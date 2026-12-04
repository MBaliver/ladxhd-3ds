// Platform layer: the only code that differs between the PC test build (SDL2) and the 3DS (citro3d).
#pragma once
#include <cstdint>
#include <cstddef>

namespace sfx { struct Encoded; }   // sfxpack.h

namespace plat {
// Test switches: words in sdmc:/3ds/ladxhd/tune.txt (3DS) or $LADXHD_TUNE (host), e.g. "nodrain nomusic".
bool tune(const char* key);
struct Tex;      // texture or render target
struct Sound;    // decoded PCM sample
struct Voice;    // a playing sound
struct Stream;   // streamed PCM (DynamicSoundEffectInstance)

struct Vtx { float x, y, u, v; uint8_t r, g, b, a; };
enum class Factor : uint8_t { Zero, One, SrcColor, InvSrcColor, SrcAlpha, InvSrcAlpha, DstColor, InvDstColor, DstAlpha, InvDstAlpha };
enum class Op : uint8_t { Add, Sub, RevSub, Min, Max };
struct Blend { Factor srcC, dstC, srcA, dstA; Op opC, opA; };

enum class Screen : uint8_t { Top = 0, Bottom = 1 };

bool init(int w, int h);
void shutdown();
// frame
bool pump();                  // events; false = quit requested
void present();
int64_t ticks100ns();         // monotonic
void sleepMs(int ms);
void screenSize(int& w, int& h);
void setScreen(Screen s);
void screenSize(Screen s, int& w, int& h);

// textures (RGBA8, straight memory order R,G,B,A)
Tex* texCreate(int w, int h, bool target);
void texDestroy(Tex* t);
void texUpload(Tex* t, int x, int y, int w, int h, const uint8_t* rgba);
void texDownload(Tex* t, int x, int y, int w, int h, uint8_t* rgba);
void texSize(Tex* t, int& w, int& h);   // allocated size (may be padded to pow2)
// Direct access to a texture's native storage, for pre-converted texels (texpack).
// texLockRaw returns false when the platform keeps no CPU-writable native storage
// (host build, render targets); the caller then goes through texUpload. After
// writing, texUnlockRaw publishes the data to the GPU (not needed if nothing was written).
// Native PICA texel formats, 8x8 Morton tiles; same numbering as texfmt::Format (texfmt.h).
enum class RawFormat : uint8_t {
    None = 0, PicaRGBA4 = 1, PicaRGBA8 = 2, PicaRGB565 = 3, PicaRGBA5551 = 4,
    PicaLA8 = 5, PicaL8 = 6, PicaA8 = 7, PicaLA4 = 8, PicaRGB8 = 9
};
// Texture stored in a given native format (None = the default for content not
// known yet). Platforms without native formats (host) ignore the format.
Tex* texCreateFmt(int w, int h, RawFormat format);
// Re-creates a texture's storage in another format, in place (the Tex* stays
// valid); its content becomes undefined. False if the format did not change.
bool texSetFormat(Tex* t, RawFormat format);
RawFormat texFormat(Tex* t);   // None on platforms without native formats
struct TexRaw {
    uint8_t* data = nullptr; size_t size = 0;   // whole storage, storeW * storeH texels
    RawFormat format = RawFormat::None;
    int storeW = 0, storeH = 0;                  // pow2 storage size
    int divX = 1, divY = 1;                      // logical-to-storage decimation
};
bool texLockRaw(Tex* t, TexRaw& out);
void texUnlockRaw(Tex* t);

// drawing
void setTarget(Tex* t);       // nullptr = back buffer
void clear(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
void setBlend(const Blend& b);
void setSampler(bool linear, bool wrap = false);
void setColorMode(int mode); // 0=normal, 1=damage flash, 2=shock flash
void setScissor(bool on, int x, int y, int w, int h);
void drawTris(Tex* t, const Vtx* v, int nv, const uint16_t* idx, int ni);   // t may be null (vertex color only); uv in texels
// nq quads of 4 vertices each (top-left, top-right, bottom-left, bottom-right), drawn as the
// triangles 0-1-2 and 2-1-3; same state and conventions as drawTris, no index array needed.
void drawQuads(Tex* t, const Vtx* v, int nq);

// input (raw state; the XNA layer maps it)
struct Input {
    uint64_t keys[4];         // XNA Keys bitmap
    uint32_t pad;             // XNA Buttons bitmap
    float lx, ly, rx, ry, lt, rt;
    bool padConnected;
    int mouseX, mouseY, wheel; bool mouseL, mouseR, mouseM;
    bool touchDown; int touchX, touchY;   // 3DS bottom screen (0..319, 0..239)
};
const Input& input();

// audio (44.1k/48k stereo s16 mixing in the backend)
Sound* soundCreate(const int16_t* pcm, int frames, int channels, int rate, int loopStart, int loopLen);
// Compressed mono sound from the sound effect pack (sfxpack.h). Nothing is
// copied or expanded: `enc.data` is borrowed and must outlive the Sound, and
// each voice decodes it incrementally inside the mixer.
Sound* soundCreateEncoded(const sfx::Encoded& enc);
Voice* voicePlay(Sound* s, float vol, float pitch, float pan, bool loop);
void voiceStop(Voice* v);
void voicePause(Voice* v, bool paused);
void voiceSet(Voice* v, float vol, float pitch, float pan);
bool voicePlaying(Voice* v);
void voiceRelease(Voice* v);
Stream* streamCreate(int rate, int channels);
void streamSubmit(Stream* s, const int16_t* pcm, int frames);
int streamPending(Stream* s);   // buffers still queued
void streamPlay(Stream* s, bool play);
void streamVolume(Stream* s, float v);
void streamClear(Stream* s);
void streamDestroy(Stream* s);

// files
const char* dataRoot();      // folder that holds Content/ and Data/
const char* saveRoot();
}

// Optional zone profiler (3DS, build with -DLADX_PROF_ZONES): PROFZ(n) accumulates the
// time spent in the enclosing scope; Game::Run logs the averages every 120 frames
// to memlog.txt as "[zones]". Compiles to nothing otherwise.
#if defined(__3DS__) && defined(LADX_PROF_ZONES)
extern "C" unsigned long long svcGetSystemTick(void);
namespace plat { extern unsigned long long g_profZone[24]; extern unsigned g_profCount[24]; }
struct PlatProfZone {
    int z; unsigned long long t0;
    explicit PlatProfZone(int zone) : z(zone), t0(svcGetSystemTick()) {}
    ~PlatProfZone() { plat::g_profZone[z] += svcGetSystemTick() - t0; plat::g_profCount[z]++; }
};
#define PROFZ(n) PlatProfZone __pz##n(n)
#else
#define PROFZ(n) ((void)0)
#endif
