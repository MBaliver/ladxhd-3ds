// sfxpack_test - host check of a SoundEffects.pack against the original XNBs.
//
// Loads the pack through the runtime loader (runtime/sfxpack.cpp), then plays
// every sound through a copy of the platform mixer's voice loop and checks:
//   1. every XNB has a pack entry with the same Duration the XNB path reports;
//   2. a one-shot voice at the pack rate produces exactly `frames` samples, and
//      their energy / waveform match the original (band-limited) sound;
//   3. the in-mixer incremental decoder (sfx::Cursor) is bit-identical to mixing
//      the fully decoded PCM, for several pitches, mixer rates, block sizes and
//      with looping (wrap-around included).
//
// Build (from the project root):
//   g++ -O2 -std=c++17 -Iruntime tools/sfxpack_test.cpp runtime/sfxpack.cpp -o build/sfxpack_test
// Run:
//   build/sfxpack_test "<game dir>/Content/SoundEffects" out/SoundEffects.pack
// Exit code 0 = all checks passed.

#define MKSFXPACK_NO_MAIN
#include "mksfxpack.cpp"   // XNB reader, resampler, SNR helpers (and sfxpack.h)

namespace plat { const char* dataRoot() { return "."; } }   // only used when LADXHD_SFXPACK is unset

namespace {

// Same structure as Sound / Voice in runtime/plat_3ds.cpp and plat_sdl.cpp.
struct Sound {
    std::vector<int16_t> pcm;
    int frames = 0, channels = 1, rate = 0, loopStart = 0, loopLen = 0;
    bool encoded = false;
    sfx::Encoded enc;
};
struct Voice {
    Sound* sound = nullptr;
    double pos = 0.0;
    float vol = 1.0f, pitch = 0.0f, pan = 0.0f;
    bool loop = false, playing = true;
    sfx::Cursor dec;
};

// The mono voice loop of mixAudioBlock()/audioCallback(), verbatim.
int mixVoice(Voice* v, float* mix, int outFrames, int mixRate) {
    Sound* s = v->sound;
    int produced = 0;
    float p = std::clamp(v->pan, -1.0f, 1.0f);
    float vol = std::max(0.0f, v->vol);
    float leftGain = vol * (p <= 0.0f ? 1.0f : 1.0f - p);
    double pitchScale = std::pow(2.0, std::clamp((double)v->pitch, -1.0, 1.0));
    double step = ((double)s->rate / (double)mixRate) * pitchScale;
    int lStart = (s->loopLen > 0 && s->loopStart >= 0 && s->loopStart < s->frames) ? s->loopStart : 0;
    int lEnd = (s->loopLen > 0 && lStart + s->loopLen <= s->frames) ? (lStart + s->loopLen) : s->frames;
    for (int i = 0; i < outFrames; ++i) {
        if (v->loop && lEnd > lStart) {
            if (v->pos >= lEnd) v->pos = lStart + std::fmod(v->pos - lStart, (double)(lEnd - lStart));
        } else if (v->pos >= s->frames) {
            v->playing = false;
            break;
        }
        int idx0 = (int)v->pos;
        if (idx0 < 0) idx0 = 0;
        if (idx0 >= s->frames) idx0 = s->frames - 1;
        int idx1 = idx0 + 1;
        if (v->loop && lEnd > lStart && idx1 >= lEnd) idx1 = lStart;
        else if (idx1 >= s->frames) idx1 = idx0;
        float frac = (float)(v->pos - (double)idx0);
        float s0, s1;
        if (s->encoded) {
            s0 = (float)v->dec.at(s->enc, idx0);
            s1 = (idx1 == idx0) ? s0 : (idx1 < idx0 ? (float)s->enc.loopSample : (float)v->dec.at(s->enc, idx1));
        } else {
            s0 = (float)s->pcm[(size_t)idx0];
            s1 = (float)s->pcm[(size_t)idx1];
        }
        mix[i] = (s0 * (1.0f - frac) + s1 * frac) * leftGain;
        produced++;
        v->pos += step;
    }
    return produced;
}

std::vector<float> play(Sound* s, float pitch, bool loop, int mixRate, int block, size_t maxOut) {
    Voice v;
    v.sound = s;
    v.pitch = pitch;
    v.loop = loop;
    std::vector<float> out, buf((size_t)block);
    while (v.playing && out.size() < maxOut) {
        int n = mixVoice(&v, buf.data(), block, mixRate);
        out.insert(out.end(), buf.begin(), buf.begin() + n);
    }
    if (out.size() > maxOut) out.resize(maxOut);
    return out;
}

double rmsDb(const std::vector<double>& v) {
    double s = 0;
    for (double x : v) s += x * x;
    return (s > 0 && !v.empty()) ? 10 * std::log10(s / v.size() / (32768.0 * 32768.0)) : -200;
}

} // namespace

int main(int argc, char** argv) {
    namespace fs = std::filesystem;
    if (argc < 3) {
        std::fprintf(stderr, "usage: %s <Content/SoundEffects dir> <SoundEffects.pack>\n", argv[0]);
        return 2;
    }
    setenv("LADXHD_SFXPACK", argv[2], 1);

    std::vector<std::string> files;
    for (const auto& de : fs::directory_iterator(argv[1]))
        if (de.path().extension() == ".xnb") files.push_back(de.path().string());
    std::sort(files.begin(), files.end());

    int failures = 0, checked = 0, missing = 0;
    long variants = 0;
    double worstDur = 0, worstEnergyRef = 0, worstEnergySrc = 0, minSnr = 1e9, sumSnr = 0, sumEnergySrc = 0;
    size_t pcmBytesAt48k = 0, pcmBytesNow = 0;
    std::vector<double> energySrc;

    for (const std::string& path : files) {
        mk::Source src;
        std::string why;
        src.name = fs::path(path).stem().string();
        if (!mk::loadXnbSound(path, src, why)) { std::printf("%-14s not packable (%s): XNB fallback\n", src.name.c_str(), why.c_str()); continue; }
        const sfx::Loaded* l = sfx::find("Content", src.name.c_str());
        if (!l) { std::printf("%-14s MISSING from the pack\n", src.name.c_str()); missing++; failures++; continue; }
        checked++;
        const sfx::Encoded& e = l->enc;
        bool ok = true;
        auto fail = [&](const char* what) { std::printf("%-14s FAIL: %s\n", src.name.c_str(), what); ok = false; };

        // 1. duration: what SoundEffect::fromPack reports vs what the XNB path reports
        double durXnb = src.durationMs > 0 ? src.durationMs / 1000.0 : (double)src.pcm.size() / src.rate;
        double durPack = l->durationMs > 0 ? l->durationMs / 1000.0 : (double)l->srcFrames / l->srcRate;
        if (durXnb != durPack) fail("Duration differs from the XNB");
        double played = (double)e.frames / e.rate, real = (double)src.pcm.size() / src.rate;
        worstDur = std::max(worstDur, std::fabs(played - real));
        if (std::fabs(played - real) > 1.0 / e.rate) fail("playback length differs by more than one sample");

        // Fully decoded PCM = the reference for the incremental decoder.
        Sound enc, pcm;
        enc.frames = pcm.frames = e.frames;
        enc.rate = pcm.rate = e.rate;
        enc.loopStart = pcm.loopStart = e.loopStart;
        enc.loopLen = pcm.loopLen = e.loopLen;
        enc.encoded = true;
        enc.enc = e;
        {
            sfx::Cursor c;
            pcm.pcm.resize((size_t)e.frames);
            for (int i = 0; i < e.frames; i++) pcm.pcm[(size_t)i] = c.at(e, i);
        }
        if (e.loopSample != pcm.pcm[(size_t)e.loopStart]) fail("loopSample mismatch");

        // 2. one-shot at the pack rate: length, energy, waveform
        std::vector<float> shot = play(&enc, 0.0f, false, e.rate, 1024, (size_t)e.frames + 4096);
        if ((int)shot.size() != e.frames) fail("one-shot did not produce exactly `frames` samples");
        std::vector<double> out(shot.begin(), shot.end());
        std::vector<double> in = mk::toDouble(src.pcm);
        std::vector<double> ref = mk::resample(in, src.rate, e.rate);
        double dRef = rmsDb(out) - rmsDb(ref), dSrc = rmsDb(out) - rmsDb(in);
        double snr = mk::snrDb(ref, out);
        worstEnergyRef = std::max(worstEnergyRef, std::fabs(dRef));
        worstEnergySrc = std::max(worstEnergySrc, std::fabs(dSrc));
        energySrc.push_back(dSrc);
        sumEnergySrc += dSrc;
        minSnr = std::min(minSnr, snr);
        sumSnr += snr;
        if (std::fabs(dRef) > 0.5) fail("energy differs from the band-limited original by more than 0.5 dB");
        if (snr < 15.0) fail("SNR below 15 dB");

        // 3. incremental decoder == decoded PCM, in every playback mode
        const float pitches[] = {0.0f, -1.0f, -0.37f, 0.5f, 1.0f};
        const int rates[] = {22050, 32728, 44100};
        const int blocks[] = {1024, 367};
        for (float pitch : pitches) for (int mr : rates) for (int blk : blocks) for (int loop = 0; loop < 2; loop++) {
            size_t maxOut = loop ? (size_t)(2.6 * e.frames * mr / e.rate / std::pow(2.0, pitch)) + 3000 : (size_t)1 << 30;
            std::vector<float> a = play(&enc, pitch, loop != 0, mr, blk, maxOut);
            std::vector<float> b = play(&pcm, pitch, loop != 0, mr, blk, maxOut);
            variants++;
            if (a.size() != b.size() || std::memcmp(a.data(), b.data(), a.size() * sizeof(float)) != 0) {
                char msg[160];
                std::snprintf(msg, sizeof msg, "incremental decode differs (pitch %.2f, mixer %d Hz, block %d, loop %d)", pitch, mr, blk, loop);
                fail(msg);
            }
        }
        pcmBytesAt48k += src.pcm.size() * 2;
        pcmBytesNow += src.pcm.size();   // today's 3DS path keeps half the frames as PCM16
        if (!ok) failures++;
    }

    std::sort(energySrc.begin(), energySrc.end());
    std::printf("\n%d sounds checked, %d missing, %ld playback variants compared bit-for-bit\n", checked, missing, variants);
    if (checked > 0) {
        std::printf("playback length vs original: worst difference %.3f ms\n", worstDur * 1000.0);
        std::printf("energy vs band-limited original: worst |diff| %.3f dB\n", worstEnergyRef);
        std::printf("energy vs full-band original:    median %.2f dB, mean %.2f dB, worst %.2f dB (content above the pack Nyquist)\n",
                    energySrc[energySrc.size() / 2], sumEnergySrc / checked, energySrc.front());
        std::printf("SNR vs band-limited original:    min %.1f dB, mean %.1f dB\n", minSnr, sumSnr / checked);
        std::printf("memory: pack %.2f MB; same sounds as PCM16 at 48 kHz %.2f MB, as today's halved PCM %.2f MB\n",
                    sfx::packBytes() / 1048576.0, pcmBytesAt48k / 1048576.0, pcmBytesNow / 1048576.0);
    }
    std::printf(failures ? "RESULT: %d FAILED\n" : "RESULT: all checks passed\n", failures);
    return failures ? 1 : 0;
}
