#pragma once
namespace dual {
    void update();
    void draw();
    // [menus] Top-screen overlay drawn after the HD Draw (Player Select card).
    void drawTop();
    // [perf-update] Loading indicator (load_indicator.cpp). loadingTick(-1) marks
    // the start of a load; the load loops then call loadingTick(0..1) as often
    // as they like (it paints at most every ~100 ms, and only once the load has
    // lasted 300 ms); loadingDone() ends it.
    void loadingTick(float progress);
    void loadingDone();
    // [loadhearts] The game's "ui heart" sprite strip, 5 frames (full, 3/4, 1/2,
    // 1/4, empty) of w x h RGBA pixels each, drawn at `scale` per texel.
    // `panel`: draw the HUD's cream box behind the hearts (else the empty
    // hearts' insides get a dark fill so they still show on a black screen).
    void loadingSetHeartSprite(const unsigned char* rgba, int w, int h, int scale, bool panel);
}
