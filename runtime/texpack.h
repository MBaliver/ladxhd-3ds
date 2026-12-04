// Pre-converted texture pack ("textures.pak").
//
// The pack is a pure cache of what the normal loaders produce on the 3DS: for
// every source texture (Data/**/*.png, and the uncompressed RGBA textures inside
// Content/**/*.xnb, including SpriteFont pages) it stores the exact bytes that
// plat_3ds texCreate() + texUpload() would leave in the texture's linear-memory
// buffer (PICA RGBA4/RGBA8, 8x8 Morton tiles, pow2 padding, divX/divY
// decimation), LZ4-compressed. Loading a texture then is one exact-size read
// plus an LZ4 decode straight into the texture memory: no PNG inflate, no RGBA8
// intermediate, no per-texel convert, and the source pixels are never read.
//
// It is built offline by tools/texpack_tool.cpp (see the comment at the top of
// that file) and looked up at <dataRoot>/cache/textures.pak. Without a pack,
// or for any asset the pack does not describe exactly (different file size,
// different texture layout), the callers fall back to the normal path.
//
// File layout (all little-endian):
//   Header  (32 bytes)
//     char[8]  magic        "LADXTPK1"
//     u32      version      kVersion
//     u32      entryCount
//     u32      indexBytes   size of the index block that follows the header
//     u32      dataOffset   file offset of the first blob (= 32 + indexBytes)
//     u32      dataBytes    total size of all blobs
//     u32      indexCrc     CRC-32 of the index block
//   Index   (entryCount records, sorted by key)
//     u16      keyLen
//     char[]   key          lower-cased asset path relative to dataRoot, '/' separated
//     u32      srcSize      size of the source file (cheap staleness check)
//     u32      srcCrc       CRC-32 of the source file (checked by the verify mode)
//     u16      w, h         logical texture size
//     u16      pow2W, pow2H storage size
//     u8       format       Format
//     u8       divX, divY
//     u8       kind         Kind
//     u32      dataOff      relative to dataOffset
//     u32      compSize     LZ4 block size
//     u32      rawSize      pow2W * pow2H * bytesPerTexel
//     u32      srcDataOff   XNB kinds: offset in the source file of the bytes
//                           the loader may leave unread (see Kind); else 0
//   Blobs   (one raw LZ4 block per entry)
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "texfmt.h"

namespace plat { struct Tex; }

namespace texpack {

constexpr uint32_t kVersion = 2; // 2: per-texture native formats (texfmt.h)
constexpr char kMagic[9] = "LADXTPK1";
constexpr size_t kHeaderBytes = 32;
constexpr size_t kEntryFixedBytes = 36; // index record size without the key

// Texel formats (same numbering as plat::RawFormat); see texfmt.h.
using texfmt::Format;
using texfmt::kNone;
using texfmt::kRGBA4;
using texfmt::kRGBA8;

enum Kind : uint8_t {
    kPng = 0,        // whole PNG file -> texture
    kXnbTexture = 1, // XNB whose RGBA pixel data [srcDataOff, srcDataOff + w*h*4) is the texture
                     // (Texture2D asset, or the page of a SpriteFont)
    kXnbHead = 2,    // XNB of which the loader only parses [0, srcDataOff); no texture, no blob
};

// Where and how plat_3ds stores a CPU-uploaded texture of a given logical size.
struct Layout {
    int w = 0, h = 0;          // logical size
    int divX = 1, divY = 1;    // decimation of textures larger than 1024
    int hwW = 0, hwH = 0;      // texels that carry image data
    int pow2W = 0, pow2H = 0;  // storage size
    Format format = kNone;
    size_t bytes() const { return (size_t)pow2W * (size_t)pow2H * texfmt::bytesPerTexel(format); }
};

struct Entry {
    std::string key;
    uint32_t srcSize = 0, srcCrc = 0;
    uint16_t w = 0, h = 0, pow2W = 0, pow2H = 0;
    uint8_t format = 0, divX = 1, divY = 1, kind = kPng;
    uint32_t dataOff = 0, compSize = 0, rawSize = 0, srcDataOff = 0;
};

// ---- format helpers (shared by the runtime, the offline tool and the tests)

// Storage plat_3ds gives a w x h texture of the given format (texCreateFmt).
Layout layoutFor(int w, int h, Format format);
// Format of a texture created before its pixels are known (texCreate(w, h, false)).
Format defaultFormat(int w, int h);
// Format for an image, from its pixels: the smallest one that keeps every
// visible pixel exact (texfmt::chooseFormat over the pixels the texture keeps).
// Used by the offline tool and by every runtime path that has the whole image.
// `lowPriority` (see lowPriorityAsset) lets inexact 16-bit formats stand in for
// RGB8/RGBA8.
texfmt::Analysis analyzeImage(int w, int h, const uint8_t* rgba);
Format chooseFormat(int w, int h, const uint8_t* rgba, bool lowPriority = false);
// Assets (by pack key, see normalizeKey) the game never shows in play: editor
// art and backup copies. They are not worth 4 bytes per texel of linear memory.
bool lowPriorityAsset(const std::string& key);
Layout layoutOf(const Entry& e);
// Mirrors texCreate()'s zero fill followed by texUpload(t, 0, 0, w, h, rgba).
// `out` must hold l.bytes().
void encodeTexels(const Layout& l, const uint8_t* rgba, uint8_t* out);
// Mirrors texDownload(t, 0, 0, w, h, rgba): `rgba` receives w*h*4 bytes.
void decodeTexels(const Layout& l, const uint8_t* texels, uint8_t* rgba);

// LZ4 block decoder. Returns false unless exactly dstLen bytes were produced
// from exactly srcLen input bytes; never reads or writes out of bounds.
bool lz4Decode(const uint8_t* src, size_t srcLen, uint8_t* dst, size_t dstLen);

uint32_t crc32(const uint8_t* data, size_t n, uint32_t crc = 0);

// Asset path -> pack key: '/' separators, no leading "./" or '/', ASCII
// lower-cased; `root` (if not empty) is stripped when the path starts with it.
// Returns "" for paths the pack never serves (empty, "..").
std::string normalizeKey(const std::string& path, const std::string& root);

// Parses the index block into `out` (sorted by key). False on malformed data.
bool parseIndex(const uint8_t* idx, size_t n, uint32_t count, uint32_t dataBytes, std::vector<Entry>& out);

#ifndef TEXPACK_TOOL
// ---- runtime loader

// Entry for an asset path as the game spells it ("Data/Map Objects/link0.png"),
// or nullptr when there is no pack or no such entry. Opens the pack on first use.
const Entry* find(const std::string& assetPath);

// Reads and decodes the entry's texels into `dst` (e.rawSize bytes).
bool readTexels(const Entry& e, uint8_t* dst, size_t dstLen);

// Fills an already created texture of e.w x e.h from the pack. Decodes
// straight into the texture storage when the platform exposes it and its
// layout matches the entry; otherwise (host) converts back to RGBA8 and
// uploads. False = texture content undefined, caller must use the PNG path.
bool fill(const Entry& e, plat::Tex* t);

// LADXHD_TEXPACK_VERIFY=1: every pack hit is cross-checked against the PNG.
bool verifyEnabled();
// Compares the pack entry with what the PNG path produces for these pixels.
bool verifyAgainst(const Entry& e, int w, int h, const uint8_t* rgba, uint32_t srcCrc);

// Accounting for the boot log.
void noteMiss();    // texture has no entry
void noteStale();   // entry exists but does not match the file on disk
void logStats(const char* tag);

// Coarse timers shown by logStats: total time inside the PNG texture loader
// and inside ContentManager asset loads (pack hits and fallbacks alike), so a
// boot log tells how much of a phase is texture/asset loading at all.
enum TimeSlot { kTimePng = 0, kTimeXnb = 1, kTimeSlots = 2 };
struct ScopedTimer {
    explicit ScopedTimer(TimeSlot s);
    ~ScopedTimer();
    TimeSlot slot;
    uint64_t t0;
};
#endif

} // namespace texpack
