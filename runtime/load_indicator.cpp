// [perf-update] Loading indicator that stays alive while a map loads.
//
// A map load runs inside one Update() call, so nothing is presented until it
// ends and a load of more than ~0.5 s looks like a freeze. The load loops call
// dual::loadingTick(progress) at their progress points; about every 100 ms it
// paints a segmented progress bar (see [loadbar]) in the bottom-left corner of the top
// screen, straight into the LCD framebuffer. No citro3d / SpriteBatch state
// and no GX command is involved: the game's rendering is untouched, and the
// next presented frame simply overwrites the bar.
#include "dual_screen.h"

#ifdef __3DS__
#include <3ds.h>
#include <algorithm>
#include <cstring>
#include <vector>

namespace plat { bool copyLastTopFrame(u8* dst); }

namespace dual {
namespace {
// [loadhearts] Three Zelda hearts that fill quarter by quarter (12 steps), drawn
// at 2x like the HUD hearts; the next quarter blinks so a long load never looks
// frozen. 7x6 heart shape plus a 1 px dark outline = 9x8 cells per heart.
constexpr int kScale = 2, kHearts = 3, kCellW = 9, kCellH = 8, kGap = 2;
constexpr int kW = kHearts * kCellW * kScale + (kHearts - 1) * kGap, kH = kCellH * kScale;
constexpr int kX = 8, kY = 240 - kH - 8;   // bottom-left: the game's save icon sits bottom-right
constexpr u64 kShowAfterTicks = (u64)SYSCLOCK_ARM11 / 1000u * 300u;   // quick loads show nothing
constexpr u64 kStepTicks = (u64)SYSCLOCK_ARM11 / 1000u * 100u;

u64 g_start = 0, g_lastDraw = 0;
u8* g_front = nullptr;      // framebuffer being displayed for this load
unsigned g_step = 0;
float g_shown = 0.0f;

const char* const kHeart[6] = {
    ".XX.XX.",
    "XXXXXXX",
    "XXXXXXX",
    ".XXXXX.",
    "..XXX..",
    "...X...",
};
bool filled(int x, int y) { return x >= 0 && x < 7 && y >= 0 && y < 6 && kHeart[y][x] == 'X'; }
// quarters in fill order: bottom-left, top-left, top-right, bottom-right
int quarterOf(int x, int y) {
    bool left = x <= 3, top = y <= 2;
    return left ? (top ? 1 : 0) : (top ? 2 : 3);
}

// Top screen framebuffer: BGR8, 240 x 400, rotated (columns are screen rows).
inline void put(u8* fb, int x, int y, u8 r, u8 g, u8 b) {
    u8* p = fb + ((size_t)x * 240u + (size_t)(239 - y)) * 3u;
    p[0] = b; p[1] = g; p[2] = r;
}
void rect(u8* fb, int x, int y, int w, int h, u8 r, u8 g, u8 b) {
    for (int i = 0; i < w; i++) for (int j = 0; j < h; j++) put(fb, x + i, y + j, r, g, b);
}
// The game's heart frames once dual_screen handed them over (else the drawn hearts below).
std::vector<u8> g_spr;
int g_sprW = 0, g_sprH = 0, g_sprScale = 2;
bool g_sprPanel = true;
int g_px = kX, g_py = kY, g_pw = kW;   // area the current painter covers (for the cache flush)

bool paintSprite(u8* fb, float progress) {
    if (g_spr.empty()) return false;
    const int s = g_sprScale, hw = g_sprW * s, gap = s;   // HUD spacing: one texel between hearts
    const int pad = g_sprPanel ? 4 * s : 0;                 // HUD box: 4 texels around the hearts
    const int w = kHearts * hw + (kHearts - 1) * gap + 2 * pad, h = g_sprH * s + 2 * pad;
    g_pw = w; g_px = 8; g_py = 240 - h - 8;   // bottom-left, clear of the save icon
    if (g_sprPanel) rect(fb, g_px, g_py, w, h, 230, 230, 170);   // same cream as the HUD box
    const int ox = g_px + pad, oy = g_py + pad;
    const u8* full = g_spr.data();
    const int total = kHearts * 4;
    int lit = (int)(progress * total + 0.5f);
    if (lit > total) lit = total;
    const bool blinkOn = (g_step & 1u) != 0;
    for (int i = 0; i < kHearts; i++) {
        int q = std::min(4, std::max(0, lit - i * 4));          // quarters filled in this heart
        if (q < 4 && lit / 4 == i && blinkOn) q++;              // the next quarter blinks
        const int frame = 4 - q;                                 // 0 = full ... 4 = empty
        const u8* f = g_spr.data() + (size_t)frame * g_sprW * g_sprH * 4;
        const int hx = ox + i * (hw + gap);
        // clear the heart's box first: blinking frames must not leave old pixels
        for (int y = 0; y < g_sprH; y++) for (int x = 0; x < g_sprW; x++) {
            const u8* p = f + ((size_t)y * g_sprW + x) * 4;
            const bool inside = full[((size_t)y * g_sprW + x) * 4 + 3] >= 128;   // part of the heart shape
            u8 r = 0, g = 0, b = 0;
            if (p[3] >= 128) { r = p[0]; g = p[1]; b = p[2]; }
            else if (g_sprPanel) { r = 230; g = 230; b = 170; }
            else if (inside) { r = 72; g = 40; b = 56; }            // empty quarter on black
            rect(fb, hx + x * s, oy + y * s, s, s, r, g, b);
        }
    }
    return true;
}

// [loadbar] A segmented bar (12 blocks) in a dark box: hearts read as a second life bar.
// Flat pixel art in the HUD's cream; the next block blinks so a long load never looks frozen.
constexpr int kSegs = 12, kSegW = 6, kSegH = 6, kSegGap = 2, kPad = 3;
constexpr int kBarW = kSegs * kSegW + (kSegs - 1) * kSegGap + 2 * kPad, kBarH = kSegH + 2 * kPad;
void paint(u8* fb, float progress) {
    g_px = 8; g_py = 240 - kBarH - 8; g_pw = kBarW;   // bottom-left: the game's save icon sits bottom-right
    rect(fb, g_px, g_py, kBarW, kBarH, 16, 8, 16);
    int lit = (int)(progress * kSegs + 0.5f);
    if (lit > kSegs) lit = kSegs;
    const bool blinkOn = (g_step & 1u) != 0;
    for (int i = 0; i < kSegs; i++) {
        u8 r = 72, g = 64, b = 56;                                   // empty
        if (i < lit) { r = 230; g = 230; b = 170; }                  // filled: HUD cream
        else if (i == lit && blinkOn) { r = 150; g = 146; b = 110; } // next block blinks
        rect(fb, g_px + kPad + i * (kSegW + kSegGap), g_py + kPad, kSegW, kSegH, r, g, b);
    }
}
} // namespace

void loadingTick(float progress) {
    if (!gspHasGpuRight()) return;
    u64 now = svcGetSystemTick();
    if (progress < 0.0f) { g_start = now; g_lastDraw = 0; g_front = nullptr; g_step = 0; g_shown = 0.0f; return; }
    if (g_start == 0 || now - g_start < kShowAfterTicks) return;
    if (g_lastDraw != 0 && now - g_lastDraw < kStepTicks) return;
    g_lastDraw = now;
    if (progress > 1.0f) progress = 1.0f;
    if (progress > g_shown) g_shown = progress;              // never moves backwards
    g_step++;
    if (!g_front) {
        // First paint of this load: draw into the back buffer and show it. From
        // then on that buffer is the one on screen and is updated in place.
        u16 w = 0, h = 0;
        u8* back = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, &w, &h);
        if (!back || w != 240 || h != 400 || gfxGetScreenFormat(GFX_TOP) != GSP_BGR8_OES) { g_start = 0; return; }
        plat::copyLastTopFrame(back);       // [loadframe] else it shows a stale frame
        paint(back, g_shown);
        GSPGPU_FlushDataCache(back, 240u * 400u * 3u);
        gfxScreenSwapBuffers(GFX_TOP, false);
        g_front = back;
        return;
    }
    paint(g_front, g_shown);
    GSPGPU_FlushDataCache(g_front + (size_t)g_px * 240u * 3u, (u32)g_pw * 240u * 3u);
}

void loadingDone() { g_start = 0; g_front = nullptr; }
void loadingSetHeartSprite(const unsigned char* rgba, int w, int h, int scale, bool panel) {
    g_sprPanel = panel;
    if (!rgba || w <= 0 || h <= 0) return;
    g_spr.assign(rgba, rgba + (size_t)w * h * 4 * 5);
    g_sprW = w; g_sprH = h; g_sprScale = scale < 1 ? 1 : (scale > 3 ? 3 : scale);
}
} // namespace dual

#else

namespace dual {
void loadingTick(float) {}
void loadingDone() {}
void loadingSetHeartSprite(const unsigned char*, int, int, int, bool) {}
}

#endif
