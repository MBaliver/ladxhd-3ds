#include <3ds.h>
#include <citro3d.h>
#include "plat.h"
#include "texfmt.h"
#include "sfxpack.h"

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <deque>
#include <string>
#include <sys/stat.h>
#include <vector>

extern "C" {
extern char* fake_heap_start;
extern char* fake_heap_end;
extern u32 __ctru_heap, __ctru_linear_heap, __ctru_heap_size, __ctru_linear_heap_size;
#if __has_include("vshader_3ds_shbin.h")
#include "vshader_3ds_shbin.h"
#else
extern const uint8_t vshader_3ds_shbin[];
extern const uint8_t vshader_3ds_shbin_end[];
#endif

// Every texture and render target lives in linear memory. libctru's default split
// (32 MB linear, rest heap) ran out of linear memory during loading, so the game's
// render targets came out empty and the top screen stayed black, so linear gets a
// fixed share and the heap takes whatever remains.
//
// The split is chosen from what the launch actually grants (pm: 96 MB for the CIA,
// 124 MB under the Homebrew Menu when nothing lowered the limit): hardware peaks
// were ~32 MB linear and ~47 MB heap, so 48 MB linear only with room to spare.
u32 g_memGrantKB = 0;
void __system_allocateHeaps(void) {
    Handle reslimit = 0;
    if (R_FAILED(svcGetResourceLimit(&reslimit, CUR_PROCESS_HANDLE))) svcBreak(USERBREAK_PANIC);
    s64 maxCommit = 0, currentCommit = 0;
    ResourceLimitType type = RESLIMIT_COMMIT;
    svcGetResourceLimitLimitValues(&maxCommit, reslimit, &type, 1);
    svcGetResourceLimitCurrentValues(&currentCommit, reslimit, &type, 1);
    svcCloseHandle(reslimit);
    const u32 remaining = (u32)(maxCommit - currentCommit) & ~0xFFFu;
    g_memGrantKB = remaining / 1024u;
    const u32 MB = 1024u * 1024u;
    __ctru_linear_heap_size = remaining >= 100u * MB ? 48u * MB : remaining >= 70u * MB ? 38u * MB : remaining / 2u;
    __ctru_heap_size = remaining - __ctru_linear_heap_size;
    if (__ctru_heap_size > (u32)(OS_HEAP_AREA_END - OS_HEAP_AREA_BEGIN)) {
        __ctru_linear_heap_size += __ctru_heap_size - (u32)(OS_HEAP_AREA_END - OS_HEAP_AREA_BEGIN);
        __ctru_heap_size = (u32)(OS_HEAP_AREA_END - OS_HEAP_AREA_BEGIN);
    }
    if (R_FAILED(svcControlMemory(&__ctru_heap, OS_HEAP_AREA_BEGIN, 0x0, __ctru_heap_size, MEMOP_ALLOC, (MemPerm)(MEMPERM_READ | MEMPERM_WRITE))))
        svcBreak(USERBREAK_PANIC);
    if (R_FAILED(svcControlMemory(&__ctru_linear_heap, 0x0, 0x0, __ctru_linear_heap_size, MEMOP_ALLOC_LINEAR, (MemPerm)(MEMPERM_READ | MEMPERM_WRITE))))
        svcBreak(USERBREAK_PANIC);
    mappableInit(OS_MAP_AREA_BEGIN, OS_MAP_AREA_END);
    fake_heap_start = (char*)__ctru_heap;
    fake_heap_end = fake_heap_start + __ctru_heap_size;
}
// libctru's default main-thread stack is 32 KB, taken from the start of the
// heap. Map loads nest constructors, reflection and file parsing deeply, and an
// overflow there is a silent crash, so give the game a real stack.
u32 __stacksize__ = 256u * 1024u;
}

namespace System::gc { void memLogLine(const char*); }

#ifdef HWTEST
// ctr-hwtest test build (make -f Makefile.3ds hwtest): the PC drives input, takes
// screenshots and gets crash reports with source lines. Never in a release.
#include "hwtarget.h"
#endif

namespace plat {

u64 g_statMusicThreadTicks = 0;   // GBS emulation time on its own thread/core (not part of the frame)
u64 g_statMusicTicks = 0;   // time spent in GbsPlayer::Pump (GBS emulation), for the frame profiler
int g_mixThreadCore = -1;   // core the mixer thread runs on, -1 = main thread
unsigned g_statUnderruns = 0, g_statStarves = 0; u64 g_statStreamFrames = 0; unsigned g_statStreamRate = 44100;
u64 g_statAudioTicks = 0;   // time spent in pumpAudio (software mixer), for the frame profiler
unsigned g_statAudioVoices = 0; // voices mixed, summed over mixed blocks
unsigned g_statAudioBlocks = 0;
bool tune(const char* key) {
    static std::string s_words; static bool s_loaded = false;
    if (!s_loaded) {
        s_loaded = true;
        if (FILE* f = std::fopen("sdmc:/3ds/ladxhd/tune.txt", "rb")) {
            char buf[256]; size_t n = std::fread(buf, 1, sizeof buf - 1, f); buf[n] = 0; std::fclose(f);
            s_words = std::string(" ") + buf + " ";
            for (auto& c : s_words) if (c == '\n' || c == '\r' || c == '\t') c = ' ';
        }
    }
    return !s_words.empty() && s_words.find(std::string(" ") + key + " ") != std::string::npos;
}
u64 g_statSyncTicks = 0; // time spent waiting in C3D_FrameBegin, for the frame profiler
u64 g_frameBeginCallTick = 0, g_frameBeginRetTick = 0;   // [drainbudget] around the vsync wait of the current frame

// citro3d's GX command queue holds a fixed number of entries per frame and
// libctru panics (svcBreak) when it overflows. Every render-target switch,
// clear and split queues entries, and some screens (map transitions, classic
// camera) do many of those in one frame. Count them and drain the queue before
// it can fill up.
extern "C" { extern char __C3D_Context[]; } // its first member is the gxCmdQueue_s
namespace {
int g_gxQueued = 0;
constexpr int kGxQueueEntries = 512;  // citro3d default is 32
void noteGxCommands(int n) {
    g_gxQueued += n;
    // [perf-60fps] Draining here (wait/stop/clear/run mid-frame) made citro3d lose
    // ~1 top-screen swap in 10 (Azahar: 54 FPS with the loop at 59.8 Hz). The queue
    // is now enlarged at init (kGxQueueEntries) and C3D_FrameBegin clears it every
    // frame, so this only stays as a safety net that should never trigger.
    static const bool s_oldDrain = tune("olddrain");
    if (g_gxQueued >= (s_oldDrain ? 12 : kGxQueueEntries - 64)) {
        if (!s_oldDrain) {
            static bool s_logged = false;
            if (!s_logged) { s_logged = true; ::System::gc::memLogLine("[gx] queue safety drain triggered (unexpected)"); }
        }
        auto* q = reinterpret_cast<gxCmdQueue_s*>(__C3D_Context);
        gxCmdQueueWait(q, -1);
        gxCmdQueueStop(q);
        gxCmdQueueClear(q);
        gxCmdQueueRun(q);
        g_gxQueued = 0;
    }
}
} // namespace

struct Tex {
    C3D_Tex c3d{};
    C3D_RenderTarget* rt = nullptr;
    int logicalW = 0;
    int logicalH = 0;
    int hwW = 0;
    int hwH = 0;
    int pow2W = 0;
    int pow2H = 0;
    int divX = 1;
    int divY = 1;
    bool isTarget = false;
    bool onVram = false;
    texfmt::Format fmt = texfmt::kNone;   // native texel format of c3d.data
    bool targetAlpha = false;             // render target: has been cleared to a non-opaque colour
};

struct Sound {
    std::vector<int16_t> pcm;
    int frames = 0;
    int channels = 0;
    int rate = 0;
    int loopStart = 0;
    int loopLen = 0;
    bool encoded = false;     // true: `enc` (sound effect pack, DSP-ADPCM), pcm is empty
    sfx::Encoded enc;
};

struct Voice {
    Sound* sound = nullptr;
    double pos = 0.0;
    float vol = 1.0f;
    float pitch = 0.0f;
    float pan = 0.0f;
    bool loop = false;
    bool playing = true;
    bool paused = false;
    bool released = false;
    sfx::Cursor dec;          // decoder position for encoded sounds (mixer only)
    float pitchCached = 0.0f; // pitch that pitchScale was computed for (mixer only)
    double pitchScale = 1.0;
};

struct StreamBuffer {
    std::vector<int16_t> pcm;
    int frames = 0;
};

struct Stream {
    int rate = 44100;         // rate of the PCM kept in `queue`
    int channels = 2;
    // Mono streams at exactly twice the mixer rate (the 44.1 kHz GBS music) are
    // halved on submit through a half-band low-pass, instead of letting the
    // mixer skip every other sample (which aliased everything above 11 kHz).
    bool halve = false;
    int halvePhase = 0;
    int16_t hist[11] = {};
    float vol = 1.0f;
    bool playing = false;
    double pos = 0.0;
    std::deque<StreamBuffer> queue;
};

namespace {

struct Vtx3ds {
    float x, y, z;
    float u, v;
    uint8_t r, g, b, a;
};
static_assert(sizeof(Vtx3ds) == 24, "Vtx3ds must be 24 bytes");

constexpr u32 DISPLAY_TRANSFER_FLAGS =
    GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) |
    GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) |
    GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO);

constexpr int MAX_VERTS = 65536;
constexpr int MAX_INDICES = 196608;
constexpr int MIX_RATE = 22050;
// Output: AUDIO_BLOCKS wave buffers of AUDIO_FRAMES frames (4 x 512 = 93 ms at
// 22050 Hz, the same latency the two 1024-frame buffers gave). They are kept
// full by the mixer thread, so a long frame on the main thread (GC pause, map
// load) no longer starves the DSP.
constexpr int AUDIO_FRAMES = 512;
constexpr int AUDIO_BLOCKS = 4;

bool g_inited = false;
bool g_romfsOk = false;
bool g_ndspOk = false;
bool g_inFrame = false;

C3D_RenderTarget* g_topTarget = nullptr;
C3D_RenderTarget* g_botTarget = nullptr;
C3D_RenderTarget* g_boundRt = nullptr;

DVLB_s* g_vshaderDvlb = nullptr;
shaderProgram_s g_program{};
int g_uLocProjection = -1;
C3D_AttrInfo g_attrInfo{};
C3D_BufInfo g_bufInfo{};

uint8_t* g_geomBuf = nullptr;
Vtx3ds* g_vbo = nullptr;
uint16_t* g_ibo = nullptr;
int g_vboUsed = 0;
int g_iboUsed = 0;
int g_vboFlushed = 0;   // geometry below these marks already had its CPU cache flushed
int g_iboFlushed = 0;
bool g_drawsPending = false;   // draw calls recorded in the command list since the last split

Tex* g_curTarget = nullptr;
Screen g_curScreen = Screen::Top;
Blend g_curBlend{Factor::One, Factor::InvSrcAlpha, Factor::One, Factor::InvSrcAlpha, Op::Add, Op::Add};
bool g_curLinear = false;
bool g_curWrap = false;
int g_colorMode = 0;
bool g_scissorOn = false;
int g_scissorX = 0;
int g_scissorY = 0;
int g_scissorW = 0;
int g_scissorH = 0;
bool g_scissorEmpty = false;

Input g_input{};

int16_t* g_audioBuf = nullptr;
ndspWaveBuf g_waveBuf[AUDIO_BLOCKS]{};
// Everything the mixer reads (voices, streams, their parameters) is guarded by
// g_audioLock: the mixer thread holds it while it mixes a block (well under
// 1 ms), the API functions hold it for a few instructions.
LightLock g_audioLock;
::Thread g_mixThread = nullptr;
volatile bool g_mixThreadExit = false;
struct AudioLock {
    AudioLock() { LightLock_Lock(&g_audioLock); }
    ~AudioLock() { LightLock_Unlock(&g_audioLock); }
    AudioLock(const AudioLock&) = delete;
    AudioLock& operator=(const AudioLock&) = delete;
};
int g_fillBlock = 0;
std::vector<int32_t> g_mixBuf;
std::vector<Sound*> g_sounds;
std::vector<Voice*> g_voices;
std::vector<Stream*> g_streams;

int nextPow2(int v) {
    int p = 8;
    while (p < v && p < 1024) p <<= 1;
    return p;
}

inline uint32_t mortonTexelIndex(int x, int dstY, int pow2W) {
    uint32_t tileX = (uint32_t)x >> 3;
    uint32_t tileY = (uint32_t)dstY >> 3;
    uint32_t tilesPerRow = (uint32_t)pow2W >> 3;
    uint32_t lx = (uint32_t)x & 7u;
    uint32_t ly = (uint32_t)dstY & 7u;
    uint32_t inTile = (lx & 1u) | ((ly & 1u) << 1) | ((lx & 2u) << 1) | ((ly & 2u) << 2) |
                      ((lx & 4u) << 2) | ((ly & 4u) << 3);
    return ((tileY * tilesPerRow + tileX) << 6) + inTile;
}

GPU_BLENDFACTOR toC3dFactor(Factor f) {
    switch (f) {
        case Factor::Zero:        return GPU_ZERO;
        case Factor::One:         return GPU_ONE;
        case Factor::SrcColor:    return GPU_SRC_COLOR;
        case Factor::InvSrcColor: return GPU_ONE_MINUS_SRC_COLOR;
        case Factor::SrcAlpha:    return GPU_SRC_ALPHA;
        case Factor::InvSrcAlpha: return GPU_ONE_MINUS_SRC_ALPHA;
        case Factor::DstColor:    return GPU_DST_COLOR;
        case Factor::InvDstColor: return GPU_ONE_MINUS_DST_COLOR;
        case Factor::DstAlpha:    return GPU_DST_ALPHA;
        case Factor::InvDstAlpha: return GPU_ONE_MINUS_DST_ALPHA;
    }
    return GPU_ONE;
}

GPU_BLENDEQUATION toC3dOp(Op op) {
    switch (op) {
        case Op::Add:    return GPU_BLEND_ADD;
        case Op::Sub:    return GPU_BLEND_SUBTRACT;
        case Op::RevSub: return GPU_BLEND_REVERSE_SUBTRACT;
        case Op::Min:    return GPU_BLEND_MIN;
        case Op::Max:    return GPU_BLEND_MAX;
    }
    return GPU_BLEND_ADD;
}

C3D_RenderTarget* activeRenderTarget() {
    if (g_curTarget) return g_curTarget->rt;
    return (g_curScreen == Screen::Top) ? g_topTarget : g_botTarget;
}

void applyScissorState() {
    g_scissorEmpty = false;
    if (!g_boundRt) return;
    if (!g_scissorOn) {
        C3D_SetScissor(GPU_SCISSOR_DISABLE, 0, 0, 0, 0);
        return;
    }

    if (g_curTarget) {
        int logW = g_curTarget->pow2W * g_curTarget->divX;
        int logH = g_curTarget->pow2H * g_curTarget->divY;
        int x0 = std::clamp(g_scissorX / g_curTarget->divX, 0, g_curTarget->pow2W);
        int y0 = std::clamp(g_scissorY / g_curTarget->divY, 0, g_curTarget->pow2H);
        int x1 = std::clamp((g_scissorX + g_scissorW) / g_curTarget->divX, x0, g_curTarget->pow2W);
        int y1 = std::clamp((g_scissorY + g_scissorH) / g_curTarget->divY, y0, g_curTarget->pow2H);
        (void)logW;
        (void)logH;
        if (x0 >= x1 || y0 >= y1) {
            g_scissorEmpty = true;
            C3D_SetScissor(GPU_SCISSOR_NORMAL, 0, 0, 1, 1);
            return;
        }
        u32 left = (u32)x0;
        u32 right = (u32)x1;
        u32 top = (u32)(g_curTarget->pow2H - y1);
        u32 bottom = (u32)(g_curTarget->pow2H - y0);
        C3D_SetScissor(GPU_SCISSOR_NORMAL, left, top, right, bottom);
    } else {
        int scrW = (g_curScreen == Screen::Top) ? 400 : 320;
        constexpr int scrH = 240;
        int x0 = std::clamp(g_scissorX, 0, scrW);
        int y0 = std::clamp(g_scissorY, 0, scrH);
        int x1 = std::clamp(g_scissorX + g_scissorW, x0, scrW);
        int y1 = std::clamp(g_scissorY + g_scissorH, y0, scrH);
        if (x0 >= x1 || y0 >= y1) {
            g_scissorEmpty = true;
            C3D_SetScissor(GPU_SCISSOR_NORMAL, 0, 0, 1, 1);
            return;
        }
        u32 left = (u32)(scrH - y1);
        u32 right = (u32)(scrH - y0);
        u32 top = (u32)(scrW - x1);
        u32 bottom = (u32)(scrW - x0);
        C3D_SetScissor(GPU_SCISSOR_NORMAL, left, top, right, bottom);
    }
}

// The GPU reads the vertex/index buffers straight from physical memory, so the CPU
// data cache must be flushed before a command list that references them is
// submitted. One flush per draw call costs two IPC round trips each (~60 us per
// call, the dominant cost of drawTris); the list is only submitted at
// C3D_FrameSplit / C3D_FrameEnd, so flush once there for everything written since.
void flushGeometry() {
    PROFZ(21);
    if (g_vboUsed > g_vboFlushed) {
        GSPGPU_FlushDataCache(g_vbo + g_vboFlushed, (u32)((size_t)(g_vboUsed - g_vboFlushed) * sizeof(Vtx3ds)));
        g_vboFlushed = g_vboUsed;
    }
    if (g_iboUsed > g_iboFlushed) {
        GSPGPU_FlushDataCache(g_ibo + g_iboFlushed, (u32)((size_t)(g_iboUsed - g_iboFlushed) * sizeof(uint16_t)));
        g_iboFlushed = g_iboUsed;
    }
}
void frameSplit() {
    flushGeometry();
    C3D_FrameSplit(0);
    g_drawsPending = false;
}
void frameEnd() {
    flushGeometry();
    C3D_FrameEnd(0);
    g_drawsPending = false;
    g_vboUsed = g_iboUsed = g_vboFlushed = g_iboFlushed = 0;
}

bool beginFrameIfNeeded() {
    if (!g_inited) return false;
    if (g_inFrame) return true;
    {
        u64 t0 = svcGetSystemTick();
        g_frameBeginCallTick = t0;
        bool ok = C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        g_frameBeginRetTick = svcGetSystemTick();
        g_gxQueued = 0;
        g_statSyncTicks += svcGetSystemTick() - t0; // vblank wait, not real work
        if (!ok) return false;
#ifdef HWTEST
        hwtShotPoint();
#endif
    }

    g_inFrame = true;
    g_boundRt = nullptr;
    g_vboUsed = g_iboUsed = g_vboFlushed = g_iboFlushed = 0;

    C3D_BindProgram(&g_program);
    C3D_SetAttrInfo(&g_attrInfo);
    C3D_SetBufInfo(&g_bufInfo);
    C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    C3D_CullFace(GPU_CULL_NONE);
    for (int i = 0; i < 6; ++i) {
        C3D_TexEnvInit(C3D_GetTexEnv(i));
    }
    return true;
}

C3D_RenderTarget* ensureActiveTarget() {
    if (!beginFrameIfNeeded()) return nullptr;
    C3D_RenderTarget* rt = activeRenderTarget();
    if (!rt) return nullptr;

    if (g_boundRt != rt) {
        { PROFZ(23); C3D_FrameDrawOn(rt);
        noteGxCommands(2); }
        g_boundRt = rt;

        C3D_Mtx proj{};
        if (g_curTarget) {
            float logW = (float)(g_curTarget->pow2W * g_curTarget->divX);
            float logH = (float)(g_curTarget->pow2H * g_curTarget->divY);
            Mtx_Ortho(&proj, 0.0f, logW, logH, 0.0f, -1.0f, 1.0f, true);
        } else {
            float scrW = (g_curScreen == Screen::Top) ? 400.0f : 320.0f;
            Mtx_OrthoTilt(&proj, 0.0f, scrW, 240.0f, 0.0f, -1.0f, 1.0f, true);
        }
        if (g_uLocProjection >= 0) {
            C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, g_uLocProjection, &proj);
        }
        applyScissorState();
    }
    return rt;
}

// Software mixer, integer only (the ARM11 pays dearly for the double/float
// version this replaces: ~0.65 ms per voice per 1024-frame block, 0.38 ms for
// an empty block). Positions are 32.32 fixed point inside the loop, samples are
// interpolated with a 15-bit fraction and gains are Q12. Results differ from
// the float mixer by at most rounding (about 1 LSB).
inline int32_t gainQ12(float g) {
    if (!(g > 0.0f)) return 0;
    if (g > 16.0f) g = 16.0f;
    return (int32_t)(g * 4096.0f + 0.5f);
}

void mixAudioBlock(int16_t* out, int outFrames) {
    if (g_mixBuf.size() != (size_t)outFrames * 2) g_mixBuf.resize((size_t)outFrames * 2);
    int32_t* mix = g_mixBuf.data();
    std::memset(mix, 0, (size_t)outFrames * 2 * sizeof(int32_t));
    bool any = false;

    for (size_t vi = 0; vi < g_voices.size();) {
        Voice* v = g_voices[vi];
        Sound* s = v->sound;
        if (!s || s->frames <= 0 || (s->channels != 1 && s->channels != 2)) {
            v->playing = false;
        }

        if (v->playing && !v->paused) {
            any = true;
            float p = std::clamp(v->pan, -1.0f, 1.0f);
            float vol = std::max(0.0f, v->vol);
            const int32_t gl = gainQ12(vol * (p <= 0.0f ? 1.0f : 1.0f - p));
            const int32_t gr = gainQ12(vol * (p >= 0.0f ? 1.0f : 1.0f + p));
            if (v->pitch != v->pitchCached) {   // pow() only when the pitch changes
                v->pitchCached = v->pitch;
                v->pitchScale = std::pow(2.0, std::clamp((double)v->pitch, -1.0, 1.0));
            }
            const double stepD = ((double)s->rate / (double)MIX_RATE) * v->pitchScale;
            const int64_t step = (int64_t)(stepD * 4294967296.0);

            const int frames = s->frames;
            const int lStart = (s->loopLen > 0 && s->loopStart >= 0 && s->loopStart < frames) ? s->loopStart : 0;
            const int lEnd = (s->loopLen > 0 && lStart + s->loopLen <= frames) ? (lStart + s->loopLen) : frames;
            const bool looping = v->loop && lEnd > lStart;
            const int64_t loopSpan = (int64_t)(lEnd - lStart) << 32;
            const int64_t endFx = (int64_t)(looping ? lEnd : frames) << 32;
            const bool encoded = s->encoded;
            const bool mono = s->channels == 1;
            const int16_t* pcm = encoded ? nullptr : s->pcm.data();

            int64_t pos = (int64_t)(v->pos * 4294967296.0);
            if (pos < 0) pos = 0;
            for (int i = 0; i < outFrames; ++i) {
                if (pos >= endFx) {
                    if (!looping) {
                        v->playing = false;
                        break;
                    }
                    pos = ((int64_t)lStart << 32) + (pos - ((int64_t)lStart << 32)) % loopSpan;
                }
                const int idx0 = (int)(pos >> 32);
                int idx1 = idx0 + 1;
                if (looping && idx1 >= lEnd) idx1 = lStart;
                else if (idx1 >= frames) idx1 = idx0;
                const int32_t frac = (int32_t)(((uint32_t)pos) >> 17);   // 15 bits

                if (mono) {
                    int32_t s0, s1;
                    if (encoded) {
                        // Packed sound: decode in place, a frame (14 samples) at a time.
                        // idx1 < idx0 only when the loop wraps back to its first sample.
                        s0 = v->dec.at(s->enc, idx0);
                        s1 = (idx1 == idx0) ? s0 : (idx1 < idx0 ? (int32_t)s->enc.loopSample : (int32_t)v->dec.at(s->enc, idx1));
                    } else {
                        s0 = pcm[idx0];
                        s1 = pcm[idx1];
                    }
                    const int32_t sample = s0 + (((s1 - s0) * frac) >> 15);
                    mix[i * 2 + 0] += (sample * gl) >> 12;
                    mix[i * 2 + 1] += (sample * gr) >> 12;
                } else {
                    const int32_t l0 = pcm[idx0 * 2 + 0], l1 = pcm[idx1 * 2 + 0];
                    const int32_t r0 = pcm[idx0 * 2 + 1], r1 = pcm[idx1 * 2 + 1];
                    mix[i * 2 + 0] += ((l0 + (((l1 - l0) * frac) >> 15)) * gl) >> 12;
                    mix[i * 2 + 1] += ((r0 + (((r1 - r0) * frac) >> 15)) * gr) >> 12;
                }
                pos += step;
            }
            v->pos = (double)pos * (1.0 / 4294967296.0);
        }

        if (!v->playing && v->released) {
            delete v;
            g_voices[vi] = g_voices.back();
            g_voices.pop_back();
        } else {
            ++vi;
        }
    }

    for (Stream* st : g_streams) {
        if (!st->playing || st->queue.empty() || st->rate <= 0) continue;
        any = true;
        const int64_t step = (int64_t)(((double)st->rate / (double)MIX_RATE) * 4294967296.0);
        const int32_t g = gainQ12(st->vol);
        int64_t pos = (int64_t)(st->pos * 4294967296.0);
        if (pos < 0) pos = 0;

        for (int i = 0; i < outFrames; ++i) {
            while (!st->queue.empty() && pos >= ((int64_t)st->queue.front().frames << 32)) {
                pos -= (int64_t)st->queue.front().frames << 32;
                st->queue.pop_front();
            }
            if (st->queue.empty()) { g_statStarves++; break; }

            const StreamBuffer& cur = st->queue.front();
            const int idx0 = (int)(pos >> 32);
            const int32_t frac = (int32_t)(((uint32_t)pos) >> 17);

            const StreamBuffer* nextBuf = &cur;
            int idx1 = idx0 + 1;
            if (idx1 >= cur.frames) {
                if (st->queue.size() > 1 && st->queue[1].frames > 0) {
                    nextBuf = &st->queue[1];
                    idx1 = 0;
                } else {
                    idx1 = idx0;
                }
            }

            if (st->channels == 1) {
                const int32_t a = cur.pcm[(size_t)idx0], b = nextBuf->pcm[(size_t)idx1];
                const int32_t sample = ((a + (((b - a) * frac) >> 15)) * g) >> 12;
                mix[i * 2 + 0] += sample;
                mix[i * 2 + 1] += sample;
            } else {
                const int32_t l0 = cur.pcm[(size_t)idx0 * 2 + 0], l1 = nextBuf->pcm[(size_t)idx1 * 2 + 0];
                const int32_t r0 = cur.pcm[(size_t)idx0 * 2 + 1], r1 = nextBuf->pcm[(size_t)idx1 * 2 + 1];
                mix[i * 2 + 0] += ((l0 + (((l1 - l0) * frac) >> 15)) * g) >> 12;
                mix[i * 2 + 1] += ((r0 + (((r1 - r0) * frac) >> 15)) * g) >> 12;
            }
            pos += step;
        }
        st->pos = (double)pos * (1.0 / 4294967296.0);
    }

    if (!any) {
        std::memset(out, 0, (size_t)outFrames * 2 * sizeof(int16_t));
        return;
    }
    for (int i = 0; i < outFrames * 2; ++i) {
        int32_t sample = mix[i];
        if (sample < -32768) sample = -32768;
        if (sample > 32767) sample = 32767;
        out[i] = (int16_t)sample;
    }
}

// Refill every wave buffer the DSP has finished. Called from the mixer thread
// (or from pump()/present() when that thread could not be created).
void pumpAudio() {
    if (!g_ndspOk || !g_audioBuf) return;
    const u64 statT0 = svcGetSystemTick();
    {
        static bool started = false;
        bool allIdle = true;
        for (auto& w : g_waveBuf) if (w.status != NDSP_WBUF_DONE && w.status != NDSP_WBUF_FREE) allIdle = false;
        if (allIdle && started) g_statUnderruns++;   // the DSP ran dry: an audible gap
        started = true;
    }
    for (int pass = 0; pass < AUDIO_BLOCKS; ++pass) {
        ndspWaveBuf& wb = g_waveBuf[g_fillBlock];
        if (wb.status != NDSP_WBUF_DONE && wb.status != NDSP_WBUF_FREE) break;
        {
            AudioLock lock;
            g_statAudioBlocks++;
            for (Voice* v : g_voices) if (v->playing && !v->paused) g_statAudioVoices++;
            mixAudioBlock(wb.data_pcm16, AUDIO_FRAMES);
        }
        DSP_FlushDataCache(wb.data_pcm16, (u32)(AUDIO_FRAMES * 2 * sizeof(int16_t)));
        ndspChnWaveBufAdd(0, &wb);
        g_fillBlock = (g_fillBlock + 1) % AUDIO_BLOCKS;
    }
    g_statAudioTicks += svcGetSystemTick() - statT0;
}

void mixThreadMain(void*) {
    while (!g_mixThreadExit) {
        pumpAudio();
        svcSleepThread(4 * 1000 * 1000LL);   // a block lasts 23 ms
    }
}

void ensureDirRecursive(const char* path) {
    if (!path || !*path) return;
    std::string p(path);
    size_t start = 0;
    auto colon = p.find(':');
    if (colon != std::string::npos && colon + 1 < p.size() && p[colon + 1] == '/') {
        start = colon + 2;
    } else if (p[0] == '/') {
        start = 1;
    }
    for (size_t i = start; i <= p.size(); ++i) {
        if (i > start && (i == p.size() || p[i] == '/')) {
            std::string sub = p.substr(0, i);
            struct stat st{};
            if (::stat(sub.c_str(), &st) != 0) {
                ::mkdir(sub.c_str(), 0755);
            }
        }
    }
}

} // namespace

bool init(int w, int h) {
    (void)w;
    (void)h;
    if (g_inited) return true;

    osSetSpeedupEnable(true);
    // Route stderr to svcOutputDebugString so diagnostics show up in the
    // emulator log (Azahar: Debug.Emulated) and in debuggers on hardware.
    consoleDebugInit(debugDevice_SVC);
    g_romfsOk = R_SUCCEEDED(romfsInit());

    gfxInitDefault();
    gfxSetDoubleBuffering(GFX_TOP, true);
    gfxSetDoubleBuffering(GFX_BOTTOM, true);

    if (!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE * 2)) {
        gfxExit();
        if (g_romfsOk) {
            romfsExit();
            g_romfsOk = false;
        }
        return false;
    }
    {
        // Enlarge citro3d's GX command queue (32 entries by default; render-target
        // switches overflowed it). It is empty right after C3D_Init, and C3D_Fini
        // frees `entries` with free(), so a malloc'd array is a drop-in.
        auto* q = reinterpret_cast<gxCmdQueue_s*>(__C3D_Context);
        if (auto* e = static_cast<gxCmdEntry_s*>(std::malloc(sizeof(gxCmdEntry_s) * kGxQueueEntries))) {
            std::free(q->entries);
            q->entries = e;
            q->maxEntries = kGxQueueEntries;
        }
    }

    // Colour only: depth/stencil is never used and VRAM is needed for render targets.
    g_topTarget = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, C3D_DEPTHTYPE(-1));
    g_botTarget = C3D_RenderTargetCreate(240, 320, GPU_RB_RGBA8, C3D_DEPTHTYPE(-1));
    if (!g_topTarget || !g_botTarget) {
        if (g_topTarget) { C3D_RenderTargetDelete(g_topTarget); g_topTarget = nullptr; }
        if (g_botTarget) { C3D_RenderTargetDelete(g_botTarget); g_botTarget = nullptr; }
        C3D_Fini();
        gfxExit();
        if (g_romfsOk) {
            romfsExit();
            g_romfsOk = false;
        }
        return false;
    }
    C3D_RenderTargetSetOutput(g_topTarget, GFX_TOP, GFX_LEFT, DISPLAY_TRANSFER_FLAGS);
    C3D_RenderTargetSetOutput(g_botTarget, GFX_BOTTOM, GFX_LEFT, DISPLAY_TRANSFER_FLAGS);

    u32 shbinSize = (u32)(vshader_3ds_shbin_end - vshader_3ds_shbin);
    g_vshaderDvlb = DVLB_ParseFile((u32*)const_cast<uint8_t*>(vshader_3ds_shbin), shbinSize);
    if (!g_vshaderDvlb) {
        C3D_RenderTargetDelete(g_topTarget); g_topTarget = nullptr;
        C3D_RenderTargetDelete(g_botTarget); g_botTarget = nullptr;
        C3D_Fini();
        gfxExit();
        if (g_romfsOk) {
            romfsExit();
            g_romfsOk = false;
        }
        return false;
    }

    shaderProgramInit(&g_program);
    shaderProgramSetVsh(&g_program, &g_vshaderDvlb->DVLE[0]);
    g_uLocProjection = shaderInstanceGetUniformLocation(g_program.vertexShader, "projection");

    AttrInfo_Init(&g_attrInfo);
    AttrInfo_AddLoader(&g_attrInfo, 0, GPU_FLOAT, 3);         // v0 = inpos
    AttrInfo_AddLoader(&g_attrInfo, 1, GPU_FLOAT, 2);         // v1 = intex
    AttrInfo_AddLoader(&g_attrInfo, 2, GPU_UNSIGNED_BYTE, 4); // v2 = inclr

    size_t vboBytes = (size_t)MAX_VERTS * sizeof(Vtx3ds);
    size_t iboBytes = (size_t)MAX_INDICES * sizeof(uint16_t);
    g_geomBuf = (uint8_t*)linearAlloc(vboBytes + iboBytes);
    if (!g_geomBuf) {
        shaderProgramFree(&g_program);
        DVLB_Free(g_vshaderDvlb);
        g_vshaderDvlb = nullptr;
        C3D_RenderTargetDelete(g_topTarget); g_topTarget = nullptr;
        C3D_RenderTargetDelete(g_botTarget); g_botTarget = nullptr;
        C3D_Fini();
        gfxExit();
        if (g_romfsOk) {
            romfsExit();
            g_romfsOk = false;
        }
        return false;
    }
    g_vbo = reinterpret_cast<Vtx3ds*>(g_geomBuf);
    g_ibo = reinterpret_cast<uint16_t*>(g_geomBuf + vboBytes);

    BufInfo_Init(&g_bufInfo);
    BufInfo_Add(&g_bufInfo, g_vbo, sizeof(Vtx3ds), 3, 0x210);

    g_curTarget = nullptr;
    g_curScreen = Screen::Top;
    g_curBlend = {Factor::One, Factor::InvSrcAlpha, Factor::One, Factor::InvSrcAlpha, Op::Add, Op::Add};
    g_curLinear = false;
    g_scissorOn = false;
    g_scissorEmpty = false;
    g_inFrame = false;
    g_boundRt = nullptr;

    // Clear both screens once so neither starts with uninitialized garbage
    if (C3D_FrameBegin(C3D_FRAME_SYNCDRAW)) {
        C3D_RenderTargetClear(g_topTarget, C3D_CLEAR_ALL, 0x000000FF, 0);
        C3D_RenderTargetClear(g_botTarget, C3D_CLEAR_ALL, 0x000000FF, 0);
        C3D_FrameEnd(0);
    }

    LightLock_Init(&g_audioLock);
    if (R_SUCCEEDED(ndspInit())) {
        const size_t audioBytes = (size_t)AUDIO_FRAMES * 2 * sizeof(int16_t) * AUDIO_BLOCKS;
        g_audioBuf = (int16_t*)linearAlloc(audioBytes);
        if (g_audioBuf) {
            g_ndspOk = true;
            std::memset(g_audioBuf, 0, audioBytes);
            ndspSetOutputMode(NDSP_OUTPUT_STEREO);
            ndspChnReset(0);
            ndspChnSetInterp(0, NDSP_INTERP_LINEAR);
            ndspChnSetRate(0, (float)MIX_RATE);
            ndspChnSetFormat(0, NDSP_FORMAT_STEREO_PCM16);
            float mix[12]{};
            mix[0] = 1.0f;
            mix[1] = 1.0f;
            ndspChnSetMix(0, mix);

            std::memset(g_waveBuf, 0, sizeof(g_waveBuf));
            DSP_FlushDataCache(g_audioBuf, (u32)audioBytes);
            for (int i = 0; i < AUDIO_BLOCKS; ++i) {
                g_waveBuf[i].data_vaddr = g_audioBuf + (size_t)i * AUDIO_FRAMES * 2;
                g_waveBuf[i].nsamples = AUDIO_FRAMES;
                ndspChnWaveBufAdd(0, &g_waveBuf[i]);
            }
            g_fillBlock = 0;

            // Mixer thread, above the GBS emulator thread in priority so it
            // preempts it when both share a core. Core 2 on a New 3DS when the
            // app may use it, else the system core (needs an APT time budget);
            // with no thread at all the main thread keeps pumping once a frame.
            s32 prio = 0x30;
            svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
            g_mixThreadExit = false;
            int core = 2;
            if (!tune("nomixer")) g_mixThread = threadCreate(mixThreadMain, nullptr, 16 * 1024, prio - 2, core, false);
            if (!g_mixThread && !tune("nomixer")) {
                core = 1;
                APT_SetAppCpuTimeLimit(60);
                g_mixThread = threadCreate(mixThreadMain, nullptr, 16 * 1024, prio - 2, core, false);
            }
            std::fprintf(stderr, g_mixThread ? "[mixer] native thread on core %d\n" : "[mixer] no native thread, mixing on the main thread\n", core);
            g_mixThreadCore = g_mixThread ? core : -1;
        } else {
            ndspExit();
        }
    }

    g_inited = true;
    {
        char line[160];
        std::snprintf(line, sizeof line, "[mem] grant: app=%u KB (APPMEMALLOC %u KB, APPMEMTYPE %u) heap=%u KB linear=%u KB",
                      g_memGrantKB, (unsigned)(*(volatile u32*)0x1FF80040 / 1024u), (unsigned)*(volatile u32*)0x1FF80030,
                      (unsigned)(__ctru_heap_size / 1024u), (unsigned)(__ctru_linear_heap_size / 1024u));
        System::gc::memLogLine(line);
    }
#ifdef HWTEST
    hwtStart();
#endif
    return true;
}

void shutdown() {
    if (!g_inited) return;
    g_inited = false;
#ifdef HWTEST
    hwtLeaving();
#endif

    if (g_inFrame) {
        C3D_FrameEnd(0);
        g_inFrame = false;
    }

    if (g_mixThread) {
        g_mixThreadExit = true;
        threadJoin(g_mixThread, 2000000000ULL);
        threadFree(g_mixThread);
        g_mixThread = nullptr;
    }
    if (g_ndspOk) {
        ndspChnWaveBufClear(0);
        ndspExit();
        g_ndspOk = false;
    }
    if (g_audioBuf) {
        linearFree(g_audioBuf);
        g_audioBuf = nullptr;
    }

    for (Voice* v : g_voices) delete v;
    g_voices.clear();
    for (Stream* s : g_streams) delete s;
    g_streams.clear();
    for (Sound* s : g_sounds) delete s;
    g_sounds.clear();

    if (g_geomBuf) {
        linearFree(g_geomBuf);
        g_geomBuf = nullptr;
        g_vbo = nullptr;
        g_ibo = nullptr;
    }

    if (g_vshaderDvlb) {
        shaderProgramFree(&g_program);
        DVLB_Free(g_vshaderDvlb);
        g_vshaderDvlb = nullptr;
    }

    if (g_botTarget) {
        C3D_RenderTargetDelete(g_botTarget);
        g_botTarget = nullptr;
    }
    if (g_topTarget) {
        C3D_RenderTargetDelete(g_topTarget);
        g_topTarget = nullptr;
    }
    g_boundRt = nullptr;
    g_curTarget = nullptr;

    C3D_Fini();
    gfxExit();
    if (g_romfsOk) {
        romfsExit();
        g_romfsOk = false;
    }
}

bool pump() {
    if (!g_inited) return false;
    if (!aptMainLoop()) return false;
#ifdef HWTEST
    if (!hwtFrame()) return false;
#endif

    hidScanInput();
    u32 kHeld = hidKeysHeld();
    touchPosition tp{};
    hidTouchRead(&tp);
#ifdef HWTEST
    hwtInput(&kHeld, nullptr, nullptr, &tp);
#endif

    std::memset(g_input.keys, 0, sizeof(g_input.keys));
    g_input.mouseX = 0;
    g_input.mouseY = 0;
    g_input.wheel = 0;
    g_input.mouseL = false;
    g_input.mouseR = false;
    g_input.mouseM = false;

    g_input.padConnected = true;
    g_input.pad = 0;
    if (kHeld & KEY_DUP)    g_input.pad |= 1u;
    if (kHeld & KEY_DDOWN)  g_input.pad |= 2u;
    if (kHeld & KEY_DLEFT)  g_input.pad |= 4u;
    if (kHeld & KEY_DRIGHT) g_input.pad |= 8u;
    if (kHeld & KEY_START)  g_input.pad |= 16u;
    if (kHeld & KEY_SELECT) g_input.pad |= 32u;
    if (kHeld & KEY_L)      g_input.pad |= 256u;
    if (kHeld & KEY_R)      g_input.pad |= 512u;
    if (kHeld & KEY_A)      g_input.pad |= 4096u;
    if (kHeld & KEY_B)      g_input.pad |= 8192u;
    if (kHeld & KEY_X)      g_input.pad |= 16384u;
    if (kHeld & KEY_Y)      g_input.pad |= 32768u;
    if (kHeld & KEY_ZL)     g_input.pad |= 8388608u;
    if (kHeld & KEY_ZR)     g_input.pad |= 4194304u;

    circlePosition cpad{};
    hidCircleRead(&cpad);
    g_input.lx = std::clamp((float)cpad.dx / 156.0f, -1.0f, 1.0f);
    g_input.ly = std::clamp((float)cpad.dy / 156.0f, -1.0f, 1.0f);

    if (g_input.lx < -0.5f || (kHeld & KEY_CPAD_LEFT))  g_input.pad |= (2097152u | 4u);
    if (g_input.lx >  0.5f || (kHeld & KEY_CPAD_RIGHT)) g_input.pad |= (1073741824u | 8u);
    if (g_input.ly >  0.5f || (kHeld & KEY_CPAD_UP))    g_input.pad |= (268435456u | 1u);
    if (g_input.ly < -0.5f || (kHeld & KEY_CPAD_DOWN))  g_input.pad |= (536870912u | 2u);

    circlePosition cstick{};
    hidCstickRead(&cstick);
    g_input.rx = std::clamp((float)cstick.dx / 150.0f, -1.0f, 1.0f);
    g_input.ry = std::clamp((float)cstick.dy / 150.0f, -1.0f, 1.0f);

    if (g_input.rx < -0.5f || (kHeld & KEY_CSTICK_LEFT))  g_input.pad |= 134217728u;
    if (g_input.rx >  0.5f || (kHeld & KEY_CSTICK_RIGHT)) g_input.pad |= 67108864u;
    if (g_input.ry >  0.5f || (kHeld & KEY_CSTICK_UP))    g_input.pad |= 16777216u;
    if (g_input.ry < -0.5f || (kHeld & KEY_CSTICK_DOWN))  g_input.pad |= 33554432u;

    g_input.lt = (kHeld & KEY_ZL) ? 1.0f : 0.0f;
    g_input.rt = (kHeld & KEY_ZR) ? 1.0f : 0.0f;

    if (kHeld & KEY_TOUCH) {
        g_input.touchDown = true;
        g_input.touchX = std::clamp((int)tp.px, 0, 319);
        g_input.touchY = std::clamp((int)tp.py, 0, 239);
    } else {
        g_input.touchDown = false;
    }

    if (!g_mixThread) pumpAudio();
    return true;
}

void present() {
    if (!g_inited) return;
    if (!g_inFrame) {
        beginFrameIfNeeded();
    }
    if (g_inFrame) {
        frameEnd();
        g_inFrame = false;
        g_boundRt = nullptr;
    }
    if (!g_mixThread) pumpAudio();
#ifdef HWTEST
    hwtFrameDone();
#endif
}

int64_t ticks100ns() {
    u64 t = svcGetSystemTick();
    u64 sec = t / SYSCLOCK_ARM11;
    u64 rem = t % SYSCLOCK_ARM11;
    return (int64_t)(sec * 10000000ULL + (rem * 10000000ULL) / SYSCLOCK_ARM11);
}

void sleepMs(int ms) {
    if (ms > 0) {
        svcSleepThread((s64)ms * 1000000LL);
    }
}

void screenSize(int& w, int& h) {
    screenSize(g_curScreen, w, h);
}

void setScreen(Screen s) {
    g_curScreen = s;
    if (g_curTarget == nullptr) {
        g_boundRt = nullptr;
    }
}

void screenSize(Screen s, int& w, int& h) {
    if (s == Screen::Top) {
        w = 400;
        h = 240;
    } else {
        w = 320;
        h = 240;
    }
}

namespace {
GPU_TEXCOLOR toGpuFormat(texfmt::Format f) {
    switch (f) {
        case texfmt::kRGBA4: return GPU_RGBA4;
        case texfmt::kRGB565: return GPU_RGB565;
        case texfmt::kRGBA5551: return GPU_RGBA5551;
        case texfmt::kLA8: return GPU_LA8;
        case texfmt::kL8: return GPU_L8;
        case texfmt::kA8: return GPU_A8;
        case texfmt::kLA4: return GPU_LA4;
        case texfmt::kRGB8: return GPU_RGB8;
        default: return GPU_RGBA8;
    }
}

// Allocates (or re-allocates) the storage of a CPU-uploaded texture in linear
// memory, zero-filled. When linear memory cannot hold the requested format, a
// 16-bit format of the same kind is used instead (the caller reads t->fmt).
bool allocTexStorage(Tex* t, texfmt::Format fmt) {
    C3D_TexInitParams params{};
    params.width = (u16)t->pow2W;
    params.height = (u16)t->pow2H;
    params.maxLevel = 0;
    params.type = GPU_TEX_2D;
    params.onVram = false;
    params.format = toGpuFormat(fmt);
    if (!C3D_TexInitWithParams(&t->c3d, nullptr, params)) {
        texfmt::Format small = texfmt::hasAlpha(fmt) ? texfmt::kRGBA4 : texfmt::kRGB565;
        if (texfmt::bytesPerTexel(fmt) <= 2) return false;
        std::fprintf(stderr, "[plat_3ds] %dx%d %s does not fit in linear memory (free=%zu), using %s\n",
                     t->pow2W, t->pow2H, texfmt::formatName(fmt), (size_t)linearSpaceFree(), texfmt::formatName(small));
        fmt = small;
        params.format = toGpuFormat(fmt);
        if (!C3D_TexInitWithParams(&t->c3d, nullptr, params)) return false;
    }
    t->fmt = fmt;
    t->onVram = false;
    std::memset(t->c3d.data, 0, t->c3d.size);
    GSPGPU_FlushDataCache(t->c3d.data, t->c3d.size);
    C3D_TexSetWrap(&t->c3d, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
    C3D_TexSetFilter(&t->c3d, GPU_LINEAR, GPU_LINEAR);
    return true;
}

// Colour-only render target in VRAM (depth/stencil is never used: the depth
// test is always off). C3D_RenderTargetCreateFromTex requires VRAM
// (0x1F000000..0x1F600000).
bool allocTargetStorage(Tex* t, texfmt::Format fmt) {
    C3D_TexInitParams params{};
    params.width = (u16)t->pow2W;
    params.height = (u16)t->pow2H;
    params.maxLevel = 0;
    params.type = GPU_TEX_2D;
    params.onVram = true;
    params.format = toGpuFormat(fmt);
    if (!C3D_TexInitWithParams(&t->c3d, nullptr, params)) return false;
    t->rt = C3D_RenderTargetCreateFromTex(&t->c3d, GPU_TEXFACE_2D, 0, C3D_DEPTHTYPE(-1));
    if (!t->rt) {
        C3D_TexDelete(&t->c3d);
        return false;
    }
    t->fmt = fmt;
    t->onVram = true;
    C3D_TexSetWrap(&t->c3d, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
    C3D_TexSetFilter(&t->c3d, GPU_LINEAR, GPU_LINEAR);
    return true;
}

// The GPU must be done with a texture's memory before it is freed or replaced.
void finishDrawsUsingTextures() {
    if (g_inFrame) {
        frameEnd();
        g_inFrame = false;
        g_boundRt = nullptr;
    }
    auto* q = reinterpret_cast<gxCmdQueue_s*>(__C3D_Context);
    gxCmdQueueWait(q, -1);
}

Tex* newTex(int w, int h, bool target) {
    int divX = (w > 1024) ? ((w + 1023) / 1024) : 1;
    int divY = (h > 1024) ? ((h + 1023) / 1024) : 1;
    int hwW = std::max(1, w / divX);
    int hwH = std::max(1, h / divY);
    auto* t = new Tex();
    t->logicalW = w;
    t->logicalH = h;
    t->hwW = hwW;
    t->hwH = hwH;
    t->pow2W = nextPow2(hwW);
    t->pow2H = nextPow2(hwH);
    t->divX = divX;
    t->divY = divY;
    t->isTarget = target;
    return t;
}

// Format of a texture created before its pixels are known. Texture2D re-picks
// it from the content on the first full upload (texSetFormat).
texfmt::Format defaultTexFormat(const Tex* t) {
    return (t->pow2W * t->pow2H > 128 * 128) ? texfmt::kRGBA4 : texfmt::kRGBA8;
}

// Render targets are 16 bits per pixel so that all game and overlay targets fit
// in the 6 MB VRAM pool. They start as RGB565: 5/6/5 colour bits instead of the
// 4/4/4 of RGBA4, which is what removes the banding from everything the game
// composes off-screen. A target only needs destination alpha if it is ever
// cleared to a non-opaque colour (overlays, shadow and blur layers); clear()
// moves it to an alpha format the first time that happens.
constexpr texfmt::Format kTargetOpaqueFormat = texfmt::kRGB565;

// Alpha format for a target of this size: RGBA8 (exact colour and alpha) while
// VRAM has room to spare, RGBA4 otherwise.
texfmt::Format targetAlphaFormat(const Tex* t, size_t alreadyHeld) {
    constexpr size_t kVramReserve = 768 * 1024;
    size_t need = (size_t)t->pow2W * (size_t)t->pow2H * 4;
    return ((size_t)vramSpaceFree() + alreadyHeld >= need + kVramReserve) ? texfmt::kRGBA8 : texfmt::kRGBA4;
}

// One memlog line per render target format decision (a handful per session):
// shows where the VRAM goes and which targets carry alpha.
void logTarget(const char* what, const Tex* t) {
    char line[160];
    std::snprintf(line, sizeof line, "[rt] %s %dx%d (%dx%d) %s %u KB vramFree=%u KB", what, t->logicalW, t->logicalH,
                  t->pow2W, t->pow2H, texfmt::formatName(t->fmt), (unsigned)(t->c3d.size / 1024),
                  (unsigned)(vramSpaceFree() / 1024));
    ::System::gc::memLogLine(line);
}

// Gives a render target destination alpha. Its contents are discarded (the
// caller is about to clear it).
void switchTargetToAlpha(Tex* t) {
    const texfmt::Format old = t->fmt;
    const texfmt::Format want = targetAlphaFormat(t, (size_t)t->c3d.size);
    finishDrawsUsingTextures();
    if (g_boundRt == t->rt) g_boundRt = nullptr;
    C3D_RenderTargetDelete(t->rt);
    t->rt = nullptr;
    C3D_TexDelete(&t->c3d);
    if (!allocTargetStorage(t, want) && !allocTargetStorage(t, texfmt::kRGBA4) && !allocTargetStorage(t, old)) {
        std::fprintf(stderr, "[plat_3ds] render target %dx%d lost: VRAM alloc failed (vramFree=%zu)\n",
                     t->pow2W, t->pow2H, (size_t)vramSpaceFree());
        t->c3d = C3D_Tex{};
    }
    g_boundRt = nullptr;
    logTarget("alpha", t);
}
} // namespace

Tex* texCreateFmt(int w, int h, RawFormat format) {
    if (!g_inited || w <= 0 || h <= 0) return nullptr;
    Tex* t = newTex(w, h, false);
    texfmt::Format fmt = texfmt::validFormat((unsigned)format) ? (texfmt::Format)format : defaultTexFormat(t);
    if (!allocTexStorage(t, fmt)) {
        std::fprintf(stderr, "[plat_3ds] texCreate %dx%d (%dx%d) linear alloc failed\n", w, h, t->pow2W, t->pow2H);
        delete t;
        return nullptr;
    }
    return t;
}

Tex* texCreate(int w, int h, bool target) {
    if (!target) return texCreateFmt(w, h, RawFormat::None);
    if (!g_inited || w <= 0 || h <= 0) return nullptr;
    Tex* t = newTex(w, h, true);
    if (!allocTargetStorage(t, kTargetOpaqueFormat)) {
        std::fprintf(stderr, "[plat_3ds] texCreate target %dx%d (%dx%d) VRAM alloc failed (vramFree=%zu)\n",
                     w, h, t->pow2W, t->pow2H, (size_t)vramSpaceFree());
        delete t;
        return nullptr;
    }
    logTarget("new", t);
    return t;
}

bool texSetFormat(Tex* t, RawFormat format) {
    if (!t || t->isTarget || !t->c3d.data || !texfmt::validFormat((unsigned)format)) return false;
    if (t->fmt == (texfmt::Format)format) return true;
    texfmt::Format old = t->fmt;
    finishDrawsUsingTextures();
    C3D_TexDelete(&t->c3d);
    if (allocTexStorage(t, (texfmt::Format)format)) return true;
    if (!allocTexStorage(t, old)) {
        std::fprintf(stderr, "[plat_3ds] texSetFormat %dx%d: linear alloc failed\n", t->pow2W, t->pow2H);
        t->c3d = C3D_Tex{};
    }
    return false;
}

RawFormat texFormat(Tex* t) {
    return t ? (RawFormat)t->fmt : RawFormat::None;
}

void texDestroy(Tex* t) {
    if (!t) return;
    if (g_curTarget == t) {
        g_curTarget = nullptr;
        g_boundRt = nullptr;
    }
    if (t->rt) {
        if (g_boundRt == t->rt) g_boundRt = nullptr;
        C3D_RenderTargetDelete(t->rt);
        t->rt = nullptr;
    }
    C3D_TexDelete(&t->c3d);
    delete t;
}

// Spreads the low 3 bits of a tile-local coordinate into the PICA Morton
// order used inside an 8x8 tile (x -> bits 0,2,4; y -> bits 1,3,5).
inline uint32_t mortonSpread3(uint32_t v) {
    return (v & 1u) | ((v & 2u) << 1) | ((v & 4u) << 2);
}

// One specialization per format, so the per-texel switch in texfmt::packTexel
// folds away in the inner loop.
template <int F>
void uploadRows(Tex* t, int y, int w, int y0, int y1, const uint8_t* rgba,
                const uint32_t* cs, const uint32_t* cd, size_t nCols) {
    const texfmt::QuantTables& q = texfmt::quant();
    const unsigned bpt = texfmt::bytesPerTexel((texfmt::Format)F);
    const uint32_t tilesPerRow = (uint32_t)t->pow2W >> 3;
    auto* dst = static_cast<uint8_t*>(t->c3d.data);
    for (int sy = y0; sy < y1; sy += t->divY) {
        int ty = sy / t->divY;
        if (ty >= t->hwH) break;
        uint32_t dstY = (uint32_t)ty; // PICA: memory row 0 = t 1.0 = image top (drawTris maps v' = 1 - v/H)
        uint8_t* rowDst = dst + (size_t)((((dstY >> 3) * tilesPerRow) << 6) + (mortonSpread3(dstY & 7u) << 1)) * bpt;
        const uint8_t* srcRow = rgba + ((size_t)(sy - y) * (size_t)w) * 4;
        for (size_t i = 0; i < nCols; i++) {
            texfmt::packTexel((texfmt::Format)F, q, srcRow + cs[i], rowDst + (size_t)cd[i] * bpt);
        }
    }
}

// Linear filtering reads the texels just outside the image, and the pow2 padding of a
// non-pow2 texture is transparent black (texCreate clears it). That turned flat fills drawn
// with the 1x1 SprWhite (stored in an 8x8 texture) into gradients, and darkened the right and
// bottom edges of scaled strips. Repeat the last column/row one texel into the padding
// (bilinear filtering never reads further than that).
template<class T>
void extendEdgesIntoPadding(Tex* t, T* dst, int ty0, int ty1, bool lastCol, bool lastRow) {
    const int pw = t->pow2W, ph = t->pow2H, hw = t->hwW, hh = t->hwH;
    (void)ph;
    if (lastCol && hw < pw) {
        for (int ty = ty0; ty < ty1; ++ty) {
            T v = dst[mortonTexelIndex(hw - 1, ty, pw)];
            dst[mortonTexelIndex(hw, ty, pw)] = v;
        }
    }
    if (lastRow && hh < ph) {
        const int txEnd = std::min(pw, hw + 1);
        for (int tx = 0; tx < txEnd; ++tx) dst[mortonTexelIndex(tx, hh, pw)] = dst[mortonTexelIndex(tx, hh - 1, pw)];
    }
}

void extendEdges(Tex* t, int ty0, int ty1, bool lastCol, bool lastRow) {
    struct U24 { uint8_t b[3]; };
    switch (texfmt::bytesPerTexel(t->fmt)) {
        case 1: extendEdgesIntoPadding(t, static_cast<uint8_t*>(t->c3d.data), ty0, ty1, lastCol, lastRow); break;
        case 2: extendEdgesIntoPadding(t, static_cast<uint16_t*>(t->c3d.data), ty0, ty1, lastCol, lastRow); break;
        case 3: extendEdgesIntoPadding(t, static_cast<U24*>(t->c3d.data), ty0, ty1, lastCol, lastRow); break;
        default: extendEdgesIntoPadding(t, static_cast<uint32_t*>(t->c3d.data), ty0, ty1, lastCol, lastRow); break;
    }
}

void texUpload(Tex* t, int x, int y, int w, int h, const uint8_t* rgba) {
    if (!t || !t->c3d.data || !rgba || w <= 0 || h <= 0) return;

    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(t->logicalW, x + w);
    int y1 = std::min(t->logicalH, y + h);
    if (x0 >= x1 || y0 >= y1) return;

    // Precompute, once per call, the source byte offset and the Morton x part
    // of every sampled column, so the inner loop has no divisions and no
    // per-texel Morton arithmetic (sx steps by divX, tx = sx / divX).
    std::vector<uint32_t> colSrc;
    std::vector<uint32_t> colDst;
    colSrc.reserve((size_t)((x1 - x0 + t->divX - 1) / t->divX));
    colDst.reserve(colSrc.capacity());
    for (int sx = x0; sx < x1; sx += t->divX) {
        int tx = sx / t->divX;
        if (tx >= t->hwW) break;
        colSrc.push_back((uint32_t)(sx - x) * 4u);
        colDst.push_back((((uint32_t)tx >> 3) << 6) + mortonSpread3((uint32_t)tx & 7u));
    }
    const size_t nCols = colSrc.size();
    const uint32_t* cs = colSrc.data();
    const uint32_t* cd = colDst.data();

    // Pixels that do not fit the texture's format are stored as the nearest
    // representable value (texfmt::packTexel).
    switch (t->fmt) {
        case texfmt::kRGBA4: uploadRows<texfmt::kRGBA4>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
        case texfmt::kRGB565: uploadRows<texfmt::kRGB565>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
        case texfmt::kRGBA5551: uploadRows<texfmt::kRGBA5551>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
        case texfmt::kLA8: uploadRows<texfmt::kLA8>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
        case texfmt::kL8: uploadRows<texfmt::kL8>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
        case texfmt::kA8: uploadRows<texfmt::kA8>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
        case texfmt::kLA4: uploadRows<texfmt::kLA4>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
        case texfmt::kRGB8: uploadRows<texfmt::kRGB8>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
        default: uploadRows<texfmt::kRGBA8>(t, y, w, y0, y1, rgba, cs, cd, nCols); break;
    }

    if (!t->isTarget) {
        const int ty0 = y0 / t->divY;
        const int ty1 = std::min(t->hwH, (y1 - 1) / t->divY + 1);
        const bool lastCol = (x1 - 1) / t->divX >= t->hwW - 1;
        const bool lastRow = ty1 >= t->hwH;
        extendEdges(t, ty0, ty1, lastCol, lastRow);
    }

    if (!t->onVram) {
        GSPGPU_FlushDataCache(t->c3d.data, t->c3d.size);
    }
}

void texDownload(Tex* t, int x, int y, int w, int h, uint8_t* rgba) {
    if (!t || !t->c3d.data || !rgba || w <= 0 || h <= 0) return;

    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(t->logicalW, x + w);
    int y1 = std::min(t->logicalH, y + h);
    if (x0 >= x1 || y0 >= y1) return;

    if (t->isTarget && g_inFrame) {
        frameSplit(); noteGxCommands(2);
    }
    if (!t->onVram) {
        GSPGPU_InvalidateDataCache(t->c3d.data, t->c3d.size);
    }

    const unsigned bpt = texfmt::bytesPerTexel(t->fmt);
    const auto* src = static_cast<const uint8_t*>(t->c3d.data);
    for (int sy = y0; sy < y1; ++sy) {
        int ty = std::min(sy / t->divY, t->hwH - 1);
        int dstY = ty; // PICA: memory row 0 = t 1.0 = image top (drawTris maps v' = 1 - v/H)
        uint8_t* dstRow = rgba + ((size_t)(sy - y) * (size_t)w) * 4;
        for (int sx = x0; sx < x1; ++sx) {
            int tx = std::min(sx / t->divX, t->hwW - 1);
            texfmt::unpackTexel(t->fmt, src + (size_t)mortonTexelIndex(tx, dstY, t->pow2W) * bpt,
                                dstRow + (size_t)(sx - x) * 4);
        }
    }
}

void texSize(Tex* t, int& w, int& h) {
    if (!t) {
        w = h = 0;
        return;
    }
    w = t->pow2W;
    h = t->pow2H;
}

bool texLockRaw(Tex* t, TexRaw& out) {
    if (!t || !t->c3d.data || t->isTarget || t->onVram) return false;
    out.data = static_cast<uint8_t*>(t->c3d.data);
    out.size = (size_t)t->c3d.size;
    out.format = (RawFormat)t->fmt;
    out.storeW = t->pow2W;
    out.storeH = t->pow2H;
    out.divX = t->divX;
    out.divY = t->divY;
    return true;
}

void texUnlockRaw(Tex* t) {
    if (!t || !t->c3d.data || t->onVram) return;
    // Pack-loaded textures bypass texUpload: give them the same one-texel edge extension.
    extendEdges(t, 0, t->hwH, true, true);
    GSPGPU_FlushDataCache(t->c3d.data, t->c3d.size);
}

void setTarget(Tex* t) {
    if (g_curTarget != t) {
        g_curTarget = t;
        g_boundRt = nullptr;
    }
}

void clear(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    PROFZ(14);
    if (g_curTarget && g_curTarget->isTarget && a != 255 && !g_curTarget->targetAlpha) {
        // First non-opaque clear: this target is composited with its alpha.
        g_curTarget->targetAlpha = true;
        if (!texfmt::hasAlpha(g_curTarget->fmt)) switchTargetToAlpha(g_curTarget);
    }
    C3D_RenderTarget* rt = ensureActiveTarget();
    if (!rt) return;
    if (g_drawsPending) {   // the fill must run after the draws already recorded
        frameSplit(); noteGxCommands(2);
        g_boundRt = nullptr;
    }
    u32 clearColor;
    if (g_curTarget) {
        // The fill value is one texel of the target's format (16-bit formats
        // repeat it in both halves, as before).
        const uint8_t px[4] = {r, g, b, a};
        uint8_t texel[4] = {0, 0, 0, 0};
        texfmt::packTexel(g_curTarget->fmt, texfmt::quant(), px, texel);
        clearColor = (u32)texel[0] | ((u32)texel[1] << 8) | ((u32)texel[2] << 16) | ((u32)texel[3] << 24);
        if (texfmt::bytesPerTexel(g_curTarget->fmt) == 2) clearColor |= clearColor << 16;
    } else {
        clearColor = ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;
    }
    C3D_ClearBits bits = rt->frameBuf.depthBuf ? C3D_CLEAR_ALL : C3D_CLEAR_COLOR;
    C3D_RenderTargetClear(rt, bits, clearColor, 0);
    noteGxCommands(2);
}

void setBlend(const Blend& b) {
    g_curBlend = b;
}

void setSampler(bool linear, bool wrap) {
    g_curLinear = linear;
    g_curWrap = wrap;
}

void setColorMode(int mode) {
    g_colorMode = mode;
}

void setScissor(bool on, int x, int y, int w, int h) {
    g_scissorOn = on;
    g_scissorX = x;
    g_scissorY = y;
    g_scissorW = w;
    g_scissorH = h;
    if (g_inFrame && g_boundRt) {
        applyScissorState();
    }
}

// Per-frame draw statistics, read and reset by the frame profiler in xna.cpp.
unsigned g_statDrawCalls = 0;
unsigned g_statIndices = 0;
#ifdef LADX_PROF_ZONES
unsigned long long g_profZone[24] = {}; unsigned g_profCount[24] = {};
#endif

namespace {
// Common part of the draw calls: target, buffer room, blend and texture stage.
// Returns false when nothing can or should be drawn.
bool prepareDraw(Tex* t, int nv, int ni) {
    C3D_RenderTarget* rt; { PROFZ(19); rt = ensureActiveTarget(); }
    if (!rt || g_scissorEmpty) return false;

    if (g_vboUsed + nv > MAX_VERTS || g_iboUsed + ni > MAX_INDICES) {
        frameEnd();
        g_inFrame = false;
        g_boundRt = nullptr;
        rt = ensureActiveTarget();
        if (!rt || g_scissorEmpty) return false;
        if (nv > MAX_VERTS || ni > MAX_INDICES) return false;
    }

    C3D_AlphaBlend(
        toC3dOp(g_curBlend.opC), toC3dOp(g_curBlend.opA),
        toC3dFactor(g_curBlend.srcC), toC3dFactor(g_curBlend.dstC),
        toC3dFactor(g_curBlend.srcA), toC3dFactor(g_curBlend.dstA));

    C3D_TexEnv* env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    if (t) {
        GPU_TEXTURE_FILTER_PARAM f = g_curLinear ? GPU_LINEAR : GPU_NEAREST;
        GPU_TEXTURE_WRAP_PARAM wu = (g_curWrap && t->hwW == t->pow2W && t->divX == 1) ? GPU_REPEAT : GPU_CLAMP_TO_EDGE;
        GPU_TEXTURE_WRAP_PARAM wv = (g_curWrap && t->hwH == t->pow2H && t->divY == 1) ? GPU_REPEAT : GPU_CLAMP_TO_EDGE;
        C3D_TexSetWrap(&t->c3d, wu, wv);
        C3D_TexSetFilter(&t->c3d, f, f);
        C3D_TexBind(0, &t->c3d);
        C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, GPU_PRIMARY_COLOR);
        C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    } else {
        C3D_TexEnvSrc(env, C3D_Both, GPU_PRIMARY_COLOR, GPU_PRIMARY_COLOR, GPU_PRIMARY_COLOR);
        C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
    }

    C3D_TexEnv* env1 = C3D_GetTexEnv(1);
    C3D_TexEnvInit(env1);
    if (g_colorMode == 1 || g_colorMode == 2) {
        // Damage / shock sprite flash: (CONSTANT.rgb * PREVIOUS.a) + PREVIOUS.rgb
        // preserves premultiplied alpha so transparent pixels (A=0) stay (0,0,0).
        C3D_TexEnvColor(env1, g_colorMode == 1 ? 0xFF1028D8u : 0xFFFFD070u);
        C3D_TexEnvSrc(env1, C3D_RGB, GPU_CONSTANT, GPU_PREVIOUS, GPU_PREVIOUS);
        C3D_TexEnvOpRgb(env1, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_ALPHA, GPU_TEVOP_RGB_SRC_COLOR);
        C3D_TexEnvFunc(env1, C3D_RGB, GPU_MULTIPLY_ADD);
        C3D_TexEnvSrc(env1, C3D_Alpha, GPU_PREVIOUS, GPU_PREVIOUS, GPU_PREVIOUS);
        C3D_TexEnvFunc(env1, C3D_Alpha, GPU_REPLACE);
    }
    return true;
}

// plat::Vtx (texel uv) -> GPU vertex (normalized uv, v flipped).
void copyVerts(Tex* t, Vtx3ds* dstV, const Vtx* v, int nv) {
    if (t) {
        float scaleU = 1.0f / (float)(t->pow2W * t->divX);
        float scaleV = 1.0f / (float)(t->pow2H * t->divY);
        for (int i = 0; i < nv; ++i) {
            dstV[i].x = v[i].x;
            dstV[i].y = v[i].y;
            dstV[i].z = 0.0f;
            dstV[i].u = v[i].u * scaleU;
            dstV[i].v = 1.0f - v[i].v * scaleV;
            std::memcpy(&dstV[i].r, &v[i].r, 4);
        }
    } else {
        for (int i = 0; i < nv; ++i) {
            dstV[i].x = v[i].x;
            dstV[i].y = v[i].y;
            dstV[i].z = 0.0f;
            dstV[i].u = 0.0f;
            dstV[i].v = 0.0f;
            std::memcpy(&dstV[i].r, &v[i].r, 4);
        }
    }
}
} // namespace

void drawTris(Tex* t, const Vtx* v, int nv, const uint16_t* idx, int ni) {
    if (!v || nv <= 0 || !idx || ni <= 0) return;
    PROFZ(13);
    g_statDrawCalls++;
    g_statIndices += (unsigned)ni;
    if (!prepareDraw(t, nv, ni)) return;

    Vtx3ds* dstV = g_vbo + g_vboUsed;
    uint16_t* dstI = g_ibo + g_iboUsed;
    copyVerts(t, dstV, v, nv);
    uint16_t base = (uint16_t)g_vboUsed;
    for (int i = 0; i < ni; ++i) {
        dstI[i] = (uint16_t)(base + idx[i]);
    }

    { PROFZ(22); C3D_DrawElements(GPU_TRIANGLES, ni, C3D_UNSIGNED_SHORT, dstI); }
    g_drawsPending = true;

    g_vboUsed += nv;
    g_iboUsed += ni;
}

void drawQuads(Tex* t, const Vtx* v, int nq) {
    if (!v || nq <= 0) return;
    constexpr int kMaxQuads = MAX_VERTS / 4;
    while (nq > kMaxQuads) {
        drawQuads(t, v, kMaxQuads);
        v += kMaxQuads * 4;
        nq -= kMaxQuads;
    }
    PROFZ(13);
    int nv = nq * 4, ni = nq * 6;
    g_statDrawCalls++;
    g_statIndices += (unsigned)ni;
    if (!prepareDraw(t, nv, ni)) return;

    Vtx3ds* dstV = g_vbo + g_vboUsed;
    uint16_t* dstI = g_ibo + g_iboUsed;
    copyVerts(t, dstV, v, nv);
    unsigned b = (unsigned)g_vboUsed;
    for (int q = 0; q < nq; ++q, b += 4, dstI += 6) {
        dstI[0] = (uint16_t)b;       dstI[1] = (uint16_t)(b + 1); dstI[2] = (uint16_t)(b + 2);
        dstI[3] = (uint16_t)(b + 2); dstI[4] = (uint16_t)(b + 1); dstI[5] = (uint16_t)(b + 3);
    }

    { PROFZ(22); C3D_DrawElements(GPU_TRIANGLES, ni, C3D_UNSIGNED_SHORT, g_ibo + g_iboUsed); }
    g_drawsPending = true;

    g_vboUsed += nv;
    g_iboUsed += ni;
}

const Input& input() {
    return g_input;
}

Sound* soundCreate(const int16_t* pcm, int frames, int channels, int rate, int loopStart, int loopLen) {
    if (!pcm || frames <= 0 || (channels != 1 && channels != 2) || rate <= 0) return nullptr;
    auto* s = new Sound();
    s->frames = frames;
    s->channels = channels;
    s->rate = rate;
    s->loopStart = loopStart;
    s->loopLen = loopLen;
    s->pcm.assign(pcm, pcm + (size_t)frames * (size_t)channels);
    AudioLock lock;
    g_sounds.push_back(s);
    return s;
}

Sound* soundCreateEncoded(const sfx::Encoded& enc) {
    if (!enc.data || enc.frames <= 0 || enc.rate <= 0) return nullptr;
    auto* s = new Sound();
    s->frames = enc.frames;
    s->channels = 1;
    s->rate = enc.rate;
    s->loopStart = enc.loopStart;
    s->loopLen = enc.loopLen;
    s->encoded = true;
    s->enc = enc;
    AudioLock lock;
    g_sounds.push_back(s);
    return s;
}

Voice* voicePlay(Sound* s, float vol, float pitch, float pan, bool loop) {
    if (!s) return nullptr;
    auto* v = new Voice();
    v->sound = s;
    v->pos = 0.0;
    v->vol = vol;
    v->pitch = pitch;
    v->pan = pan;
    v->loop = loop;
    v->playing = true;
    v->paused = false;
    v->released = false;
    AudioLock lock;
    g_voices.push_back(v);
    return v;
}

void voiceStop(Voice* v) {
    if (!v) return;
    AudioLock lock;
    v->playing = false;
    v->paused = false;
    v->pos = 0.0;
}

void voicePause(Voice* v, bool paused) {
    if (!v) return;
    AudioLock lock;
    v->paused = paused;
}

void voiceSet(Voice* v, float vol, float pitch, float pan) {
    if (!v) return;
    AudioLock lock;
    v->vol = vol;
    v->pitch = pitch;
    v->pan = pan;
}

bool voicePlaying(Voice* v) {
    if (!v) return false;
    AudioLock lock;
    return v->playing;
}

void voiceRelease(Voice* v) {
    if (!v) return;
    AudioLock lock;
    v->released = true;
    if (!v->playing) {
        auto it = std::find(g_voices.begin(), g_voices.end(), v);
        if (it != g_voices.end()) {
            *it = g_voices.back();
            g_voices.pop_back();
        }
        delete v;
    }
}

Stream* streamCreate(int rate, int channels) {
    if (rate <= 0 || (channels != 1 && channels != 2)) return nullptr;
    auto* st = new Stream();
    st->rate = rate;
    st->channels = channels;
    if (channels == 1 && rate == 2 * MIX_RATE) {
        st->halve = true;
        st->rate = MIX_RATE;
    }
    AudioLock lock;
    g_streams.push_back(st);
    return st;
}

// May be called from any thread (the GBS emulator thread submits the music
// directly, so it keeps flowing while the main thread is busy).
void streamSubmit(Stream* s, const int16_t* pcm, int frames) {
    if (!s || !pcm || frames <= 0) return;
    StreamBuffer buf;
    if (s->halve) {
        // 11-tap half-band FIR (-6 dB at MIX_RATE/2), then keep every other
        // sample. hist/halvePhase carry over between submits (chunks are 441
        // frames, an odd number). Only one thread submits to a given stream.
        static const int kTap[11] = {3, 0, -25, 0, 150, 256, 150, 0, -25, 0, 3};
        buf.pcm.reserve((size_t)frames / 2 + 1);
        for (int i = 0; i < frames; ++i) {
            std::memmove(s->hist, s->hist + 1, sizeof(int16_t) * 10);
            s->hist[10] = pcm[i];
            if (s->halvePhase ^= 1) continue;
            int32_t acc = 256;
            for (int k = 0; k < 11; ++k) acc += kTap[k] * s->hist[k];
            acc >>= 9;
            if (acc > 32767) acc = 32767;
            if (acc < -32768) acc = -32768;
            buf.pcm.push_back((int16_t)acc);
        }
        buf.frames = (int)buf.pcm.size();
        if (buf.frames == 0) return;
    } else {
        buf.frames = frames;
        buf.pcm.assign(pcm, pcm + (size_t)frames * (size_t)s->channels);
    }
    AudioLock lock;
    g_statStreamFrames += (u64)buf.frames;
    g_statStreamRate = (unsigned)s->rate;
    s->queue.push_back(std::move(buf));
}

int streamPending(Stream* s) {
    if (!s) return 0;
    AudioLock lock;
    return (int)s->queue.size();
}

void streamPlay(Stream* s, bool play) {
    if (!s) return;
    AudioLock lock;
    s->playing = play;
}

void streamVolume(Stream* s, float v) {
    if (!s) return;
    AudioLock lock;
    s->vol = v;
}

void streamClear(Stream* s) {
    if (!s) return;
    AudioLock lock;
    s->queue.clear();
    s->pos = 0.0;
    s->halvePhase = 0;
    std::memset(s->hist, 0, sizeof s->hist);
}

void streamDestroy(Stream* s) {
    if (!s) return;
    AudioLock lock;
    auto it = std::find(g_streams.begin(), g_streams.end(), s);
    if (it != g_streams.end()) {
        *it = g_streams.back();
        g_streams.pop_back();
    }
    delete s;
}

const char* dataRoot() {
    static std::string root;
    if (root.empty()) {
        struct stat st{};
        if (::stat("sdmc:/3ds/ladxhd/Data", &st) == 0) {
            root = "sdmc:/3ds/ladxhd";
        } else if (g_romfsOk && ::stat("romfs:/Data", &st) == 0) {
            root = "romfs:";
        } else {
            root = "sdmc:/3ds/ladxhd";
        }
    }
    return root.c_str();
}

const char* saveRoot() {
    static std::string root;
    if (root.empty()) {
        root = "sdmc:/3ds/ladxhd/save";
        ensureDirRecursive(root.c_str());
    }
    return root.c_str();
}

// [loadframe] The loading indicator shows the top screen's back buffer, which
// still holds the frame before the last one (e.g. Link standing in the doorway
// before he turned to walk out). Copy the last rendered frame into it first.
// Not done while a frame is being drawn: the target is then partly redrawn.
bool copyLastTopFrame(u8* dst) {
    if (!g_inited || g_inFrame || !g_topTarget || !dst) return false;
    const u32 bytes = 240u * 400u * 3u;
    GSPGPU_FlushDataCache(dst, bytes);
    C3D_SyncDisplayTransfer((u32*)g_topTarget->frameBuf.colorBuf, GX_BUFFER_DIM(240, 400),
                            (u32*)dst, GX_BUFFER_DIM(240, 400), DISPLAY_TRANSFER_FLAGS);
    GSPGPU_InvalidateDataCache(dst, bytes);
    return true;
}

} // namespace plat
