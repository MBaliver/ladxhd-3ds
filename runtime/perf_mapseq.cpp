// [perf-update] Host-only test hook: LADXHD_TEST_MAPSEQ="frame:map:entry;frame:map:entry;..."
// requests map changes at the given frames (counted from the first frame in game)
// and, 150 frames after each, prints the number of live objects after a full
// collection. Used to check that an old map is released when the next one loads.
#ifndef __3DS__
#include "types.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace System::gc { void debugWhyAlive(const char* typeSubstr); }

namespace {
struct Step { int frame; std::string map, entry; };
std::vector<Step> g_steps;
int g_frame = 0;
bool g_active = false;

void tickImpl() {
    using namespace ::ProjectZ;
    if (!Game1::GameManager || !InGame::Map::MapManager::ObjLink || !Game1::GameManager->MapManager || !Game1::GameManager->MapManager->CurrentMap) return;
    ++g_frame;
    if (g_frame % 120 == 0 && std::getenv("LADXHD_TEST_POS")) {
        auto* link = InGame::Map::MapManager::ObjLink;
        auto* cm = Game1::GameManager->MapManager->CurrentMap;
        std::fprintf(stderr, "[pos] f=%d map=%s link=%.0f,%.0f\n", g_frame, cm->MapName ? cm->MapName->utf8().c_str() : "?",
                     link->EntityPosition ? link->EntityPosition->get_X() : -1.0f, link->EntityPosition ? link->EntityPosition->get_Y() : -1.0f);
    }
    if (std::getenv("LADXHD_TEST_DIR")) {
        static int lastDir = -9, lastState = -9;
        auto* link = InGame::Map::MapManager::ObjLink;
        auto* ts = ::System::cast<InGame::GameSystems::MapTransitionSystem>(Game1::GameManager->GameSystems->get_Item(::System::TypeOf<InGame::GameSystems::MapTransitionSystem>()));
        int st = (int)ts->CurrentState;
        if (link->Direction != lastDir || st != lastState) {
            auto* cm = Game1::GameManager->MapManager->CurrentMap;
            std::fprintf(stderr, "[dir] f=%d map=%s dir=%d state=%d cs=%d pos=%.0f,%.0f\n", g_frame, cm->MapName ? cm->MapName->utf8().c_str() : "?",
                         link->Direction, st, (int)link->CurrentState, link->EntityPosition->get_X(), link->EntityPosition->get_Y());
            lastDir = link->Direction; lastState = st;
        }
    }
    for (auto& s : g_steps) {
        if (g_frame == s.frame) {
            auto* ts = ::System::cast<InGame::GameSystems::MapTransitionSystem>(Game1::GameManager->GameSystems->get_Item(::System::TypeOf<InGame::GameSystems::MapTransitionSystem>()));
            std::fprintf(stderr, "[mapseq] f=%d -> %s (%s)\n", g_frame, s.map.c_str(), s.entry.c_str());
            ts->AppendMapChange_s_s(::System::String::FromUtf8(s.map), ::System::String::FromUtf8(s.entry));
        }
        if (g_frame == s.frame + 150) {
            ::System::gc::collect();
            if (const char* why = std::getenv("LADXHD_GC_WHY")) ::System::gc::debugWhyAlive(why);
            auto* cm = Game1::GameManager->MapManager->CurrentMap;
            std::fprintf(stderr, "[mapseq] f=%d map=%s live objects=%u\n", g_frame, cm->MapName ? cm->MapName->utf8().c_str() : "?", (unsigned)::System::gc::liveObjects());
        }
    }
}

struct Init {
    Init() {
        const char* e = std::getenv("LADXHD_TEST_MAPSEQ");
        if (std::getenv("LADXHD_TEST_DIR")) g_active = true;
        if (!e || !*e) return;
        std::string all(e);
        size_t pos = 0;
        while (pos < all.size()) {
            size_t end = all.find(';', pos);
            if (end == std::string::npos) end = all.size();
            std::string ev = all.substr(pos, end - pos);
            size_t c1 = ev.find(':'), c2 = c1 == std::string::npos ? c1 : ev.find(':', c1 + 1);
            if (c2 != std::string::npos) g_steps.push_back(Step{std::atoi(ev.c_str()), ev.substr(c1 + 1, c2 - c1 - 1), ev.substr(c2 + 1)});
            pos = end + 1;
        }
        g_active = true;
    }
} g_init;
} // namespace

// Called once per frame by the host loop in Game::Run.
void perfMapSeqTick() { if (g_active) tickImpl(); }
#endif
