// mksfxpack - offline sound effect packer for the 3DS port.
//
// Reads every Content/SoundEffects/*.xnb (PCM), band-limits it to the 3DS
// mixer rate, encodes it as DSP-ADPCM and writes one SoundEffects.pack that the
// runtime (runtime/sfxpack.cpp) loads with a single read. It then decodes the
// pack again with the runtime's own decoder (runtime/sfxpack.h) and reports the
// error against the original for every sound.
//
// Build (from the project root):
//   g++ -O2 -std=c++17 -Iruntime tools/mksfxpack.cpp -o build/mksfxpack
//
// Run:
//   build/mksfxpack "<game dir>/Content/SoundEffects" out/SoundEffects.pack
//
// Install: copy the pack to sdmc:/3ds/ladxhd/Content/SoundEffects.pack
// (`./install_3ds.sh --assets` builds, runs and uploads all of this).
// Host test: LADXHD_SFXPACK=out/SoundEffects.pack build/ladxhd-host
//
// Options:
//   --rate N        target sample rate (default 22050). Keep it equal to
//                   MIX_RATE in runtime/plat_3ds.cpp: at that rate the mixer
//                   copies samples 1:1 (no interpolation) at pitch 0, and
//                   nothing above MIX_RATE/2 can be played anyway.
//   --report FILE   per-sound TSV: spectrum, size, SNR
//   --dump-wav DIR  write the decoded result of every sound as WAV (to listen)
//   --quiet         only print the summary
//
// Sounds the tool cannot pack (stereo, compressed XNB, unknown format) are
// skipped with a warning; the game keeps loading those from their XNB.

#include "sfxpack.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <numeric>
#include <string>
#include <vector>

namespace mk {

// ---------------------------------------------------------------- XNB input
struct Source {
    std::string name;
    int rate = 0;
    int loopStart = 0, loopLen = 0, durationMs = 0;
    std::vector<int16_t> pcm;   // mono
};

static bool readFile(const std::string& path, std::vector<uint8_t>& out) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
    std::fseek(f, 0, SEEK_END);
    long sz = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    out.resize(sz > 0 ? (size_t)sz : 0);
    size_t got = sz > 0 ? std::fread(out.data(), 1, (size_t)sz, f) : 0;
    std::fclose(f);
    return got == out.size();
}

struct Reader {
    const std::vector<uint8_t>& b;
    size_t pos;
    bool ok = true;
    bool need(size_t n) { if (pos + n > b.size()) ok = false; return ok; }
    uint8_t u8() { if (!need(1)) return 0; return b[pos++]; }
    uint16_t u16() { if (!need(2)) return 0; uint16_t v; std::memcpy(&v, &b[pos], 2); pos += 2; return v; }
    uint32_t u32() { if (!need(4)) return 0; uint32_t v; std::memcpy(&v, &b[pos], 4); pos += 4; return v; }
    uint32_t v7() { uint32_t r = 0; int sh = 0; for (;;) { uint8_t c = u8(); r |= (uint32_t)(c & 0x7F) << sh; if (!(c & 0x80) || !ok) break; sh += 7; } return r; }
    std::string str() { uint32_t n = v7(); if (!need(n)) return {}; std::string s((const char*)&b[pos], n); pos += n; return s; }
};

// Mirrors ContentManager::loadAsset + readXnbSoundEffect in runtime/xna.cpp.
static bool loadXnbSound(const std::string& path, Source& out, std::string& why) {
    std::vector<uint8_t> bytes;
    if (!readFile(path, bytes)) { why = "cannot read"; return false; }
    if (bytes.size() < 10 || bytes[0] != 'X' || bytes[1] != 'N' || bytes[2] != 'B') { why = "not an XNB"; return false; }
    if (bytes[5] & 0xC0u) { why = "compressed XNB"; return false; }
    Reader r{bytes, 10};
    uint32_t numReaders = r.v7();
    std::vector<std::string> readers;
    for (uint32_t i = 0; i < numReaders && r.ok; i++) { readers.push_back(r.str()); (void)r.u32(); }
    (void)r.v7();
    uint32_t tid = r.v7();
    if (!r.ok || tid == 0 || tid > readers.size()) { why = "bad XNB header"; return false; }
    if (readers[tid - 1].find("SoundEffectReader") == std::string::npos) { why = "not a SoundEffect"; return false; }

    uint32_t fmtSize = r.u32();
    size_t fmtStart = r.pos;
    uint16_t tag = r.u16();
    uint16_t ch = r.u16();
    uint32_t rate = r.u32();
    (void)r.u32();
    (void)r.u16();
    uint16_t bits = r.u16();
    r.pos = fmtStart + fmtSize;
    uint32_t dataSize = r.u32();
    if (!r.ok || !r.need(dataSize)) { why = "truncated"; return false; }
    const uint8_t* d = &bytes[r.pos];
    r.pos += dataSize;
    out.loopStart = (int)r.u32();
    out.loopLen = (int)r.u32();
    out.durationMs = (int)r.u32();
    if (!r.ok) { why = "truncated"; return false; }
    if (ch != 1) { why = "not mono"; return false; }
    if (rate == 0) { why = "bad rate"; return false; }
    out.rate = (int)rate;

    if (tag == 1 && bits == 16) {
        out.pcm.resize(dataSize / 2);
        std::memcpy(out.pcm.data(), d, out.pcm.size() * 2);
    } else if (tag == 1 && bits == 8) {
        out.pcm.resize(dataSize);
        for (size_t i = 0; i < dataSize; i++) out.pcm[i] = (int16_t)(((int)d[i] - 128) << 8);
    } else if (tag == 3 && bits == 32) {
        out.pcm.resize(dataSize / 4);
        for (size_t i = 0; i < out.pcm.size(); i++) {
            float f; std::memcpy(&f, d + i * 4, 4);
            f = std::max(-1.0f, std::min(1.0f, f));
            out.pcm[i] = (int16_t)(f * 32767.0f);
        }
    } else { why = "unsupported sample format"; return false; }
    if (out.pcm.empty()) { why = "empty"; return false; }
    return true;
}

// ---------------------------------------------------------------- resampler
// Kaiser-windowed sinc, exact polyphase for the rational ratio outRate/inRate.
// Stopband starts at the lower Nyquist (nothing aliases), ~96 dB attenuation,
// passband flat up to 0.93 x Nyquist. Zero phase: output sample n sits at
// input time n * inRate / outRate + offset.
static double besselI0(double x) {
    double s = 1, t = 1;
    for (int k = 1; k < 64; k++) { t *= (x / (2.0 * k)) * (x / (2.0 * k)); s += t; if (t < 1e-17 * s) break; }
    return s;
}

static std::vector<double> resample(const std::vector<double>& in, int inRate, int outRate, double offset = 0.0) {
    if (inRate == outRate && offset == 0.0) return in;
    int g = std::gcd(inRate, outRate);
    const int L = outRate / g, M = inRate / g;        // out = in * L / M
    const double lowNyq = 0.5 * std::min(inRate, outRate);
    const double trans = 0.07 * lowNyq;               // transition band width (Hz)
    const double fc = (lowNyq - 0.5 * trans) / inRate;   // cutoff, cycles per input sample
    const double atten = 96.0;
    const double beta = 0.1102 * (atten - 8.7);
    const double dw = 2.0 * M_PI * trans / inRate;
    const int half = (int)std::ceil((atten - 8.0) / (2.285 * dw) / 2.0) + 1;   // taps on each side
    const int taps = 2 * half;
    const double i0b = besselI0(beta);

    size_t outLen = (size_t)(((uint64_t)in.size() * L + M / 2) / M);
    std::vector<double> out(outLen);
    std::vector<std::vector<double>> bank(L);
    const long n = (long)in.size();
    for (size_t o = 0; o < outLen; o++) {
        // input position = o * M / L + offset
        double posFrac = (double)(((uint64_t)o * M) % L) / L + offset;
        long ipos = (long)(((uint64_t)o * M) / L) + (long)std::floor(posFrac);
        double frac = posFrac - std::floor(posFrac);
        std::vector<double>& w = bank[o % L];
        if (w.empty()) {
            w.resize(taps);
            double sum = 0;
            for (int k = 0; k < taps; k++) {
                double t = (double)(k - half + 1) - frac;    // distance (input samples) from the output instant
                double x = t / half;
                double win = (std::fabs(x) >= 1.0) ? 0.0 : besselI0(beta * std::sqrt(1.0 - x * x)) / i0b;
                double a = 2.0 * M_PI * fc * t;
                double s = (std::fabs(a) < 1e-12) ? 1.0 : std::sin(a) / a;
                w[k] = 2.0 * fc * s * win;
                sum += w[k];
            }
            for (double& v : w) v /= sum;   // unity DC gain for every phase
        }
        double acc = 0;
        long first = ipos - half + 1;
        int k0 = (int)std::max(0L, -first);
        int k1 = (int)std::min((long)taps, n - first);
        for (int k = k0; k < k1; k++) acc += w[k] * in[(size_t)(first + k)];
        out[o] = acc;
    }
    return out;
}

static std::vector<double> toDouble(const std::vector<int16_t>& v) { return std::vector<double>(v.begin(), v.end()); }

static std::vector<int16_t> toInt16(const std::vector<double>& v, int* clipped = nullptr) {
    std::vector<int16_t> o(v.size());
    int c = 0;
    for (size_t i = 0; i < v.size(); i++) {
        double x = std::nearbyint(v[i]);
        if (x > 32767) { x = 32767; c++; }
        if (x < -32768) { x = -32768; c++; }
        o[i] = (int16_t)x;
    }
    if (clipped) *clipped = c;
    return o;
}

// ---------------------------------------------------------------- spectrum
static void fft(std::vector<std::complex<double>>& a) {
    const size_t n = a.size();
    for (size_t i = 1, j = 0; i < n; i++) {
        size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (size_t len = 2; len <= n; len <<= 1) {
        double ang = -2.0 * M_PI / (double)len;
        std::complex<double> wl(std::cos(ang), std::sin(ang));
        for (size_t i = 0; i < n; i += len) {
            std::complex<double> w(1);
            for (size_t j = 0; j < len / 2; j++) {
                auto u = a[i + j], v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wl;
            }
        }
    }
}

// Welch power spectrum (Hann, 2048 points, 50 % overlap). Returns power per bin 0..N/2.
static std::vector<double> powerSpectrum(const std::vector<int16_t>& x, int N = 2048) {
    std::vector<double> p(N / 2 + 1, 0.0);
    std::vector<std::complex<double>> buf(N);
    std::vector<double> win(N);
    for (int i = 0; i < N; i++) win[i] = 0.5 - 0.5 * std::cos(2.0 * M_PI * i / N);
    long n = (long)x.size();
    for (long start = -N / 2; start < n; start += N / 2) {
        for (int i = 0; i < N; i++) {
            long k = start + i;
            buf[i] = (k >= 0 && k < n) ? win[i] * (double)x[(size_t)k] : 0.0;
        }
        fft(buf);
        for (int i = 0; i <= N / 2; i++) p[i] += std::norm(buf[i]);
    }
    return p;
}

struct Spectrum {
    double above[3] = {};   // energy fraction above: target Nyquist, 8 kHz, 5.5125 kHz
    double roll99 = 0;      // frequency below which 99 % of the energy lies
    double roll999 = 0;     // ... 99.9 %
};

static Spectrum analyze(const std::vector<int16_t>& x, int rate, double nyq) {
    const int N = 2048;
    std::vector<double> p = powerSpectrum(x, N);
    p[0] = 0;   // ignore DC
    double total = std::accumulate(p.begin(), p.end(), 0.0);
    Spectrum s;
    if (total <= 0) return s;
    const double lim[3] = {nyq, 8000.0, 5512.5};
    double acc = 0;
    bool got99 = false, got999 = false;
    for (int i = 0; i <= N / 2; i++) {
        double f = (double)i * rate / N;
        for (int k = 0; k < 3; k++) if (f >= lim[k]) s.above[k] += p[i] / total;
        acc += p[i];
        if (!got99 && acc >= 0.99 * total) { s.roll99 = f; got99 = true; }
        if (!got999 && acc >= 0.999 * total) { s.roll999 = f; got999 = true; }
    }
    return s;
}

// ---------------------------------------------------------------- DSP-ADPCM encoder
struct Encoded {
    int16_t coef[16] = {};
    std::vector<uint8_t> data;
    int16_t loopHist1 = 0, loopHist2 = 0;
};

static inline int clamp16(int v) { return v > 32767 ? 32767 : (v < -32768 ? -32768 : v); }

// 8 predictor pairs for this sound: k-means over 14-sample frames, where each
// cluster's predictor is the least-squares order-2 LPC of its member frames and
// a frame's distance to a cluster is its (energy-normalised) prediction error.
static void trainCoefs(const std::vector<int16_t>& x, int16_t coef[16]) {
    struct St { double r00, r01, r02, r11, r12, r22, w; };
    const size_t nf = (x.size() + sfx::kFrameSamples - 1) / sfx::kFrameSamples;
    std::vector<St> st(nf);
    auto X = [&](long i) -> double { return (i >= 0 && i < (long)x.size()) ? (double)x[(size_t)i] : 0.0; };
    for (size_t f = 0; f < nf; f++) {
        St s{};
        for (int n = 0; n < sfx::kFrameSamples; n++) {
            long i = (long)f * sfx::kFrameSamples + n;
            double a = X(i), b = X(i - 1), c = X(i - 2);
            s.r00 += a * a; s.r01 += a * b; s.r02 += a * c;
            s.r11 += b * b; s.r12 += b * c; s.r22 += c * c;
        }
        // Weight: quiet frames count as much as loud ones (the ear hears the
        // noise relative to the signal), with a floor so silence is ignored.
        s.w = 1.0 / (s.r00 + 14.0 * 64.0 * 64.0);
        st[f] = s;
    }
    auto err = [](const St& s, double a1, double a2) {
        return s.r00 - 2 * a1 * s.r01 - 2 * a2 * s.r02 + a1 * a1 * s.r11 + 2 * a1 * a2 * s.r12 + a2 * a2 * s.r22;
    };
    double a1[8] = {0.0, 0.9375, 1.796875, 1.53125, 1.90625, 1.0, 2.0, 1.25};
    double a2[8] = {0.0, 0.0, -0.8125, -0.859375, -0.9375, 0.0, -1.0, -0.5};
    std::vector<int> owner(nf, 0);
    for (int iter = 0; iter < 40; iter++) {
        bool changed = false;
        for (size_t f = 0; f < nf; f++) {
            int best = 0; double be = 1e300;
            for (int k = 0; k < 8; k++) { double e = err(st[f], a1[k], a2[k]); if (e < be) { be = e; best = k; } }
            if (best != owner[f]) { owner[f] = best; changed = true; }
        }
        if (!changed && iter > 0) break;
        for (int k = 0; k < 8; k++) {
            double r01 = 0, r02 = 0, r11 = 0, r12 = 0, r22 = 0; int cnt = 0;
            for (size_t f = 0; f < nf; f++) if (owner[f] == k) {
                const St& s = st[f];
                r01 += s.w * s.r01; r02 += s.w * s.r02; r11 += s.w * s.r11; r12 += s.w * s.r12; r22 += s.w * s.r22; cnt++;
            }
            if (cnt == 0) continue;
            r11 += 1e-9; r22 += 1e-9;
            double det = r11 * r22 - r12 * r12;
            if (std::fabs(det) < 1e-12 * (r11 * r22 + 1e-30)) continue;
            double n1 = (r01 * r22 - r02 * r12) / det;
            double n2 = (r02 * r11 - r01 * r12) / det;
            // Keep the decoder's 32-bit accumulator safe and the filter sane.
            a1[k] = std::max(-3.99, std::min(3.99, n1));
            a2[k] = std::max(-3.99, std::min(3.99, n2));
        }
    }
    for (int k = 0; k < 8; k++) {
        coef[k * 2 + 0] = (int16_t)std::lrint(a1[k] * 2048.0);
        coef[k * 2 + 1] = (int16_t)std::lrint(a2[k] * 2048.0);
    }
}

// Closed-loop encode of one frame with predictor `ci` and `shift`. Returns the
// squared error; writes nibbles and the resulting history.
static double encodeFrameWith(const int16_t* x, const int16_t* coef, int ci, int shift, int h1, int h2,
                              int8_t* nibOut, int& h1Out, int& h2Out, double bail) {
    const int c1 = coef[ci * 2], c2 = coef[ci * 2 + 1];
    const int scale = 1 << shift;
    double err = 0;
    for (int n = 0; n < sfx::kFrameSamples; n++) {
        const int pred = c1 * h1 + c2 * h2;
        const int target = (int)x[n] * 2048 - pred;
        int q = (int)std::floor((double)target / (double)(scale * 2048) + 0.5);
        int bestQ = 0, bestV = 0, bestD = 1 << 30;
        for (int c = q - 1; c <= q + 1; c++) {
            int cc = c < -8 ? -8 : (c > 7 ? 7 : c);
            int v = clamp16((cc * scale * 2048 + 1024 + pred) >> 11);
            int d = std::abs(v - (int)x[n]);
            if (d < bestD) { bestD = d; bestQ = cc; bestV = v; }
        }
        nibOut[n] = (int8_t)bestQ;
        err += (double)bestD * bestD;
        if (err >= bail) return err;
        h2 = h1; h1 = bestV;
    }
    h1Out = h1; h2Out = h2;
    return err;
}

static Encoded encode(const std::vector<int16_t>& pcm, int loopStart) {
    Encoded e;
    trainCoefs(pcm, e.coef);
    const size_t nf = (pcm.size() + sfx::kFrameSamples - 1) / sfx::kFrameSamples;
    e.data.assign(nf * sfx::kFrameBytes, 0);
    const size_t loopFrame = (size_t)std::max(0, loopStart) / sfx::kFrameSamples;
    int h1 = 0, h2 = 0;
    for (size_t f = 0; f < nf; f++) {
        if (f == loopFrame) { e.loopHist1 = (int16_t)h1; e.loopHist2 = (int16_t)h2; }
        int16_t x[sfx::kFrameSamples] = {};
        for (int n = 0; n < sfx::kFrameSamples; n++) {
            size_t i = f * sfx::kFrameSamples + n;
            x[n] = i < pcm.size() ? pcm[i] : 0;
        }
        double best = 1e300; int bci = 0, bsh = 0, bh1 = 0, bh2 = 0;
        int8_t bn[sfx::kFrameSamples] = {};
        for (int ci = 0; ci < 8; ci++) {
            for (int sh = 0; sh <= 12; sh++) {
                int8_t nb[sfx::kFrameSamples]; int o1 = 0, o2 = 0;
                double er = encodeFrameWith(x, e.coef, ci, sh, h1, h2, nb, o1, o2, best);
                if (er < best) { best = er; bci = ci; bsh = sh; bh1 = o1; bh2 = o2; std::memcpy(bn, nb, sizeof bn); }
            }
        }
        uint8_t* d = &e.data[f * sfx::kFrameBytes];
        d[0] = (uint8_t)((bci << 4) | bsh);
        for (int n = 0; n < sfx::kFrameSamples; n += 2)
            d[1 + n / 2] = (uint8_t)(((bn[n] & 0xF) << 4) | (bn[n + 1] & 0xF));
        h1 = bh1; h2 = bh2;
    }
    return e;
}

// Decode with the runtime decoder, the same way the mixer walks a voice.
static std::vector<int16_t> decode(const Encoded& e, int frames, int rate, int loopStart, int loopLen) {
    sfx::Encoded d;
    d.data = e.data.data();
    d.frames = frames;
    d.rate = rate;
    d.loopStart = loopStart;
    d.loopLen = loopLen;
    std::memcpy(d.coef, e.coef, sizeof d.coef);
    d.loopHist1 = e.loopHist1;
    d.loopHist2 = e.loopHist2;
    sfx::Cursor c;
    std::vector<int16_t> out((size_t)frames);
    for (int i = 0; i < frames; i++) out[(size_t)i] = c.at(d, i);
    return out;
}

static double snrDb(const std::vector<double>& ref, const std::vector<double>& test) {
    double s = 0, n = 0;
    size_t len = std::min(ref.size(), test.size());
    for (size_t i = 0; i < len; i++) { s += ref[i] * ref[i]; double d = ref[i] - test[i]; n += d * d; }
    for (size_t i = len; i < ref.size(); i++) { s += ref[i] * ref[i]; n += ref[i] * ref[i]; }
    if (s <= 0) return 0;
    if (n <= 0) return 200;
    return 10.0 * std::log10(s / n);
}

[[maybe_unused]] static void writeWav(const std::string& path, const std::vector<int16_t>& pcm, int rate) {
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return;
    uint32_t dataBytes = (uint32_t)pcm.size() * 2, riff = 36 + dataBytes, fmtLen = 16, byteRate = (uint32_t)rate * 2, r = (uint32_t)rate;
    uint16_t tag = 1, ch = 1, align = 2, bits = 16;
    std::fwrite("RIFF", 1, 4, f); std::fwrite(&riff, 4, 1, f); std::fwrite("WAVEfmt ", 1, 8, f);
    std::fwrite(&fmtLen, 4, 1, f); std::fwrite(&tag, 2, 1, f); std::fwrite(&ch, 2, 1, f); std::fwrite(&r, 4, 1, f);
    std::fwrite(&byteRate, 4, 1, f); std::fwrite(&align, 2, 1, f); std::fwrite(&bits, 2, 1, f);
    std::fwrite("data", 1, 4, f); std::fwrite(&dataBytes, 4, 1, f);
    std::fwrite(pcm.data(), 2, pcm.size(), f);
    std::fclose(f);
}

// ---------------------------------------------------------------- per-sound result
struct Result {
    Source src;
    int rate = 0, frames = 0, loopStart = 0, loopLen = 0, clipped = 0;
    Encoded enc;
    Spectrum spec;
    double peakDb = 0, rmsDb = 0;
    double snrCodec = 0;   // decoded vs band-limited reference, at the pack rate
    double snrTotal = 0;   // decoded (resampled back) vs the original file
    double snrBand = 0;    // band-limited reference (resampled back) vs original: the ceiling for snrTotal
    std::vector<int16_t> ref, decoded;
};

[[maybe_unused]] static Result process(Source src, int targetRate) {
    Result r;
    r.src = std::move(src);
    const Source& s = r.src;
    // Never upsample: a source already at or below the target keeps its rate.
    r.rate = std::min(s.rate, targetRate);
    std::vector<double> in = toDouble(s.pcm);
    std::vector<double> refD = resample(in, s.rate, r.rate);
    r.ref = toInt16(refD, &r.clipped);
    r.frames = (int)r.ref.size();

    // Loop points, mapped to the new rate. A loop that ran to the end still does.
    const double ratio = (double)r.rate / (double)s.rate;
    const bool srcLoopValid = s.loopLen > 0 && s.loopStart >= 0 && s.loopStart < (int)s.pcm.size();
    if (srcLoopValid) {
        r.loopStart = std::min(r.frames - 1, (int)std::lrint(s.loopStart * ratio));
        if (s.loopStart + s.loopLen >= (int)s.pcm.size()) r.loopLen = r.frames - r.loopStart;
        else r.loopLen = std::max(1, std::min(r.frames - r.loopStart, (int)std::lrint(s.loopLen * ratio)));
    } else {
        r.loopStart = 0;
        r.loopLen = s.loopLen > 0 ? r.frames : 0;
    }

    r.enc = encode(r.ref, r.loopStart);
    r.decoded = decode(r.enc, r.frames, r.rate, r.loopStart, r.loopLen);

    double peak = 0, sq = 0;
    for (int16_t v : s.pcm) { peak = std::max(peak, std::fabs((double)v)); sq += (double)v * v; }
    r.peakDb = peak > 0 ? 20 * std::log10(peak / 32768.0) : -120;
    r.rmsDb = sq > 0 ? 10 * std::log10(sq / s.pcm.size() / (32768.0 * 32768.0)) : -120;
    r.spec = analyze(s.pcm, s.rate, 0.5 * targetRate);

    r.snrCodec = snrDb(toDouble(r.ref), toDouble(r.decoded));
    r.snrTotal = snrDb(in, resample(toDouble(r.decoded), r.rate, s.rate));
    r.snrBand = snrDb(in, resample(toDouble(r.ref), r.rate, s.rate));
    return r;
}

} // namespace mk

#ifndef MKSFXPACK_NO_MAIN
int main(int argc, char** argv) {
    namespace fs = std::filesystem;
    int targetRate = 22050;
    std::string reportPath, dumpDir, inDir, outPath;
    bool quiet = false;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "--rate" && i + 1 < argc) targetRate = std::atoi(argv[++i]);
        else if (a == "--report" && i + 1 < argc) reportPath = argv[++i];
        else if (a == "--dump-wav" && i + 1 < argc) dumpDir = argv[++i];
        else if (a == "--quiet") quiet = true;
        else if (inDir.empty()) inDir = a;
        else if (outPath.empty()) outPath = a;
        else { std::fprintf(stderr, "unexpected argument: %s\n", a.c_str()); return 2; }
    }
    if (inDir.empty() || outPath.empty() || targetRate < 4000 || targetRate > 48000) {
        std::fprintf(stderr, "usage: %s [--rate 22050] [--report FILE.tsv] [--dump-wav DIR] [--quiet] <Content/SoundEffects dir> <out/SoundEffects.pack>\n", argv[0]);
        return 2;
    }

    std::vector<std::string> files;
    std::error_code ec;
    for (const auto& de : fs::directory_iterator(inDir, ec)) {
        std::string ext = de.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        if (de.is_regular_file() && ext == ".xnb") files.push_back(de.path().string());
    }
    if (ec || files.empty()) { std::fprintf(stderr, "no .xnb files in %s\n", inDir.c_str()); return 1; }
    std::sort(files.begin(), files.end());

    std::vector<mk::Result> results;
    uint64_t srcBytes = 0;
    int skipped = 0;
    for (const std::string& path : files) {
        mk::Source src;
        std::string why;
        src.name = fs::path(path).stem().string();
        if (src.name.size() >= sizeof(sfx::PackEntry::name)) why = "name too long";
        if (!why.empty() || !mk::loadXnbSound(path, src, why)) {
            std::fprintf(stderr, "skip %s: %s (stays on the XNB path)\n", src.name.c_str(), why.c_str());
            skipped++;
            continue;
        }
        srcBytes += (uint64_t)fs::file_size(path);
        results.push_back(mk::process(std::move(src), targetRate));
        const mk::Result& r = results.back();
        if (!quiet)
            std::printf("%-14s %5d Hz %7.3f s -> %5d Hz %7d bytes  codec SNR %5.1f dB  vs original %5.1f dB (band limit %5.1f)  >%d Hz: %.4f%%\n",
                        r.src.name.c_str(), r.src.rate, (double)r.src.pcm.size() / r.src.rate, r.rate, (int)r.enc.data.size(),
                        r.snrCodec, r.snrTotal, r.snrBand, targetRate / 2, 100.0 * r.spec.above[0]);
    }
    if (results.empty()) { std::fprintf(stderr, "nothing to pack\n"); return 1; }
    std::sort(results.begin(), results.end(), [](const mk::Result& a, const mk::Result& b) { return a.src.name < b.src.name; });

    // ---- write the pack
    sfx::PackHeader hdr{};
    hdr.magic = sfx::kPackMagic;
    hdr.version = sfx::kPackVersion;
    hdr.codec = sfx::kCodecDspAdpcm;
    hdr.count = (uint32_t)results.size();
    hdr.entrySize = sizeof(sfx::PackEntry);
    hdr.dataOffset = (uint32_t)(sizeof(sfx::PackHeader) + results.size() * sizeof(sfx::PackEntry));
    std::vector<sfx::PackEntry> entries(results.size());
    uint32_t off = hdr.dataOffset;
    for (size_t i = 0; i < results.size(); i++) {
        const mk::Result& r = results[i];
        sfx::PackEntry& e = entries[i];
        std::memset(&e, 0, sizeof e);
        std::memcpy(e.name, r.src.name.data(), r.src.name.size());
        e.dataOffset = off;
        e.dataBytes = (uint32_t)r.enc.data.size();
        e.frames = r.frames;
        e.rate = r.rate;
        e.loopStart = r.loopStart;
        e.loopLen = r.loopLen;
        e.durationMs = r.src.durationMs;
        e.srcFrames = (int32_t)r.src.pcm.size();
        e.srcRate = r.src.rate;
        std::memcpy(e.coef, r.enc.coef, sizeof e.coef);
        e.loopHist1 = r.enc.loopHist1;
        e.loopHist2 = r.enc.loopHist2;
        off += e.dataBytes;   // always a multiple of 8
    }
    hdr.fileSize = off;

    if (fs::path(outPath).has_parent_path()) fs::create_directories(fs::path(outPath).parent_path(), ec);
    FILE* f = std::fopen(outPath.c_str(), "wb");
    if (!f) { std::fprintf(stderr, "cannot write %s\n", outPath.c_str()); return 1; }
    bool ok = std::fwrite(&hdr, sizeof hdr, 1, f) == 1 &&
              std::fwrite(entries.data(), sizeof(sfx::PackEntry), entries.size(), f) == entries.size();
    for (const mk::Result& r : results) ok = ok && std::fwrite(r.enc.data.data(), 1, r.enc.data.size(), f) == r.enc.data.size();
    ok = (std::fclose(f) == 0) && ok;
    if (!ok) { std::fprintf(stderr, "write error on %s\n", outPath.c_str()); return 1; }

    // ---- report
    if (!reportPath.empty()) {
        FILE* rf = std::fopen(reportPath.c_str(), "w");
        if (rf) {
            std::fprintf(rf, "name\tsrc_rate\tsrc_frames\tseconds\tduration_ms\tloop_start\tloop_len\tpeak_dbfs\trms_dbfs\t"
                             "pct_above_nyquist\tpct_above_8k\tpct_above_5k5\trolloff99_hz\trolloff999_hz\t"
                             "rate\tframes\tbytes\tclipped\tsnr_codec_db\tsnr_vs_original_db\tsnr_bandlimit_db\n");
            for (const mk::Result& r : results)
                std::fprintf(rf, "%s\t%d\t%zu\t%.4f\t%d\t%d\t%d\t%.2f\t%.2f\t%.5f\t%.5f\t%.5f\t%.0f\t%.0f\t%d\t%d\t%zu\t%d\t%.2f\t%.2f\t%.2f\n",
                             r.src.name.c_str(), r.src.rate, r.src.pcm.size(), (double)r.src.pcm.size() / r.src.rate, r.src.durationMs,
                             r.src.loopStart, r.src.loopLen, r.peakDb, r.rmsDb, 100 * r.spec.above[0], 100 * r.spec.above[1], 100 * r.spec.above[2],
                             r.spec.roll99, r.spec.roll999, r.rate, r.frames, r.enc.data.size(), r.clipped, r.snrCodec, r.snrTotal, r.snrBand);
            std::fclose(rf);
        }
    }
    if (!dumpDir.empty()) {
        fs::create_directories(dumpDir, ec);
        for (const mk::Result& r : results) mk::writeWav((fs::path(dumpDir) / (r.src.name + ".wav")).string(), r.decoded, r.rate);
    }

    // ---- summary
    auto stats = [&](double mk::Result::*m, double& mn, double& med, double& mean) {
        std::vector<double> v;
        for (const mk::Result& r : results) v.push_back(r.*m);
        std::sort(v.begin(), v.end());
        mn = v.front(); med = v[v.size() / 2]; mean = std::accumulate(v.begin(), v.end(), 0.0) / v.size();
    };
    double seconds = 0, sigTot = 0, noiseCodec = 0;
    int clipped = 0;
    for (const mk::Result& r : results) {
        seconds += (double)r.src.pcm.size() / r.src.rate;
        clipped += r.clipped;
        for (size_t i = 0; i < r.ref.size(); i++) {
            double a = r.ref[i], d = a - r.decoded[i];
            sigTot += a * a; noiseCodec += d * d;
        }
    }
    double a, b, c;
    std::printf("\n%zu sounds packed, %d skipped, %.1f s of audio\n", results.size(), skipped, seconds);
    std::printf("source XNB: %.2f MB   pack: %.2f MB (%u bytes) at <= %d Hz, %.2f bits/sample\n",
                srcBytes / 1048576.0, hdr.fileSize / 1048576.0, hdr.fileSize, targetRate, 8.0 * sfx::kFrameBytes / sfx::kFrameSamples);
    stats(&mk::Result::snrCodec, a, b, c);
    std::printf("codec SNR (decoded vs band-limited reference): min %.1f  median %.1f  mean %.1f dB; pooled over all samples %.1f dB\n",
                a, b, c, noiseCodec > 0 ? 10 * std::log10(sigTot / noiseCodec) : 200.0);
    stats(&mk::Result::snrTotal, a, b, c);
    std::printf("SNR vs original file (includes everything above %d Hz that was removed): min %.1f  median %.1f  mean %.1f dB\n",
                targetRate / 2, a, b, c);
    stats(&mk::Result::snrBand, a, b, c);
    std::printf("  ceiling from band-limiting alone:                                   min %.1f  median %.1f  mean %.1f dB\n", a, b, c);
    std::printf("samples clipped by band-limiting overshoot: %d\n", clipped);
    std::printf("wrote %s\n", outPath.c_str());
    return 0;
}
#endif
