// [menus] Settings v9 parchment UI (docs/menu-spec.md §6, mockups v9 set_*).
//
// Included by dual_screen.cpp inside its anonymous namespace after layout_a.inc.
// Reuses ps:: parchment kit, la:: frame/cap helpers, and the existing settings getters/setters.

namespace sv9 {

using ps::PAGE; using ps::ROW; using ps::ROW_HI; using ps::SEL; using ps::SEL_HI; using ps::ORN;
using ps::EDGE; using ps::DEEP; using ps::DARK; using ps::TXT; using ps::TXT2; using ps::INK;
using ps::RED; using ps::RED_TXT; using ps::RED_FILL; using ps::BG_IN; using ps::KNOB; using ps::WHITE;
using ps::Lit; using ps::Fmt; using ps::str; using ps::fstr; using ps::fset; using ps::fvalid;
using ps::shape; using ps::inset; using ps::say; using ps::seal; using ps::rect; using ps::measure;

constexpr int ROWS_Y0 = 32, ROW_H = 32, ROW_GAP = 4, VIS_ROWS = 4;
constexpr int LIST_X0 = 14, LIST_R_SB = 285, LIST_R_FULL = 303;
constexpr int SB_X0 = 292, SB_X1 = 297, SB_Y0 = 32, SB_Y1 = 172;
constexpr int TW = ps::TW, TH = ps::TH;

enum class Kind : int { Toggle, Cycle, Slider10, Seg3, Seg2, Sub, Info };

enum Id : int {
    ID_PAGE_PREV   = 900,
    ID_PAGE_NEXT   = 901,
    ID_DONE        = 902,
    ID_SCROLL_ZONE = 903,
    ID_CONFIRM_YES = 904,
    ID_CONFIRM_NO  = 905,
    ID_ROW         = 920,   // + row (0..15)
    ID_PREV        = 940,   // + row
    ID_NEXT        = 960,   // + row
    ID_SEG0        = 980,   // + row
    ID_SEG1        = 1000,  // + row
    ID_SEG2        = 1020,  // + row
    ID_SLIDER      = 1040,  // + row
};

struct VRow {
    const char* label;          // .lng key or English fallback
    const char* labelFb;        // fallback if label is a .lng key
    const char* desc;           // top-screen card line 1
    const char* desc2;          // top-screen card line 2 (optional)
    Kind kind;
    int (*get)();
    void (*set)(int);
    int min, max, step;
    const char* const* opts;    // optional .lng keys or labels for Cycle / Seg
    bool optsLng;
    int indent;
    bool (*enabled)();
    const char* disabledTag;
    const char* disabledDesc;
    Lit lLab;
    Lit lDesc;
    Lit lDesc2;
    Lit lDisTag;
    Lit lDisDesc;
    Fmt fLab;
    Fmt fVal;
};

struct VPage {
    const char* title;          // uppercase plate text
    const char* name;           // button name
    const char* icon;           // sprite key
    VRow* rows;
    int count;
};

struct State {
    int page = 0;
    int focus = 0;
    int scroll = 0;             // first visible row index
    bool inCamCustom = false;
    int customFocus = 0;
    int customScroll = 0;
    bool inAllItemsConfirm = false;
    int sliderRow = -1;         // row index while dragging a pip slider
    bool sbDragging = false;
    int sbDragStartY = 0;
    int sbDragStartScroll = 0;
};
State V;

// ---------------------------------------------------------------------------- getters / setters (Camera Custom & Cheats)

bool isClassicOrCustom() { return GameSettings::CameraMode != 0; }
bool isCustomCam() { return GameSettings::CameraMode == 2; }
bool isModernOrCustom() { return GameSettings::CameraMode != 1; }

int g_classicBorder() { return static_cast<int>(GameSettings::ClassicBorder); }
void s_classicBorder(int v) {
    GameSettings::ClassicBorder = std::clamp(v, 0, 2);
    Game1::ScaleChanged = true;
    Camera::SnapCameraTimer = 20.0f;
}

int g_borderAlpha() { return static_cast<int>(std::lround(GameSettings::ClassicAlpha * 100.0f)); }
void s_borderAlpha(int v) { GameSettings::ClassicAlpha = static_cast<float>(std::clamp(v, 0, 100)) * 0.01f; }

int g_borderBias() { return static_cast<int>(GameSettings::ClassicBias); }
void s_borderBias(int v) { GameSettings::ClassicBias = std::clamp(v, 0, 2); }

int g_classicScroll() { return GameSettings::ClassicScrolling ? 1 : 0; }
void s_classicScroll(int v) {
    GameSettings::ClassicScrolling = v != 0;
    Game1::ScaleChanged = true;
    Camera::SnapCameraTimer = 20.0f;
}

int g_classicScale() { return GameSettings::ClassicScaling ? 1 : 0; }
void s_classicScale(int v) {
    GameSettings::ClassicScaling = v != 0;
    Game1::ScaleChanged = true;
    Camera::SnapCameraTimer = 20.0f;
}

#define CAM_AREA(fn, field) \
    int g_##fn() { return GameSettings::field ? 1 : 0; } \
    void s_##fn(int v) { GameSettings::field = v != 0; Game1::ScaleChanged = true; Camera::SnapCameraTimer = 20.0f; }
CAM_AREA(camOv, ClassicOverworld)
CAM_AREA(camHouse, ClassicHouses)
CAM_AREA(camCave, ClassicCaves)
CAM_AREA(camDun, ClassicDungeons)
CAM_AREA(camCastle, ClassicCastle)
CAM_AREA(camEgg, ClassicEgg)
CAM_AREA(cam2d, Classic2DMaps)
CAM_AREA(camBoss, ClassicBosses)
#undef CAM_AREA

int g_chInv() { return GameSettings::ChInvincibility ? 1 : 0; }
void s_chInv(int v) { GameSettings::ChInvincibility = v != 0; }
int g_chRup() { return GameSettings::ChInfinRupees ? 1 : 0; }
void s_chRup(int v) { GameSettings::ChInfinRupees = v != 0; }
int g_chPow() { return GameSettings::ChInfinPowder ? 1 : 0; }
void s_chPow(int v) { GameSettings::ChInfinPowder = v != 0; }
int g_chBom() { return GameSettings::ChInfinBombs ? 1 : 0; }
void s_chBom(int v) { GameSettings::ChInfinBombs = v != 0; }
int g_chArr() { return GameSettings::ChInfinArrows ? 1 : 0; }
void s_chArr(int v) { GameSettings::ChInfinArrows = v != 0; }
int g_chClip() { return GameSettings::ChNoClipping ? 1 : 0; }
void s_chClip(int v) {
    GameSettings::ChNoClipping = v != 0;
    if (Game1::InProgress) ::ProjectZ::InGame::GameSystems::CheatSystem::ToggleNoClipping();
}
int g_chOhk() { return GameSettings::ChOneHitKills ? 1 : 0; }
void s_chOhk(int v) { GameSettings::ChOneHitKills = v != 0; }
int g_chAll() { return GameSettings::ChGiveAllItems ? 1 : 0; }
void s_chAll(int v) {
    bool on = v != 0;
    GameSettings::ChGiveAllItems = on;
    if (Game1::InProgress) {
        if (on) ::ProjectZ::InGame::GameSystems::CheatSystem::EnableGiveAllItems();
        else ::ProjectZ::InGame::GameSystems::CheatSystem::DisableGiveAllItems();
    }
}

int g_infoZero() { return 0; }
void s_infoNoop(int) {}

// ---------------------------------------------------------------------------- row tables

const char* const kCamModeOpts[3] = {"Modern", "Classic", "Custom"};
const char* const kBorderOpts[3]  = {"tooltip_camera_camborderA", "tooltip_camera_camborderB", "tooltip_camera_camborderC"};
const char* const kBiasOpts[3]    = {"tooltip_camera_biasA", "tooltip_camera_biasB", "tooltip_camera_biasC"};

#define R_LIT(key, fb, d1, d2) {key, fb, d1, d2,
#define R_END }

VRow kGameVRows[] = {
    { "settings_game_language", "Language", "Changes the game's display language.", "Only installed languages are selectable.", Kind::Cycle, gLang, sLang, -1, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_game_classicsword", "Classic Sword", "Hold the sword button to swing and hold.", "Matches the original Game Boy behavior.", Kind::Toggle, g_classicSword, s_classicSword, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_game_autosave", "Autosave", "Automatically saves when entering or", "leaving dungeons and buildings.", Kind::Toggle, g_autosave, s_autosave, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_game_hide_achievement", "Hide Achievements", "Hides achievement pop-up banners", "while playing.", Kind::Toggle, g_hideAch, s_hideAch, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kReduxVRows[] = {
    { "settings_redux_dungeonteleport", "Map Teleporter", "Warp between discovered dungeon rooms", "or Manbo's Pond targets from the map.", Kind::Cycle, g_teleport, s_teleport, 0, 3, 1, kTeleVals, true, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_vwfont", "Variable Width Font", "Uses a narrower proportional font", "in dialog boxes on the top screen.", Kind::Toggle, g_vwf, s_vwf, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_nohelptext", "Disable Helper Messages", "Suppresses repeated reminder dialogs", "like picking up Guardian Acorns.", Kind::Toggle, g_noHelp, s_noHelp, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_dialogskip", "Enable Dialog Skip", "Hold START to fast-forward through", "dialog text.", Kind::Toggle, g_dialogSkip, s_dialogSkip, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_uncensor", "Disable Censorship", "Restores original Japanese sprites", "and dialog references.", Kind::Toggle, g_uncensor, s_uncensor, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_unmissables", "Nothing is Missable", "Keeps secret items, photos and shells", "obtainable throughout the game.", Kind::Toggle, g_unmissables, s_unmissables, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_photoscolor", "Colored Photographs", "Displays album photos in full color", "instead of Game Boy monochrome.", Kind::Toggle, g_photos, s_photos, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_redux_noanimaldmg", "No Animal Damage", "Prevents Link from hurting cuccos", "and friendly animals.", Kind::Toggle, g_noAnimalDmg, s_noAnimalDmg, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kCameraVRows[] = {
    { "settings_camera_cameratype", "Type", "Modern follows Link smoothly; Classic snaps", "room by room; Custom sets each area.", Kind::Seg3, g_camType, s_camType, 0, 2, 1, kCamModeOpts, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_custommenu", "Customize Camera", "Pick Modern or Classic camera per area.", "Only active when Type is set to Custom.", Kind::Sub, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 16, isCustomCam, "Custom only", "Set Type to Custom to customize each area.", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_fogdiscovery", "Map Discovery Fog", "Darkens neighboring unvisited rooms", "in dungeons.", Kind::Toggle, g_fog, s_fog, 0, 1, 1, nullptr, false, 0, isModernOrCustom, "Modern/Custom", "Off while Camera Type is set to Classic.", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_camborder", "Classic Border", "Draws a frame around the 160x128 play", "field when Classic camera is active.", Kind::Cycle, g_classicBorder, s_classicBorder, 0, 2, 1, kBorderOpts, true, 0, isClassicOrCustom, "Classic/Custom", "Requires Classic or Custom camera mode.", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_blackpercent", "Classic Border Alpha", "Opacity of the classic camera border.", "Works in Classic and Custom modes.", Kind::Slider10, g_borderAlpha, s_borderAlpha, 0, 100, 10, nullptr, false, 16, isClassicOrCustom, "Classic/Custom", "Requires Classic or Custom camera mode.", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_bias", "Classic Border Bias", "Vertical alignment of the classic", "viewport when scaled.", Kind::Cycle, g_borderBias, s_borderBias, 0, 2, 1, kBiasOpts, true, 16, isClassicOrCustom, "Classic/Custom", "Requires Classic or Custom camera mode.", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_classicscrolling", "Classic Scrolling", "Uses original Game Boy screen transition", "speed between rooms.", Kind::Toggle, g_classicScroll, s_classicScroll, 0, 1, 1, nullptr, false, 0, isClassicOrCustom, "Classic/Custom", "Requires Classic or Custom camera mode.", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_classicscaling", "Classic Scale Lock", "Locks game zoom to fit the 160x128", "classic frame cleanly.", Kind::Toggle, g_classicScale, s_classicScale, 0, 1, 1, nullptr, false, 0, isClassicOrCustom, "Classic/Custom", "Requires Classic or Custom camera mode.", {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_smoothcamera", "Smooth Camera", "Smooths camera movement towards", "Link's position.", Kind::Toggle, g_smoothCam, s_smoothCam, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_cameralock", "Camera Lock", "Locks camera position during specific", "sequences.", Kind::Toggle, g_camLock, s_camLock, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camera_persistentitems", "Persistent Item Drops", "Dropped rupees and hearts stay when", "leaving and re-entering a screen.", Kind::Toggle, g_itemDrops, s_itemDrops, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kCamCustomVRows[] = {
    { "settings_camcustom_overworld", "Overworld", "Modern: camera follows Link smoothly.", "Classic: moves room by room, like the GB.", Kind::Seg2, g_camOv, s_camOv, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_houses", "Houses", "Modern: camera follows Link smoothly.", "Classic: moves room by room, like the GB.", Kind::Seg2, g_camHouse, s_camHouse, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_caves", "Caves", "Modern: camera follows Link smoothly.", "Classic: moves room by room, like the GB.", Kind::Seg2, g_camCave, s_camCave, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_dungeons", "Dungeons", "Modern: camera follows Link smoothly.", "Classic: moves room by room, like the GB.", Kind::Seg2, g_camDun, s_camDun, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_castle", "Castle", "Kanalet Castle and Southern Face Shrine.", "Classic moves room by room, like the GB.", Kind::Seg2, g_camCastle, s_camCastle, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_egg", "Inside Egg", "Wind Fish's Egg interior rooms.", "Classic moves room by room, like the GB.", Kind::Seg2, g_camEgg, s_camEgg, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_2dMaps", "2D Maps", "2D side-scrolling underground passages.", "Takes priority over other area rules.", Kind::Seg2, g_cam2d, s_cam2d, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_camcustom_bosses", "Boss Fights", "Camera mode used during boss fights.", "Takes priority over other area rules.", Kind::Seg2, g_camBoss, s_camBoss, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kVideoVRows[] = {
    { "settings_video_game_scale", "Game Scale", "Top-screen zoom level (also cycled", "in-game with ZL / ZR).", Kind::Cycle, g_scale, s_scale, 0, 6, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "Heart Size", "Size of the life hearts on the top screen", "(1x, 2x, or 3x).", Kind::Cycle, g_heartSize, s_heartSize, 1, 3, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "Text Size", "Scale of the dialog box on the top", "screen (1x or 2x).", Kind::Cycle, g_textSize, s_textSize, 1, 2, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "HUD Background", "Draws a parchment box behind top-screen", "hearts, rupees, and keys.", Kind::Toggle, g_hudPanelGet, s_hudPanel, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "Modern Rupees", "Uses green/blue/red/silver rupee colors", "and green HUD icon.", Kind::Toggle, g_modernRupeesGet, s_modernRupees, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_video_pixelsnap", "Pixel Snapping", "Snaps camera and sprites to integer", "pixels to avoid shimmer.", Kind::Toggle, g_pixelSnap, s_pixelSnap, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_video_epilepsysafe", "Epilepsy Safe", "Reduces rapid full-screen flashing", "effects.", Kind::Toggle, g_epilepsy, s_epilepsy, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_fogeffects", "Fog Effects", "Enables ambient fog overlays in", "certain areas.", Kind::Toggle, g_fogFx, s_fogFx, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_globallights", "Global Lights", "Applies ambient dungeon and cave", "color tinting.", Kind::Toggle, g_globalLights, s_globalLights, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_screenshake", "Screen Shake", "Camera shake from explosions, bosses,", "and heavy impacts.", Kind::Toggle, g_shake, s_shake, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_exscreenshake", "Extra Screen Shake", "Additional subtle shake on smaller hits", "and sword clashes.", Kind::Toggle, g_exShake, s_exShake, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_graphics_classicsprites", "Classic Sprites", "Uses classic style sprites for pickups", "such as rupees and items.", Kind::Toggle, g_classicSprites, s_classicSprites, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kAudioVRows[] = {
    { "settings_audio_music_volume", "Music Volume", "Adjusts background music volume.", "Changes are heard immediately.", Kind::Slider10, g_music, s_music, 0, 100, 10, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_effect_volume", "Effect Volume", "Adjusts sound effects volume.", "Changes are heard immediately.", Kind::Slider10, g_effects, s_effects, 0, 100, 10, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_classic_music", "Classic Music Cues", "Uses classic overworld music region", "transitions.", Kind::Toggle, g_classicMusic, s_classicMusic, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_heartbeep", "Low Hearts Alarm", "Plays a warning beep when health is", "critically low.", Kind::Toggle, g_heartBeep, s_heartBeep, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_mute_powerups", "No PowerUp Music", "Keeps area music playing instead of", "the Piece of Power / Acorn track.", Kind::Toggle, g_mutePowerups, s_mutePowerups, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_audio_mute_achievement", "Mute Achievement Sound", "Mutes the fanfare when unlocking an", "achievement.", Kind::Toggle, g_muteAch, s_muteAch, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kControlVRows[] = {
    { "settings_controls_swapbuttons", "Swap A / B", "Swaps confirm and cancel buttons in", "game menus and dialogs.", Kind::Toggle, g_swap, s_swap, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_controls_classicmove", "Classic Movement", "Uses 8-directional classic movement", "feel.", Kind::Toggle, g_oldMove, s_oldMove, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_controls_digitalanalog", "Digital Analog", "Treats Circle Pad input as crisp", "8-way directions.", Kind::Toggle, g_digitalAnalog, s_digitalAnalog, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "Pause Menu", "Opens Save, Settings and Quit options.", "Press SELECT there to focus a page.", Kind::Info, g_infoZero, s_infoNoop, 0, 0, 0, &kCamModeOpts[0], false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "Cycle Bottom Page", "Switches between Items, Journey, and", "Map on the bottom screen.", Kind::Info, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "Top Screen Zoom", "Cycles top-screen camera zoom level", "(1x, 2x, 3x, Auto).", Kind::Info, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { nullptr, "Equip Items", "Drag an item to A/B/X/Y/L/R while playing,", "or press buttons while paused on Items.", Kind::Info, g_infoZero, s_infoNoop, 0, 0, 0, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

VRow kCheatsVRows[] = {
    { "settings_cheats_invincibility", "Invincibility", "Makes Link impervious to damage", "and eliminates knockback.", Kind::Toggle, g_chInv, s_chInv, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_infiniterupees", "Infinite Rupees", "Keeps your rupee count at 999.", "Rupees are never spent.", Kind::Toggle, g_chRup, s_chRup, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_infinitepowder", "Infinite Magic Powder", "Keeps Magic Powder at maximum.", "Never runs out on use.", Kind::Toggle, g_chPow, s_chPow, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_infinitebombs", "Infinite Bombs", "Keeps Bombs at maximum.", "Never runs out on use.", Kind::Toggle, g_chBom, s_chBom, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_infinitearrows", "Infinite Arrows", "Keeps Arrows at maximum.", "Never runs out on use.", Kind::Toggle, g_chArr, s_chArr, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_disableclipping", "Disable Clipping", "Allows Link to pass through most solid", "walls (not holes, water, or lava).", Kind::Toggle, g_chClip, s_chClip, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_onehitkills", "One Hit Kills", "Defeats any enemy vulnerable to the", "attack in a single hit.", Kind::Toggle, g_chOhk, s_chOhk, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
    { "settings_cheats_giveallitems", "Have All Items", "Every equippable item, at its highest tier.", "Turning it off gives back only what you found.", Kind::Toggle, g_chAll, s_chAll, 0, 1, 1, nullptr, false, 0, nullptr, nullptr, nullptr, {}, {}, {}, {}, {}, {}, {} },
};

constexpr int kPageCount = 7;
VPage kPages[kPageCount] = {
    { "GAME",     "Game",     "sword1",       kGameVRows,    static_cast<int>(sizeof(kGameVRows) / sizeof(VRow)) },
    { "REDUX",    "Redux",    "feather",      kReduxVRows,   static_cast<int>(sizeof(kReduxVRows) / sizeof(VRow)) },
    { "CAMERA",   "Camera",   "dmap",         kCameraVRows,  static_cast<int>(sizeof(kCameraVRows) / sizeof(VRow)) },
    { "VIDEO",    "Video",    "mirrorShield", kVideoVRows,   static_cast<int>(sizeof(kVideoVRows) / sizeof(VRow)) },
    { "AUDIO",    "Audio",    "ocarina",      kAudioVRows,   static_cast<int>(sizeof(kAudioVRows) / sizeof(VRow)) },
    { "CONTROLS", "Controls", "pegasusBoots", kControlVRows, static_cast<int>(sizeof(kControlVRows) / sizeof(VRow)) },
    { "CHEATS",   "Cheats",   "nightmarekey", kCheatsVRows,  static_cast<int>(sizeof(kCheatsVRows) / sizeof(VRow)) },
};
constexpr int kCamCustomCount = static_cast<int>(sizeof(kCamCustomVRows) / sizeof(VRow));

// ---------------------------------------------------------------------------- helpers

String* rowLabel(VRow& r) {
    if (!r.lLab.s || r.lLab.stamp != g_langStamp) {
        r.lLab.key = r.label;
        r.lLab.fb = r.labelFb;
        r.lLab.lng = (r.label != nullptr);
    }
    String* s = str(r.lLab);
    if (s && r.label && std::strcmp(r.label, "settings_game_language") == 0) {
        PS_LIT(lLang, "Language");
        return str(lLang);
    }
    if (s) {
        std::string u = s->utf8();
        if (!u.empty() && u.back() == ':') {
            u.pop_back();
            int k = static_cast<int>(reinterpret_cast<intptr_t>(&r) & 0x7FFFFFFF) ^ (g_langStamp * 131);
            if (!fvalid(r.fLab, k)) fset(r.fLab, k, managed(u.c_str()));
            return r.fLab.s;
        }
    }
    return s;
}

String* rowDesc1(VRow& r) {
    r.lDesc.key = nullptr; r.lDesc.fb = r.desc; r.lDesc.lng = false;
    return str(r.lDesc);
}
String* rowDesc2(VRow& r) {
    if (!r.desc2) return nullptr;
    r.lDesc2.key = nullptr; r.lDesc2.fb = r.desc2; r.lDesc2.lng = false;
    return str(r.lDesc2);
}

bool rowEnabled(const VRow& r) { return !r.enabled || r.enabled(); }

void activeList(VRow*& outRows, int& outCount, int*& outFocus, int*& outScroll) {
    if (V.inCamCustom) {
        outRows = kCamCustomVRows; outCount = kCamCustomCount;
        outFocus = &V.customFocus; outScroll = &V.customScroll;
    } else {
        outRows = kPages[V.page].rows; outCount = kPages[V.page].count;
        outFocus = &V.focus; outScroll = &V.scroll;
    }
}

void clampScroll(int count, int focus, int& scroll) {
    int maxS = std::max(0, count - VIS_ROWS);
    scroll = std::clamp(scroll, 0, maxS);
    if (focus < scroll) scroll = focus;
    if (focus >= scroll + VIS_ROWS) scroll = focus - VIS_ROWS + 1;
    scroll = std::clamp(scroll, 0, maxS);
}

void chevron(DrawCtx& d, int x, int cy, Color c) {
    for (int k = 0; k < 3; ++k) {
        d.fill(x + k, cy - 2 + k, 1, 1, c);
        d.fill(x + k, cy + 2 - k, 1, 1, c);
    }
}

void pageArrow(DrawCtx& d, int x, int cy, int dir, Color c) {
    for (int k = 0; k < 5; ++k) {
        int ax = dir < 0 ? x + k : x - k;
        d.fill(ax, cy - k, 1, 2 * k + 1, c);
    }
}

String* cycleText(VRow& r) {
    int v = r.get ? r.get() : 0;
    if (r.label && std::strcmp(r.label, "settings_game_language") == 0) {
        Language* lang = Game1::LanguageManager;
        if (lang && lang->_languageStrings) {
            int k = v * 1000 + g_langStamp;
            if (!fvalid(r.fVal, k)) {
                static const char* const kLangNames[] = {"English", "Deutsch", "Français", "Italiano", "Español", "Português (BR)", "Português (PT)", "Русский", "Svenska", "Indonesia", "中文"};
                std::string code = fromLangCode();
                const char* nm = code == "eng" ? "English" : code == "por" ? "Português" : code == "bra" ? "Português (BR)" : code.c_str();
                (void)kLangNames;
                fset(r.fVal, k, managed(nm));
            }
            return r.fVal.s;
        }
    }
    if (r.label && std::strcmp(r.label, "settings_video_game_scale") == 0) {
        if (v <= 0) {
            if (!fvalid(r.fVal, -100 - g_langStamp)) fset(r.fVal, -100 - g_langStamp, lngStr("settings_video_autodetect", "Auto"));
            return r.fVal.s;
        }
        int z = static_cast<int>(zoomForStep(v));
        return fstr(r.fVal, z, "%dx", z);
    }
    if (!r.label && (std::strcmp(r.labelFb, "Heart Size") == 0 || std::strcmp(r.labelFb, "Text Size") == 0))
        return fstr(r.fVal, v, "%dx", v);
    if (r.opts) {
        int idx = std::clamp(v, r.min, r.max);
        int k = idx * 1000 + g_langStamp;
        if (!fvalid(r.fVal, k)) fset(r.fVal, k, r.optsLng ? lngStr(r.opts[idx], r.opts[idx]) : managed(r.opts[idx]));
        return r.fVal.s;
    }
    return fstr(r.fVal, v, "%d", v);
}

String* controlTagText(VRow& r) {
    if (!r.labelFb) return nullptr;
    if (std::strcmp(r.labelFb, "Pause Menu") == 0) { PS_LIT(s, "START"); return str(s); }
    if (std::strcmp(r.labelFb, "Cycle Bottom Page") == 0) { PS_LIT(s, "SELECT"); return str(s); }
    if (std::strcmp(r.labelFb, "Top Screen Zoom") == 0) { PS_LIT(s, "ZL / ZR"); return str(s); }
    if (std::strcmp(r.labelFb, "Equip Items") == 0) { PS_LIT(s, "Drag / A B X Y"); return str(s); }
    return nullptr;
}

// ---------------------------------------------------------------------------- drawing: controls

void drawSegmented(DrawCtx& d, int row, int x1, int y0, int y1, const char* const* labels, int n, int active, bool en) {
    int w = (n == 3) ? 156 : (n == 2 && labels[0][0] == 'M') ? 116 : 92;
    int x0 = x1 - w;
    int sw = w / n;
    shape(d, x0, y0 + 4, x1, y1 - 4, 3, ROW, en ? EDGE : ORN);
    for (int k = 0; k < n; ++k) {
        int sx0 = x0 + k * sw;
        int sx1 = (k == n - 1) ? x1 : (x0 + (k + 1) * sw - 1);
        bool on = (k == active);
        if (on) {
            shape(d, sx0, y0 + 4, sx1, y1 - 4, 2, ps::SEL_HI, DARK);
            rect(d, sx0 + 1, y0 + 5, sx1 - 1, y1 - 5, DARK);
        }
        String* s = nullptr;
        if (std::strcmp(labels[k], "Off") == 0) { PS_LIT(a, "Off"); s = str(a); }
        else if (std::strcmp(labels[k], "On") == 0) { PS_LIT(a, "On"); s = str(a); }
        else if (std::strcmp(labels[k], "Modern") == 0) { PS_LIT(a, "Modern"); s = str(a); }
        else if (std::strcmp(labels[k], "Classic") == 0) { PS_LIT(a, "Classic"); s = str(a); }
        else if (std::strcmp(labels[k], "Custom") == 0) { PS_LIT(a, "Custom"); s = str(a); }
        say(d, s, (sx0 + sx1) / 2.0f, (y0 + y1) / 2.0f, on ? DARK : (en ? TXT2 : EDGE), 0);
        if (en) regBtn((k == 0 ? ID_SEG0 : k == 1 ? ID_SEG1 : ID_SEG2) + row, sx0, y0 + 4, sx1 - sx0 + 1, y1 - y0 - 7);
    }
}

void drawSlider10(DrawCtx& d, int row, int x1, int y0, int y1, VRow& r, bool en) {
    int v = r.get ? std::clamp(r.get(), r.min, r.max) : 0;
    int pips = (v - r.min + (r.step / 2)) / std::max(1, r.step);
    int cy = (y0 + y1) / 2;
    String* pct = fstr(r.fVal, v, "%d%%", v);
    say(d, pct, static_cast<float>(x1), static_cast<float>(cy), en ? TXT : EDGE, 1);
    int trackR = x1 - 32;
    int pipW = 8, pipGap = 2, count = 10;
    int trackX0 = trackR - (count * pipW + (count - 1) * pipGap);
    for (int i = 0; i < count; ++i) {
        int px0 = trackX0 + i * (pipW + pipGap);
        bool lit = i < pips;
        rect(d, px0, cy - 6, px0 + pipW - 1, cy + 6, lit ? DARK : EDGE);
        d.fill(px0 + 1, cy - 5, pipW - 2, 11, lit ? (en ? KNOB : EDGE) : ROW);
    }
    if (en) regBtn(ID_SLIDER + row, trackX0 - 4, y0 + 2, (trackR - trackX0) + 8, y1 - y0 - 3);
}

void drawCycle(DrawCtx& d, int row, int x1, int y0, int y1, VRow& r, bool en) {
    int w = 116;
    int x0 = x1 - w;
    int cy = (y0 + y1) / 2;
    shape(d, x0, y0 + 4, x1, y1 - 4, 2, en ? SEL : ROW, en ? DARK : EDGE);
    for (int k = 0; k < 3; ++k) { d.fill(x0 + 8 - k, cy - 2 + k, 1, 1, en ? TXT : EDGE); d.fill(x0 + 8 - k, cy + 2 - k, 1, 1, en ? TXT : EDGE); }
    chevron(d, x1 - 8, cy, en ? TXT : EDGE);
    String* val = cycleText(r);
    say(d, val, (x0 + x1) / 2.0f, static_cast<float>(cy), en ? TXT : EDGE, 0);
    if (en) {
        regBtn(ID_PREV + row, x0, y0 + 3, w / 2, y1 - y0 - 5);
        regBtn(ID_NEXT + row, x0 + w / 2, y0 + 3, w - w / 2, y1 - y0 - 5);
    }
}

void drawRow(DrawCtx& d, int visIdx, int rowIdx, VRow& r, bool focused, int listR) {
    int y0 = ROWS_Y0 + visIdx * (ROW_H + ROW_GAP);
    int y1 = y0 + ROW_H - 1;
    int x0 = LIST_X0 + r.indent;
    int x1 = listR;
    int cy = (y0 + y1) / 2;
    bool en = rowEnabled(r);

    if (r.indent > 0) {
        int cx = LIST_X0 + r.indent / 2;
        d.fill(cx, y0 - ROW_GAP, 1, ROW_GAP + ROW_H / 2 + 1, EDGE);
        d.fill(cx, cy, r.indent / 2 - 1, 1, EDGE);
    }

    if (!en) {
        shape(d, x0, y0, x1, y1, 3, ROW, EDGE);
        if (focused) rect(d, x0 + 1, y0 + 1, x1 - 1, y1 - 1, DARK);
    } else if (focused) {
        shape(d, x0, y0, x1, y1, 3, SEL, DARK, &SEL_HI);
    } else {
        shape(d, x0, y0, x1, y1, 3, ROW, ROW, &ROW_HI, &EDGE);
        d.fill(x0, cy - 2, 2, 5, PAGE);
        d.fill(x1 - 1, cy - 2, 2, 5, PAGE);
    }

    if (focused) {
        if (DictAtlasEntry* f = la::spr("feather")) d.atlas(f, x0 + 4, cy - f->SourceRectangle.Height / 2);
    }

    say(d, rowLabel(r), static_cast<float>(x0 + 20), static_cast<float>(cy), en ? TXT : EDGE);
    regBtn(ID_ROW + rowIdx, x0, y0, x1 - x0 + 1, ROW_H);

    int vr = x1 - 8;
    if (!en && r.disabledTag) {
        r.lDisTag.key = nullptr; r.lDisTag.fb = r.disabledTag; r.lDisTag.lng = false;
        say(d, str(r.lDisTag), static_cast<float>(vr), static_cast<float>(cy), EDGE, 1);
        return;
    }

    static const char* const kOffOn[2] = {"Off", "On"};
    static const char* const kModCls[2] = {"Modern", "Classic"};
    static const char* const kModClsCus[3] = {"Modern", "Classic", "Custom"};
    switch (r.kind) {
        case Kind::Toggle:   drawSegmented(d, rowIdx, vr, y0, y1, kOffOn, 2, r.get() ? 1 : 0, en); break;
        case Kind::Seg2:     drawSegmented(d, rowIdx, vr, y0, y1, kModCls, 2, r.get() ? 1 : 0, en); break;
        case Kind::Seg3:     drawSegmented(d, rowIdx, vr, y0, y1, kModClsCus, 3, std::clamp(r.get(), 0, 2), en); break;
        case Kind::Cycle:    drawCycle(d, rowIdx, vr, y0, y1, r, en); break;
        case Kind::Slider10: drawSlider10(d, rowIdx, vr, y0, y1, r, en); break;
        case Kind::Sub: {
            PS_LIT(areas, "8 areas");
            say(d, str(areas), static_cast<float>(vr - 10), static_cast<float>(cy), TXT2, 1);
            chevron(d, vr - 4, cy, TXT);
            break;
        }
        case Kind::Info:
            if (String* tag = controlTagText(r)) say(d, tag, static_cast<float>(vr), static_cast<float>(cy), TXT2, 1);
            break;
    }
}

void drawPrimaryDone(DrawCtx& d, int id, bool isStart, String* label) {
    int x0 = 88, x1 = 231, y0 = 197, y1 = 236, cy = (y0 + y1) / 2;
    rect(d, x0 - 1, y0 - 1, x1 + 1, y1 + 1, EDGE);
    shape(d, x0, y0, x1, y1, 3, ORN, DARK, &PAGE);
    rect(d, x0 + 1, y0 + 1, x1 - 1, y1 - 1, DARK);
    if (isStart) {
        PS_LIT(t, "START");
        float cw = measure(str(t), false).X + 10;
        float lw = measure(label, true).X;
        int sx = static_cast<int>((x0 + x1) / 2.0f - (cw + lw) / 2.0f);
        int nx = la::startCap(d, sx, cy);
        say(d, label, static_cast<float>(nx), static_cast<float>(cy), DARK, -1, true);
    } else {
        float lw = measure(label, true).X;
        int sx = static_cast<int>((x0 + x1) / 2.0f - (14 + lw) / 2.0f);
        seal(d, 'A', sx, cy);
        say(d, label, static_cast<float>(sx + 15), static_cast<float>(cy), DARK, -1, true);
    }
    regBtn(id, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

void drawFooterPageBtn(DrawCtx& d, int id, int side, const char* icon, String* name, char glyph) {
    int x0 = side == 0 ? 4 : 236, x1 = side == 0 ? 83 : 315, y0 = 197, y1 = 236;
    shape(d, x0, y0, x1, y1, 4, ROW, DARK, &ROW_HI);
    d.fill(x0 + 2, y1 - 3, x1 - x0 - 3, 3, EDGE);
    int ix0 = side == 0 ? x0 + 12 : x0 + 2, ix1 = side == 0 ? x1 - 2 : x1 - 12;
    DictAtlasEntry* ic = icon ? la::spr(icon) : nullptr;
    int iw = ic ? ic->SourceRectangle.Width : 0;
    float w = (iw ? iw + 4 : 0) + measure(name, false).X;
    int x = static_cast<int>((ix0 + ix1) / 2.0f - w / 2.0f);
    int cy = 210;
    if (ic) d.atlas(ic, x, cy - ic->SourceRectangle.Height / 2);
    say(d, name, static_cast<float>(x + (iw ? iw + 4 : 0)), static_cast<float>(cy), TXT);
    seal(d, glyph, (ix0 + ix1) / 2 - 5, 226);
    pageArrow(d, side == 0 ? x0 + 6 : x1 - 6, (y0 + y1) / 2 - 1, side == 0 ? -1 : 1, TXT);
    regBtn(id, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

void drawPlateTitle(DrawCtx& d, const char* icon, const char* title, const char* sub) {
    static Fmt fTitle, fSub;
    int tk = 0; for (const char* p = title; *p; ++p) tk = tk * 131 + *p;
    if (!fvalid(fTitle, tk)) fset(fTitle, tk, managed(title));
    String* t = fTitle.s;
    String* s = nullptr;
    if (sub) {
        int sk = 0; for (const char* p = sub; *p; ++p) sk = sk * 131 + *p;
        if (!fvalid(fSub, sk)) fset(fSub, sk, managed(sub));
        s = fSub.s;
    }
    int w = static_cast<int>(measure(t, true).X) + 30 + (s ? static_cast<int>(measure(s, false).X) + 18 : 0);
    shape(d, 4, 3, 4 + w, 25, 3, ROW, DARK, &ROW_HI);
    if (DictAtlasEntry* ic = la::spr(icon)) d.atlas(ic, 9, 14 - ic->SourceRectangle.Height / 2);
    say(d, t, 25, 14, TXT, -1, true);
    if (s) {
        int x = 25 + static_cast<int>(measure(t, true).X) + 5;
        chevron(d, x, 14, TXT2);
        say(d, s, static_cast<float>(x + 8), 15, TXT2);
    }
}

// ---------------------------------------------------------------------------- bottom screen

void drawBottom(DrawCtx& d) {
    d.fill(0, 0, SCREEN_W, SCREEN_H, BG_IN);
    ps::parchment(d, la::FR_X0, la::FR_Y0, la::FR_X1, la::FR_Y1);

    if (V.inAllItemsConfirm) {
        drawPlateTitle(d, "nightmarekey", "CHEATS", "Have All Items");
        PS_LIT(q, "TURN IT ON?");
        say(d, str(q), SCREEN_W / 2.0f, 104, TXT, 0, true);
        PS_LIT(lLeave, "Leave off");
        PS_LIT(lTurn, "TURN ON");
        drawFooterPageBtn(d, ID_CONFIRM_NO, 0, nullptr, str(lLeave), 'B');
        drawPrimaryDone(d, ID_CONFIRM_YES, false, str(lTurn));
        return;
    }

    VPage& pg = kPages[V.page];
    drawPlateTitle(d, pg.icon, pg.title, V.inCamCustom ? "Customize" : nullptr);

    VRow* rows = nullptr;
    int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    clampScroll(count, *focus, *scroll);

    bool hasSb = count > VIS_ROWS;
    int listR = hasSb ? LIST_R_SB : LIST_R_FULL;
    for (int i = 0; i < VIS_ROWS && *scroll + i < count; ++i) {
        int rIdx = *scroll + i;
        drawRow(d, i, rIdx, rows[rIdx], rIdx == *focus, listR);
    }

    if (hasSb) {
        rect(d, SB_X0, SB_Y0, SB_X1, SB_Y1, EDGE);
        d.fill(SB_X0 + 1, SB_Y0 + 1, SB_X1 - SB_X0 - 1, SB_Y1 - SB_Y0 - 1, ROW);
        int h = SB_Y1 - SB_Y0 - 2;
        int th = std::max(14, h * VIS_ROWS / count);
        int maxS = std::max(1, count - VIS_ROWS);
        int ty = SB_Y0 + 1 + (h - th) * (*scroll) / maxS;
        rect(d, SB_X0 + 1, ty, SB_X1 - 1, ty + th, DARK);
        d.fill(SB_X0 + 2, ty + 1, SB_X1 - SB_X0 - 3, th - 1, KNOB);
        regBtn(ID_SCROLL_ZONE, 282, SB_Y0, 31, SB_Y1 - SB_Y0 + 1);
    }

    PS_LIT(lDone, "DONE");
    if (V.inCamCustom) {
        PS_LIT(lCam, "Camera");
        drawFooterPageBtn(d, ID_PAGE_PREV, 0, "dmap", str(lCam), 'B');
        drawPrimaryDone(d, ID_DONE, true, str(lDone));
    } else {
        int pl = (V.page + kPageCount - 1) % kPageCount;
        int pr = (V.page + 1) % kPageCount;
        static Lit lNames[kPageCount];
        lNames[pl].key = nullptr; lNames[pl].fb = kPages[pl].name; lNames[pl].lng = false;
        lNames[pr].key = nullptr; lNames[pr].fb = kPages[pr].name; lNames[pr].lng = false;
        drawFooterPageBtn(d, ID_PAGE_PREV, 0, kPages[pl].icon, str(lNames[pl]), 'L');
        drawPrimaryDone(d, ID_DONE, true, str(lDone));
        drawFooterPageBtn(d, ID_PAGE_NEXT, 1, kPages[pr].icon, str(lNames[pr]), 'R');
    }
}

// ---------------------------------------------------------------------------- top screen

void drawTop(DrawCtx& d) {
    if (V.inAllItemsConfirm) {
        d.fill(0, 0, TW, TH, Color(0, 0, 0, 150));
        ps::parchment(d, 40, 24, TW - 41, TH - 12);
        PS_LIT(lTitle, "HAVE ALL ITEMS");
        ps::banner(d, str(lTitle), TW / 2, 32);
        ps::meander(d, 56, 344, 58);
        PS_LIT(lBag, "These go into your bag now:");
        say(d, str(lBag), 56, 74, TXT2);
        static const char* const kItems[13] = {"sword2", "mirrorShield", "stonelifter2", "hookshot", "magicRod", "pegasusBoots", "ocarina", "feather", "shovel", "boomerang", "bow", "bomb", "powder"};
        for (int k = 0; k < 13; ++k) {
            int x = 56 + k * 22;
            ps::itemCell(d, kItems[k], x, 84, true);
        }
        PS_LIT(l1a, "Sword, Shield, Bracelet");   PS_LIT(l1b, "L-1 to L-2");
        PS_LIT(l2a, "Bombs, Powder, Arrows");     PS_LIT(l2b, "30, 20, 30");
        PS_LIT(l3a, "Your button slots");         PS_LIT(l3b, "kept");
        say(d, str(l1a), 56, 120, TXT2); say(d, str(l1b), 344, 120, TXT, 1);
        say(d, str(l2a), 56, 134, TXT2); say(d, str(l2b), 344, 134, TXT, 1);
        say(d, str(l3a), 56, 148, TXT2); say(d, str(l3b), 344, 148, TXT, 1);
        ps::meander(d, 56, 344, 166);
        PS_LIT(lOff1, "Turn it off later and you get back only");
        PS_LIT(lOff2, "the items you found yourself.");
        say(d, str(lOff1), TW / 2.0f, 184, TXT, 0);
        say(d, str(lOff2), TW / 2.0f, 198, TXT, 0);
        return;
    }

    VRow* rows = nullptr;
    int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    VRow& r = rows[std::clamp(*focus, 0, count - 1)];
    bool en = rowEnabled(r);

    // Camera root page keeps the live game visible at 100%, with a compact 2-line bottom card.
    if (V.page == 2 && !V.inCamCustom) {
        ps::parchment(d, 20, 190, TW - 21, 234);
        String* nm = rowLabel(r);
        String* d1 = en ? rowDesc1(r) : nullptr;
        String* d2 = en ? rowDesc2(r) : nullptr;
        if (!en && r.disabledDesc) {
            r.lDisDesc.key = nullptr; r.lDisDesc.fb = r.disabledDesc; r.lDisDesc.lng = false;
            d1 = str(r.lDisDesc);
        }
        static Fmt fLine1;
        if (nm && d1) {
            if (en) {
                int k = (*focus) * 32 + g_langStamp * 1024;
                if (!fvalid(fLine1, k)) fset(fLine1, k, String::Concat(String::Concat(nm, managed(": ")), d1));
                say(d, fLine1.s, 34, 204, TXT);
            } else {
                say(d, nm, 34, 204, TXT);
                say(d, d1, 34, 219, TXT2);
                return;
            }
        }
        if (r.kind == Kind::Seg3) {
            bool classicNow = Camera::get_ClassicMode();
            PS_LIT(lRoomC, "This room uses: Classic (moves room by room).");
            PS_LIT(lRoomM, "This room uses: Modern (camera follows Link).");
            say(d, classicNow ? str(lRoomC) : str(lRoomM), 34, 219, TXT2);
        } else if (d2) {
            say(d, d2, 34, 219, TXT2);
        }
        return;
    }

    d.fill(0, 0, TW, TH, Color(0, 0, 0, 150));
    ps::parchment(d, 40, 32, TW - 41, 224);
    String* nm = rowLabel(r);
    static Fmt fBanner;
    int bk = (V.page * 64 + *focus + (V.inCamCustom ? 1000 : 0)) * 256 + g_langStamp;
    if (!fvalid(fBanner, bk) && nm) fset(fBanner, bk, nm->ToUpper());
    ps::banner(d, fBanner.s ? fBanner.s : nm, TW / 2, 40);
    ps::meander(d, 56, 344, 66);

    const char* cardIcon = V.inCamCustom ? "dkey1" : kPages[V.page].icon;
    inset(d, 56, 78, 75, 97, true);
    if (DictAtlasEntry* ic = la::spr(cardIcon)) ps::atlasC(d, ic, 66, 88);

    if (!en && r.disabledDesc) {
        r.lDisDesc.key = nullptr; r.lDisDesc.fb = r.disabledDesc; r.lDisDesc.lng = false;
        say(d, str(r.lDisDesc), 84, 84, TXT);
    } else {
        say(d, rowDesc1(r), 84, 84, TXT);
        if (String* d2 = rowDesc2(r)) say(d, d2, 84, 98, TXT2);
    }

    int my = 114;
    if (V.page == 6) {   // Cheats: fixed red seal warning band
        PS_LIT(lWarn, "Cheats mark this save with a CHEATS seal.");
        shape(d, 56, 112, 344, 133, 3, RED_FILL, RED);
        say(d, str(lWarn), TW / 2.0f, 122, RED_TXT, 0);
        my = 142;
    }
    ps::meander(d, 56, 344, my);

    int vy = my + 18;
    PS_LIT(lCur, "Current");
    say(d, str(lCur), 56, vy, TXT2);
    if (r.kind == Kind::Toggle || r.kind == Kind::Seg2) {
        bool on = r.get && r.get() != 0;
        if (r.kind == Kind::Seg2) {
            PS_LIT(m, "Modern"); PS_LIT(c, "Classic");
            say(d, on ? str(c) : str(m), 344, vy, TXT, 1);
        } else {
            PS_LIT(sOn, "On"); PS_LIT(sOff, "Off");
            say(d, on ? str(sOn) : str(sOff), 344, vy, TXT, 1);
        }
    } else if (r.kind == Kind::Slider10) {
        say(d, fstr(r.fVal, r.get(), "%d%%", r.get()), 344, vy, TXT, 1);
    } else if (r.kind == Kind::Cycle) {
        say(d, cycleText(r), 344, vy, TXT, 1);
    } else if (r.kind == Kind::Info) {
        if (String* tag = controlTagText(r)) say(d, tag, 344, vy, TXT, 1);
    }

    if (V.inCamCustom) {
        int cls = 0;
        for (int i = 0; i < kCamCustomCount; ++i) if (kCamCustomVRows[i].get()) ++cls;
        static Fmt fCls;
        PS_LIT(lAreas, "Areas on Classic");
        say(d, str(lAreas), 56, vy + 16, TXT2);
        say(d, fstr(fCls, cls, "%d of 8", cls), 344, vy + 16, TXT, 1);
    } else if (V.page == 6) {
        int chOn = 0;
        for (int i = 0; i < kPages[6].count; ++i) if (kCheatsVRows[i].get()) ++chOn;
        static Fmt fCh;
        PS_LIT(lChOn, "Cheats active");
        say(d, str(lChOn), 56, vy + 16, TXT2);
        say(d, fstr(fCh, chOn, "%d of 8", chOn), 344, vy + 16, TXT, 1);
    } else if (r.kind == Kind::Seg3) {
        int idx = std::clamp(r.get(), 0, 2);
        PS_LIT(m0, "Modern"); PS_LIT(m1, "Classic"); PS_LIT(m2, "Custom");
        say(d, idx == 0 ? str(m0) : idx == 1 ? str(m1) : str(m2), 344, vy, TXT, 1);
    }
}

// ---------------------------------------------------------------------------- actions & input

void onOpen() {
    V.scroll = 0;
    V.focus = 0;
    V.inCamCustom = false;
    V.customFocus = 0;
    V.customScroll = 0;
    V.inAllItemsConfirm = false;
    V.sliderRow = -1;
    V.sbDragging = false;
}

void setPage(int p) {
    V.page = std::clamp(p, 0, kPageCount - 1);
    V.focus = 0;
    V.scroll = 0;
    V.inCamCustom = false;
    V.inAllItemsConfirm = false;
}

void changePage(int dir) {
    V.page = (V.page + dir + kPageCount) % kPageCount;
    V.focus = 0;
    V.scroll = 0;
    sfxClick();
}

void applyRow(int rowIdx, int dir, int directVal = -999) {
    VRow* rows = nullptr;
    int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    if (rowIdx < 0 || rowIdx >= count) return;
    VRow& r = rows[rowIdx];
    *focus = rowIdx;
    if (!rowEnabled(r)) { sfxBump(); return; }

    if (r.kind == Kind::Sub) {
        V.inCamCustom = true;
        V.customFocus = 0;
        V.customScroll = 0;
        sfxClick();
        return;
    }
    if (r.kind == Kind::Info) { sfxSelect(); return; }

    // Have All Items confirmation when turning On.
    if (&r == &kCheatsVRows[7]) {
        int cur = r.get();
        int want = (directVal != -999) ? directVal : (cur ? 0 : 1);
        if (want && !cur) { V.inAllItemsConfirm = true; sfxClick(); return; }
        if (!want && cur) { r.set(0); markDirty(); sfxClick(); return; }
        sfxBump();
        return;
    }

    if (r.kind == Kind::Toggle || r.kind == Kind::Seg2) {
        int cur = r.get() ? 1 : 0;
        int want = (directVal != -999) ? (directVal ? 1 : 0) : (cur ^ 1);
        if (want == cur && directVal != -999) return;
        r.set(want);
        markDirty();
        sfxClick();
        return;
    }
    if (r.kind == Kind::Seg3) {
        int cur = std::clamp(r.get(), 0, 2);
        int want = (directVal != -999) ? std::clamp(directVal, 0, 2) : ((cur + dir + 3) % 3);
        if (want == cur && directVal != -999) return;
        r.set(want);
        markDirty();
        sfxClick();
        return;
    }
    if (r.kind == Kind::Slider10) {
        int cur = r.get();
        int v = (directVal != -999) ? std::clamp(directVal, r.min, r.max) : std::clamp(cur + dir * r.step, r.min, r.max);
        if (v == cur) { if (directVal == -999) sfxBump(); return; }
        r.set(v);
        markDirty();
        sfxSelect();
        return;
    }
    if (r.kind == Kind::Cycle) {
        if (r.label && std::strcmp(r.label, "settings_game_language") == 0) {
            r.set(dir);
            ++g_langStamp;
        } else {
            int v = r.get() + dir * r.step;
            if (v > r.max) v = r.min;
            else if (v < r.min) v = r.max;
            if (r.label && std::strcmp(r.label, "settings_video_game_scale") == 0) {
                int maxScale = Game1::MaxGameScale + 1;
                if (v >= maxScale) v = 0;
                if (v < 0) v = maxScale - 1;
            }
            r.set(v);
        }
        markDirty();
        sfxClick();
    }
}

void onStart() {
    if (V.inAllItemsConfirm) { V.inAllItemsConfirm = false; sfxClick(); return; }   // START leaves off
    if (V.inCamCustom) { V.inCamCustom = false; sfxClick(); return; }               // START goes back to Camera
    resumeFromSettings();
}

void nav(uint32_t dirs, uint32_t pressedPad) {
    if (V.inAllItemsConfirm) {
        if (pressedPad & PAD_A) {
            V.inAllItemsConfirm = false;
            kCheatsVRows[7].set(1);
            markDirty();
            sfxEquip();
        } else if (pressedPad & PAD_B) {
            V.inAllItemsConfirm = false;
            sfxClick();
        }
        return;
    }
    if (V.inCamCustom) {
        if (pressedPad & PAD_B) { V.inCamCustom = false; sfxClick(); return; }
    } else {
        if (pressedPad & PAD_L) { changePage(-1); return; }
        if (pressedPad & PAD_R) { changePage(1); return; }
        if (pressedPad & PAD_B) { resumeFromSettings(); return; }
    }

    VRow* rows = nullptr;
    int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);

    if (dirs & PAD_DOWN) { *focus = (*focus + 1) % count; sfxSelect(); }
    if (dirs & PAD_UP)   { *focus = (*focus + count - 1) % count; sfxSelect(); }
    clampScroll(count, *focus, *scroll);

    int dir = (dirs & PAD_LEFT) ? -1 : (dirs & PAD_RIGHT) ? 1 : 0;
    if (dir != 0) {
        VRow& r = rows[*focus];
        if (!rowEnabled(r)) { sfxBump(); return; }
        if (r.kind == Kind::Toggle || r.kind == Kind::Seg2) applyRow(*focus, dir, dir > 0 ? 1 : 0);
        else if (r.kind == Kind::Seg3) applyRow(*focus, dir, std::clamp(r.get() + dir, 0, 2));
        else if (r.kind == Kind::Sub) { if (dir > 0) applyRow(*focus, 1); }
        else applyRow(*focus, dir);
    }
    if (pressedPad & PAD_A) applyRow(*focus, 1);
}

int sliderValueFromX(int rowIdx, int tx, int listR) {
    int vr = listR - 8;
    int trackR = vr - 32;
    int trackX0 = trackR - 98;
    int rel = std::clamp(tx - trackX0, 0, 98);
    int pips = (rel * 10 + 49) / 98;
    return std::clamp(pips, 0, 10) * 10;
}

bool handleTap(int id) {
    if (id == ID_DONE) { onStart(); return true; }
    if (id == ID_CONFIRM_YES) {
        V.inAllItemsConfirm = false;
        kCheatsVRows[7].set(1);
        markDirty();
        sfxEquip();
        return true;
    }
    if (id == ID_CONFIRM_NO) { V.inAllItemsConfirm = false; sfxClick(); return true; }
    if (id == ID_PAGE_PREV) {
        if (V.inCamCustom) { V.inCamCustom = false; sfxClick(); }
        else changePage(-1);
        return true;
    }
    if (id == ID_PAGE_NEXT && !V.inCamCustom) { changePage(1); return true; }
    if (id >= ID_PREV && id < ID_PREV + 20) { applyRow(id - ID_PREV, -1); return true; }
    if (id >= ID_NEXT && id < ID_NEXT + 20) { applyRow(id - ID_NEXT, 1); return true; }
    if (id >= ID_SEG0 && id < ID_SEG0 + 20) { applyRow(id - ID_SEG0, 0, 0); return true; }
    if (id >= ID_SEG1 && id < ID_SEG1 + 20) { applyRow(id - ID_SEG1, 0, 1); return true; }
    if (id >= ID_SEG2 && id < ID_SEG2 + 20) { applyRow(id - ID_SEG2, 0, 2); return true; }
    if (id >= ID_ROW && id < ID_ROW + 20) {
        int rIdx = id - ID_ROW;
        VRow* rows = nullptr; int count = 0, *focus = nullptr, *scroll = nullptr;
        activeList(rows, count, focus, scroll);
        if (rIdx >= 0 && rIdx < count) {
            *focus = rIdx;
            if (!rowEnabled(rows[rIdx])) { sfxBump(); return true; }
            if (rows[rIdx].kind == Kind::Sub || rows[rIdx].kind == Kind::Toggle || rows[rIdx].kind == Kind::Seg2)
                applyRow(rIdx, 1);
            else
                sfxSelect();
        }
        return true;
    }
    return false;
}

bool handleTouchHold(int id, int tx, int ty, bool justDown) {
    VRow* rows = nullptr; int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    bool hasSb = count > VIS_ROWS;
    int listR = hasSb ? LIST_R_SB : LIST_R_FULL;

    if (justDown && id == ID_SCROLL_ZONE && hasSb) {
        V.sbDragging = true;
        V.sbDragStartY = ty;
        V.sbDragStartScroll = *scroll;
        return true;
    }
    if (justDown && id >= ID_SLIDER && id < ID_SLIDER + 20) {
        int rIdx = id - ID_SLIDER;
        V.sliderRow = rIdx;
        *focus = rIdx;
        applyRow(rIdx, 0, sliderValueFromX(rIdx, tx, listR));
        return true;
    }
    if (V.sbDragging && hasSb) {
        int maxS = std::max(1, count - VIS_ROWS);
        int dy = ty - V.sbDragStartY;
        int dRows = static_cast<int>(std::lround(static_cast<float>(dy) * maxS / static_cast<float>(SB_Y1 - SB_Y0 - 16)));
        *scroll = std::clamp(V.sbDragStartScroll + dRows, 0, maxS);
        *focus = std::clamp(*focus, *scroll, std::min(count - 1, *scroll + VIS_ROWS - 1));
        return true;
    }
    if (V.sliderRow >= 0) {
        applyRow(V.sliderRow, 0, sliderValueFromX(V.sliderRow, tx, listR));
        return true;
    }
    return false;
}

bool endTouchHold() {
    bool was = V.sbDragging || V.sliderRow >= 0;
    V.sbDragging = false;
    V.sliderRow = -1;
    return was;
}

uint64_t sig() {
    uint64_t h = 1469598103934665603ull;
    auto add = [&](int64_t v) { h = (h ^ static_cast<uint64_t>(v)) * 1099511628211ull; };
    add(V.page); add(V.focus); add(V.scroll);
    add(V.inCamCustom); add(V.customFocus); add(V.customScroll);
    add(V.inAllItemsConfirm);
    add(g_langStamp);
    VRow* rows = nullptr; int count = 0, *focus = nullptr, *scroll = nullptr;
    activeList(rows, count, focus, scroll);
    for (int i = 0; i < count; ++i) if (rows[i].get) add(rows[i].get());
    return h;
}

} // namespace sv9
