// Pre-converted texture pack: shared format code + runtime loader. See texpack.h.
//
// The format half of this file (layoutFor / encodeTexels / decodeTexels) restates
// what plat_3ds.cpp texCreate / texUpload / texDownload do, because the offline
// tool and the host build cannot link plat_3ds.cpp. tools/texpack_selftest.sh
// compiles the real functions out of plat_3ds.cpp and xna.cpp and checks, for
// every asset, that both produce the same bytes: rerun it whenever the texture
// code in plat_3ds.cpp changes. At run time the loader additionally refuses any
// entry whose layout differs from the texture texCreate actually made.
#include "texpack.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>

#ifndef TEXPACK_TOOL
#include "plat.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __3DS__
#include <3ds.h>
namespace System::gc { void memLogLine(const char*); }
#else
#include <chrono>
#endif
#endif

namespace texpack {

// ---------------------------------------------------------------- format

namespace {
int nextPow2(int v) {
    int p = 8;
    while (p < v && p < 1024) p <<= 1;
    return p;
}

// PICA texel index inside the storage: 8x8 tiles in row order, Morton order
// inside a tile (x -> bits 0,2,4; y -> bits 1,3,5). Row 0 = top of the image.
inline uint32_t mortonSpread3(uint32_t v) {
    return (v & 1u) | ((v & 2u) << 1) | ((v & 4u) << 2);
}
inline uint32_t texelIndex(uint32_t tx, uint32_t ty, uint32_t pow2W) {
    return ((((ty >> 3) * (pow2W >> 3)) + (tx >> 3)) << 6) + mortonSpread3(tx & 7u) + (mortonSpread3(ty & 7u) << 1);
}

inline uint16_t rd16(const uint8_t* p) { return (uint16_t)(p[0] | (p[1] << 8)); }
inline uint32_t rd32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
} // namespace

Layout layoutFor(int w, int h, Format format) {
    Layout l;
    l.w = w;
    l.h = h;
    l.divX = (w > 1024) ? ((w + 1023) / 1024) : 1;
    l.divY = (h > 1024) ? ((h + 1023) / 1024) : 1;
    l.hwW = std::max(1, w / l.divX);
    l.hwH = std::max(1, h / l.divY);
    l.pow2W = nextPow2(l.hwW);
    l.pow2H = nextPow2(l.hwH);
    l.format = format;
    return l;
}

Format defaultFormat(int w, int h) {
    Layout l = layoutFor(w, h, kRGBA8);
    return (l.pow2W * l.pow2H > 128 * 128) ? kRGBA4 : kRGBA8;
}

texfmt::Analysis analyzeImage(int w, int h, const uint8_t* rgba) {
    // Only the pixels a decimated (> 1024) texture keeps count.
    Layout l = layoutFor(w, h, kRGBA8);
    const texfmt::QuantTables& q = texfmt::quant();
    texfmt::Analysis a;
    texfmt::ColourSet set;
    size_t cols = (size_t)std::min(w, l.hwW * l.divX);
    for (int sy = 0; sy < h; sy += l.divY) {
        if (sy / l.divY >= l.hwH) break;
        texfmt::analyzeRow(a, set, q, rgba + (size_t)sy * (size_t)w * 4, cols, (size_t)l.divX);
    }
    return a;
}

Format chooseFormat(int w, int h, const uint8_t* rgba, bool lowPriority) {
    return texfmt::chooseFormat(analyzeImage(w, h, rgba), lowPriority);
}

bool lowPriorityAsset(const std::string& key) {
    return key.compare(0, 12, "data/editor/") == 0 || key.compare(0, 12, "data/backup/") == 0;
}

Layout layoutOf(const Entry& e) {
    Layout l;
    l.w = e.w;
    l.h = e.h;
    l.divX = e.divX ? e.divX : 1;
    l.divY = e.divY ? e.divY : 1;
    l.hwW = std::max(1, l.w / l.divX);
    l.hwH = std::max(1, l.h / l.divY);
    l.pow2W = e.pow2W;
    l.pow2H = e.pow2H;
    l.format = (Format)e.format;
    return l;
}

void encodeTexels(const Layout& l, const uint8_t* rgba, uint8_t* out) {
    std::memset(out, 0, l.bytes());
    const texfmt::QuantTables& q = texfmt::quant();
    const unsigned bpt = texfmt::bytesPerTexel(l.format);

    for (int sy = 0; sy < l.h; sy += l.divY) {
        int ty = sy / l.divY;
        if (ty >= l.hwH) break;
        const uint8_t* srcRow = rgba + (size_t)sy * (size_t)l.w * 4;
        for (int sx = 0; sx < l.w; sx += l.divX) {
            int tx = sx / l.divX;
            if (tx >= l.hwW) break;
            const uint8_t* p = srcRow + (size_t)sx * 4;
            uint32_t idx = texelIndex((uint32_t)tx, (uint32_t)ty, (uint32_t)l.pow2W);
            texfmt::packTexel(l.format, q, p, out + (size_t)idx * bpt);
        }
    }
}

void decodeTexels(const Layout& l, const uint8_t* texels, uint8_t* rgba) {
    const unsigned bpt = texfmt::bytesPerTexel(l.format);
    for (int sy = 0; sy < l.h; sy++) {
        int ty = std::min(sy / l.divY, l.hwH - 1);
        uint8_t* dstRow = rgba + (size_t)sy * (size_t)l.w * 4;
        for (int sx = 0; sx < l.w; sx++) {
            int tx = std::min(sx / l.divX, l.hwW - 1);
            uint32_t idx = texelIndex((uint32_t)tx, (uint32_t)ty, (uint32_t)l.pow2W);
            uint8_t* p = dstRow + (size_t)sx * 4;
            texfmt::unpackTexel(l.format, texels + (size_t)idx * bpt, p);
        }
    }
}

bool lz4Decode(const uint8_t* src, size_t srcLen, uint8_t* dst, size_t dstLen) {
    const uint8_t* ip = src;
    const uint8_t* const iend = src + srcLen;
    uint8_t* op = dst;
    uint8_t* const oend = dst + dstLen;

    while (ip < iend) {
        const unsigned token = *ip++;

        size_t lit = token >> 4;
        if (lit == 15) {
            uint8_t b;
            do {
                if (ip >= iend) return false;
                b = *ip++;
                lit += b;
            } while (b == 255);
        }
        if (lit > (size_t)(iend - ip) || lit > (size_t)(oend - op)) return false;
        std::memcpy(op, ip, lit);
        op += lit;
        ip += lit;
        if (ip == iend) break; // the last sequence is literals only

        if ((size_t)(iend - ip) < 2) return false;
        const size_t off = (size_t)ip[0] | ((size_t)ip[1] << 8);
        ip += 2;
        if (off == 0 || off > (size_t)(op - dst)) return false;

        size_t len = token & 15u;
        if (len == 15) {
            uint8_t b;
            do {
                if (ip >= iend) return false;
                b = *ip++;
                len += b;
            } while (b == 255);
        }
        len += 4;
        if (len > (size_t)(oend - op)) return false;

        const uint8_t* m = op - off;
        if (off >= len) {
            std::memcpy(op, m, len);
            op += len;
        } else if (off == 1) {
            std::memset(op, *m, len);
            op += len;
        } else {
            // Overlapping match = a pattern of period `off` (runs of equal
            // texels are the common case). Copy it out in doubling chunks:
            // every memcpy below reads only bytes that are already final.
            size_t chunk = off;
            while (len > chunk) {
                std::memcpy(op, m, chunk);
                op += chunk;
                len -= chunk;
                chunk <<= 1;
            }
            std::memcpy(op, m, len);
            op += len;
        }
    }
    return op == oend && ip == iend;
}

uint32_t crc32(const uint8_t* data, size_t n, uint32_t crc) {
    static uint32_t table[256];
    static bool ready = false;
    if (!ready) {
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t c = i;
            for (int k = 0; k < 8; k++) c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            table[i] = c;
        }
        ready = true;
    }
    crc = ~crc;
    for (size_t i = 0; i < n; i++) crc = table[(crc ^ data[i]) & 0xFFu] ^ (crc >> 8);
    return ~crc;
}

std::string normalizeKey(const std::string& path, const std::string& root) {
    std::string p = path;
    for (char& c : p) {
        if (c == '\\') c = '/';
    }
    if (!root.empty()) {
        std::string r = root;
        for (char& c : r) {
            if (c == '\\') c = '/';
        }
        while (r.size() > 1 && r.back() == '/') r.pop_back();
        if (p.size() > r.size() && p.compare(0, r.size(), r) == 0 && p[r.size()] == '/') {
            p.erase(0, r.size() + 1);
        }
    }
    for (;;) {
        if (p.size() >= 2 && p[0] == '.' && p[1] == '/') p.erase(0, 2);
        else if (!p.empty() && p[0] == '/') p.erase(0, 1);
        else break;
    }
    if (p.empty() || p.size() > 0xFFFF) return "";
    if (p == ".." || p.compare(0, 3, "../") == 0 || p.find("/../") != std::string::npos) return "";
    for (char& c : p) {
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    }
    return p;
}

bool parseIndex(const uint8_t* idx, size_t n, uint32_t count, uint32_t dataBytes, std::vector<Entry>& out) {
    out.clear();
    out.reserve(count);
    size_t pos = 0;
    for (uint32_t i = 0; i < count; i++) {
        if (n - pos < 2) return false;
        size_t keyLen = rd16(idx + pos);
        pos += 2;
        if (n - pos < keyLen + kEntryFixedBytes) return false;
        Entry e;
        e.key.assign((const char*)idx + pos, keyLen);
        pos += keyLen;
        const uint8_t* p = idx + pos;
        pos += kEntryFixedBytes;
        e.srcSize = rd32(p + 0);
        e.srcCrc = rd32(p + 4);
        e.w = rd16(p + 8);
        e.h = rd16(p + 10);
        e.pow2W = rd16(p + 12);
        e.pow2H = rd16(p + 14);
        e.format = p[16];
        e.divX = p[17];
        e.divY = p[18];
        e.kind = p[19];
        e.dataOff = rd32(p + 20);
        e.compSize = rd32(p + 24);
        e.rawSize = rd32(p + 28);
        e.srcDataOff = rd32(p + 32);

        if (e.kind == kXnbHead) {
            if (e.compSize != 0 || e.rawSize != 0 || e.srcDataOff > e.srcSize) return false;
        } else {
            if (e.kind != kPng && e.kind != kXnbTexture) return false;
            if (!texfmt::validFormat(e.format)) return false;
            if (e.w == 0 || e.h == 0 || e.divX == 0 || e.divY == 0) return false;
            if (e.pow2W < 8 || e.pow2H < 8 || e.pow2W > 1024 || e.pow2H > 1024) return false;
            if ((size_t)e.rawSize != layoutOf(e).bytes()) return false;
            if (e.kind == kXnbTexture &&
                (uint64_t)e.srcDataOff + (uint64_t)e.w * e.h * 4 > (uint64_t)e.srcSize) return false;
        }
        if (e.dataOff > dataBytes || e.compSize > dataBytes - e.dataOff) return false;
        if (!out.empty() && !(out.back().key < e.key)) return false; // sorted, unique
        out.push_back(std::move(e));
    }
    return pos == n;
}

#ifndef TEXPACK_TOOL
// ---------------------------------------------------------------- runtime

namespace {

struct Pack {
    int state = 0; // 0 = not tried yet, 1 = open, -1 = no usable pack
    int fd = -1;
    uint32_t dataOffset = 0;
    std::vector<Entry> entries;
};
Pack g_pack;

struct Stats {
    unsigned hits = 0, misses = 0, stale = 0, failed = 0;
    unsigned verifyOk = 0, verifyBad = 0;
    uint64_t compBytes = 0, rawBytes = 0;
    uint64_t readTime = 0, decodeTime = 0; // platform ticks
    uint64_t slotTime[kTimeSlots] = {};
    unsigned slotCalls[kTimeSlots] = {};
};
Stats g_stats;

#ifdef __3DS__
inline uint64_t nowTicks() { return svcGetSystemTick(); }
inline unsigned ticksToMs(uint64_t t) { return (unsigned)(t / CPU_TICKS_PER_MSEC); }
#else
inline uint64_t nowTicks() {
    return (uint64_t)std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}
inline unsigned ticksToMs(uint64_t t) { return (unsigned)(t / 1000); }
#endif

std::string dataRootStr() {
    const char* r = plat::dataRoot();
    return (r && *r) ? std::string(r) : std::string(".");
}

// One read() per call site whenever the file system delivers it in one go: on
// the 3DS every read is an fs:USER IPC whose cost grows with the size asked
// for, so always ask for exactly what is needed.
bool readExact(int fd, uint64_t off, uint8_t* dst, size_t n) {
    if (::lseek(fd, (off_t)off, SEEK_SET) < 0) return false;
    size_t done = 0;
    while (done < n) {
        ssize_t got = ::read(fd, dst + done, n - done);
        if (got <= 0) return false;
        done += (size_t)got;
    }
    return true;
}

void closePack(const char* why) {
    if (g_pack.fd >= 0) ::close(g_pack.fd);
    g_pack.fd = -1;
    g_pack.entries.clear();
    g_pack.state = -1;
    if (why) std::fprintf(stderr, "[texpack] %s; using the PNG path\n", why);
}

bool openPack() {
    if (g_pack.state != 0) return g_pack.state > 0;
    g_pack.state = -1;

    std::string path = dataRootStr() + "/cache/textures.pak";
    if (const char* env = std::getenv("LADXHD_TEXPACK"); env && *env) {
        if (!std::strcmp(env, "0") || !std::strcmp(env, "off")) return false;
        path = env;
    }
    g_pack.fd = ::open(path.c_str(), O_RDONLY);
    if (g_pack.fd < 0) return false; // no pack: silently use the PNG path

    uint8_t hdr[kHeaderBytes];
    if (!readExact(g_pack.fd, 0, hdr, sizeof hdr) || std::memcmp(hdr, kMagic, 8) != 0) {
        closePack("textures.pak: bad header");
        return false;
    }
    const uint32_t version = rd32(hdr + 8);
    const uint32_t count = rd32(hdr + 12);
    const uint32_t indexBytes = rd32(hdr + 16);
    const uint32_t dataOffset = rd32(hdr + 20);
    const uint32_t dataBytes = rd32(hdr + 24);
    const uint32_t indexCrc = rd32(hdr + 28);
    struct stat st{};
    if (version != kVersion || count > 65536 || indexBytes > (4u << 20) ||
        dataOffset != kHeaderBytes + indexBytes ||
        ::fstat(g_pack.fd, &st) != 0 || (uint64_t)st.st_size < (uint64_t)dataOffset + dataBytes) {
        closePack("textures.pak: unsupported version or truncated file");
        return false;
    }
    std::unique_ptr<uint8_t[]> idx(new (std::nothrow) uint8_t[indexBytes ? indexBytes : 1]);
    if (!idx || !readExact(g_pack.fd, kHeaderBytes, idx.get(), indexBytes) ||
        crc32(idx.get(), indexBytes) != indexCrc ||
        !parseIndex(idx.get(), indexBytes, count, dataBytes, g_pack.entries)) {
        closePack("textures.pak: corrupt index");
        return false;
    }
    g_pack.dataOffset = dataOffset;
    g_pack.state = 1;
    return true;
}

unsigned g_verifyReported = 0;
void verifyReport(bool ok, const Entry& e, const char* what) {
    if (ok) {
        g_stats.verifyOk++;
        return;
    }
    g_stats.verifyBad++;
    if (g_verifyReported++ < 50) std::fprintf(stderr, "[texpack] VERIFY MISMATCH %s: %s\n", e.key.c_str(), what);
}

} // namespace

const Entry* find(const std::string& assetPath) {
    if (!openPack()) return nullptr;
    std::string key = normalizeKey(assetPath, dataRootStr());
    if (key.empty()) return nullptr;
    auto it = std::lower_bound(g_pack.entries.begin(), g_pack.entries.end(), key,
                               [](const Entry& e, const std::string& k) { return e.key < k; });
    if (it == g_pack.entries.end() || it->key != key) return nullptr;
    return &*it;
}

bool readTexels(const Entry& e, uint8_t* dst, size_t dstLen) {
    if (g_pack.state <= 0 || e.kind == kXnbHead || !dst || dstLen != e.rawSize) return false;
    // Only the compressed blob is ever held in the main heap, and only for the
    // duration of this call.
    std::unique_ptr<uint8_t[]> comp(new (std::nothrow) uint8_t[e.compSize ? e.compSize : 1]);
    if (!comp) return false;

    uint64_t t0 = nowTicks();
    bool ok = readExact(g_pack.fd, (uint64_t)g_pack.dataOffset + e.dataOff, comp.get(), e.compSize);
    uint64_t t1 = nowTicks();
    ok = ok && lz4Decode(comp.get(), e.compSize, dst, dstLen);
    uint64_t t2 = nowTicks();

    g_stats.readTime += t1 - t0;
    g_stats.decodeTime += t2 - t1;
    if (ok) {
        g_stats.compBytes += e.compSize;
        g_stats.rawBytes += e.rawSize;
    } else {
        std::fprintf(stderr, "[texpack] %s: unreadable or corrupt blob\n", e.key.c_str());
    }
    return ok;
}

bool fill(const Entry& e, plat::Tex* t) {
    if (!t) return false;
    bool ok = false;
    plat::TexRaw raw;
    if (plat::texLockRaw(t, raw)) {
        // The entry must describe exactly the storage texCreate made; if the
        // platform's rules ever change, stale packs degrade to the PNG path.
        if ((uint8_t)raw.format == e.format && raw.storeW == e.pow2W && raw.storeH == e.pow2H &&
            raw.divX == e.divX && raw.divY == e.divY && raw.size == e.rawSize) {
            ok = readTexels(e, raw.data, raw.size);
            plat::texUnlockRaw(t);
        }
    } else {
        // No native storage (host build): show the same texels the 3DS would,
        // converted back to RGBA8 the way texDownload reads them.
        std::vector<uint8_t> texels(e.rawSize);
        if (readTexels(e, texels.data(), texels.size())) {
            std::vector<uint8_t> rgba((size_t)e.w * e.h * 4);
            decodeTexels(layoutOf(e), texels.data(), rgba.data());
            plat::texUpload(t, 0, 0, e.w, e.h, rgba.data());
            ok = true;
        }
    }
    if (ok) g_stats.hits++;
    else g_stats.failed++;
    return ok;
}

bool verifyEnabled() {
    static int on = -1;
    if (on < 0) {
        const char* env = std::getenv("LADXHD_TEXPACK_VERIFY");
        on = (env && *env && std::strcmp(env, "0") != 0) ? 1 : 0;
        if (on) std::atexit([] { logStats("exit"); });
    }
    return on == 1;
}

bool verifyAgainst(const Entry& e, int w, int h, const uint8_t* rgba, uint32_t srcCrc) {
    if (srcCrc != e.srcCrc) {
        verifyReport(false, e, "source file differs from the one the pack was built from");
        return false;
    }
    Layout l = layoutFor(w, h, chooseFormat(w, h, rgba, e.kind == kPng && lowPriorityAsset(e.key)));
    if (w != e.w || h != e.h || l.pow2W != e.pow2W || l.pow2H != e.pow2H || l.divX != e.divX ||
        l.divY != e.divY || (uint8_t)l.format != e.format || l.bytes() != e.rawSize) {
        verifyReport(false, e, "layout differs");
        return false;
    }
    std::vector<uint8_t> want(l.bytes()), got(l.bytes());
    encodeTexels(l, rgba, want.data());
    Stats saved = g_stats; // the cross-check must not count as a load
    bool ok = readTexels(e, got.data(), got.size());
    g_stats = saved;
    if (!ok) {
        verifyReport(false, e, "blob does not decode");
        return false;
    }
    if (std::memcmp(want.data(), got.data(), want.size()) != 0) {
        verifyReport(false, e, "texels differ");
        return false;
    }
    verifyReport(true, e, "");
    return true;
}

ScopedTimer::ScopedTimer(TimeSlot s) : slot(s), t0(nowTicks()) {}
ScopedTimer::~ScopedTimer() {
    g_stats.slotTime[slot] += nowTicks() - t0;
    g_stats.slotCalls[slot]++;
}

void noteMiss() { g_stats.misses++; }
void noteStale() { g_stats.stale++; }

void logStats(const char* tag) {
    char line[320];
    if (g_pack.state <= 0) {
        std::snprintf(line, sizeof line, "[texpack] %s: no pack (PNG path); png loads %u in %u ms, xnb loads %u in %u ms",
                      tag ? tag : "", g_stats.slotCalls[kTimePng], ticksToMs(g_stats.slotTime[kTimePng]),
                      g_stats.slotCalls[kTimeXnb], ticksToMs(g_stats.slotTime[kTimeXnb]));
    } else {
        int n = std::snprintf(line, sizeof line,
                              "[texpack] %s: hits=%u miss=%u stale=%u failed=%u comp=%u KB raw=%u KB read=%u ms lz4=%u ms; "
                              "png loads %u in %u ms, xnb loads %u in %u ms",
                              tag ? tag : "", g_stats.hits, g_stats.misses, g_stats.stale, g_stats.failed,
                              (unsigned)(g_stats.compBytes / 1024), (unsigned)(g_stats.rawBytes / 1024),
                              ticksToMs(g_stats.readTime), ticksToMs(g_stats.decodeTime),
                              g_stats.slotCalls[kTimePng], ticksToMs(g_stats.slotTime[kTimePng]),
                              g_stats.slotCalls[kTimeXnb], ticksToMs(g_stats.slotTime[kTimeXnb]));
        if (verifyEnabled() && n > 0 && (size_t)n < sizeof line) {
            std::snprintf(line + n, sizeof line - (size_t)n, " verify_ok=%u verify_mismatch=%u",
                          g_stats.verifyOk, g_stats.verifyBad);
        }
    }
    std::fprintf(stderr, "%s\n", line);
#ifdef __3DS__
    ::System::gc::memLogLine(line);
#endif
}
#endif // !TEXPACK_TOOL

} // namespace texpack
