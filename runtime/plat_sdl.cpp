#include "plat.h"
#include "sfxpack.h"
#include <SDL.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <mutex>
#include <string>
#include <vector>

namespace plat {
bool tune(const char* key) {
    const char* e = std::getenv("LADXHD_TUNE");
    if (!e) return false;
    std::string w = std::string(" ") + e + " ";
    return w.find(std::string(" ") + key + " ") != std::string::npos;
}

struct Tex {
    SDL_Texture* sdl = nullptr;
    int w = 0;
    int h = 0;
    bool target = false;
    std::vector<uint8_t> rgba;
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
};

struct StreamBuffer {
    std::vector<int16_t> pcm;
    int frames = 0;
};

struct Stream {
    int rate = 44100;
    int channels = 2;
    float vol = 1.0f;
    bool playing = false;
    double pos = 0.0;
    std::deque<StreamBuffer> queue;
};

namespace {

constexpr int MIX_RATE = 44100;

bool g_inited = false;
SDL_Window* g_win = nullptr;
SDL_Renderer* g_ren = nullptr;
SDL_GameController* g_pad = nullptr;
SDL_JoystickID g_padId = -1;
SDL_AudioDeviceID g_audioDev = 0;

Tex* g_curTarget = nullptr;
Screen g_curScreen = Screen::Top;
SDL_Texture* g_topTex = nullptr;
SDL_Texture* g_botTex = nullptr;
SDL_Texture* g_compTex = nullptr;
Blend g_curBlend{Factor::One, Factor::InvSrcAlpha, Factor::One, Factor::InvSrcAlpha, Op::Add, Op::Add};
SDL_BlendMode g_curSdlBlend = SDL_BLENDMODE_BLEND;
bool g_curLinear = false;
bool g_isSoftware = false;

Input g_input{};
bool g_fingerDown = false;
SDL_FingerID g_fingerId = 0;
float g_fingerNormX = 0.0f;
float g_fingerNormY = 0.0f;
int64_t g_maxFrames = 0;
int64_t g_pumpCount = 0;
int64_t g_presentCount = 0;
const char* g_dumpBmpPath = nullptr;

std::mutex g_audioMtx;
std::vector<Sound*> g_sounds;
std::vector<Voice*> g_voices;
std::vector<Stream*> g_streams;
std::vector<float> g_mixBuf;

SDL_BlendFactor toSdlFactor(Factor f) {
    switch (f) {
        case Factor::Zero:        return SDL_BLENDFACTOR_ZERO;
        case Factor::One:         return SDL_BLENDFACTOR_ONE;
        case Factor::SrcColor:    return SDL_BLENDFACTOR_SRC_COLOR;
        case Factor::InvSrcColor: return SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR;
        case Factor::SrcAlpha:    return SDL_BLENDFACTOR_SRC_ALPHA;
        case Factor::InvSrcAlpha: return SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        case Factor::DstColor:    return SDL_BLENDFACTOR_DST_COLOR;
        case Factor::InvDstColor: return SDL_BLENDFACTOR_ONE_MINUS_DST_COLOR;
        case Factor::DstAlpha:    return SDL_BLENDFACTOR_DST_ALPHA;
        case Factor::InvDstAlpha: return SDL_BLENDFACTOR_ONE_MINUS_DST_ALPHA;
    }
    return SDL_BLENDFACTOR_ONE;
}

SDL_BlendOperation toSdlOp(Op op) {
    switch (op) {
        case Op::Add:    return SDL_BLENDOPERATION_ADD;
        case Op::Sub:    return SDL_BLENDOPERATION_SUBTRACT;
        case Op::RevSub: return SDL_BLENDOPERATION_REV_SUBTRACT;
        case Op::Min:    return SDL_BLENDOPERATION_MINIMUM;
        case Op::Max:    return SDL_BLENDOPERATION_MAXIMUM;
    }
    return SDL_BLENDOPERATION_ADD;
}

SDL_BlendMode fallbackBlendMode(const Blend& b) {
    if (b.srcC == Factor::One && b.dstC == Factor::Zero &&
        b.srcA == Factor::One && b.dstA == Factor::Zero &&
        b.opC == Op::Add && b.opA == Op::Add) {
        return SDL_BLENDMODE_NONE;
    }
    if (b.dstC == Factor::One && b.opC == Op::Add) {
        return SDL_BLENDMODE_ADD;
    }
    if (b.srcC == Factor::DstColor && b.dstC == Factor::Zero && b.opC == Op::Add) {
        return SDL_BLENDMODE_MOD;
    }
    return SDL_BLENDMODE_BLEND;
}

void applyCurrentBlend(SDL_Texture* tex) {
    if (tex) {
        if (SDL_SetTextureBlendMode(tex, g_curSdlBlend) != 0) {
            SDL_SetTextureBlendMode(tex, fallbackBlendMode(g_curBlend));
        }
    } else if (g_ren) {
        if (SDL_SetRenderDrawBlendMode(g_ren, g_curSdlBlend) != 0) {
            SDL_SetRenderDrawBlendMode(g_ren, fallbackBlendMode(g_curBlend));
        }
    }
}

inline void setKeyBit(Input& in, int xnaKey) {
    if (xnaKey > 0 && xnaKey < 256) {
        in.keys[xnaKey >> 6] |= (1ull << (xnaKey & 63));
    }
}

int scancodeToXnaKey(SDL_Scancode sc) {
    if (sc >= SDL_SCANCODE_A && sc <= SDL_SCANCODE_Z) {
        return 65 + (sc - SDL_SCANCODE_A);
    }
    if (sc >= SDL_SCANCODE_1 && sc <= SDL_SCANCODE_9) {
        return 49 + (sc - SDL_SCANCODE_1);
    }
    if (sc == SDL_SCANCODE_0) return 48;
    if (sc >= SDL_SCANCODE_F1 && sc <= SDL_SCANCODE_F12) {
        return 112 + (sc - SDL_SCANCODE_F1);
    }
    if (sc >= SDL_SCANCODE_KP_1 && sc <= SDL_SCANCODE_KP_9) {
        return 97 + (sc - SDL_SCANCODE_KP_1);
    }
    if (sc == SDL_SCANCODE_KP_0) return 96;

    switch (sc) {
        case SDL_SCANCODE_BACKSPACE:   return 8;
        case SDL_SCANCODE_TAB:         return 9;
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER:    return 13;
        case SDL_SCANCODE_PAUSE:       return 19;
        case SDL_SCANCODE_CAPSLOCK:    return 20;
        case SDL_SCANCODE_ESCAPE:      return 27;
        case SDL_SCANCODE_SPACE:       return 32;
        case SDL_SCANCODE_PAGEUP:      return 33;
        case SDL_SCANCODE_PAGEDOWN:    return 34;
        case SDL_SCANCODE_END:         return 35;
        case SDL_SCANCODE_HOME:        return 36;
        case SDL_SCANCODE_LEFT:        return 37;
        case SDL_SCANCODE_UP:          return 38;
        case SDL_SCANCODE_RIGHT:       return 39;
        case SDL_SCANCODE_DOWN:        return 40;
        case SDL_SCANCODE_INSERT:      return 45;
        case SDL_SCANCODE_DELETE:      return 46;
        case SDL_SCANCODE_KP_MULTIPLY: return 106;
        case SDL_SCANCODE_KP_PLUS:     return 107;
        case SDL_SCANCODE_KP_MINUS:    return 109;
        case SDL_SCANCODE_KP_PERIOD:   return 110;
        case SDL_SCANCODE_KP_DIVIDE:   return 111;
        case SDL_SCANCODE_LSHIFT:      return 160;
        case SDL_SCANCODE_RSHIFT:      return 161;
        case SDL_SCANCODE_LCTRL:       return 162;
        case SDL_SCANCODE_RCTRL:       return 163;
        case SDL_SCANCODE_LALT:        return 164;
        case SDL_SCANCODE_RALT:        return 165;
        case SDL_SCANCODE_SEMICOLON:   return 186;
        case SDL_SCANCODE_EQUALS:      return 187;
        case SDL_SCANCODE_COMMA:       return 188;
        case SDL_SCANCODE_MINUS:       return 189;
        case SDL_SCANCODE_PERIOD:      return 190;
        case SDL_SCANCODE_SLASH:       return 191;
        case SDL_SCANCODE_GRAVE:       return 192;
        default:                       return 0;
    }
}

void openFirstController() {
    if (g_pad) return;
    int n = SDL_NumJoysticks();
    for (int i = 0; i < n; ++i) {
        if (SDL_IsGameController(i)) {
            g_pad = SDL_GameControllerOpen(i);
            if (g_pad) {
                g_padId = SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(g_pad));
                break;
            }
        }
    }
}

float normAxis(Sint16 v) {
    if (v < 0) return std::max(-1.0f, (float)v / 32768.0f);
    return std::min(1.0f, (float)v / 32767.0f);
}

void SDLCALL audioCallback(void*, Uint8* stream, int len) {
    int outFrames = len / (2 * (int)sizeof(int16_t));
    auto* out = reinterpret_cast<int16_t*>(stream);
    if (outFrames <= 0) {
        std::memset(stream, 0, (size_t)len);
        return;
    }

    std::vector<Voice*> toDelete;
    {
        std::lock_guard<std::mutex> lock(g_audioMtx);
        g_mixBuf.assign((size_t)outFrames * 2, 0.0f);

        for (size_t vi = 0; vi < g_voices.size();) {
            Voice* v = g_voices[vi];
            Sound* s = v->sound;
            if (!s || s->frames <= 0 || (s->channels != 1 && s->channels != 2)) {
                v->playing = false;
            }

            if (v->playing && !v->paused) {
                float p = std::clamp(v->pan, -1.0f, 1.0f);
                float vol = std::max(0.0f, v->vol);
                float leftGain = vol * (p <= 0.0f ? 1.0f : 1.0f - p);
                float rightGain = vol * (p >= 0.0f ? 1.0f : 1.0f + p);
                double pitchScale = std::pow(2.0, std::clamp((double)v->pitch, -1.0, 1.0));
                double step = ((double)s->rate / (double)MIX_RATE) * pitchScale;

                int lStart = (s->loopLen > 0 && s->loopStart >= 0 && s->loopStart < s->frames) ? s->loopStart : 0;
                int lEnd = (s->loopLen > 0 && lStart + s->loopLen <= s->frames) ? (lStart + s->loopLen) : s->frames;

                for (int i = 0; i < outFrames; ++i) {
                    if (v->loop && lEnd > lStart) {
                        if (v->pos >= lEnd) {
                            v->pos = lStart + std::fmod(v->pos - lStart, (double)(lEnd - lStart));
                        }
                    } else if (v->pos >= s->frames) {
                        v->playing = false;
                        break;
                    }

                    int idx0 = (int)v->pos;
                    if (idx0 < 0) idx0 = 0;
                    if (idx0 >= s->frames) idx0 = s->frames - 1;
                    int idx1 = idx0 + 1;
                    if (v->loop && lEnd > lStart && idx1 >= lEnd) {
                        idx1 = lStart;
                    } else if (idx1 >= s->frames) {
                        idx1 = idx0;
                    }
                    float frac = (float)(v->pos - (double)idx0);

                    if (s->channels == 1) {
                        float s0, s1;
                        if (s->encoded) {
                            // Packed sound: decode in place, a frame (14 samples) at a time.
                            // idx1 < idx0 only when the loop wraps back to its first sample.
                            s0 = (float)v->dec.at(s->enc, idx0);
                            s1 = (idx1 == idx0) ? s0 : (idx1 < idx0 ? (float)s->enc.loopSample : (float)v->dec.at(s->enc, idx1));
                        } else {
                            s0 = (float)s->pcm[(size_t)idx0];
                            s1 = (float)s->pcm[(size_t)idx1];
                        }
                        float sample = s0 * (1.0f - frac) + s1 * frac;
                        g_mixBuf[(size_t)i * 2 + 0] += sample * leftGain;
                        g_mixBuf[(size_t)i * 2 + 1] += sample * rightGain;
                    } else {
                        float l = (float)s->pcm[(size_t)idx0 * 2 + 0] * (1.0f - frac) + (float)s->pcm[(size_t)idx1 * 2 + 0] * frac;
                        float r = (float)s->pcm[(size_t)idx0 * 2 + 1] * (1.0f - frac) + (float)s->pcm[(size_t)idx1 * 2 + 1] * frac;
                        g_mixBuf[(size_t)i * 2 + 0] += l * leftGain;
                        g_mixBuf[(size_t)i * 2 + 1] += r * rightGain;
                    }

                    v->pos += step;
                }
            }

            if (!v->playing && v->released) {
                toDelete.push_back(v);
                g_voices[vi] = g_voices.back();
                g_voices.pop_back();
            } else {
                ++vi;
            }
        }

        for (Stream* st : g_streams) {
            if (!st->playing || st->queue.empty() || st->rate <= 0) continue;
            double step = (double)st->rate / (double)MIX_RATE;
            float vol = std::max(0.0f, st->vol);

            for (int i = 0; i < outFrames; ++i) {
                while (!st->queue.empty() && st->pos >= (double)st->queue.front().frames) {
                    st->pos -= (double)st->queue.front().frames;
                    st->queue.pop_front();
                }
                if (st->queue.empty()) break;

                const StreamBuffer& cur = st->queue.front();
                if (cur.frames <= 0) {
                    st->queue.pop_front();
                    st->pos = 0.0;
                    continue;
                }

                int idx0 = (int)st->pos;
                if (idx0 < 0) idx0 = 0;
                if (idx0 >= cur.frames) idx0 = cur.frames - 1;
                float frac = (float)(st->pos - (double)idx0);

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
                    float sample = (float)cur.pcm[idx0] * (1.0f - frac) + (float)nextBuf->pcm[idx1] * frac;
                    g_mixBuf[(size_t)i * 2 + 0] += sample * vol;
                    g_mixBuf[(size_t)i * 2 + 1] += sample * vol;
                } else {
                    float l = (float)cur.pcm[(size_t)idx0 * 2 + 0] * (1.0f - frac) + (float)nextBuf->pcm[(size_t)idx1 * 2 + 0] * frac;
                    float r = (float)cur.pcm[(size_t)idx0 * 2 + 1] * (1.0f - frac) + (float)nextBuf->pcm[(size_t)idx1 * 2 + 1] * frac;
                    g_mixBuf[(size_t)i * 2 + 0] += l * vol;
                    g_mixBuf[(size_t)i * 2 + 1] += r * vol;
                }

                st->pos += step;
            }
        }

        for (int i = 0; i < outFrames * 2; ++i) {
            long sample = std::lrintf(g_mixBuf[(size_t)i]);
            if (sample < -32768) sample = -32768;
            if (sample > 32767) sample = 32767;
            out[i] = static_cast<int16_t>(sample);
        }
    }

    for (Voice* v : toDelete) {
        delete v;
    }
}

SDL_Texture* activeScreenTex() {
    return (g_curScreen == Screen::Top) ? g_topTex : g_botTex;
}

SDL_Texture* desiredRenderTarget() {
    return g_curTarget ? g_curTarget->sdl : activeScreenTex();
}

void computeLayout(int winW, int winH, SDL_Rect& topDst, SDL_Rect& botDst) {
    if (winW <= 0 || winH <= 0) {
        topDst = {0, 0, 0, 0};
        botDst = {0, 0, 0, 0};
        return;
    }
    float scale = std::min(static_cast<float>(winW) / 400.0f, static_cast<float>(winH) / 480.0f);
    float ox = (static_cast<float>(winW) - 400.0f * scale) * 0.5f;
    float oy = (static_cast<float>(winH) - 480.0f * scale) * 0.5f;

    int topX = static_cast<int>(std::lround(ox));
    int topY = static_cast<int>(std::lround(oy));
    int topRight = static_cast<int>(std::lround(ox + 400.0f * scale));
    int midY = static_cast<int>(std::lround(oy + 240.0f * scale));
    int botLeft = static_cast<int>(std::lround(ox + 40.0f * scale));
    int botRight = static_cast<int>(std::lround(ox + 360.0f * scale));
    int botBottom = static_cast<int>(std::lround(oy + 480.0f * scale));

    topDst = {topX, topY, std::max(0, topRight - topX), std::max(0, midY - topY)};
    botDst = {botLeft, midY, std::max(0, botRight - botLeft), std::max(0, botBottom - midY)};
}

bool mapToBottom(float px, float py, const SDL_Rect& botDst, int& outX, int& outY) {
    if (botDst.w <= 0 || botDst.h <= 0) return false;
    if (px < static_cast<float>(botDst.x) || px >= static_cast<float>(botDst.x + botDst.w) ||
        py < static_cast<float>(botDst.y) || py >= static_cast<float>(botDst.y + botDst.h)) {
        return false;
    }
    int tx = static_cast<int>(((px - static_cast<float>(botDst.x)) * 320.0f) / static_cast<float>(botDst.w));
    int ty = static_cast<int>(((py - static_cast<float>(botDst.y)) * 240.0f) / static_cast<float>(botDst.h));
    outX = std::clamp(tx, 0, 319);
    outY = std::clamp(ty, 0, 239);
    return true;
}

void dumpBackbufferBmp(const char* path) {
    if (!g_ren || !path || !*path) return;
    if (!g_compTex) {
        g_compTex = SDL_CreateTexture(
            g_ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 400, 480);
    }
    if (!g_compTex) return;

    SDL_Texture* prevTarget = SDL_GetRenderTarget(g_ren);
    SDL_SetRenderTarget(g_ren, g_compTex);
    SDL_RenderSetClipRect(g_ren, nullptr);
    SDL_SetRenderDrawBlendMode(g_ren, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(g_ren, 18, 20, 26, 255);
    SDL_RenderClear(g_ren);

    if (g_topTex) {
        SDL_Rect topDst{0, 0, 400, 240};
        SDL_SetTextureBlendMode(g_topTex, SDL_BLENDMODE_NONE);
        SDL_RenderCopy(g_ren, g_topTex, nullptr, &topDst);
    }
    if (g_botTex) {
        SDL_Rect botDst{40, 240, 320, 240};
        SDL_SetTextureBlendMode(g_botTex, SDL_BLENDMODE_NONE);
        SDL_RenderCopy(g_ren, g_botTex, nullptr, &botDst);
    }

    SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormat(0, 400, 480, 32, SDL_PIXELFORMAT_RGBA32);
    if (surf) {
        if (SDL_RenderReadPixels(g_ren, nullptr, SDL_PIXELFORMAT_RGBA32, surf->pixels, surf->pitch) == 0) {
            SDL_SaveBMP(surf, path);
        }
        SDL_FreeSurface(surf);
    }

    SDL_SetRenderTarget(g_ren, prevTarget);
}

} // namespace

bool init(int w, int h) {
    (void)w;
    (void)h;
    if (g_inited) return true;

    if (const char* mf = std::getenv("LADXHD_MAX_FRAMES")) {
        if (*mf) g_maxFrames = std::strtoll(mf, nullptr, 10);
    }
    if (const char* db = std::getenv("LADXHD_DUMP_BMP")) {
        if (*db) g_dumpBmpPath = db;
    }
    g_pumpCount = 0;
    g_presentCount = 0;
    g_fingerDown = false;
    g_fingerId = 0;
    g_fingerNormX = 0.0f;
    g_fingerNormY = 0.0f;
    g_curScreen = Screen::Top;
    g_curTarget = nullptr;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    int winW = 800;
    int winH = 960;
    if (const char* ws = std::getenv("LADXHD_WINDOW_SCALE"); ws && *ws) {
        char* end = nullptr;
        double scale = std::strtod(ws, &end);
        if (end != ws && scale > 0.0) {
            winW = std::max(1, static_cast<int>(std::lround(400.0 * scale)));
            winH = std::max(1, static_cast<int>(std::lround(480.0 * scale)));
        }
    }

    g_win = SDL_CreateWindow("Link's Awakening DS HD",
                             SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                             winW, winH,
                             SDL_WINDOW_RESIZABLE);
    if (!g_win) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }

    g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE | SDL_RENDERER_PRESENTVSYNC);
    if (!g_ren) {
        g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE);
    }
    if (!g_ren) {
        g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_SOFTWARE | SDL_RENDERER_TARGETTEXTURE);
    }
    if (!g_ren) {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(g_win);
        g_win = nullptr;
        SDL_Quit();
        return false;
    }

    SDL_RendererInfo rinfo{};
    if (SDL_GetRendererInfo(g_ren, &rinfo) == 0) {
        g_isSoftware = (rinfo.flags & SDL_RENDERER_SOFTWARE) != 0;
    } else {
        g_isSoftware = false;
    }

    g_topTex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 400, 240);
    g_botTex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 320, 240);
    if (!g_topTex || !g_botTex) {
        std::fprintf(stderr, "SDL_CreateTexture for dual screens failed: %s\n", SDL_GetError());
        if (g_topTex) { SDL_DestroyTexture(g_topTex); g_topTex = nullptr; }
        if (g_botTex) { SDL_DestroyTexture(g_botTex); g_botTex = nullptr; }
        SDL_DestroyRenderer(g_ren);
        g_ren = nullptr;
        SDL_DestroyWindow(g_win);
        g_win = nullptr;
        SDL_Quit();
        return false;
    }

    SDL_SetTextureBlendMode(g_topTex, SDL_BLENDMODE_NONE);
    SDL_SetTextureBlendMode(g_botTex, SDL_BLENDMODE_NONE);

    SDL_SetRenderTarget(g_ren, g_topTex);
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
    SDL_RenderClear(g_ren);

    SDL_SetRenderTarget(g_ren, g_botTex);
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
    SDL_RenderClear(g_ren);

    SDL_SetRenderTarget(g_ren, g_topTex);

    if (g_isSoftware) {
        g_curSdlBlend = SDL_BLENDMODE_BLEND;
    } else {
        g_curSdlBlend = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD);
    }

    openFirstController();

    SDL_AudioSpec want{}, have{};
    want.freq = MIX_RATE;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 1024;
    want.callback = audioCallback;
    g_audioDev = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (g_audioDev != 0) {
        SDL_PauseAudioDevice(g_audioDev, 0);
    } else {
        std::fprintf(stderr, "Warning: SDL_OpenAudioDevice failed: %s\n", SDL_GetError());
    }

    g_inited = true;
    return true;
}

void shutdown() {
    if (!g_inited) return;
    g_inited = false;

    if (g_audioDev != 0) {
        SDL_CloseAudioDevice(g_audioDev);
        g_audioDev = 0;
    }

    {
        std::lock_guard<std::mutex> lock(g_audioMtx);
        for (Voice* v : g_voices) delete v;
        g_voices.clear();
        for (Stream* s : g_streams) delete s;
        g_streams.clear();
        for (Sound* s : g_sounds) delete s;
        g_sounds.clear();
    }

    if (g_pad) {
        SDL_GameControllerClose(g_pad);
        g_pad = nullptr;
        g_padId = -1;
    }
    if (g_compTex) {
        SDL_DestroyTexture(g_compTex);
        g_compTex = nullptr;
    }
    if (g_botTex) {
        SDL_DestroyTexture(g_botTex);
        g_botTex = nullptr;
    }
    if (g_topTex) {
        SDL_DestroyTexture(g_topTex);
        g_topTex = nullptr;
    }
    if (g_ren) {
        SDL_DestroyRenderer(g_ren);
        g_ren = nullptr;
    }
    if (g_win) {
        SDL_DestroyWindow(g_win);
        g_win = nullptr;
    }
    g_curTarget = nullptr;
    g_curScreen = Screen::Top;
    g_fingerDown = false;
    SDL_Quit();
}

bool pump() {
    if (!g_inited) return false;

    ++g_pumpCount;
    if (g_maxFrames > 0 && g_pumpCount > g_maxFrames) {
        return false;
    }

    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
            case SDL_QUIT:
                return false;
            case SDL_MOUSEWHEEL:
                g_input.wheel += ev.wheel.y * 120;
                break;
            case SDL_FINGERDOWN:
                if (!g_fingerDown) {
                    g_fingerDown = true;
                    g_fingerId = ev.tfinger.fingerId;
                    g_fingerNormX = ev.tfinger.x;
                    g_fingerNormY = ev.tfinger.y;
                }
                break;
            case SDL_FINGERMOTION:
                if (g_fingerDown && ev.tfinger.fingerId == g_fingerId) {
                    g_fingerNormX = ev.tfinger.x;
                    g_fingerNormY = ev.tfinger.y;
                }
                break;
            case SDL_FINGERUP:
                if (g_fingerDown && ev.tfinger.fingerId == g_fingerId) {
                    g_fingerDown = false;
                }
                break;
            case SDL_CONTROLLERDEVICEADDED:
                if (!g_pad && SDL_IsGameController(ev.cdevice.which)) {
                    g_pad = SDL_GameControllerOpen(ev.cdevice.which);
                    if (g_pad) {
                        g_padId = SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(g_pad));
                    }
                }
                break;
            case SDL_CONTROLLERDEVICEREMOVED:
                if (g_pad && ev.cdevice.which == g_padId) {
                    SDL_GameControllerClose(g_pad);
                    g_pad = nullptr;
                    g_padId = -1;
                    openFirstController();
                }
                break;
            default:
                break;
        }
    }

    std::memset(g_input.keys, 0, sizeof(g_input.keys));
    int numKeys = 0;
    const Uint8* kb = SDL_GetKeyboardState(&numKeys);
    if (kb) {
        for (int sc = 0; sc < numKeys; ++sc) {
            if (kb[sc]) {
                int xk = scancodeToXnaKey(static_cast<SDL_Scancode>(sc));
                if (xk) setKeyBit(g_input, xk);
            }
        }
    }

    // Host test hook: LADXHD_TEST_KEYS="f0-f1:k+k;..." holds XNA key codes
    // (37..40 = arrows) during frames [f0, f1], counted from the first pump.
    {
        struct KeyEv { int f0, f1; std::vector<int> keys; };
        static std::vector<KeyEv> s_ev;
        static bool s_parsed = false;
        static int s_frame = 0;
        if (!s_parsed) {
            s_parsed = true;
            if (const char* e = std::getenv("LADXHD_TEST_KEYS")) {
                std::string all(e);
                size_t pos = 0;
                while (pos < all.size()) {
                    size_t end = all.find(';', pos);
                    if (end == std::string::npos) end = all.size();
                    std::string ev = all.substr(pos, end - pos);
                    KeyEv k{0, 0, {}};
                    size_t colon = ev.find(':');
                    if (colon != std::string::npos && std::sscanf(ev.c_str(), "%d-%d", &k.f0, &k.f1) == 2) {
                        size_t kp = colon + 1;
                        while (kp < ev.size()) { k.keys.push_back(std::atoi(ev.c_str() + kp)); kp = ev.find('+', kp); if (kp == std::string::npos) break; ++kp; }
                        s_ev.push_back(k);
                    }
                    pos = end + 1;
                }
            }
        }
        ++s_frame;
        if (s_frame % 100 == 0 && std::getenv("LADXHD_TEST_DIR")) std::fprintf(stderr, "[pump] %d\n", s_frame);
        for (auto& k : s_ev)
            if (s_frame >= k.f0 && s_frame <= k.f1)
                for (int xk : k.keys) if (xk > 0 && xk < 256) setKeyBit(g_input, xk);
    }

    int mx = 0, my = 0;
    Uint32 mb = SDL_GetMouseState(&mx, &my);
    g_input.mouseX = mx;
    g_input.mouseY = my;
    g_input.mouseL = (mb & SDL_BUTTON(SDL_BUTTON_LEFT)) != 0;
    g_input.mouseM = (mb & SDL_BUTTON(SDL_BUTTON_MIDDLE)) != 0;
    g_input.mouseR = (mb & SDL_BUTTON(SDL_BUTTON_RIGHT)) != 0;

    int winW = 0, winH = 0;
    if (g_win) SDL_GetWindowSize(g_win, &winW, &winH);
    SDL_Rect topDst{}, botDst{};
    computeLayout(winW, winH, topDst, botDst);

    g_input.touchDown = false;
    int tx = 0, ty = 0;
    if (g_fingerDown && mapToBottom(g_fingerNormX * static_cast<float>(winW), g_fingerNormY * static_cast<float>(winH), botDst, tx, ty)) {
        g_input.touchDown = true;
        g_input.touchX = tx;
        g_input.touchY = ty;
    } else if (g_input.mouseL && mapToBottom(static_cast<float>(mx), static_cast<float>(my), botDst, tx, ty)) {
        g_input.touchDown = true;
        g_input.touchX = tx;
        g_input.touchY = ty;
    }

    g_input.pad = 0;
    g_input.lx = g_input.ly = g_input.rx = g_input.ry = g_input.lt = g_input.rt = 0.0f;
    g_input.padConnected = (g_pad != nullptr && SDL_GameControllerGetAttached(g_pad) == SDL_TRUE);
    if (g_input.padConnected) {
        auto btn = [&](SDL_GameControllerButton b, uint32_t xnaBit) {
            if (SDL_GameControllerGetButton(g_pad, b)) g_input.pad |= xnaBit;
        };
        btn(SDL_CONTROLLER_BUTTON_DPAD_UP,       1u);
        btn(SDL_CONTROLLER_BUTTON_DPAD_DOWN,     2u);
        btn(SDL_CONTROLLER_BUTTON_DPAD_LEFT,     4u);
        btn(SDL_CONTROLLER_BUTTON_DPAD_RIGHT,    8u);
        btn(SDL_CONTROLLER_BUTTON_START,         16u);
        btn(SDL_CONTROLLER_BUTTON_BACK,          32u);
        btn(SDL_CONTROLLER_BUTTON_LEFTSTICK,     64u);
        btn(SDL_CONTROLLER_BUTTON_RIGHTSTICK,    128u);
        btn(SDL_CONTROLLER_BUTTON_LEFTSHOULDER,  256u);
        btn(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, 512u);
        btn(SDL_CONTROLLER_BUTTON_GUIDE,         2048u);
        btn(SDL_CONTROLLER_BUTTON_A,             4096u);
        btn(SDL_CONTROLLER_BUTTON_B,             8192u);
        btn(SDL_CONTROLLER_BUTTON_X,             16384u);
        btn(SDL_CONTROLLER_BUTTON_Y,             32768u);

        g_input.lx =  normAxis(SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_LEFTX));
        g_input.ly = -normAxis(SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_LEFTY));
        g_input.rx =  normAxis(SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_RIGHTX));
        g_input.ry = -normAxis(SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_RIGHTY));
        g_input.lt = std::clamp((float)SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) / 32767.0f, 0.0f, 1.0f);
        g_input.rt = std::clamp((float)SDL_GameControllerGetAxis(g_pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) / 32767.0f, 0.0f, 1.0f);

        if (g_input.lx < -0.5f) g_input.pad |= 2097152u;     // LeftThumbstickLeft
        if (g_input.lx >  0.5f) g_input.pad |= 1073741824u;  // LeftThumbstickRight
        if (g_input.ly >  0.5f) g_input.pad |= 268435456u;   // LeftThumbstickUp
        if (g_input.ly < -0.5f) g_input.pad |= 536870912u;   // LeftThumbstickDown
        if (g_input.rx < -0.5f) g_input.pad |= 134217728u;   // RightThumbstickLeft
        if (g_input.rx >  0.5f) g_input.pad |= 67108864u;    // RightThumbstickRight
        if (g_input.ry >  0.5f) g_input.pad |= 16777216u;    // RightThumbstickUp
        if (g_input.ry < -0.5f) g_input.pad |= 33554432u;    // RightThumbstickDown
        if (g_input.lt >  0.5f) g_input.pad |= 8388608u;     // LeftTrigger
        if (g_input.rt >  0.5f) g_input.pad |= 4194304u;     // RightTrigger
    }

    return true;
}

void present() {
    if (!g_ren) return;
    ++g_presentCount;

    SDL_SetRenderTarget(g_ren, nullptr);
    SDL_RenderSetClipRect(g_ren, nullptr);
    SDL_SetRenderDrawBlendMode(g_ren, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(g_ren, 18, 20, 26, 255);
    SDL_RenderClear(g_ren);

    int outW = 0, outH = 0;
    SDL_GetRendererOutputSize(g_ren, &outW, &outH);
    SDL_Rect topDst{}, botDst{};
    computeLayout(outW, outH, topDst, botDst);

    if (g_topTex && topDst.w > 0 && topDst.h > 0) {
        SDL_SetTextureBlendMode(g_topTex, SDL_BLENDMODE_NONE);
        SDL_RenderCopy(g_ren, g_topTex, nullptr, &topDst);
    }
    if (g_botTex && botDst.w > 0 && botDst.h > 0) {
        SDL_SetTextureBlendMode(g_botTex, SDL_BLENDMODE_NONE);
        SDL_RenderCopy(g_ren, g_botTex, nullptr, &botDst);
    }

    if (g_dumpBmpPath && *g_dumpBmpPath) {
        bool shouldDump = (g_maxFrames > 0 && g_pumpCount >= g_maxFrames) ||
                          (g_presentCount == 1) ||
                          (g_maxFrames == 0 && (g_presentCount % 60) == 0);
        if (shouldDump) {
            dumpBackbufferBmp(g_dumpBmpPath);
        }
    }

    SDL_RenderPresent(g_ren);
    SDL_SetRenderTarget(g_ren, desiredRenderTarget());
}

int64_t ticks100ns() {
    using ticks_t = std::chrono::duration<int64_t, std::ratio<1, 10000000>>;
    return std::chrono::duration_cast<ticks_t>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

void sleepMs(int ms) {
    if (ms > 0) SDL_Delay(static_cast<Uint32>(ms));
}

void screenSize(int& w, int& h) {
    screenSize(g_curScreen, w, h);
}

void setScreen(Screen s) {
    g_curScreen = s;
    if (g_curTarget == nullptr && g_ren) {
        SDL_SetRenderTarget(g_ren, activeScreenTex());
        SDL_RenderSetClipRect(g_ren, nullptr);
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

Tex* texCreate(int w, int h, bool target) {
    if (!g_ren || w <= 0 || h <= 0) return nullptr;
    SDL_Texture* sdl = SDL_CreateTexture(
        g_ren, SDL_PIXELFORMAT_RGBA32,
        target ? SDL_TEXTUREACCESS_TARGET : SDL_TEXTUREACCESS_STREAMING,
        w, h);
    if (!sdl) return nullptr;
    SDL_SetTextureBlendMode(sdl, SDL_BLENDMODE_BLEND);

    auto* t = new Tex();
    t->sdl = sdl;
    t->w = w;
    t->h = h;
    t->target = target;
    if (!target) {
        t->rgba.assign((size_t)w * (size_t)h * 4, 0);
    }
    return t;
}

void texDestroy(Tex* t) {
    if (!t) return;
    if (g_curTarget == t) {
        g_curTarget = nullptr;
        if (g_ren) SDL_SetRenderTarget(g_ren, activeScreenTex());
    }
    if (t->sdl) SDL_DestroyTexture(t->sdl);
    delete t;
}

void texUpload(Tex* t, int x, int y, int w, int h, const uint8_t* rgba) {
    if (!t || !t->sdl || !rgba || w <= 0 || h <= 0) return;

    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(t->w, x + w);
    int y1 = std::min(t->h, y + h);
    if (x0 >= x1 || y0 >= y1) return;

    int cw = x1 - x0;
    int ch = y1 - y0;
    int srcPitch = w * 4;
    const uint8_t* srcPtr = rgba + ((size_t)(y0 - y) * (size_t)w + (size_t)(x0 - x)) * 4;

    SDL_Rect r{x0, y0, cw, ch};
    SDL_UpdateTexture(t->sdl, &r, srcPtr, srcPitch);

    if (!t->target && !t->rgba.empty()) {
        for (int row = 0; row < ch; ++row) {
            uint8_t* dst = t->rgba.data() + ((size_t)(y0 + row) * (size_t)t->w + (size_t)x0) * 4;
            const uint8_t* src = srcPtr + (size_t)row * (size_t)srcPitch;
            std::memcpy(dst, src, (size_t)cw * 4);
        }
    }
}

void texDownload(Tex* t, int x, int y, int w, int h, uint8_t* rgba) {
    if (!t || !rgba || w <= 0 || h <= 0) return;

    int x0 = std::max(0, x);
    int y0 = std::max(0, y);
    int x1 = std::min(t->w, x + w);
    int y1 = std::min(t->h, y + h);
    if (x0 >= x1 || y0 >= y1) return;

    int cw = x1 - x0;
    int ch = y1 - y0;
    int dstPitch = w * 4;
    uint8_t* dstPtr = rgba + ((size_t)(y0 - y) * (size_t)w + (size_t)(x0 - x)) * 4;

    if (t->target && t->sdl && g_ren) {
        SDL_Texture* prev = SDL_GetRenderTarget(g_ren);
        SDL_SetRenderTarget(g_ren, t->sdl);
        SDL_Rect r{x0, y0, cw, ch};
        SDL_RenderReadPixels(g_ren, &r, SDL_PIXELFORMAT_RGBA32, dstPtr, dstPitch);
        SDL_SetRenderTarget(g_ren, prev);
    } else if (!t->rgba.empty()) {
        for (int row = 0; row < ch; ++row) {
            const uint8_t* src = t->rgba.data() + ((size_t)(y0 + row) * (size_t)t->w + (size_t)x0) * 4;
            uint8_t* dst = dstPtr + (size_t)row * (size_t)dstPitch;
            std::memcpy(dst, src, (size_t)cw * 4);
        }
    }
}

void texSize(Tex* t, int& w, int& h) {
    if (!t) {
        w = h = 0;
        return;
    }
    w = t->w;
    h = t->h;
}

// The host keeps plain RGBA8 SDL textures: no native PICA storage to expose,
// so pre-converted texels are decoded and sent through texUpload instead.
bool texLockRaw(Tex*, TexRaw&) { return false; }
Tex* texCreateFmt(int w, int h, RawFormat) { return texCreate(w, h, false); }
bool texSetFormat(Tex*, RawFormat) { return false; }
RawFormat texFormat(Tex*) { return RawFormat::None; }
void texUnlockRaw(Tex*) {}

void setTarget(Tex* t) {
    g_curTarget = t;
    if (g_ren) {
        SDL_SetRenderTarget(g_ren, desiredRenderTarget());
    }
}

void clear(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (!g_ren) return;
    SDL_SetRenderDrawColor(g_ren, r, g, b, a);
    SDL_RenderClear(g_ren);
}

void setBlend(const Blend& b) {
    g_curBlend = b;
    if (g_isSoftware) {
        g_curSdlBlend = fallbackBlendMode(b);
        return;
    }
    if (b.srcC == Factor::One && b.dstC == Factor::Zero &&
        b.srcA == Factor::One && b.dstA == Factor::Zero &&
        b.opC == Op::Add && b.opA == Op::Add) {
        g_curSdlBlend = SDL_BLENDMODE_NONE;
        return;
    }
    g_curSdlBlend = SDL_ComposeCustomBlendMode(
        toSdlFactor(b.srcC), toSdlFactor(b.dstC), toSdlOp(b.opC),
        toSdlFactor(b.srcA), toSdlFactor(b.dstA), toSdlOp(b.opA));
}

void setSampler(bool linear, bool wrap) {
    (void)wrap;
    g_curLinear = linear;
}
void setColorMode(int) {}

void setScissor(bool on, int x, int y, int w, int h) {
    if (!g_ren) return;
    if (on) {
        SDL_Rect r{x, y, std::max(0, w), std::max(0, h)};
        SDL_RenderSetClipRect(g_ren, &r);
    } else {
        SDL_RenderSetClipRect(g_ren, nullptr);
    }
}

void drawTris(Tex* t, const Vtx* v, int nv, const uint16_t* idx, int ni) {
    if (!g_ren || !v || nv <= 0 || !idx || ni <= 0) return;

    SDL_Texture* tex = (t && t->sdl) ? t->sdl : nullptr;
    applyCurrentBlend(tex);

    if (tex) {
        SDL_SetTextureScaleMode(tex, g_curLinear ? SDL_ScaleModeLinear : SDL_ScaleModeNearest);
        static thread_local std::vector<float> uvBuf;
        uvBuf.resize((size_t)nv * 2);
        float invW = t->w > 0 ? 1.0f / (float)t->w : 0.0f;
        float invH = t->h > 0 ? 1.0f / (float)t->h : 0.0f;
        for (int i = 0; i < nv; ++i) {
            uvBuf[(size_t)i * 2 + 0] = v[i].u * invW;
            uvBuf[(size_t)i * 2 + 1] = v[i].v * invH;
        }
        SDL_RenderGeometryRaw(
            g_ren, tex,
            &v[0].x, (int)sizeof(Vtx),
            reinterpret_cast<const SDL_Color*>(&v[0].r), (int)sizeof(Vtx),
            uvBuf.data(), (int)(2 * sizeof(float)),
            nv, idx, ni, (int)sizeof(uint16_t));
    } else {
        SDL_RenderGeometryRaw(
            g_ren, nullptr,
            &v[0].x, (int)sizeof(Vtx),
            reinterpret_cast<const SDL_Color*>(&v[0].r), (int)sizeof(Vtx),
            &v[0].u, (int)sizeof(Vtx),
            nv, idx, ni, (int)sizeof(uint16_t));
    }
}

void drawQuads(Tex* t, const Vtx* v, int nq) {
    static std::vector<uint16_t> idx;
    constexpr int kMaxQuads = 16384;   // 16-bit indices
    while (nq > 0) {
        int n = nq < kMaxQuads ? nq : kMaxQuads;
        if ((int)idx.size() < n * 6) {
            size_t q = idx.size() / 6;
            idx.resize((size_t)n * 6);
            for (; q < (size_t)n; ++q) {
                uint16_t b = (uint16_t)(q * 4);
                uint16_t* d = &idx[q * 6];
                d[0] = b; d[1] = b + 1; d[2] = b + 2; d[3] = b + 2; d[4] = b + 1; d[5] = b + 3;
            }
        }
        drawTris(t, v, n * 4, idx.data(), n * 6);
        v += n * 4;
        nq -= n;
    }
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

    std::lock_guard<std::mutex> lock(g_audioMtx);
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

    std::lock_guard<std::mutex> lock(g_audioMtx);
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

    std::lock_guard<std::mutex> lock(g_audioMtx);
    g_voices.push_back(v);
    return v;
}

void voiceStop(Voice* v) {
    if (!v) return;
    std::lock_guard<std::mutex> lock(g_audioMtx);
    v->playing = false;
    v->paused = false;
    v->pos = 0.0;
}

void voicePause(Voice* v, bool paused) {
    if (!v) return;
    std::lock_guard<std::mutex> lock(g_audioMtx);
    v->paused = paused;
}

void voiceSet(Voice* v, float vol, float pitch, float pan) {
    if (!v) return;
    std::lock_guard<std::mutex> lock(g_audioMtx);
    v->vol = vol;
    v->pitch = pitch;
    v->pan = pan;
}

bool voicePlaying(Voice* v) {
    if (!v) return false;
    std::lock_guard<std::mutex> lock(g_audioMtx);
    return v->playing;
}

void voiceRelease(Voice* v) {
    if (!v) return;
    bool delNow = false;
    {
        std::lock_guard<std::mutex> lock(g_audioMtx);
        v->released = true;
        if (!v->playing) {
            auto it = std::find(g_voices.begin(), g_voices.end(), v);
            if (it != g_voices.end()) {
                *it = g_voices.back();
                g_voices.pop_back();
            }
            delNow = true;
        }
    }
    if (delNow) delete v;
}

Stream* streamCreate(int rate, int channels) {
    if (rate <= 0 || (channels != 1 && channels != 2)) return nullptr;
    auto* st = new Stream();
    st->rate = rate;
    st->channels = channels;

    std::lock_guard<std::mutex> lock(g_audioMtx);
    g_streams.push_back(st);
    return st;
}

void streamSubmit(Stream* s, const int16_t* pcm, int frames) {
    if (!s || !pcm || frames <= 0) return;
    StreamBuffer buf;
    buf.frames = frames;
    buf.pcm.assign(pcm, pcm + (size_t)frames * (size_t)s->channels);

    std::lock_guard<std::mutex> lock(g_audioMtx);
    s->queue.push_back(std::move(buf));
}

int streamPending(Stream* s) {
    if (!s) return 0;
    std::lock_guard<std::mutex> lock(g_audioMtx);
    return (int)s->queue.size();
}

void streamPlay(Stream* s, bool play) {
    if (!s) return;
    std::lock_guard<std::mutex> lock(g_audioMtx);
    s->playing = play;
}

void streamVolume(Stream* s, float v) {
    if (!s) return;
    std::lock_guard<std::mutex> lock(g_audioMtx);
    s->vol = v;
}

void streamClear(Stream* s) {
    if (!s) return;
    std::lock_guard<std::mutex> lock(g_audioMtx);
    s->queue.clear();
    s->pos = 0.0;
}

void streamDestroy(Stream* s) {
    if (!s) return;
    {
        std::lock_guard<std::mutex> lock(g_audioMtx);
        auto it = std::find(g_streams.begin(), g_streams.end(), s);
        if (it != g_streams.end()) {
            *it = g_streams.back();
            g_streams.pop_back();
        }
    }
    delete s;
}

const char* dataRoot() {
    static std::string root;
    if (root.empty()) {
        if (const char* env = std::getenv("LADXHD_DATA"); env && *env) {
            root = env;
        } else {
            const char* home = std::getenv("HOME");
            root = std::string(home ? home : ".") + "/Downloads/Links Awakening DX HD v2.0.6 [Linux - x86-64]/Link's Awakening DX HD v2.0.6 [Linux x86-64 - OpenGL]";
        }
    }
    return root.c_str();
}

const char* saveRoot() {
    static std::string root;
    if (root.empty()) {
        if (const char* env = std::getenv("LADXHD_SAVE"); env && *env) {
            root = env;
        } else {
            const char* home = std::getenv("HOME");
            root = std::string(home ? home : ".") + "/Downloads/ladxhd-3ds/build/save";
        }
        std::error_code ec;
        std::filesystem::create_directories(root, ec);
    }
    return root.c_str();
}

} // namespace plat
