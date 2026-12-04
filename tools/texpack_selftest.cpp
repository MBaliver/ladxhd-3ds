// texpack_selftest: proves that textures.pak holds exactly the texels the PNG
// path produces on the 3DS. Run it through tools/texpack_selftest.sh, which
// first copies the *real* functions verbatim out of the runtime sources:
//   runtime/xna.cpp      decodePngRGBA (+ its libpng read callback)
//   runtime/plat_3ds.cpp struct Tex, nextPow2, texCreate, texUpload, texDownload
//                        (+ the Morton / RGBA4 helpers they use)
// into texpack_selftest_plat.inc / texpack_selftest_png.inc. They are compiled
// here against the tiny libctru/citro3d stand-ins below, so every comparison is
// against the code that actually runs on the console, not a re-implementation.
//
// Checks, for every entry of the pack:
//   1. texCreate(w, h) + texUpload(pixels) == LZ4-decoded pack blob, byte for
//      byte over the whole texture storage, and the same format/size, where
//      pixels = decodePngRGBA(png) for PNG entries and the raw RGBA block of the
//      XNB for XNB entries (what readXnbTexture2D hands to Texture2D::fromRGBA);
//   2. texDownload of that texture == texpack::decodeTexels (what the host build
//      shows when it loads the pack).
// Plus a randomized sweep of sizes/pixels comparing texpack::encodeTexels with
// texCreate + texUpload directly.
#include "texpack.h"

#include <png.h>

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <csetjmp>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <random>
#include <string>
#include <vector>

// ---- stand-ins for the libctru / citro3d symbols the extracted functions use
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
enum GPU_TEXCOLOR {
    GPU_RGBA8 = 0x0, GPU_RGB8 = 0x1, GPU_RGBA5551 = 0x2, GPU_RGB565 = 0x3, GPU_RGBA4 = 0x4,
    GPU_LA8 = 0x5, GPU_HILO8 = 0x6, GPU_L8 = 0x7, GPU_A8 = 0x8, GPU_LA4 = 0x9
};
enum GPU_TEXTURE_MODE_PARAM { GPU_TEX_2D = 0x0 };
enum GPU_TEXFACE { GPU_TEXFACE_2D = 0 };
enum GPU_TEXTURE_WRAP_PARAM { GPU_CLAMP_TO_EDGE = 0 };
enum GPU_TEXTURE_FILTER_PARAM { GPU_LINEAR = 1 };
struct C3D_Tex {
    void* data = nullptr;
    size_t size = 0;
    GPU_TEXCOLOR fmt = GPU_RGBA8;
    u16 width = 0, height = 0;
};
struct C3D_TexInitParams {
    u16 width, height;
    u8 maxLevel;
    GPU_TEXCOLOR format;
    GPU_TEXTURE_MODE_PARAM type;
    bool onVram;
};
struct C3D_RenderTarget {};
struct C3D_DEPTHTYPE {
    C3D_DEPTHTYPE(int) {}
};
static bool C3D_TexInitWithParams(C3D_Tex* tex, void*, C3D_TexInitParams p) {
    if (p.onVram) return false; // render targets are not part of this test
    tex->width = p.width;
    tex->height = p.height;
    tex->fmt = p.format;
    static const unsigned kBytes[] = {4, 3, 2, 2, 2, 2, 2, 1, 1, 1}; // per GPU_TEXCOLOR
    tex->size = (size_t)p.width * p.height * kBytes[p.format];
    tex->data = std::malloc(tex->size);
    // Fresh linear memory is not zeroed: make sure the result does not depend on it.
    if (tex->data) std::memset(tex->data, 0xA5, tex->size);
    return tex->data != nullptr;
}
static void C3D_TexDelete(C3D_Tex* tex) {
    std::free(tex->data);
    tex->data = nullptr;
}
static C3D_RenderTarget* C3D_RenderTargetCreateFromTex(C3D_Tex*, GPU_TEXFACE, int, C3D_DEPTHTYPE) { return nullptr; }
static void C3D_TexSetWrap(C3D_Tex*, GPU_TEXTURE_WRAP_PARAM, GPU_TEXTURE_WRAP_PARAM) {}
static void C3D_TexSetFilter(C3D_Tex*, GPU_TEXTURE_FILTER_PARAM, GPU_TEXTURE_FILTER_PARAM) {}
static void C3D_FrameSplit(int) {}
static void GSPGPU_FlushDataCache(const void*, size_t) {}
static void GSPGPU_InvalidateDataCache(const void*, size_t) {}
static size_t vramSpaceFree() { return 0; }
static size_t linearSpaceFree() { return 0; }

#include "plat.h"
#include "texfmt.h"

namespace plat {
namespace {
bool g_inited = true;
bool g_inFrame = false;
void frameSplit() { C3D_FrameSplit(0); }
void noteGxCommands(int) {}
} // namespace
#include "texpack_selftest_plat.inc"
} // namespace plat

namespace runtime_png {
#include "texpack_selftest_png.inc"
} // namespace runtime_png

namespace fs = std::filesystem;

static bool readFile(const fs::path& p, std::vector<uint8_t>& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    f.seekg(0, std::ios::end);
    std::streamoff sz = f.tellg();
    f.seekg(0);
    out.resize((size_t)sz);
    if (sz > 0) f.read((char*)out.data(), sz);
    return (bool)f;
}
static uint32_t get32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

// Real runtime result for an RGBA image: texture storage bytes + layout.
struct Real {
    std::vector<uint8_t> texels, readback;
    texpack::Layout l;
};
static bool realUpload(int w, int h, const std::vector<uint8_t>& rgba, texpack::Format fmt, Real& r) {
    plat::Tex* t = plat::texCreateFmt(w, h, (plat::RawFormat)fmt);
    if (!t) return false;
    plat::texUpload(t, 0, 0, w, h, rgba.data());
    r.texels.assign((const uint8_t*)t->c3d.data, (const uint8_t*)t->c3d.data + t->c3d.size);
    r.readback.assign((size_t)w * h * 4, 0);
    plat::texDownload(t, 0, 0, w, h, r.readback.data());
    r.l.w = t->logicalW;
    r.l.h = t->logicalH;
    r.l.divX = t->divX;
    r.l.divY = t->divY;
    r.l.hwW = t->hwW;
    r.l.hwH = t->hwH;
    r.l.pow2W = t->pow2W;
    r.l.pow2H = t->pow2H;
    r.l.format = t->fmt;
    C3D_TexDelete(&t->c3d);
    delete t;
    return true;
}
static bool realRawLoad(int w, int h, texpack::Format fmt, const std::vector<uint8_t>& raw, std::vector<uint8_t>& out) {
    plat::Tex* t = plat::texCreateFmt(w, h, (plat::RawFormat)fmt);
    if (!t) return false;
    plat::TexRaw tr;
    if (!plat::texLockRaw(t, tr) || tr.size != raw.size()) {
        C3D_TexDelete(&t->c3d);
        delete t;
        return false;
    }
    std::memcpy(tr.data, raw.data(), raw.size());
    plat::texUnlockRaw(t);
    out.assign((const uint8_t*)t->c3d.data, (const uint8_t*)t->c3d.data + t->c3d.size);
    C3D_TexDelete(&t->c3d);
    delete t;
    return true;
}
static bool sameLayout(const texpack::Layout& a, const texpack::Layout& b) {
    return a.w == b.w && a.h == b.h && a.divX == b.divX && a.divY == b.divY && a.hwW == b.hwW && a.hwH == b.hwH &&
           a.pow2W == b.pow2W && a.pow2H == b.pow2H && a.format == b.format;
}

int main(int argc, char** argv) {
    if (argc != 3) {
        std::fprintf(stderr, "usage: texpack_selftest <game dir with Data/> <textures.pak>\n");
        return 2;
    }
    fs::path root = argv[1];
    int failures = 0;

    // ---- 1. randomized: shared encoder vs the real texCreate + texUpload
    std::mt19937 rng(12345);
    const int fixed[][2] = {{1, 1}, {8, 8}, {9, 7}, {128, 128}, {129, 128}, {128, 129}, {1024, 1024}, {1025, 3},
                            {3, 1025}, {1232, 950}, {1280, 256}, {2048, 2048}, {2049, 17}, {737, 322}, {16, 1300}};
    int sweeps = 0;
    for (int it = 0; it < 120; it++) {
        int w, h;
        if (it < (int)(sizeof fixed / sizeof fixed[0])) {
            w = fixed[it][0];
            h = fixed[it][1];
        } else {
            w = 1 + (int)(rng() % 1400);
            h = 1 + (int)(rng() % 700);
        }
        // Random pixels, in every format (so mostly the lossy "nearest value" path) ...
        texpack::Format fmt = (texpack::Format)(1 + it % (texfmt::kFormatCount - 1));
        std::vector<uint8_t> rgba((size_t)w * h * 4);
        for (auto& b : rgba) b = (uint8_t)rng();
        // ... and, every other round, pixels built to fit the format exactly.
        bool exact = (it & 1) != 0;
        if (exact) {
            for (size_t i = 0; i < rgba.size(); i += 4) {
                uint8_t texel[4] = {0, 0, 0, 0};
                texfmt::packTexel(fmt, texfmt::quant(), &rgba[i], texel);
                texfmt::unpackTexel(fmt, texel, &rgba[i]);
            }
        }
        Real r;
        if (!realUpload(w, h, rgba, fmt, r)) {
            std::fprintf(stderr, "FAIL sweep %dx%d: texCreateFmt failed\n", w, h);
            failures++;
            continue;
        }
        texpack::Layout l = texpack::layoutFor(w, h, fmt);
        std::vector<uint8_t> mine(l.bytes()), mineExt, back((size_t)w * h * 4);
        texpack::encodeTexels(l, rgba.data(), mine.data());
        texpack::decodeTexels(l, mine.data(), back.data());
        if (!sameLayout(l, r.l) || !realRawLoad(w, h, fmt, mine, mineExt) || mineExt != r.texels || back != r.readback) {
            std::fprintf(stderr, "FAIL sweep %dx%d %s: shared encoder differs from plat_3ds\n", w, h, texfmt::formatName(fmt));
            failures++;
        }
        if (exact) {
            // The analysis must agree that this image fits, and the GPU must read it back unchanged.
            texfmt::Analysis a = texpack::analyzeImage(w, h, rgba.data());
            bool same = l.divX == 1 && l.divY == 1 ? back == rgba : true;
            if (!texfmt::formatIsExact(fmt, a) || !same) {
                std::fprintf(stderr, "FAIL sweep %dx%d %s: exact image not preserved\n", w, h, texfmt::formatName(fmt));
                failures++;
            }
            // And the chosen format must never be larger than this one, nor inexact.
            texpack::Format chosen = texfmt::chooseFormat(a);
            if (texfmt::bytesPerTexel(chosen) > texfmt::bytesPerTexel(fmt) || !texfmt::formatIsExact(chosen, a)) {
                std::fprintf(stderr, "FAIL sweep %dx%d: chose %s for an exact %s image\n", w, h, texfmt::formatName(chosen), texfmt::formatName(fmt));
                failures++;
            }
        }
        sweeps++;
    }
    // The texture made before its pixels are known uses the documented default.
    for (int sz : {8, 64, 128, 129, 512}) {
        plat::Tex* t = plat::texCreateFmt(sz, sz, plat::RawFormat::None);
        if (!t || t->fmt != texpack::defaultFormat(sz, sz)) {
            std::fprintf(stderr, "FAIL default format for %dx%d\n", sz, sz);
            failures++;
        }
        if (t) {
            C3D_TexDelete(&t->c3d);
            delete t;
        }
    }

    // ---- 2. every pack entry vs the real PNG path
    std::vector<uint8_t> pak;
    if (!readFile(argv[2], pak) || pak.size() < texpack::kHeaderBytes || std::memcmp(pak.data(), texpack::kMagic, 8)) {
        std::fprintf(stderr, "error: cannot read pack %s\n", argv[2]);
        return 2;
    }
    uint32_t count = get32(&pak[12]), indexBytes = get32(&pak[16]), dataOffset = get32(&pak[20]), dataBytes = get32(&pak[24]);
    std::vector<texpack::Entry> entries;
    if ((uint64_t)dataOffset + dataBytes > pak.size() ||
        !texpack::parseIndex(&pak[texpack::kHeaderBytes], indexBytes, count, dataBytes, entries)) {
        std::fprintf(stderr, "error: bad pack index\n");
        return 2;
    }
    std::map<std::string, fs::path> files;
    for (const char* top : {"Data", "Content"}) {
        if (!fs::is_directory(root / top)) continue;
        for (const auto& de : fs::recursive_directory_iterator(root / top)) {
            if (de.is_regular_file()) files[texpack::normalizeKey(fs::relative(de.path(), root).generic_string(), "")] = de.path();
        }
    }

    size_t identical = 0, headOnly = 0, exactEntries = 0;
    int maxColourErr = 0, maxAlphaErr = 0;
    uint64_t texelBytes = 0;
    for (const texpack::Entry& e : entries) {
        auto fail = [&](const char* why) {
            failures++;
            std::fprintf(stderr, "FAIL %s: %s\n", e.key.c_str(), why);
        };
        auto it = files.find(e.key);
        std::vector<uint8_t> png, rgba;
        if (it == files.end() || !readFile(it->second, png)) {
            fail("source file not found");
            continue;
        }
        int32_t w = 0, h = 0;
        if (png.size() != e.srcSize || texpack::crc32(png.data(), png.size()) != e.srcCrc) {
            fail("source file differs from the one the pack was built from");
            continue;
        }
        if (e.kind == texpack::kXnbHead) {
            headOnly++; // no texture: the runtime reads any byte it turns out to need (XnbLazyFile)
            continue;
        }
        if (e.kind == texpack::kXnbTexture) {
            w = e.w;
            h = e.h;
            size_t n = (size_t)w * h * 4;
            if ((size_t)e.srcDataOff + n > png.size()) {
                fail("XNB pixel block out of range");
                continue;
            }
            rgba.assign(png.begin() + e.srcDataOff, png.begin() + e.srcDataOff + n);
        } else if (!runtime_png::decodePngRGBA(png, w, h, rgba)) {
            fail("runtime decodePngRGBA failed");
            continue;
        }
        // Same call the runtime makes without a pack (Texture2D::fromPixels).
        texpack::Format fmt = texpack::chooseFormat(w, h, rgba.data(), e.kind == texpack::kPng && texpack::lowPriorityAsset(e.key));
        Real r;
        if (!realUpload(w, h, rgba, fmt, r)) {
            fail("texCreate failed");
            continue;
        }
        if (!sameLayout(r.l, texpack::layoutOf(e)) || r.texels.size() != e.rawSize) {
            fail("layout differs from texCreate");
            continue;
        }
        std::vector<uint8_t> got(e.rawSize), gotExt;
        if (!texpack::lz4Decode(&pak[dataOffset + e.dataOff], e.compSize, got.data(), got.size())) {
            fail("blob does not decode");
            continue;
        }
        if (!realRawLoad(w, h, (texpack::Format)e.format, got, gotExt) || gotExt != r.texels) {
            fail("texels differ from texUpload");
            continue;
        }
        std::vector<uint8_t> back((size_t)w * h * 4);
        texpack::decodeTexels(texpack::layoutOf(e), got.data(), back.data());
        if (back != r.readback) {
            fail("host decode differs from texDownload");
            continue;
        }
        // How far is what the GPU samples from the source image? (visible pixels)
        int colourErr = 0, alphaErr = 0;
        if (e.divX == 1 && e.divY == 1) {
            for (size_t i = 0; i < rgba.size(); i += 4) {
                alphaErr = std::max(alphaErr, std::abs((int)rgba[i + 3] - (int)back[i + 3]));
                if (rgba[i + 3] == 0) continue;
                for (int c = 0; c < 3; c++) colourErr = std::max(colourErr, std::abs((int)rgba[i + c] - (int)back[i + c]));
            }
        }
        bool flatTier = fmt == texfmt::kRGB565 || fmt == texfmt::kRGBA5551 || (e.kind == texpack::kPng && texpack::lowPriorityAsset(e.key));
        if (alphaErr != 0 && !texpack::lowPriorityAsset(e.key)) {
            fail("alpha is not preserved exactly");
            continue;
        }
        if (colourErr > (flatTier ? 4 : 0) && !texpack::lowPriorityAsset(e.key)) {
            fail("colour error above the documented bound");
            continue;
        }
        if (colourErr == 0 && alphaErr == 0) exactEntries++;
        if (!texpack::lowPriorityAsset(e.key)) {
            maxColourErr = std::max(maxColourErr, colourErr);
            maxAlphaErr = std::max(maxAlphaErr, alphaErr);
        }
        identical++;
        texelBytes += e.rawSize;
    }

    std::printf("selftest: %d random size/format rounds; %zu/%zu texture entries byte-identical to "
                "decodePngRGBA + texCreateFmt + texUpload (%.2f MB of texels); %zu head-only; %d failure(s)\n",
                sweeps, identical, entries.size() - headOnly, texelBytes / 1048576.0, headOnly, failures);
    std::printf("quality vs source (game assets): %zu entries pixel-exact, the rest within %d/255 per colour channel, "
                "alpha error %d\n", exactEntries, maxColourErr, maxAlphaErr);
    return failures ? 1 : 0;
}
