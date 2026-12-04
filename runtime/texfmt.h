// Native PICA200 texel formats: one definition of how an RGBA8 pixel is stored
// in each format, what the GPU reads back from it, and which format a given
// image should use. Header-only and dependency-free so the 3DS platform layer
// (plat_3ds.cpp), the texture pack (texpack.cpp), the offline tool and the
// tests all run literally the same code.
//
// Format choice (chooseFormat), in order:
//  1. The smallest format that reproduces every visible pixel EXACTLY as the GPU
//     expands it (5 bits -> (v << 3) | (v >> 2), 6 bits -> (v << 2) | (v >> 4),
//     4 bits -> v * 17):
//       1 byte/texel   L8 (opaque grey), A8 (black + alpha), LA4 (grey + alpha, 4 bits each)
//       2 bytes/texel  RGB565 (opaque), RGBA5551 (alpha 0/255), LA8 (grey + alpha), RGBA4
//  2. Flat-colour art (at most kFlatColours distinct visible colours, i.e. pixel
//     art, no gradients) whose alpha is all 255 or all 0/255: RGB565 / RGBA5551.
//     Alpha stays exact; each colour moves by at most 4/255 per channel (2/255
//     for green in 565), uniformly wherever that colour is used, so no banding
//     can appear. The old blanket RGBA4 moved colours by up to 8/255 and cut
//     alpha to 16 levels.
//  3. Everything else (partial alpha with colour, or many colours) is kept
//     exact: RGB8 (3 bytes/texel) when opaque, else RGBA8 (4 bytes/texel).
//     Only assets flagged low priority by the caller (editor-only art) take a
//     16-bit format here instead.
// Fully transparent pixels (alpha 0) do not constrain the colour bits.
#pragma once
#include <cstddef>
#include <cstdint>

namespace texfmt {

// Stable numbering: stored in textures.pak and mirrored by plat::RawFormat.
enum Format : uint8_t {
    kNone = 0,
    kRGBA4 = 1,
    kRGBA8 = 2,
    kRGB565 = 3,
    kRGBA5551 = 4,
    kLA8 = 5,
    kL8 = 6,
    kA8 = 7,
    kLA4 = 8,
    kRGB8 = 9,
    kFormatCount = 10,
};

inline bool validFormat(unsigned f) { return f >= kRGBA4 && f < kFormatCount; }

inline unsigned bytesPerTexel(Format f) {
    switch (f) {
        case kL8: case kA8: case kLA4: return 1;
        case kRGBA4: case kRGB565: case kRGBA5551: case kLA8: return 2;
        case kRGB8: return 3;
        default: return 4;
    }
}

inline bool hasAlpha(Format f) {
    return f == kRGBA4 || f == kRGBA8 || f == kRGBA5551 || f == kLA8 || f == kA8 || f == kLA4;
}

inline const char* formatName(Format f) {
    switch (f) {
        case kRGBA4: return "RGBA4";
        case kRGBA8: return "RGBA8";
        case kRGB565: return "RGB565";
        case kRGBA5551: return "RGBA5551";
        case kLA8: return "LA8";
        case kL8: return "L8";
        case kA8: return "A8";
        case kLA4: return "LA4";
        case kRGB8: return "RGB8";
        default: return "none";
    }
}

// What the PICA makes of an n-bit channel value.
inline uint8_t expand4(unsigned v) { return (uint8_t)(v * 17u); }
inline uint8_t expand5(unsigned v) { return (uint8_t)((v << 3) | (v >> 2)); }
inline uint8_t expand6(unsigned v) { return (uint8_t)((v << 2) | (v >> 4)); }

// 8-bit channel -> nearest n-bit value under the expansions above.
struct QuantTables {
    uint8_t q4[256], q5[256], q6[256];
    bool exact4[256], exact5[256], exact6[256]; // expandN(qN[c]) == c
    QuantTables() {
        for (int c = 0; c < 256; c++) {
            q4[c] = (uint8_t)((c * 15 + 127) / 255);
            int best5 = 0, best6 = 0;
            for (int v = 1; v < 32; v++) {
                int d = (int)expand5((unsigned)v) - c, b = (int)expand5((unsigned)best5) - c;
                if (d * d < b * b) best5 = v;
            }
            for (int v = 1; v < 64; v++) {
                int d = (int)expand6((unsigned)v) - c, b = (int)expand6((unsigned)best6) - c;
                if (d * d < b * b) best6 = v;
            }
            q5[c] = (uint8_t)best5;
            q6[c] = (uint8_t)best6;
            exact4[c] = expand4(q4[c]) == c;
            exact5[c] = expand5(q5[c]) == c;
            exact6[c] = expand6(q6[c]) == c;
        }
    }
};
inline const QuantTables& quant() {
    static const QuantTables t;
    return t;
}

// RGBA8 pixel -> texel bytes as they sit in texture memory (little-endian).
// Lossy when the pixel does not fit the format: nearest value per channel.
// L formats take the red channel; A8 keeps only alpha; alpha-less formats drop it.
inline void packTexel(Format f, const QuantTables& q, const uint8_t* p, uint8_t* d) {
    switch (f) {
        case kRGBA4: {
            unsigned v = ((unsigned)q.q4[p[0]] << 12) | ((unsigned)q.q4[p[1]] << 8) | ((unsigned)q.q4[p[2]] << 4) | q.q4[p[3]];
            d[0] = (uint8_t)v;
            d[1] = (uint8_t)(v >> 8);
            break;
        }
        case kRGB565: {
            unsigned v = ((unsigned)q.q5[p[0]] << 11) | ((unsigned)q.q6[p[1]] << 5) | q.q5[p[2]];
            d[0] = (uint8_t)v;
            d[1] = (uint8_t)(v >> 8);
            break;
        }
        case kRGBA5551: {
            unsigned v = ((unsigned)q.q5[p[0]] << 11) | ((unsigned)q.q5[p[1]] << 6) | ((unsigned)q.q5[p[2]] << 1) | (p[3] >= 128 ? 1u : 0u);
            d[0] = (uint8_t)v;
            d[1] = (uint8_t)(v >> 8);
            break;
        }
        case kLA8:
            d[0] = p[3];
            d[1] = p[0];
            break;
        case kL8:
            d[0] = p[0];
            break;
        case kA8:
            d[0] = p[3];
            break;
        case kLA4:
            d[0] = (uint8_t)((q.q4[p[0]] << 4) | q.q4[p[3]]);
            break;
        case kRGB8:
            d[0] = p[2];
            d[1] = p[1];
            d[2] = p[0];
            break;
        default: // kRGBA8: u32 (R << 24 | G << 16 | B << 8 | A)
            d[0] = p[3];
            d[1] = p[2];
            d[2] = p[1];
            d[3] = p[0];
            break;
    }
}

// Texel bytes -> the RGBA8 colour the PICA samples from them.
inline void unpackTexel(Format f, const uint8_t* s, uint8_t* p) {
    switch (f) {
        case kRGBA4: {
            unsigned v = (unsigned)s[0] | ((unsigned)s[1] << 8);
            p[0] = expand4((v >> 12) & 15u);
            p[1] = expand4((v >> 8) & 15u);
            p[2] = expand4((v >> 4) & 15u);
            p[3] = expand4(v & 15u);
            break;
        }
        case kRGB565: {
            unsigned v = (unsigned)s[0] | ((unsigned)s[1] << 8);
            p[0] = expand5((v >> 11) & 31u);
            p[1] = expand6((v >> 5) & 63u);
            p[2] = expand5(v & 31u);
            p[3] = 255;
            break;
        }
        case kRGBA5551: {
            unsigned v = (unsigned)s[0] | ((unsigned)s[1] << 8);
            p[0] = expand5((v >> 11) & 31u);
            p[1] = expand5((v >> 6) & 31u);
            p[2] = expand5((v >> 1) & 31u);
            p[3] = (v & 1u) ? 255 : 0;
            break;
        }
        case kLA8:
            p[0] = p[1] = p[2] = s[1];
            p[3] = s[0];
            break;
        case kL8:
            p[0] = p[1] = p[2] = s[0];
            p[3] = 255;
            break;
        case kA8:
            p[0] = p[1] = p[2] = 0;
            p[3] = s[0];
            break;
        case kLA4:
            p[0] = p[1] = p[2] = expand4((unsigned)s[0] >> 4);
            p[3] = expand4((unsigned)s[0] & 15u);
            break;
        case kRGB8:
            p[0] = s[2];
            p[1] = s[1];
            p[2] = s[0];
            p[3] = 255;
            break;
        default:
            p[0] = s[3];
            p[1] = s[2];
            p[2] = s[1];
            p[3] = s[0];
            break;
    }
}

constexpr unsigned kFlatColours = 256;

// What an image needs from its texel format.
struct Analysis {
    bool flat = true;        // at most kFlatColours distinct visible colours
    bool opaque = true;      // every alpha is 255
    bool binaryAlpha = true; // every alpha is 0 or 255
    bool grey = true;        // r == g == b on every visible pixel
    bool black = true;       // r == g == b == 0 on every visible pixel
    bool rgb565 = true;      // visible colours exact in 5/6/5 bits
    bool rgb555 = true;      // visible colours exact in 5/5/5 bits
    bool rgb444 = true;      // visible colours exact in 4/4/4 bits
    bool alpha4 = true;      // alpha exact in 4 bits
};

// Small exact set of 24-bit colours that gives up past kFlatColours entries.
struct ColourSet {
    uint32_t slot[1024] = {}; // colour + 1, 0 = empty
    unsigned count = 0;
    bool add(uint32_t rgb) {  // false once more than kFlatColours colours were seen
        uint32_t key = rgb + 1u;
        uint32_t h = (rgb * 2654435761u) >> 22;
        for (;;) {
            uint32_t v = slot[h];
            if (v == key) return true;
            if (v == 0) {
                if (count >= kFlatColours) return false;
                slot[h] = key;
                count++;
                return true;
            }
            h = (h + 1u) & 1023u;
        }
    }
};

// `stride` lets the caller analyse exactly the pixels a decimated texture keeps.
inline void analyzeRow(Analysis& a, ColourSet& set, const QuantTables& q, const uint8_t* p, size_t n, size_t stride = 1) {
    uint32_t last = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; i += stride) {
        const uint8_t* c = p + i * 4;
        const unsigned al = c[3];
        if (al != 255) {
            a.opaque = false;
            if (al != 0) a.binaryAlpha = false;
            if (!q.exact4[al]) a.alpha4 = false;
            if (al == 0) continue; // invisible: colour bits are free
        }
        const unsigned r = c[0], g = c[1], b = c[2];
        const uint32_t rgb = (r << 16) | (g << 8) | b;
        if (rgb == last) continue; // same colour as the previous visible pixel: nothing new
        last = rgb;
        if (a.flat && !set.add(rgb)) a.flat = false;
        if (r != g || g != b) a.grey = false;
        if ((r | g | b) != 0) a.black = false;
        if (!q.exact5[r] || !q.exact5[b]) a.rgb565 = a.rgb555 = false;
        else if (!q.exact5[g]) a.rgb555 = false;
        if (!q.exact6[g]) a.rgb565 = false;
        if (!q.exact4[r] || !q.exact4[g] || !q.exact4[b]) a.rgb444 = false;
    }
}

inline Format chooseFormat(const Analysis& a, bool lowPriority = false) {
    // 1 byte per texel
    if (a.opaque && a.grey) return kL8;
    if (a.black) return kA8;
    if (a.grey && a.rgb444 && a.alpha4) return kLA4;
    // 2 bytes per texel
    if (a.opaque && a.rgb565) return kRGB565;
    if (a.binaryAlpha && a.rgb555) return kRGBA5551;
    if (a.grey) return kLA8;
    if (a.rgb444 && a.alpha4) return kRGBA4;
    // flat-colour art: 16 bits with exact alpha and colours within 4/255
    if (a.opaque && (a.flat || lowPriority)) return kRGB565;
    if (a.binaryAlpha && (a.flat || lowPriority)) return kRGBA5551;
    if (lowPriority) return kRGBA4;
    // exact fallbacks
    return a.opaque ? kRGB8 : kRGBA8;
}

// Can `f` hold an image with these properties without changing any visible pixel?
inline bool formatIsExact(Format f, const Analysis& a) {
    switch (f) {
        case kRGBA8: return true;
        case kRGB8: return a.opaque;
        case kRGB565: return a.opaque && a.rgb565;
        case kRGBA5551: return a.binaryAlpha && a.rgb555;
        case kRGBA4: return a.rgb444 && a.alpha4;
        case kLA8: return a.grey;
        case kL8: return a.opaque && a.grey;
        case kA8: return a.black;
        case kLA4: return a.grey && a.rgb444 && a.alpha4;
        default: return false;
    }
}

} // namespace texfmt
