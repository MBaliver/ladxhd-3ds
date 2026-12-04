// Runtime side of the sound effect pack (see sfxpack.h, tools/mksfxpack.cpp).
#include "sfxpack.h"
#include "plat.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <strings.h>
#include <vector>

#ifdef __3DS__
#include <3ds.h>
namespace System::gc { void memLogLine(const char*); }
#endif

namespace sfx {
namespace {

struct Pack {
    bool tried = false;
    uint8_t* blob = nullptr;     // the whole file; never freed, sounds point into it
    size_t bytes = 0;
    std::vector<std::string> names;
    std::vector<Loaded> items;
};

Pack g_pack;

void logLine(const char* text) {
    std::fprintf(stderr, "%s\n", text);
#ifdef __3DS__
    ::System::gc::memLogLine(text);
#endif
}

// Two reads in total: the 32-byte header, then everything else with its exact
// size straight into the final buffer (SD reads are billed per requested byte
// and per call, so no stdio buffering and no growing vectors).
bool readPack(const std::string& path, Pack& p) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
    std::setvbuf(f, nullptr, _IONBF, 0);

    PackHeader hdr{};
    bool ok = std::fread(&hdr, 1, sizeof hdr, f) == sizeof hdr;
    ok = ok && hdr.magic == kPackMagic && hdr.version == kPackVersion && hdr.codec == kCodecDspAdpcm;
    ok = ok && hdr.entrySize == sizeof(PackEntry) && hdr.count > 0 && hdr.count <= 4096;
    ok = ok && hdr.fileSize <= 64u * 1024u * 1024u;
    ok = ok && hdr.dataOffset == sizeof(PackHeader) + (uint64_t)hdr.count * sizeof(PackEntry) && hdr.dataOffset <= hdr.fileSize;
    if (!ok) {
        std::fclose(f);
        logLine("[sfx] SoundEffects.pack: bad header, using the XNB files");
        return false;
    }

    auto* blob = (uint8_t*)std::malloc(hdr.fileSize);
    if (!blob) {
        std::fclose(f);
        logLine("[sfx] SoundEffects.pack: out of memory, using the XNB files");
        return false;
    }
    std::memcpy(blob, &hdr, sizeof hdr);
    const size_t rest = hdr.fileSize - sizeof hdr;
    const size_t got = std::fread(blob + sizeof hdr, 1, rest, f);
    std::fclose(f);
    if (got != rest) {
        std::free(blob);
        logLine("[sfx] SoundEffects.pack: truncated, using the XNB files");
        return false;
    }

    p.blob = blob;
    p.bytes = hdr.fileSize;
    p.names.reserve(hdr.count);
    p.items.reserve(hdr.count);
    for (uint32_t i = 0; i < hdr.count; i++) {
        PackEntry e;
        std::memcpy(&e, blob + sizeof(PackHeader) + (size_t)i * sizeof(PackEntry), sizeof e);
        e.name[sizeof e.name - 1] = 0;
        const uint64_t needBytes = ((uint64_t)(e.frames > 0 ? e.frames : 0) + kFrameSamples - 1) / kFrameSamples * kFrameBytes;
        const bool valid = e.name[0] && e.frames > 0 && e.rate > 0 && e.srcFrames > 0 && e.srcRate > 0 &&
                           e.dataOffset >= hdr.dataOffset && (uint64_t)e.dataOffset + e.dataBytes <= hdr.fileSize &&
                           e.dataBytes >= needBytes;
        if (!valid) continue;   // that one sound falls back to its XNB

        Loaded l{};
        l.enc.data = blob + e.dataOffset;
        l.enc.frames = e.frames;
        l.enc.rate = e.rate;
        // Same validity rule as the mixers: an unusable loop means "loop the whole sound".
        const bool loopOk = e.loopLen > 0 && e.loopStart >= 0 && e.loopStart < e.frames &&
                            (int64_t)e.loopStart + e.loopLen <= e.frames;
        l.enc.loopStart = loopOk ? e.loopStart : 0;
        l.enc.loopLen = loopOk ? e.loopLen : 0;
        std::memcpy(l.enc.coef, e.coef, sizeof l.enc.coef);
        l.enc.loopHist1 = e.loopHist1;
        l.enc.loopHist2 = e.loopHist2;
        Cursor c;
        l.enc.loopSample = c.at(l.enc, l.enc.loopStart);
        l.durationMs = e.durationMs;
        l.srcFrames = e.srcFrames;
        l.srcRate = e.srcRate;
        p.names.emplace_back(e.name);
        p.items.push_back(l);
    }
    if (p.items.empty()) {
        std::free(blob);
        p.blob = nullptr;
        p.bytes = 0;
        logLine("[sfx] SoundEffects.pack: no usable sound, using the XNB files");
        return false;
    }
    return true;
}

void ensureLoaded(const char* contentDir) {
    if (g_pack.tried) return;
    g_pack.tried = true;

    std::string path;
#ifndef __3DS__
    // Host: the game data folder is the untouched PC release, so the pack is
    // normally given explicitly.
    if (const char* env = std::getenv("LADXHD_SFXPACK"); env && *env) path = env;
#endif
    if (path.empty()) {
        const char* root = plat::dataRoot();
        path = root ? root : ".";
        if (!path.empty() && path.back() != '/') path += '/';
        path += (contentDir && *contentDir) ? contentDir : "Content";
        if (path.back() != '/') path += '/';
        path += "SoundEffects.pack";
    }

#ifdef __3DS__
    const u64 t0 = svcGetSystemTick();
#endif
    if (!readPack(path, g_pack)) {
        g_pack = Pack{};
        g_pack.tried = true;
        return;
    }
    char line[160];
#ifdef __3DS__
    std::snprintf(line, sizeof line, "[sfx] pack: %u sounds, %u KB kept compressed, read in %u ms",
                  (unsigned)g_pack.items.size(), (unsigned)(g_pack.bytes / 1024),
                  (unsigned)((svcGetSystemTick() - t0) / CPU_TICKS_PER_MSEC));
#else
    std::snprintf(line, sizeof line, "[sfx] pack: %u sounds, %u KB kept compressed (%s)",
                  (unsigned)g_pack.items.size(), (unsigned)(g_pack.bytes / 1024), path.c_str());
#endif
    logLine(line);
}

} // namespace

const Loaded* find(const char* contentDir, const char* name) {
    if (!name || !*name) return nullptr;
    ensureLoaded(contentDir);
    for (size_t i = 0; i < g_pack.items.size(); i++) {
        if (::strcasecmp(g_pack.names[i].c_str(), name) == 0) return &g_pack.items[i];
    }
    return nullptr;
}

size_t packBytes() { return g_pack.bytes; }
int packCount() { return (int)g_pack.items.size(); }

} // namespace sfx
