// Sound effect pack: every Content/SoundEffects/*.xnb pre-converted offline by
// tools/mksfxpack.cpp into one file (Content/SoundEffects.pack).
//
// Why: the 164 XNB effects are 21 MB of 48 kHz PCM16. Loading them took ~8.7 s
// at boot and (even halved to 24 kHz) held ~10.5 MB of the 3DS main heap. The
// pack stores them band-limited at the mixer rate and compressed ~3.5:1, is
// read with a single exact-size read and is never expanded: voices decode
// straight out of it, 14 samples at a time, inside the mixer.
//
// Codec: GameCube/3DS "DSP-ADPCM" (the same bitstream ndsp's NDSP_FORMAT_ADPCM
// plays): 8-byte frames = 1 header byte (predictor << 4 | shift) + 14 signed
// nibbles, 2nd-order prediction with 8 coefficient pairs per sound.
//
// This header is shared by the runtime (both platform mixers) and by the
// offline tool, so the tool verifies with the exact decoder the game runs.
#pragma once
#include <cstddef>
#include <cstdint>

namespace sfx {

constexpr int kFrameSamples = 14;   // samples per ADPCM frame
constexpr int kFrameBytes = 8;      // bytes per ADPCM frame

// One encoded mono sound. `data` is borrowed (points into the pack blob, which
// lives for the whole run) and everything here is immutable after creation, so
// the mixer can read it without locking.
struct Encoded {
    const uint8_t* data = nullptr;  // ceil(frames / 14) frames of 8 bytes
    int32_t frames = 0;             // sample count
    int32_t rate = 0;               // Hz
    int32_t loopStart = 0;          // samples, at `rate`
    int32_t loopLen = 0;            // samples, at `rate` (0 = whole sound)
    int16_t coef[16] = {};          // 8 x (c1, c2), 2048 = 1.0
    int16_t loopHist1 = 0;          // decoder history at the start of the frame
    int16_t loopHist2 = 0;          //   that contains loopStart
    int16_t loopSample = 0;         // decoded sample at loopStart (filled by the loader)
};

inline void decodeFrame(const uint8_t* src, const int16_t* coef, int16_t& h1, int16_t& h2, int16_t* out) {
    const int32_t shift = src[0] & 0x0F;
    const int32_t ci = (src[0] >> 4) & 7;
    const int32_t c1 = coef[ci * 2 + 0];
    const int32_t c2 = coef[ci * 2 + 1];
    const int32_t scale = (int32_t)1 << (shift > 12 ? 12 : shift);
    int32_t a = h1, b = h2;
    for (int n = 0; n < kFrameSamples; ++n) {
        int32_t nib = (n & 1) ? (src[1 + (n >> 1)] & 0x0F) : (src[1 + (n >> 1)] >> 4);
        if (nib >= 8) nib -= 16;
        int32_t v = (nib * scale * 2048 + 1024 + c1 * a + c2 * b) >> 11;
        if (v > 32767) v = 32767;
        if (v < -32768) v = -32768;
        out[n] = (int16_t)v;
        b = a;
        a = v;
    }
    h1 = (int16_t)a;
    h2 = (int16_t)b;
}

// Per-voice decoder state. Plain data, lives inside the platform Voice, never
// allocates. The mixer asks for samples by index; indices normally only move
// forward (by the resampling step), so each call decodes at most a frame or
// two. A backwards jump (loop wrap, restart) reseeks from the loop context or
// from the start of the sound.
struct Cursor {
    int32_t base = -1;              // index of buf[0]; -1 = nothing decoded yet
    int16_t h1 = 0, h2 = 0;         // history after buf
    int16_t prev = 0;               // sample at base - 1
    int16_t buf[kFrameSamples] = {};

    void reset() { base = -1; h1 = h2 = prev = 0; }

    inline int16_t at(const Encoded& e, int32_t i) {
        if (i < 0) i = 0;
        if (i >= e.frames) i = e.frames - 1;
        if (base >= 0) {
            const int32_t d = i - base;
            if (d >= 0 && d < kFrameSamples) return buf[d];
            if (d == -1) return prev;
        }
        if (base < 0 || i < base) {
            const int32_t loopBase = (e.loopStart / kFrameSamples) * kFrameSamples;
            if (loopBase > 0 && i >= loopBase) {
                base = loopBase - kFrameSamples;
                h1 = e.loopHist1;
                h2 = e.loopHist2;
            } else {
                base = -kFrameSamples;
                h1 = h2 = 0;
            }
        }
        while (i >= base + kFrameSamples) {
            prev = h1;
            base += kFrameSamples;
            decodeFrame(e.data + (size_t)(base / kFrameSamples) * kFrameBytes, e.coef, h1, h2, buf);
        }
        return buf[i - base];
    }
};

// ---------------------------------------------------------------- pack file
// Little-endian, written by tools/mksfxpack.cpp.
//   PackHeader
//   PackEntry[count]        sorted by name
//   ADPCM frames            each sound 8-byte aligned
constexpr uint32_t kPackMagic = 0x50584653u;   // "SFXP"
constexpr uint16_t kPackVersion = 1;
constexpr uint16_t kCodecDspAdpcm = 1;

struct PackHeader {
    uint32_t magic;
    uint16_t version;
    uint16_t codec;
    uint32_t count;
    uint32_t entrySize;      // sizeof(PackEntry)
    uint32_t dataOffset;     // first byte of sample data
    uint32_t fileSize;       // whole file; a truncated upload is rejected
    uint32_t reserved[2];
};
static_assert(sizeof(PackHeader) == 32, "PackHeader layout");

struct PackEntry {
    char name[32];           // asset name without folder/extension, zero padded
    uint32_t dataOffset;     // from the start of the file
    uint32_t dataBytes;
    int32_t frames;          // samples stored
    int32_t rate;            // Hz stored
    int32_t loopStart;       // samples, at `rate`
    int32_t loopLen;
    int32_t durationMs;      // the XNB's duration field (0 = not set)
    int32_t srcFrames;       // original sample count / rate: SoundEffect.Duration
    int32_t srcRate;         //   is computed from these, exactly as for the XNB
    int16_t coef[16];
    int16_t loopHist1;
    int16_t loopHist2;
};
static_assert(sizeof(PackEntry) == 104, "PackEntry layout");

// Runtime loader (sfxpack.cpp; not linked into the offline tool). The pack is looked up once, lazily:
//   $LADXHD_SFXPACK (host testing), else <dataRoot>/<contentDir>/SoundEffects.pack.
// Missing or invalid pack => find() returns nullptr and callers fall back to
// the XNB files.
struct Loaded {
    Encoded enc;
    int32_t durationMs;
    int32_t srcFrames;
    int32_t srcRate;
};
// `name` is the asset name without folder or extension ("D360-01-01");
// compared case-insensitively like the SD card's FAT would.
const Loaded* find(const char* contentDir, const char* name);
size_t packBytes();     // heap held by the pack (0 = no pack)
int packCount();

} // namespace sfx
