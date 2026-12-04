// texpack_tool: builds the pre-converted texture pack read by runtime/texpack.cpp.
//
// Every Data/**/*.png of the game, and every uncompressed RGBA texture inside
// Content/**/*.xnb (Texture2D assets and SpriteFont pages), is converted on the
// PC to the exact bytes the 3DS runtime would otherwise produce at boot (decode
// -> plat_3ds texCreate + texUpload: RGBA4/RGBA8, Morton tiles, pow2 padding),
// then LZ4-compressed into a single file. BitmapFont XNBs get a marker telling
// the loader how few bytes it needs to read. The runtime looks for it at
//   sdmc:/3ds/ladxhd/cache/textures.pak        (3DS)
//   $LADXHD_DATA/cache/textures.pak            (host; or set LADXHD_TEXPACK=<file>)
// and falls back to the PNGs for anything missing or out of date, so the pack
// is optional. Rebuild it whenever a file under Data/ or Content/ changes (the
// runtime only notices a changed file size).
//
// Normal use (builds this tool if needed, then the pack):
//   tools/make_texpack.sh                      # -> out/textures.pak from the default assets
//   tools/make_texpack.sh "<game dir with Data/ and Content/>" out/textures.pak
// `./install_3ds.sh --assets` (or `--texpack`) runs that and uploads the result.
//
// By hand:
//   g++ -std=c++20 -O2 -DTEXPACK_TOOL -Iruntime tools/texpack_tool.cpp runtime/texpack.cpp \
//       $(pkg-config --cflags --libs libpng) -o build/texpack_tool
//   build/texpack_tool build  "<game dir>" out/textures.pak [--all-languages]
//   build/texpack_tool verify "<game dir>" out/textures.pak   # re-derives every entry from the PNGs
//   build/texpack_tool list   out/textures.pak
//
// Localized PNGs that the 3DS build never opens (system.cpp,
// isSkipped3dsLocalizedPng: _chn _deu _esp _fre _ind _ita _rus _swe) are left
// out unless --all-languages is given; so are textures that ship "_mipN.png"
// levels, which the game loads through a different (processed) path. DXT or
// compressed XNBs are also left to the runtime.
//
// tools/texpack_selftest.sh proves the conversion here is byte-identical to the
// real runtime functions.
#include "texpack.h"

#include <png.h>

#include <algorithm>
#include <cctype>
#include <csetjmp>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

// ---------------------------------------------------------------- PNG
// Same libpng transforms as runtime/xna.cpp decodePngRGBA (8-bit RGBA output).

struct PngMemReader {
    const uint8_t* data;
    size_t size;
    size_t pos;
};

void pngReadCallback(png_structp png_ptr, png_bytep out, png_size_t count) {
    auto* r = (PngMemReader*)png_get_io_ptr(png_ptr);
    if (!r || r->pos + count > r->size) {
        png_error(png_ptr, "unexpected end of PNG stream");
        return;
    }
    std::memcpy(out, r->data + r->pos, count);
    r->pos += count;
}

bool decodePngRGBA(const std::vector<uint8_t>& bytes, int32_t& outW, int32_t& outH, std::vector<uint8_t>& outRGBA) {
    if (bytes.size() < 8 || png_sig_cmp(bytes.data(), 0, 8) != 0) return false;
    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    if (!png) return false;
    png_infop info = png_create_info_struct(png);
    if (!info) {
        png_destroy_read_struct(&png, nullptr, nullptr);
        return false;
    }
    if (setjmp(png_jmpbuf(png))) {
        png_destroy_read_struct(&png, &info, nullptr);
        return false;
    }

    PngMemReader reader{bytes.data(), bytes.size(), 0};
    png_set_read_fn(png, &reader, pngReadCallback);
    png_read_info(png, info);

    png_uint_32 width = png_get_image_width(png, info);
    png_uint_32 height = png_get_image_height(png, info);
    png_byte colorType = png_get_color_type(png, info);
    png_byte bitDepth = png_get_bit_depth(png, info);

    if (bitDepth == 16) png_set_strip_16(png);
    if (colorType == PNG_COLOR_TYPE_PALETTE) png_set_palette_to_rgb(png);
    if (colorType == PNG_COLOR_TYPE_GRAY && bitDepth < 8) png_set_expand_gray_1_2_4_to_8(png);
    if (png_get_valid(png, info, PNG_INFO_tRNS)) png_set_tRNS_to_alpha(png);
    if (colorType == PNG_COLOR_TYPE_RGB || colorType == PNG_COLOR_TYPE_GRAY || colorType == PNG_COLOR_TYPE_PALETTE) {
        png_set_filler(png, 0xFF, PNG_FILLER_AFTER);
    }
    if (colorType == PNG_COLOR_TYPE_GRAY || colorType == PNG_COLOR_TYPE_GRAY_ALPHA) {
        png_set_gray_to_rgb(png);
    }
    png_read_update_info(png, info);

    outW = (int32_t)width;
    outH = (int32_t)height;
    png_size_t rowBytes = png_get_rowbytes(png, info);
    outRGBA.resize((size_t)height * rowBytes);
    std::vector<png_bytep> rows(height);
    for (png_uint_32 y = 0; y < height; y++) rows[y] = outRGBA.data() + (size_t)y * rowBytes;
    png_read_image(png, rows.data());
    png_read_end(png, nullptr);
    png_destroy_read_struct(&png, &info, nullptr);
    return rowBytes == (png_size_t)width * 4;
}

// ---------------------------------------------------------------- LZ4
// LZ4 block compressor (hash chains + lazy matching). Offline, so it favours
// ratio over speed; the output is a standard LZ4 block.

inline uint32_t read32(const uint8_t* p) {
    uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}

std::vector<uint8_t> lz4Compress(const uint8_t* src, size_t n) {
    constexpr size_t kMinMatch = 4, kMfLimit = 12, kLastLiterals = 5, kMaxOffset = 65535;
    constexpr int kHashBits = 16, kMaxAttempts = 256;
    constexpr size_t kNiceLen = 4096;

    std::vector<uint8_t> out;
    out.reserve(n / 4 + 64);

    auto putLen = [&](size_t v) { // length continuation bytes (value already minus 15)
        while (v >= 255) {
            out.push_back(255);
            v -= 255;
        }
        out.push_back((uint8_t)v);
    };
    auto emit = [&](size_t litStart, size_t litLen, size_t off, size_t matchLen) {
        size_t ml = matchLen ? matchLen - kMinMatch : 0;
        out.push_back((uint8_t)((std::min<size_t>(litLen, 15) << 4) | (matchLen ? std::min<size_t>(ml, 15) : 0)));
        if (litLen >= 15) putLen(litLen - 15);
        out.insert(out.end(), src + litStart, src + litStart + litLen);
        if (matchLen) {
            out.push_back((uint8_t)(off & 0xFF));
            out.push_back((uint8_t)(off >> 8));
            if (ml >= 15) putLen(ml - 15);
        }
    };

    if (n < kMfLimit + 1) {
        emit(0, n, 0, 0);
        return out;
    }

    const size_t matchEnd = n - kLastLiterals; // matches may not cover the last 5 bytes
    const size_t lastStart = n - kMfLimit;     // and may not start in the last 12
    std::vector<int32_t> head((size_t)1 << kHashBits, -1);
    std::vector<int32_t> prev(n, -1);
    auto hashAt = [&](size_t p) { return (read32(src + p) * 2654435761u) >> (32 - kHashBits); };
    auto insert = [&](size_t p) {
        uint32_t h = hashAt(p);
        prev[p] = head[h];
        head[h] = (int32_t)p;
    };
    auto longest = [&](size_t p, size_t& bestOff) {
        size_t best = 0;
        int attempts = kMaxAttempts;
        for (int32_t c = head[hashAt(p)]; c >= 0 && p - (size_t)c <= kMaxOffset && attempts-- > 0; c = prev[(size_t)c]) {
            const uint8_t* a = src + c;
            const uint8_t* b = src + p;
            if (best && a[best] != b[best]) continue; // cannot beat the current best
            size_t len = 0;
            const size_t maxLen = matchEnd - p;
            while (len < maxLen && a[len] == b[len]) len++;
            if (len > best) {
                best = len;
                bestOff = p - (size_t)c;
                if (len >= kNiceLen || len == maxLen) break;
            }
        }
        return best >= kMinMatch ? best : (size_t)0;
    };

    size_t anchor = 0, i = 0, inserted = 0; // positions < inserted are in the chains
    auto insertUpTo = [&](size_t end) {
        end = std::min(end, n - 3);
        for (; inserted < end; inserted++) insert(inserted);
    };

    while (i < lastStart) {
        insertUpTo(i);
        size_t off = 0;
        size_t len = longest(i, off);
        if (!len) {
            i++;
            continue;
        }
        // Lazy matching: prefer a longer match starting one byte later.
        while (i + 1 < lastStart && len < kNiceLen) {
            insertUpTo(i + 1);
            size_t off2 = 0;
            size_t len2 = longest(i + 1, off2);
            if (len2 <= len) break;
            i++;
            len = len2;
            off = off2;
        }
        emit(anchor, i - anchor, off, len);
        i += len;
        anchor = i;
    }
    emit(anchor, n - anchor, 0, 0);
    return out;
}

// ---------------------------------------------------------------- files

bool readFile(const fs::path& p, std::vector<uint8_t>& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    f.seekg(0, std::ios::end);
    std::streamoff sz = f.tellg();
    f.seekg(0);
    out.resize((size_t)sz);
    if (sz > 0) f.read((char*)out.data(), sz);
    return (bool)f;
}

std::string lower(std::string s) {
    for (char& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

bool endsWith(const std::string& s, const char* suffix) {
    size_t n = std::strlen(suffix);
    return s.size() >= n && s.compare(s.size() - n, n, suffix) == 0;
}

// Mirrors system.cpp isSkipped3dsLocalizedPng (lower-cased file name).
bool isSkippedLanguagePng(const std::string& baseLow) {
    static constexpr const char* kTags[] = {"_chn", "_deu", "_esp", "_fre", "_ind", "_ita", "_rus", "_swe"};
    for (const char* tag : kTags) {
        if (baseLow.find(tag) != std::string::npos) return true;
    }
    return false;
}

// "<name>_mip<digits>.png": a mip level of another texture (MipChain.IsMipFile).
bool isMipFile(const std::string& baseLow) {
    if (!endsWith(baseLow, ".png")) return false;
    size_t end = baseLow.size() - 4, d = end;
    while (d > 0 && std::isdigit((unsigned char)baseLow[d - 1])) d--;
    return d < end && d >= 4 && baseLow.compare(d - 4, 4, "_mip") == 0;
}

struct Source {
    std::string key; // pack key
    fs::path file;
    bool xnb = false;
};

std::vector<Source> collectSources(const fs::path& root, bool allLanguages) {
    std::vector<Source> out;
    fs::path data = root / "Data";
    if (!fs::is_directory(data)) {
        std::fprintf(stderr, "error: %s is not a directory\n", data.string().c_str());
        std::exit(2);
    }
    for (const auto& de : fs::recursive_directory_iterator(data)) {
        if (!de.is_regular_file()) continue;
        std::string baseLow = lower(de.path().filename().string());
        if (!endsWith(baseLow, ".png") || isMipFile(baseLow)) continue;
        if (!allLanguages && isSkippedLanguagePng(baseLow)) continue;
        // Textures with shipped mip levels go through MipChain (a processed decode), not this cache.
        fs::path mip1 = de.path();
        mip1.replace_extension();
        mip1 += "_mip1.png";
        if (fs::exists(mip1)) continue;
        std::string key = texpack::normalizeKey(fs::relative(de.path(), root).generic_string(), "");
        if (key.empty()) continue;
        out.push_back({key, de.path(), false});
    }
    fs::path content = root / "Content";
    if (fs::is_directory(content)) {
        for (const auto& de : fs::recursive_directory_iterator(content)) {
            if (!de.is_regular_file() || !endsWith(lower(de.path().filename().string()), ".xnb")) continue;
            std::string key = texpack::normalizeKey(fs::relative(de.path(), root).generic_string(), "");
            if (!key.empty()) out.push_back({key, de.path(), true});
        }
    }
    std::sort(out.begin(), out.end(), [](const Source& a, const Source& b) { return a.key < b.key; });
    for (size_t i = 1; i < out.size(); i++) {
        if (out[i].key == out[i - 1].key) {
            std::fprintf(stderr, "error: %s and %s differ only in case\n", out[i - 1].file.string().c_str(),
                         out[i].file.string().c_str());
            std::exit(2);
        }
    }
    return out;
}

void put16(std::vector<uint8_t>& v, uint32_t x) {
    v.push_back((uint8_t)(x & 0xFF));
    v.push_back((uint8_t)((x >> 8) & 0xFF));
}
void put32(std::vector<uint8_t>& v, uint32_t x) {
    put16(v, x & 0xFFFF);
    put16(v, x >> 16);
}
uint32_t get32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

// ---------------------------------------------------------------- XNB
// Walks an XNB the way runtime/xna.cpp ContentManager::loadAsset does, far
// enough to locate what the pack can replace.

struct XnbInfo {
    texpack::Kind kind = texpack::kPng; // kXnbTexture or kXnbHead when usable
    uint32_t w = 0, h = 0;
    size_t dataOff = 0; // kXnbTexture: start of the RGBA pixels; kXnbHead: bytes the loader parses
};

bool parseXnb(const std::vector<uint8_t>& b, XnbInfo& info) {
    size_t pos = 10;
    bool ok = b.size() >= 10 && b[0] == 'X' && b[1] == 'N' && b[2] == 'B' && !(b[5] & 0xC0u);
    auto u8 = [&]() -> uint32_t {
        if (pos + 1 > b.size()) {
            ok = false;
            return 0;
        }
        return b[pos++];
    };
    auto u16 = [&]() -> uint32_t {
        uint32_t lo = u8();
        return lo | (u8() << 8);
    };
    auto u32 = [&]() -> uint32_t {
        uint32_t lo = u16();
        return lo | (u16() << 16);
    };
    auto varint = [&]() -> uint32_t {
        uint32_t v = 0;
        for (int shift = 0; ok && shift < 35; shift += 7) {
            uint32_t c = u8();
            v |= (c & 0x7Fu) << shift;
            if (!(c & 0x80u)) break;
        }
        return v;
    };
    auto str = [&]() -> std::string {
        uint32_t n = varint();
        if (!ok || pos + n > b.size()) {
            ok = false;
            return "";
        }
        std::string s((const char*)&b[pos], n);
        pos += n;
        return s;
    };
    if (!ok) return false;

    uint32_t numReaders = varint();
    std::vector<std::string> readers;
    for (uint32_t i = 0; ok && i < numReaders; i++) {
        readers.push_back(str());
        u32(); // reader version
    }
    varint(); // shared resource count
    uint32_t tid = varint();
    if (!ok || tid == 0 || tid > readers.size()) return false;
    const std::string& name = readers[tid - 1];

    // Same order of tests as loadAsset.
    bool font = false;
    if (name.find("Texture2DReader") != std::string::npos) {
    } else if (name.find("SpriteFontReader") != std::string::npos) {
        font = true;
        if (varint() == 0) return false; // font without a texture
    } else if (name.find("SoundEffectReader") != std::string::npos || name.find("EffectReader") != std::string::npos) {
        return false;
    } else if (name.find("BitmapFontContentReader") != std::string::npos) {
        // readXnbBitmapFont: texture names, font name, three u16; nothing after that is used.
        uint32_t texCount = u32();
        for (uint32_t i = 0; ok && i < texCount && i < 4096; i++) str();
        str();
        u16();
        u16();
        u16();
        if (!ok) return false;
        info.kind = texpack::kXnbHead;
        info.dataOff = pos;
        return true;
    } else {
        return false;
    }

    // readXnbTexture2D
    uint32_t fmt = u32();
    info.w = u32();
    info.h = u32();
    uint32_t mips = u32();
    uint32_t dataSize = u32();
    if (!ok || fmt != 0 || mips != 1) return false; // DXT / mip chains stay with the runtime
    if (info.w == 0 || info.h == 0 || info.w > 0xFFFF || info.h > 0xFFFF) return false;
    if ((uint64_t)dataSize != (uint64_t)info.w * info.h * 4 || pos + (uint64_t)dataSize > b.size()) return false;
    if (!font && pos + dataSize != b.size()) return false;
    info.kind = texpack::kXnbTexture;
    info.dataOff = pos;
    return true;
}

// Source file -> entry fields + the texels the 3DS would hold for it (none for kXnbHead).
bool convert(const Source& s, texpack::Entry& e, std::vector<uint8_t>& texels) {
    std::vector<uint8_t> png;
    if (!readFile(s.file, png)) {
        std::fprintf(stderr, "warning: cannot read %s\n", s.file.string().c_str());
        return false;
    }
    int32_t w = 0, h = 0;
    std::vector<uint8_t> rgba;
    const uint8_t* pixels = nullptr;
    e = texpack::Entry{};
    e.key = s.key;
    e.srcSize = (uint32_t)png.size();
    e.srcCrc = texpack::crc32(png.data(), png.size());
    texels.clear();
    if (s.xnb) {
        XnbInfo info;
        if (!parseXnb(png, info)) return false; // not a texture the pack can serve
        e.kind = info.kind;
        e.srcDataOff = (uint32_t)info.dataOff;
        if (info.kind == texpack::kXnbHead) {
            e.format = 0;
            e.divX = e.divY = 0;
            return true;
        }
        w = (int32_t)info.w;
        h = (int32_t)info.h;
        pixels = png.data() + info.dataOff;
    } else {
        if (!decodePngRGBA(png, w, h, rgba)) {
            std::fprintf(stderr, "warning: cannot decode %s (left to the runtime)\n", s.file.string().c_str());
            return false;
        }
        pixels = rgba.data();
    }
    if (w <= 0 || h <= 0 || w > 0xFFFF || h > 0xFFFF) return false;
    // Smallest native format that keeps every visible pixel exact (texfmt.h).
    texpack::Layout l = texpack::layoutFor(w, h, texpack::chooseFormat(w, h, pixels, !s.xnb && texpack::lowPriorityAsset(s.key)));
    texels.resize(l.bytes());
    texpack::encodeTexels(l, pixels, texels.data());

    e.w = (uint16_t)w;
    e.h = (uint16_t)h;
    e.pow2W = (uint16_t)l.pow2W;
    e.pow2H = (uint16_t)l.pow2H;
    e.format = (uint8_t)l.format;
    e.divX = (uint8_t)l.divX;
    e.divY = (uint8_t)l.divY;
    e.rawSize = (uint32_t)texels.size();
    return true;
}

struct LoadedPack {
    std::vector<uint8_t> bytes;
    std::vector<texpack::Entry> entries;
    uint32_t dataOffset = 0;
};

bool loadPack(const fs::path& p, LoadedPack& pk) {
    if (!readFile(p, pk.bytes) || pk.bytes.size() < texpack::kHeaderBytes ||
        std::memcmp(pk.bytes.data(), texpack::kMagic, 8) != 0) {
        std::fprintf(stderr, "error: %s is not a texture pack\n", p.string().c_str());
        return false;
    }
    const uint8_t* h = pk.bytes.data();
    uint32_t version = get32(h + 8), count = get32(h + 12), indexBytes = get32(h + 16);
    uint32_t dataBytes = get32(h + 24), indexCrc = get32(h + 28);
    pk.dataOffset = get32(h + 20);
    if (version != texpack::kVersion || pk.dataOffset != texpack::kHeaderBytes + indexBytes ||
        (uint64_t)pk.dataOffset + dataBytes > pk.bytes.size() ||
        texpack::crc32(h + texpack::kHeaderBytes, indexBytes) != indexCrc ||
        !texpack::parseIndex(h + texpack::kHeaderBytes, indexBytes, count, dataBytes, pk.entries)) {
        std::fprintf(stderr, "error: %s: bad header or index\n", p.string().c_str());
        return false;
    }
    return true;
}

// Texture memory by format, against the old rule (RGBA4 above 128x128, else RGBA8).
void printFormatSummary(const std::vector<texpack::Entry>& entries) {
    size_t count[texfmt::kFormatCount] = {};
    uint64_t bytes[texfmt::kFormatCount] = {};
    uint64_t total = 0, legacy = 0, rgba8 = 0;
    for (const texpack::Entry& e : entries) {
        if (e.kind == texpack::kXnbHead || !texfmt::validFormat(e.format)) continue;
        count[e.format]++;
        bytes[e.format] += e.rawSize;
        total += e.rawSize;
        uint64_t texels = (uint64_t)e.pow2W * e.pow2H;
        legacy += texels * (texels > 128 * 128 ? 2 : 4);
        rgba8 += texels * 4;
    }
    std::printf("texture memory by format (all pack entries):\n");
    for (unsigned f = 1; f < texfmt::kFormatCount; f++) {
        if (count[f]) std::printf("  %-8s %4zu textures %8.2f MB\n", texfmt::formatName((texfmt::Format)f), count[f], bytes[f] / 1048576.0);
    }
    std::printf("  total %.2f MB (old RGBA4/RGBA8 rule: %.2f MB, all RGBA8: %.2f MB)\n", total / 1048576.0,
                legacy / 1048576.0, rgba8 / 1048576.0);
}

int cmdBuild(const fs::path& root, const fs::path& outPath, bool allLanguages) {
    std::vector<Source> sources = collectSources(root, allLanguages);
    std::vector<texpack::Entry> entries;
    std::vector<uint8_t> data;
    std::map<std::vector<uint8_t>, uint32_t> blobOffsets; // identical textures share one blob
    uint64_t rawTotal = 0, srcTotal = 0;
    size_t heads = 0;

    for (const Source& s : sources) {
        texpack::Entry e;
        std::vector<uint8_t> texels;
        if (!convert(s, e, texels)) continue;
        if (e.kind == texpack::kXnbHead) {
            heads++;
            srcTotal += e.srcSize;
            entries.push_back(std::move(e));
            continue;
        }
        std::vector<uint8_t> comp = lz4Compress(texels.data(), texels.size());

        std::vector<uint8_t> back(texels.size());
        if (!texpack::lz4Decode(comp.data(), comp.size(), back.data(), back.size()) || back != texels) {
            std::fprintf(stderr, "error: LZ4 round trip failed for %s\n", s.key.c_str());
            return 1;
        }
        e.compSize = (uint32_t)comp.size();
        auto it = blobOffsets.find(comp);
        if (it != blobOffsets.end()) {
            e.dataOff = it->second;
        } else {
            e.dataOff = (uint32_t)data.size();
            data.insert(data.end(), comp.begin(), comp.end());
            blobOffsets.emplace(std::move(comp), e.dataOff);
        }
        rawTotal += e.rawSize;
        srcTotal += e.srcSize;
        entries.push_back(std::move(e));
    }

    std::vector<uint8_t> index;
    for (const texpack::Entry& e : entries) {
        put16(index, (uint32_t)e.key.size());
        index.insert(index.end(), e.key.begin(), e.key.end());
        put32(index, e.srcSize);
        put32(index, e.srcCrc);
        put16(index, e.w);
        put16(index, e.h);
        put16(index, e.pow2W);
        put16(index, e.pow2H);
        index.push_back(e.format);
        index.push_back(e.divX);
        index.push_back(e.divY);
        index.push_back(e.kind);
        put32(index, e.dataOff);
        put32(index, e.compSize);
        put32(index, e.rawSize);
        put32(index, e.srcDataOff);
    }

    std::vector<uint8_t> header(texpack::kMagic, texpack::kMagic + 8);
    put32(header, texpack::kVersion);
    put32(header, (uint32_t)entries.size());
    put32(header, (uint32_t)index.size());
    put32(header, (uint32_t)(texpack::kHeaderBytes + index.size()));
    put32(header, (uint32_t)data.size());
    put32(header, texpack::crc32(index.data(), index.size()));

    if (outPath.has_parent_path()) fs::create_directories(outPath.parent_path());
    fs::path tmp = outPath;
    tmp += ".tmp";
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        f.write((const char*)header.data(), (std::streamsize)header.size());
        f.write((const char*)index.data(), (std::streamsize)index.size());
        f.write((const char*)data.data(), (std::streamsize)data.size());
        if (!f) {
            std::fprintf(stderr, "error: cannot write %s\n", tmp.string().c_str());
            return 1;
        }
    }
    fs::rename(tmp, outPath);
    printFormatSummary(entries);

    size_t total = header.size() + index.size() + data.size();
    std::printf("%s: %zu textures (+%zu head-only XNB), %zu blobs, sources %.2f MB -> GPU texels %.2f MB -> pack %.2f MB (index %zu bytes)\n",
                outPath.string().c_str(), entries.size() - heads, heads, blobOffsets.size(), srcTotal / 1048576.0,
                rawTotal / 1048576.0, total / 1048576.0, index.size());
    return 0;
}

int cmdVerify(const fs::path& root, const fs::path& pakPath) {
    LoadedPack pk;
    if (!loadPack(pakPath, pk)) return 1;
    std::vector<Source> sources = collectSources(root, true);
    std::map<std::string, const Source*> byKey;
    for (const Source& s : sources) byKey[s.key] = &s;

    size_t ok = 0, bad = 0;
    for (const texpack::Entry& e : pk.entries) {
        auto fail = [&](const char* why) {
            bad++;
            std::fprintf(stderr, "MISMATCH %s: %s\n", e.key.c_str(), why);
        };
        auto it = byKey.find(e.key);
        if (it == byKey.end()) {
            fail("no such source file");
            continue;
        }
        texpack::Entry want;
        std::vector<uint8_t> texels;
        if (!convert(*it->second, want, texels)) {
            fail("source does not decode");
            continue;
        }
        if (want.srcSize != e.srcSize || want.srcCrc != e.srcCrc) {
            fail("source changed since the pack was built");
            continue;
        }
        if (want.kind != e.kind || want.srcDataOff != e.srcDataOff) {
            fail("kind or source offset differs");
            continue;
        }
        if (e.kind == texpack::kXnbHead) {
            ok++;
            continue;
        }
        if (want.w != e.w || want.h != e.h || want.pow2W != e.pow2W || want.pow2H != e.pow2H ||
            want.format != e.format || want.divX != e.divX || want.divY != e.divY || want.rawSize != e.rawSize) {
            fail("layout differs");
            continue;
        }
        std::vector<uint8_t> got(e.rawSize);
        if (!texpack::lz4Decode(pk.bytes.data() + pk.dataOffset + e.dataOff, e.compSize, got.data(), got.size())) {
            fail("blob does not decode");
            continue;
        }
        if (got != texels) {
            fail("texels differ");
            continue;
        }
        ok++;
    }
    std::printf("verify: %zu entries identical, %zu mismatches\n", ok, bad);
    return bad ? 1 : 0;
}

int cmdList(const fs::path& pakPath) {
    LoadedPack pk;
    if (!loadPack(pakPath, pk)) return 1;
    for (const texpack::Entry& e : pk.entries) {
        if (e.kind == texpack::kXnbHead) {
            std::printf("%-56s head-only XNB: %u of %u bytes read\n", e.key.c_str(), e.srcDataOff, e.srcSize);
            continue;
        }
        std::printf("%-56s %4ux%-4u -> %4ux%-4u %-8s div %ux%u  src %7u  lz4 %7u  raw %8u\n", e.key.c_str(), e.w, e.h,
                    e.pow2W, e.pow2H, texfmt::formatName((texfmt::Format)e.format), e.divX, e.divY, e.srcSize,
                    e.compSize, e.rawSize);
    }
    printFormatSummary(pk.entries);
    return 0;
}

int usage() {
    std::fprintf(stderr,
                 "usage: texpack_tool build  <game dir with Data/> <out.pak> [--all-languages]\n"
                 "       texpack_tool verify <game dir with Data/> <in.pak>\n"
                 "       texpack_tool list   <in.pak>\n");
    return 2;
}

} // namespace

int main(int argc, char** argv) {
    std::vector<std::string> args;
    bool allLanguages = false;
    for (int i = 1; i < argc; i++) {
        if (!std::strcmp(argv[i], "--all-languages")) allLanguages = true;
        else args.push_back(argv[i]);
    }
    if (args.size() == 3 && args[0] == "build") return cmdBuild(args[1], args[2], allLanguages);
    if (args.size() == 3 && args[0] == "verify") return cmdVerify(args[1], args[2]);
    if (args.size() == 2 && args[0] == "list") return cmdList(args[1]);
    return usage();
}
