#ifdef __3DS__
#include <3ds.h>
#include "plat.h"
#endif

#include "types.h"
#include <cstdio>
#include <exception>
#include <string>
#include <cstdlib>
#include <cstring>

extern void __init_strings();
extern void __register_types();
extern void __init_statics();

#ifdef HWTEST
#include "hwtarget.h"
#endif

namespace {
int reportFatal(const char* kind, const char* msg) {
    std::fprintf(stderr, "%s: %s\n", kind, msg);
#ifdef HWTEST
    { char why[256]; std::snprintf(why, sizeof why, "%s: %s", kind, msg); hwtFatal(why); }
    plat::shutdown();
    hwtExit();
    return 1;
#endif
#ifdef __3DS__
    plat::shutdown();
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    std::printf("%s:\n%s\n\nPress START to exit.\n", kind, msg);
    std::fflush(stdout);
    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) break;
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }
    gfxExit();
#endif
    return 1;
}
} // namespace

// ---- test hook (perf scenario) -------------------------------------------------
// "world" loads save slot 0 exactly as it is on disk once the game finished loading,
// so a prepared save drops the game straight into a map for profiling. Host:
// LADXHD_PERF_SCENARIO=world. 3DS (no environment): one line in
// sdmc:/3ds/ladxhd/scenario.txt; any other name there is forwarded to the
// LADXHD_TEST_SCENARIO scenarios of dual_screen.cpp.
namespace Microsoft::Xna::Framework { extern void (*g_testFrameHook)(); }
namespace {
std::string g_perfScenario;
// Tune word "maploop" (with the "world" scenario): every ~10 s the game goes through the
// library door and back (MapTransitionSystem.AppendMapChange, as ObjDoor does), so load
// times can be measured without driving Link by keys.
void mapLoopTick() {
    using ::ProjectZ::Game1;
    static int s_frames = 0, s_step = 0;
    if (++s_frames < 600) return;
    s_frames = 0;
    auto* ts = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(
        Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
    const char* map = (s_step++ & 1) ? "overworld.map" : "library.map";
    ts->AppendMapChange_s_s(::System::String::FromUtf8(std::string(map)), ::System::String::FromUtf8(std::string("l1")));
}
void perfScenarioTick() {
    using ::ProjectZ::Game1;
    static int s_wait = 0;
    if (!Game1::get_FinishedLoading() || !Game1::GameManager || !Game1::ScreenManager) return;
    ::System::String* game = ::System::String::FromUtf8(std::string("GAME"));
    if (!Game1::ScreenManager->GetScreen(game)) return;
    if (++s_wait < 30) return;
    ::Microsoft::Xna::Framework::g_testFrameHook = ::plat::tune("maploop") ? mapLoopTick : nullptr;
    Game1::ScreenManager->ChangeScreen(game);
    Game1::GameManager->LoadSaveFile(0);
}
void initTestScenario() {
#ifdef __3DS__
    if (FILE* sf = std::fopen("sdmc:/3ds/ladxhd/scenario.txt", "r")) {
        char name[64] = {0};
        if (std::fgets(name, sizeof name, sf)) {
            name[std::strcspn(name, "\r\n \t")] = 0;
            if (std::strcmp(name, "world") == 0) g_perfScenario = name;
            else if (name[0]) setenv("LADXHD_TEST_SCENARIO", name, 1);
        }
        std::fclose(sf);
    }
#else
    if (const char* e = std::getenv("LADXHD_PERF_SCENARIO")) g_perfScenario = e;
#endif
    if (g_perfScenario == "world") ::Microsoft::Xna::Framework::g_testFrameHook = perfScenarioTick;
}
} // namespace
// ---- end of test hook ----------------------------------------------------------

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    // Everything below this frame is scanned for managed references when the GC
    // runs at a safe point in the middle of a frame.
#ifdef HWTEST
    static const HwtConfig hwtConfig = {"ladxhd", nullptr, nullptr, nullptr, 0, 0, 180000};
    hwtInit(&hwtConfig);
#endif
    volatile int stackBaseMarker = 0;
    ::System::gc::setStackBase((void*)(&stackBaseMarker + 1));
    try {
        initTestScenario();
        __init_strings();
        __register_types();
        __init_statics();

        auto* game = (::System::gc_alloc<::ProjectZ::Game1>())->__ctor(false, false, 0);
        ::System::gc::pin(static_cast<::System::Object*>(game));
        game->Run();
#ifdef HWTEST
        hwtExit();
#endif
        return 0;
    } catch (::System::Exception* ex) {
        std::string msg = "(null)";
        if (ex) {
            if (auto* s = ex->ToString()) {
                msg = s->utf8();
            } else if (auto* m = ex->get_Message()) {
                msg = m->utf8();
            }
        }
        return reportFatal("Unhandled .NET exception", msg.c_str());
    } catch (const std::exception& e) {
        return reportFatal("Unhandled std::exception", e.what());
    } catch (...) {
        return reportFatal("Unhandled unknown exception", "(unknown)");
    }
}
