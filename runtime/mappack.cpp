// [mappack] Reader for cache/maps.pak (tools/pack_maps.py): the map files
// (Data/Maps/*.map, *.map.data, Tilesets/*.txt, Data/*.data) in one file that
// stays open. On the real console an SD open in Data/Maps costs 70-90 ms, which
// was most of a house load (~150 of ~220 ms) and ~210 ms of an overworld load.
// Missing pack or missing entry: FileStream opens the loose file as before.
#include "plat.h"
#include "texpack.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace mappack {
namespace {
struct Entry { uint32_t offset, size; };
FILE* g_file = nullptr;
int g_state = 0;   // 0 = not tried, 1 = open, -1 = unavailable
std::string g_rootLow;   // lower-cased data root + '/'
std::unordered_map<std::string, Entry> g_index;

uint32_t rd32(const uint8_t* p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

std::string lower(const std::string& s) {
    std::string o(s);
    for (char& c : o) {
        if (c == '\\') c = '/';
        else if (c >= 'A' && c <= 'Z') c = (char)(c + 32);
    }
    return o;
}

void open() {
    g_state = -1;
    const char* root = plat::dataRoot();
    if (!root) return;
    g_rootLow = lower(root);
    while (!g_rootLow.empty() && g_rootLow.back() == '/') g_rootLow.pop_back();
    g_rootLow += '/';
    std::string path = std::string(root) + "/cache/maps.pak";
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return;
    std::setvbuf(f, nullptr, _IONBF, 0);   // every read below asks for exactly what it needs
    uint8_t head[16];
    if (std::fread(head, 1, 16, f) != 16 || std::memcmp(head, "LAMAPPK1", 8) != 0) { std::fclose(f); return; }
    uint32_t count = rd32(head + 8), indexBytes = rd32(head + 12);
    if (count > 100000 || indexBytes > 8u * 1024u * 1024u) { std::fclose(f); return; }
    std::vector<uint8_t> idx(indexBytes);
    if (indexBytes && std::fread(idx.data(), 1, indexBytes, f) != indexBytes) { std::fclose(f); return; }
    size_t p = 0;
    for (uint32_t i = 0; i < count; i++) {
        if (p + 2 > idx.size()) { g_index.clear(); std::fclose(f); return; }
        size_t n = (size_t)idx[p] | ((size_t)idx[p + 1] << 8);
        p += 2;
        if (p + n + 8 > idx.size()) { g_index.clear(); std::fclose(f); return; }
        std::string name((const char*)idx.data() + p, n);
        p += n;
        g_index[name] = Entry{rd32(idx.data() + p), rd32(idx.data() + p + 4)};
        p += 8;
    }
    g_file = f;
    g_state = 1;
}
} // namespace

// `resolved` is the real path FileStream would open (e.g.
// "sdmc:/3ds/ladxhd/Data/Maps/overworld.map"). Returns false when the pack does
// not provide the file.
bool read(const std::string& resolved, std::vector<uint8_t>& out) {
    if (g_state == 0) open();
    if (g_state != 1) return false;
    std::string key = lower(resolved);
    if (key.compare(0, g_rootLow.size(), g_rootLow) != 0) return false;
    auto it = g_index.find(key.substr(g_rootLow.size()));
    if (it == g_index.end()) return false;
    out.resize(it->second.size);
    if (std::fseek(g_file, (long)it->second.offset, SEEK_SET) != 0) return false;
    if (it->second.size && std::fread(out.data(), 1, it->second.size, g_file) != it->second.size) return false;
    // [mappack-lz4] "LZ4M" + u32 raw size + LZ4 block (tools/pack_maps.py)
    if (out.size() >= 8 && std::memcmp(out.data(), "LZ4M", 4) == 0) {
        const uint32_t raw = rd32(out.data() + 4);
        if (raw > 64u * 1024u * 1024u) return false;
        std::vector<uint8_t> dec(raw);
        if (!texpack::lz4Decode(out.data() + 8, out.size() - 8, dec.data(), raw)) return false;
        out.swap(dec);
    }
    return true;
}

// A write to a packed path (the map editor) makes the pack stale for that file.
void forget(const std::string& resolved) {
    if (g_state != 1) return;
    std::string key = lower(resolved);
    if (key.compare(0, g_rootLow.size(), g_rootLow) != 0) return;
    g_index.erase(key.substr(g_rootLow.size()));
}
} // namespace mappack
