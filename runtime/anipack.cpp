// [perf-update] Reader for cache/animations.pak (tools/pack_animations.py): all
// Data/Animations/**/*.ani files in one file that stays open, so loading an
// animation costs one seek+read instead of an SD card open (~20 ms each).
// Missing pack or missing entry: the caller reads the loose file as before.
#include "plat.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace anipack {
namespace {
struct Entry { uint32_t offset, size; };
FILE* g_file = nullptr;
int g_state = 0;   // 0 = not tried, 1 = open, -1 = unavailable
std::unordered_map<std::string, Entry> g_index;

uint32_t rd32(const uint8_t* p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

void open() {
    g_state = -1;
    std::string path = std::string(plat::dataRoot()) + "/cache/animations.pak";
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return;
    std::setvbuf(f, nullptr, _IONBF, 0);   // every read below asks for exactly what it needs
    uint8_t head[16];
    if (std::fread(head, 1, 16, f) != 16 || std::memcmp(head, "LAANIPK1", 8) != 0) { std::fclose(f); return; }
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

// `path` is any spelling of the file's path; it is matched from "data/animations/"
// on, case-insensitively. Returns false when the pack does not provide the file.
bool read(const std::u16string& path, std::vector<uint8_t>& out) {
    if (g_state == 0) open();
    if (g_state != 1) return false;
    std::string key;
    key.reserve(path.size());
    for (char16_t c : path) {
        if (c >= 0x80) return false;
        char ch = (char)c;
        if (ch == '\\') ch = '/';
        if (ch >= 'A' && ch <= 'Z') ch = (char)(ch + 32);
        key.push_back(ch);
    }
    size_t at = key.rfind("data/animations/");
    if (at == std::string::npos) return false;
    if (at > 0 && key[at - 1] != '/') return false;
    auto it = g_index.find(key.substr(at));
    if (it == g_index.end()) return false;
    out.resize(it->second.size);
    if (std::fseek(g_file, (long)it->second.offset, SEEK_SET) != 0) return false;
    if (it->second.size && std::fread(out.data(), 1, it->second.size, g_file) != it->second.size) return false;
    return true;
}
} // namespace anipack
