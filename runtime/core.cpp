// Core .NET runtime implementation: GC, Object, Exceptions, String, StringComparer,
// Type/reflection, number/enum formatting, and Prim<T> parsing/char helpers.
#include "collections.h"

#ifdef __3DS__
#include <3ds.h>
#include <malloc.h>
#include <unistd.h>
extern "C" u32 __ctru_heap_size;
extern "C" u32 __ctru_heap;
namespace plat { extern u64 g_frameBeginCallTick, g_frameBeginRetTick; bool tune(const char*); }   // [drainbudget] plat_3ds.cpp
#endif

#include <algorithm>
#include <chrono>
#include <csetjmp>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <new>
#include <typeindex>
#include <unordered_map>
#include <unordered_set>

extern void __trace_statics();
::System::String* __S_lit(const char16_t* s);

::System::String* __S_lit(const char16_t* s) {
    if (!s) return ::System::String::get_Empty();
    return ::System::String::Lit(s, (int32_t)std::char_traits<char16_t>::length(s));
}

namespace System {

// ================================================================ GC
namespace {

struct GcState {
    std::mutex mtx;
    Object* head = nullptr;
    std::vector<Object*> pinned;
    std::unordered_set<Object*> pinnedSet;
    std::vector<Object**> roots;
    std::vector<Object*> markStack;
    size_t liveBytes = 0;
    size_t liveObjects = 0;
    size_t totalAllocs = 0;
    size_t collections = 0;
    size_t nextCollectBytes = 16u * 1024u * 1024u;
    // [lazysweep] 3DS: dead objects found by a collection, linked through
    // __gc_next and destroyed a few at a time (delete costs ~3 us per object on
    // hardware: freeing a whole discarded overworld took 0.8 s in one go).
    Object* deadHead = nullptr;
    size_t deadCount = 0;
    bool collectSoon = false;
};

GcState& gcState() {
    static GcState st;
    return st;
}

// Object::__gc_mark packs the mark flag (bit 0) and the registered allocation
// size (bits 1..31). This replaces a side table (unordered_map<Object*, size_t>)
// that cost a heap node insert per allocation and a find/erase per free: a
// measurable share of load time on the ARM11, and ~24 bytes of heap per live
// object. Accounting (liveBytes/liveObjects) is unchanged.
constexpr uint32_t kGcMarkBit = 1u;
constexpr size_t kGcMaxPackedSize = 0x7FFFFFFFu;

} // namespace

namespace gc {

#ifndef __3DS__
// Host diagnostic: inside the LADXHD_GC_GARBAGE window every allocation calls this
// (break on it in gdb to see who allocates per frame).
volatile int g_garbWindow = 0;
__attribute__((noinline)) void garbageAllocHook(Object* o) { asm volatile("" :: "r"(o) : "memory"); }
#endif
void registerObject(Object* o, size_t size) {
    if (!o) return;
#ifndef __3DS__
    if (g_garbWindow) garbageAllocHook(o);
#endif
    auto& st = gcState();
    std::lock_guard<std::mutex> lk(st.mtx);
    if (size > kGcMaxPackedSize) size = kGcMaxPackedSize;
    o->__gc_next = st.head;
    o->__gc_mark = (uint32_t)size << 1; // unmarked
    st.head = o;
    st.liveBytes += size;
    st.liveObjects++;
    st.totalAllocs++;
}

#ifndef __3DS__
// Host diagnostic (gc::debugWhyAlive): who marked each object first.
bool g_whyEnabled = false;
Object* g_whyCurrent = nullptr;
std::unordered_map<Object*, Object*> g_whyParent;
#endif

void mark(Object* o) {
    if (!o || (o->__gc_mark & kGcMarkBit) != 0) return;
    o->__gc_mark |= kGcMarkBit;
#ifndef __3DS__
    if (g_whyEnabled) g_whyParent[o] = g_whyCurrent;
#endif
    gcState().markStack.push_back(o);
}

namespace {
uintptr_t g_stackBase = 0;
bool g_collecting = false;
std::vector<uintptr_t> g_stackWords;

// Marks every object that some word in [lo, hi) points into. Pointers may be
// to any subobject (virtual bases, fields), so each object is treated as the
// address range of its allocation.
// The scan reads every stack word on purpose (including sanitizer redzones).
#if defined(__SANITIZE_ADDRESS__)
__attribute__((no_sanitize_address))
#endif
void markFromStack(uintptr_t lo, uintptr_t hi) {
    auto& st = gcState();
    g_stackWords.clear();
    for (auto* p = reinterpret_cast<const uintptr_t*>((lo + sizeof(uintptr_t) - 1) & ~(sizeof(uintptr_t) - 1));
         reinterpret_cast<uintptr_t>(p) + sizeof(uintptr_t) <= hi; ++p) {
        g_stackWords.push_back(*p);
    }
    std::sort(g_stackWords.begin(), g_stackWords.end());
    g_stackWords.erase(std::unique(g_stackWords.begin(), g_stackWords.end()), g_stackWords.end());
    if (g_stackWords.empty()) return;
    uintptr_t minWord = g_stackWords.front(), maxWord = g_stackWords.back();
    for (Object* o = st.head; o; o = o->__gc_next) {
        if ((o->__gc_mark & kGcMarkBit) != 0) continue;
        uintptr_t start = reinterpret_cast<uintptr_t>(dynamic_cast<void*>(o));
        size_t size = o->__gc_mark >> 1;
        if (size < sizeof(Object)) size = sizeof(Object);
        if (start > maxWord || start + size < minWord) continue;
        auto it = std::lower_bound(g_stackWords.begin(), g_stackWords.end(), start);
        if (it != g_stackWords.end() && *it <= start + size) mark(o);
    }
}

void collectImpl(bool scanStack, uintptr_t stackLo, std::initializer_list<Object*> keep);
} // namespace

// [lazysweep] Destroys pending dead objects for at most budgetUs (all when < 0).
size_t drainDead(int64_t budgetUs) {
    auto& st = gcState();
    if (!st.deadHead) return 0;
    const int64_t t0 = budgetUs >= 0 ? nowUs() : 0;
    size_t n = 0;
    while (st.deadHead) {
        Object* o = st.deadHead;
        st.deadHead = o->__gc_next;
        st.deadCount--;
        delete o;
#ifdef __3DS__
        // Synthetic test (tune.txt "slowdelete"): Azahar frees ~3.5x faster than
        // the console; spin ~2.5 us per object to model the real cost.
        static const bool s_slowDel = plat::tune("slowdelete");
        if (s_slowDel) { u64 e = svcGetSystemTick() + (u64)SYSCLOCK_ARM11 / 400000u; while (svcGetSystemTick() < e) {} }
#endif
        if ((++n & 63u) == 0 && budgetUs >= 0 && nowUs() - t0 >= budgetUs) break;
    }
    return n;
}

void requestCollectSoon() { gcState().collectSoon = true; }
size_t pendingDead() { return gcState().deadCount; }

void collect() { collectImpl(false, 0, {}); }


namespace {
void collectImpl(bool scanStack, uintptr_t stackLo, std::initializer_list<Object*> keep) {
    auto& st = gcState();
    if (g_collecting) return; // never nest: a collection inside the mark phase frees live objects
    g_collecting = true;
    st.collections++;
    st.markStack.clear();
    const int64_t __t0 = nowUs();   // [gcphase] per-phase timing for memlog
    const size_t __objsBefore = st.liveObjects;

    for (Object* p : st.pinned) mark(p);
    for (Object** slot : st.roots) {
        if (slot && *slot) mark(*slot);
    }
    for (Object* p : keep) mark(p);
    if (scanStack) markFromStack(stackLo, g_stackBase);
    __trace_statics();
    const int64_t __t1 = nowUs();
    size_t __marked = 0;

    while (!st.markStack.empty()) {
        ++__marked;
        Object* cur = st.markStack.back();
        st.markStack.pop_back();
#ifndef __3DS__
        g_whyCurrent = cur;
#endif
        cur->__trace();
    }

    const int64_t __t2 = nowUs();
    // Sweep: unlink and delete unmarked objects in place. No side list of dead
    // objects: allocating one near the heap limit is what used to fail.
    Object** link = &st.head;
    while (*link) {
        Object* cur = *link;
        if ((cur->__gc_mark & kGcMarkBit) != 0) {
            cur->__gc_mark &= ~kGcMarkBit;
            link = &cur->__gc_next;
        } else {
            *link = cur->__gc_next;
            size_t size = cur->__gc_mark >> 1;
            st.liveBytes -= std::min(size, st.liveBytes);
            if (st.liveObjects > 0) st.liveObjects--;
#ifdef __3DS__
            cur->__gc_next = st.deadHead;   // destroyed later by drainDead()
            st.deadHead = cur;
            st.deadCount++;
#else
            delete cur;                      // host: at once (ASan / GC_STRESS see use-after-free)
#endif
        }
    }
    g_collecting = false;
    {
        const int64_t __t3 = nowUs();
        char b[200];
        std::snprintf(b, sizeof b, "[gcphase] roots=%lld ms mark=%lld ms (%u traced) sweep=%lld ms (%u walked, %u freed) stack=%d",
                      (long long)((__t1 - __t0) / 1000), (long long)((__t2 - __t1) / 1000), (unsigned)__marked,
                      (long long)((__t3 - __t2) / 1000), (unsigned)__objsBefore, (unsigned)(__objsBefore - st.liveObjects), scanStack ? 1 : 0);
        memLogLine(b);
    }

    size_t doubled = st.liveBytes * 2u;
    st.nextCollectBytes = doubled > (16u * 1024u * 1024u) ? doubled : (16u * 1024u * 1024u);
}

// Spills the callee-saved registers into this frame (jmp_buf) and collects with
// the stack from here up to the base as conservative roots.
__attribute__((noinline)) void collectAtSafePoint(std::initializer_list<Object*> keep) {
    jmp_buf regs;
    if (setjmp(regs) != 0) return;
    volatile uintptr_t lo = reinterpret_cast<uintptr_t>(&regs);
    PerfScope perf(kPerfGc);
    collectImpl(true, lo, keep);
}
} // namespace

#ifdef __3DS__
namespace {
// liveBytes only counts sizeof() of managed objects, not what they own
// (vector/string/dictionary storage), so on 3DS the real heap can run out long
// before liveBytes reaches nextCollectBytes. Track the real malloc usage too.
constexpr size_t kHeapReserve = 14u * 1024u * 1024u;   // keep this much headroom for one frame (map loads)
constexpr size_t kMinGrowthBetweenPressureGc = 2u * 1024u * 1024u;
// Mid-load collections (gc::safePoint): start once less than this is free, and
// then again only after the heap grew by kMinGrowthBetweenSafePointGc.
constexpr size_t kSafePointReserve = 20u * 1024u * 1024u;
constexpr size_t kMinGrowthBetweenSafePointGc = 3u * 1024u * 1024u;
size_t g_heapInUseAfterGc = 0;
uint32_t g_frameCounter = 0;

size_t heapInUse() { return (size_t)mallinfo().uordblks; }
size_t heapLimit() { return (size_t)__ctru_heap_size; }
// [heapbound] mallinfo() walks the whole heap: ~25 ms per call on the console
// with the overworld loaded (8 calls = ~200 ms of every overworld load, plus a
// dropped frame every 512 frames in game). The program break bounds what is in
// use (newlib takes all of its memory through sbrk), so while break + reserve
// stays under the limit no pressure test can pass and the walk is skipped. The
// value returned then is that upper bound, not the exact use.
// After the first overworld load the break stays near the peak (~48 MB of 67.5),
// so the bound alone rarely clears a 20 MB reserve. Then the estimate is the
// last exact value plus the GC-managed growth since it was taken, as long as
// the break has not moved (native allocations inside the arena are covered
// by kEstimateSlack); the heap is walked again only when the estimate gets
// within that slack of the reserve, or the break grew.
size_t heapArenaBound() { return (size_t)((uintptr_t)sbrk(0) - (uintptr_t)__ctru_heap); }
size_t gcLiveBytesNow() { return gcState().liveBytes; }
size_t heapInUseUnless(size_t reserve) {
    constexpr size_t kEstimateSlack = 3u * 1024u * 1024u;
    static size_t s_exact = 0, s_liveAt = 0, s_arenaAt = 0;
    size_t limit = heapLimit();
    size_t bound = heapArenaBound();
    if (bound <= limit && bound + reserve <= limit) return bound;
    size_t live = gcLiveBytesNow();
    if (s_exact && bound == s_arenaAt) {
        size_t est = s_exact + (live > s_liveAt ? live - s_liveAt : 0);
        if (est + reserve + kEstimateSlack <= limit) return est;
    }
    s_exact = heapInUse();
    s_liveAt = live;
    s_arenaAt = bound;
    return s_exact;
}

// Also written to sdmc:/3ds/ladxhd/memlog.txt so it can be read after a run
// (emulator or hardware) without a debugger.
FILE* memLogFile() {
    static FILE* f = nullptr;
    static bool tried = false;
    if (!tried) {
        tried = true;
        f = std::fopen("sdmc:/3ds/ladxhd/memlog.txt", "w");
    }
    return f;
}

void logMemory(const char* tag, uint64_t gcTicks) {
    auto& st = gcState();
    char line[256];
    std::snprintf(line, sizeof line, "[mem] f=%u %s heap=%u/%u KB arena=%u KB gcLive=%u KB objs=%u next=%u KB linearFree=%u KB vramFree=%u KB gc=%u us\n",
                 (unsigned)g_frameCounter,
                 tag, (unsigned)(heapInUse() / 1024), (unsigned)(heapLimit() / 1024), (unsigned)(heapArenaBound() / 1024),
                 (unsigned)(st.liveBytes / 1024), (unsigned)st.liveObjects,
                 (unsigned)(st.nextCollectBytes / 1024), (unsigned)(linearSpaceFree() / 1024),
                 (unsigned)(vramSpaceFree() / 1024), (unsigned)(gcTicks / CPU_TICKS_PER_USEC));
    std::fputs(line, stderr);
    if (FILE* f = memLogFile()) {
        std::fputs(line, f);
        std::fflush(f);
    }
}
} // namespace

void memLogLine(const char* text) {
    if (FILE* f = memLogFile()) {
        std::fprintf(f, "%s\n", text);
        std::fflush(f);
    }
}
namespace {
} // namespace
int64_t nowUs() { return (int64_t)(svcGetSystemTick() / CPU_TICKS_PER_USEC); }
#else
void memLogLine(const char* text) { std::fprintf(stderr, "%s\n", text); }
int64_t nowUs() {
    return (int64_t)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
#endif

#ifdef __3DS__
#ifdef HWTEST
// Test build: stop right at the failing allocation, so the crash report carries
// its stack (a thrown bad_alloc only reaches main's catch, without a trace).
[[noreturn]] void outOfMemory(const char* where) {
    char line[160];
    std::snprintf(line, sizeof line, "[oom] %s: heapInUse=%u KB limit=%u KB", where,
                  (unsigned)(heapInUse() / 1024), (unsigned)(heapLimit() / 1024));
    memLogLine(line);
    std::abort();
}
#define LADX_OOM(where) outOfMemory(where)
#else
#define LADX_OOM(where) throw std::bad_alloc()
#endif
namespace {
bool g_inEmergencyGc = false;
constexpr size_t kEmergencyReserveBytes = 1536u * 1024u;
void* g_emergencyReserve = nullptr;
// Last resort when operator new fails anywhere: collect right there, with the
// native stack as conservative roots, and let new retry. Riskier than a safe
// point (native code may hold references outside the stack), but the
// alternative is a certain crash.
void onOutOfMemory() {
    if (g_collecting) {
        // Out of memory inside the collector itself (mark stack growth): give
        // it the reserve once; a nested collection would sweep unmarked live objects.
        if (g_emergencyReserve) { std::free(g_emergencyReserve); g_emergencyReserve = nullptr; return; }
        LADX_OOM("inside the collector");
    }
    if (g_inEmergencyGc || g_stackBase == 0) LADX_OOM(g_inEmergencyGc ? "during the emergency GC" : "before the GC started");
    // [lazysweep] garbage already found but not yet freed: free it and let new retry
    if (gcState().deadHead) { drainDead(-1); return; }
    g_inEmergencyGc = true;
    // The collector itself allocates (mark stack, dead list): hand it the reserve.
    std::free(g_emergencyReserve);
    g_emergencyReserve = nullptr;
    size_t before = heapInUse();
    uint64_t t0 = svcGetSystemTick();
    collectAtSafePoint({});
    g_heapInUseAfterGc = heapInUse();
    char tag[48];
    std::snprintf(tag, sizeof tag, "gc(EMERGENCY,-%uKB)", (unsigned)((before - std::min(before, g_heapInUseAfterGc)) / 1024));
    logMemory(tag, svcGetSystemTick() - t0);
    g_emergencyReserve = std::malloc(kEmergencyReserveBytes);
    g_inEmergencyGc = false;
    if (before - std::min(before, g_heapInUseAfterGc) < 256u * 1024u) LADX_OOM("emergency GC freed < 256 KB");
}
} // namespace
#endif

void setStackBase(void* highestFrame) {
    g_stackBase = reinterpret_cast<uintptr_t>(highestFrame);
#ifdef __3DS__
    if (!g_emergencyReserve) g_emergencyReserve = std::malloc(kEmergencyReserveBytes);
    std::set_new_handler(onOutOfMemory);
#endif
}

void safePoint(std::initializer_list<Object*> keep) {
    if (g_stackBase == 0) return;
    auto& st = gcState();
#ifdef __3DS__
    static const int s_oldDrain = plat::tune("olddrainall") ? 1 : 0;   // A/B switch (tune.txt)
    if (s_oldDrain && st.deadHead) drainDead(-1);
#endif
    // [drainbudget] Pending dead objects are NOT all destroyed here any more: this
    // runs for every object a map load parses, and draining the leftovers of the
    // previous overworld (~230k objects) here added ~0.6 s to the next load.
    // They are freed below only when the heap is actually short.
    // Cheap gate: only look at the heap after a batch of new objects.
    static size_t lastChecked = 0;
    if (st.liveObjects < lastChecked) lastChecked = st.liveObjects;
    if (st.liveObjects - lastChecked < 2048u) return;
    lastChecked = st.liveObjects;
#ifdef __3DS__
    // [perf-update] mallinfo() walks the whole heap (~4 ms with a loaded map):
    // sample it at most every 150 ms of load instead of every 2048 objects.
    int64_t hc0 = nowUs();
    static int64_t lastHeapCheckUs = 0;
    if (hc0 - lastHeapCheckUs < 150000) return;
    lastHeapCheckUs = hc0;
    size_t inUse = heapInUseUnless(kSafePointReserve);
    g_perfUs[kPerfSafePoint] += nowUs() - hc0; g_perfCount[kPerfSafePoint]++;
    size_t limit = heapLimit();
    // A collection that freed almost nothing means the load is producing live
    // data, not garbage: wait for twice the growth before trying again.
    static size_t minGrowth = kMinGrowthBetweenSafePointGc;
    if (!(limit > kSafePointReserve && inUse + kSafePointReserve > limit &&
          inUse >= g_heapInUseAfterGc + minGrowth)) return;
    if (st.deadHead) {
        // garbage already found: freeing it may be all that is needed
        drainDead(-1);
        inUse = heapInUse();
        if (!(inUse + kSafePointReserve > limit && inUse >= g_heapInUseAfterGc + minGrowth)) return;
    }
    uint64_t t0 = svcGetSystemTick();
    size_t before = inUse;
    collectAtSafePoint(keep);
    g_heapInUseAfterGc = heapInUse();
    minGrowth = (before - std::min(before, g_heapInUseAfterGc) < 1024u * 1024u)
                    ? kMinGrowthBetweenSafePointGc * 2u : kMinGrowthBetweenSafePointGc;
    char tag[48];
    std::snprintf(tag, sizeof tag, "gc(safepoint,-%uKB)", (unsigned)((before - std::min(before, g_heapInUseAfterGc)) / 1024));
    logMemory(tag, svcGetSystemTick() - t0);
#else
    // Host: only under LADXHD_GC_STRESS, to exercise the conservative scan.
    static int stress = -1;
    if (stress < 0) { const char* e = std::getenv("LADXHD_GC_STRESS"); stress = (e && *e && *e != '0') ? 1 : 0; }
    if (!stress) return;
    size_t before = st.liveObjects;
    collectAtSafePoint(keep);
    std::fprintf(stderr, "[gc-stress] safepoint objs %u -> %u\n", (unsigned)before, (unsigned)st.liveObjects);
#endif
    lastChecked = st.liveObjects;
}

void maybeCollect() {
    auto& st = gcState();
#ifdef __3DS__
    ++g_frameCounter;
    if (!g_emergencyReserve && g_stackBase != 0) g_emergencyReserve = std::malloc(kEmergencyReserveBytes);
    // [lazysweep] destroy pending dead objects in the frame's spare time
    if (st.deadHead) {
        // [drainbudget] Use the frame's spare time: the frame period is
        // Update (before the vsync wait) + Draw (after it); assume the next
        // Update costs what this one did and keep ~1.2 ms of margin.
        const u64 tpu = (u64)SYSCLOCK_ARM11 / 1000000u;
        const u64 now = svcGetSystemTick();
        static u64 s_prevEnd = 0;
        int64_t updUs = (s_prevEnd && plat::g_frameBeginCallTick > s_prevEnd) ? (int64_t)((plat::g_frameBeginCallTick - s_prevEnd) / tpu) : 8000;
        int64_t drawUs = plat::g_frameBeginRetTick && now > plat::g_frameBeginRetTick ? (int64_t)((now - plat::g_frameBeginRetTick) / tpu) : 4000;
        int64_t budget = std::clamp<int64_t>(15500 - updUs - drawUs, 1000, 10000);
        static const bool s_oldDrain = plat::tune("olddrainall");
        if (s_oldDrain) budget = 2000;
        drainDead(budget);
        s_prevEnd = svcGetSystemTick();
    }
    const bool soon = st.collectSoon;
    st.collectSoon = false;
    // mallinfo() walks the whole newlib heap (~4-8 ms per call in the overworld).
    // Query it only after meaningful GC-managed allocation growth (512 KB) or
    // lazily (every 128 frames) when already within 4 MB of pressure reserve, and
    // every 512 frames regardless, so native (non-GC) growth is still noticed.
    static size_t s_inUse = 0;
    static size_t s_lastMallinfoLive = 0;
    size_t limit = heapLimit();
    bool nearPressure = limit > kHeapReserve && s_inUse + kHeapReserve + 4u * 1024u * 1024u > limit;
    if (s_inUse == 0 || st.liveBytes >= s_lastMallinfoLive + 512u * 1024u || (nearPressure && (g_frameCounter & 127u) == 1u) || (g_frameCounter & 511u) == 1u) {
        s_inUse = heapInUseUnless(kHeapReserve + 4u * 1024u * 1024u);
        s_lastMallinfoLive = st.liveBytes;
    }
    size_t inUse = s_inUse;
    // Near the limit, let garbage pile up to half of what was free after the
    // last collection (2..4 MB) so the ~0.2 s pause comes rarely, not every 2 MB.
    size_t freeAfterGc = limit > g_heapInUseAfterGc ? limit - g_heapInUseAfterGc : 0;
    size_t growth = std::min<size_t>(4u * 1024u * 1024u, std::max(kMinGrowthBetweenPressureGc, freeAfterGc / 3u));
    bool pressure = limit > kHeapReserve && inUse + kHeapReserve > limit &&
                    inUse >= g_heapInUseAfterGc + growth;
    if (pressure && st.deadHead) {
        // part of that heap is garbage already found: free it before collecting again
        drainDead(-1);
        s_inUse = inUse = heapInUse();
        pressure = inUse + kHeapReserve > limit && inUse >= g_heapInUseAfterGc + growth;
    }
    if (st.liveBytes >= st.nextCollectBytes || pressure || soon) {
        uint64_t t0 = svcGetSystemTick();
        collect();
        g_heapInUseAfterGc = heapInUse();
        s_inUse = g_heapInUseAfterGc;
        s_lastMallinfoLive = st.liveBytes;
        logMemory(pressure ? "gc(pressure)" : soon ? "gc(mapswitch)" : "gc", svcGetSystemTick() - t0);
    } else if ((g_frameCounter % 120u) == 0) {
        // [heapbound] the tick line costs a heap walk plus an SD flush every
        // 2 s of play (a dropped frame on the console): only with "memtick".
        static const bool s_memTick = plat::tune("memtick");
        if (s_memTick) logMemory("tick", 0);
    }
#else
    // LADXHD_GC_STRESS=2: collect at the end of every frame, so an object that
    // is reachable only through an untraced reference dies immediately (and
    // AddressSanitizer reports its next use).
    static int stressAll = -1;
    if (stressAll < 0) { const char* e = std::getenv("LADXHD_GC_STRESS"); stressAll = (e && std::atoi(e) >= 2) ? 1 : 0; }
    const bool soon = st.collectSoon;
    st.collectSoon = false;
    if (stressAll || soon || st.liveBytes >= st.nextCollectBytes) {
        collect();
    }
    // Host diagnostic: LADXHD_GC_HISTO=<frame> prints what is alive at that frame.
    static int histoFrame = -2;
    static int frame = 0;
    if (histoFrame == -2) { const char* e = std::getenv("LADXHD_GC_HISTO"); histoFrame = e ? std::atoi(e) : -1; }
    if (++frame == histoFrame) {
        collect();
        std::unordered_map<std::type_index, std::pair<size_t, size_t>> h;
        for (Object* o = st.head; o; o = o->__gc_next) {
            auto& e = h[std::type_index(typeid(*o))];
            e.first++; e.second += o->__gc_mark >> 1;
        }
        std::vector<std::pair<std::type_index, std::pair<size_t, size_t>>> v(h.begin(), h.end());
        std::sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second.first > b.second.first; });
        std::fprintf(stderr, "[gc-histo] live objects=%u bytes=%u\n", (unsigned)st.liveObjects, (unsigned)st.liveBytes);
        if (const char* wa = std::getenv("LADXHD_GC_WHY_AGG")) { void debugWhyAgg(const char*); debugWhyAgg(wa); }
        for (size_t i = 0; i < v.size() && i < 40; i++) {
            std::fprintf(stderr, "[gc-histo] %8u objs %9u B  %s\n", (unsigned)v[i].second.first, (unsigned)v[i].second.second, v[i].first.name());
        }
    }
    // Host diagnostic: LADXHD_GC_GARBAGE=<frame> collects at that frame, then 120
    // frames later prints, by type, every object allocated in between (the
    // per-frame allocation rate that drives collections in steady state).
    static int garbFrame = -2;
    static std::unordered_set<Object*>* garbBase = nullptr;
    if (garbFrame == -2) { const char* e = std::getenv("LADXHD_GC_GARBAGE"); garbFrame = e ? std::atoi(e) : -1; }
    if (garbFrame > 0 && frame == garbFrame) {
        collect();
        garbBase = new std::unordered_set<Object*>();
        for (Object* o = st.head; o; o = o->__gc_next) garbBase->insert(o);
        st.nextCollectBytes = (size_t)-1 / 2;   // no collection inside the window
        g_garbWindow = 1;
    }
    if (garbBase && frame == garbFrame + 120) {
        std::unordered_map<std::type_index, std::pair<size_t, size_t>> h;
        size_t n = 0;
        for (Object* o = st.head; o; o = o->__gc_next) {
            if (garbBase->count(o)) continue;
            auto& e = h[std::type_index(typeid(*o))];
            e.first++; e.second += o->__gc_mark >> 1; n++;
        }
        std::vector<std::pair<std::type_index, std::pair<size_t, size_t>>> v(h.begin(), h.end());
        std::sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second.first > b.second.first; });
        std::fprintf(stderr, "[gc-garbage] %u objects allocated in 120 frames\n", (unsigned)n);
        for (size_t i = 0; i < v.size() && i < 40; i++)
            std::fprintf(stderr, "[gc-garbage] %8u objs %9u B  %s\n", (unsigned)v[i].second.first, (unsigned)v[i].second.second, v[i].first.name());
        delete garbBase; garbBase = nullptr;
        g_garbWindow = 0;
        st.nextCollectBytes = st.liveBytes + 4u * 1024u * 1024u;
    }
#endif
}

void addRoot(Object** slot) {
    if (!slot) return;
    auto& st = gcState();
    std::lock_guard<std::mutex> lk(st.mtx);
    st.roots.push_back(slot);
}

void pin(Object* o) {
    if (!o) return;
    auto& st = gcState();
    std::lock_guard<std::mutex> lk(st.mtx);
    if (st.pinnedSet.insert(o).second) {
        st.pinned.push_back(o);
    }
}

size_t liveBytes() {
    auto& st = gcState();
    std::lock_guard<std::mutex> lk(st.mtx);
    return st.liveBytes;
}

int64_t g_perfUs[kPerfSlots] = {};
uint32_t g_perfCount[kPerfSlots] = {};
void perfReport(const char* what, int64_t totalUs) {
    static const char* const names[kPerfSlots] = {"tiles", "objparse", "pools", "create", "addmap", "spawned", "init",
                                                  "gc", "fileio", "aniparse", "aniclone", "heapcheck"};
    char line[420];
    int n = std::snprintf(line, sizeof line, "[maplod] %s %d ms |", what, (int)(totalUs / 1000));
    for (int i = 0; i < kPerfSlots && n < (int)sizeof line - 40; i++) {
        if (g_perfCount[i]) n += std::snprintf(line + n, sizeof line - n, " %s=%d(%u)", names[i], (int)(g_perfUs[i] / 1000), (unsigned)g_perfCount[i]);
        g_perfUs[i] = 0; g_perfCount[i] = 0;
    }
    memLogLine(line);
}

#ifndef __3DS__
// Prints, for the first live object whose C++ type name contains `typeSubstr`,
// the chain of objects that keeps it reachable (root first is printed last).
// Host diagnostic: for every live object whose type matches, count the chain of
// its first two owners (parent <- grandparent) and print the most common ones.
void debugWhyAgg(const char* typeSubstr) {
    g_whyParent.clear();
    g_whyEnabled = true; g_whyCurrent = nullptr;
    collect();
    g_whyEnabled = false;
    auto& st = gcState();
    std::unordered_map<std::string, size_t> agg;
    auto tn = [](Object* o) -> std::string { return o ? typeid(*o).name() : "(root)"; };
    for (Object* o = st.head; o; o = o->__gc_next) {
        if (!std::strstr(typeid(*o).name(), typeSubstr)) continue;
        auto it = g_whyParent.find(o);
        Object* p = it == g_whyParent.end() ? nullptr : it->second;
        Object* gp = nullptr;
        if (p) { auto it2 = g_whyParent.find(p); gp = it2 == g_whyParent.end() ? nullptr : it2->second; }
        Object* ggp = nullptr;
        if (gp) { auto it3 = g_whyParent.find(gp); ggp = it3 == g_whyParent.end() ? nullptr : it3->second; }
        agg[tn(p) + " <- " + tn(gp) + " <- " + tn(ggp)]++;
    }
    std::vector<std::pair<std::string, size_t>> v(agg.begin(), agg.end());
    std::sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second > b.second; });
    for (size_t i = 0; i < v.size() && i < 25; i++) std::fprintf(stderr, "[gc-whyagg] %8u  %s\n", (unsigned)v[i].second, v[i].first.c_str());
    g_whyParent.clear();
}

void debugWhyAlive(const char* typeSubstr) {
    g_whyParent.clear();
    g_whyEnabled = true; g_whyCurrent = nullptr;
    collect();
    g_whyEnabled = false;
    auto& st = gcState();
    for (Object* o = st.head; o; o = o->__gc_next) {
        if (!std::strstr(typeid(*o).name(), typeSubstr)) continue;
        std::fprintf(stderr, "[gc-why] %s is kept alive by:\n", typeid(*o).name());
        Object* c = o;
        for (int depth = 0; depth < 60 && c; depth++) {
            auto it = g_whyParent.find(c);
            Object* parent = it == g_whyParent.end() ? nullptr : it->second;
            std::fprintf(stderr, "[gc-why]   <- %s\n", parent ? typeid(*parent).name() : "(root: static / pinned / registered)");
            c = parent;
        }
        break;
    }
    g_whyParent.clear();
}
#endif

size_t totalAllocs() { return gcState().totalAllocs; }
size_t collections() { return gcState().collections; }

size_t liveObjects() {
    auto& st = gcState();
    std::lock_guard<std::mutex> lk(st.mtx);
    return st.liveObjects;
}

} // namespace gc

// ================================================================ Exceptions & fatal
[[noreturn]] void fatal(const char* msg) {
    std::fprintf(stderr, "FATAL: %s\n", msg ? msg : "(null)");
    std::fflush(stderr);
    std::abort();
}

[[noreturn]] void throwIndex() {
    throw gc_new<IndexOutOfRangeException>(String::Lit(u"Index was outside the bounds of the array.", 42));
}

[[noreturn]] void throwInvalidOperation(const char* msg) {
    throw gc_new<InvalidOperationException>(msg ? String::FromUtf8(msg, std::strlen(msg)) : String::get_Empty());
}

[[noreturn]] void throwInvalidCast(const char* to) {
    std::string msg = "Specified cast is not valid";
    if (to && *to) {
        msg += " to ";
        msg += to;
    }
    msg += '.';
    throw gc_new<InvalidCastException>(String::FromUtf8(msg));
}

[[noreturn]] void throwNullReference() {
    throw gc_new<NullReferenceException>(String::Lit(u"Object reference not set to an instance of an object.", 53));
}

[[noreturn]] void throwKeyNotFound(String* key) {
    String* k = key ? key : String::Lit(u"(null)", 6);
    throw gc_new<KeyNotFoundException>(String::Concat(String::Lit(u"The given key was not present in the dictionary: ", 49), k));
}

Type* Object::GetType() {
    return makeType(typeid(*this), 0, nullptr, nullptr);
}

String* Object::ToString() {
    Type* t = GetType();
    if (t) {
        String* s = t->ToString();
        if (s) return s;
    }
    return String::Lit(u"System.Object", 13);
}

String* Exception::ToString() {
    Type* t = GetType();
    String* tname = (t && t->ToString()) ? t->ToString() : String::Lit(u"System.Exception", 16);
    String* res = (Message && !Message->s.empty())
        ? String::Concat({tname, String::Lit(u": ", 2), Message})
        : tname;
    if (InnerException) {
        res = String::Concat({res, String::Lit(u" ---> ", 6), InnerException->ToString()});
    }
    return res;
}

// ================================================================ UTF-8 / UTF-16 helpers
namespace {

std::u16string utf8ToUtf16(const char* u8, size_t n) {
    std::u16string out;
    if (!u8 || n == 0) return out;
    out.reserve(n);
    size_t i = 0;
    while (i < n) {
        uint8_t b0 = (uint8_t)u8[i];
        if (b0 < 0x80) {
            out.push_back((char16_t)b0);
            i++;
        } else if ((b0 & 0xE0) == 0xC0 && i + 1 < n) {
            uint8_t b1 = (uint8_t)u8[i + 1];
            if ((b1 & 0xC0) == 0x80) {
                uint32_t cp = ((uint32_t)(b0 & 0x1F) << 6) | (uint32_t)(b1 & 0x3F);
                out.push_back(cp >= 0x80 ? (char16_t)cp : (char16_t)0xFFFD);
                i += 2;
            } else {
                out.push_back((char16_t)0xFFFD);
                i++;
            }
        } else if ((b0 & 0xF0) == 0xE0 && i + 2 < n) {
            uint8_t b1 = (uint8_t)u8[i + 1];
            uint8_t b2 = (uint8_t)u8[i + 2];
            if ((b1 & 0xC0) == 0x80 && (b2 & 0xC0) == 0x80) {
                uint32_t cp = ((uint32_t)(b0 & 0x0F) << 12) | ((uint32_t)(b1 & 0x3F) << 6) | (uint32_t)(b2 & 0x3F);
                out.push_back((cp >= 0x800 && !(cp >= 0xD800 && cp <= 0xDFFF)) ? (char16_t)cp : (char16_t)0xFFFD);
                i += 3;
            } else {
                out.push_back((char16_t)0xFFFD);
                i++;
            }
        } else if ((b0 & 0xF8) == 0xF0 && i + 3 < n) {
            uint8_t b1 = (uint8_t)u8[i + 1];
            uint8_t b2 = (uint8_t)u8[i + 2];
            uint8_t b3 = (uint8_t)u8[i + 3];
            if ((b1 & 0xC0) == 0x80 && (b2 & 0xC0) == 0x80 && (b3 & 0xC0) == 0x80) {
                uint32_t cp = ((uint32_t)(b0 & 0x07) << 18) | ((uint32_t)(b1 & 0x3F) << 12)
                            | ((uint32_t)(b2 & 0x3F) << 6) | (uint32_t)(b3 & 0x3F);
                if (cp >= 0x10000 && cp <= 0x10FFFF) {
                    cp -= 0x10000;
                    out.push_back((char16_t)(0xD800 + (cp >> 10)));
                    out.push_back((char16_t)(0xDC00 + (cp & 0x3FF)));
                } else {
                    out.push_back((char16_t)0xFFFD);
                }
                i += 4;
            } else {
                out.push_back((char16_t)0xFFFD);
                i++;
            }
        } else {
            out.push_back((char16_t)0xFFFD);
            i++;
        }
    }
    return out;
}

std::string utf16ToUtf8(const std::u16string& s) {
    std::string out;
    out.reserve(s.size());
    size_t i = 0;
    while (i < s.size()) {
        uint32_t c = (uint32_t)s[i++];
        if (c >= 0xD800 && c <= 0xDBFF && i < s.size()) {
            uint32_t c2 = (uint32_t)s[i];
            if (c2 >= 0xDC00 && c2 <= 0xDFFF) {
                i++;
                uint32_t cp = 0x10000 + (((c - 0xD800) << 10) | (c2 - 0xDC00));
                out.push_back((char)(0xF0 | (cp >> 18)));
                out.push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
                out.push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
                out.push_back((char)(0x80 | (cp & 0x3F)));
                continue;
            }
        }
        if (c >= 0xD800 && c <= 0xDFFF) c = 0xFFFD;
        if (c < 0x80) {
            out.push_back((char)c);
        } else if (c < 0x800) {
            out.push_back((char)(0xC0 | (c >> 6)));
            out.push_back((char)(0x80 | (c & 0x3F)));
        } else {
            out.push_back((char)(0xE0 | (c >> 12)));
            out.push_back((char)(0x80 | ((c >> 6) & 0x3F)));
            out.push_back((char)(0x80 | (c & 0x3F)));
        }
    }
    return out;
}

inline char16_t asciiFoldLower(char16_t c) {
    if (c >= u'A' && c <= u'Z') return (char16_t)(c + 32);
    if ((c >= 0x00C0 && c <= 0x00D6) || (c >= 0x00D8 && c <= 0x00DE)) return (char16_t)(c + 32);
    if (c == 0x0178) return (char16_t)0x00FF;
    return c;
}

inline char16_t asciiFoldUpper(char16_t c) {
    if (c >= u'a' && c <= u'z') return (char16_t)(c - 32);
    if ((c >= 0x00E0 && c <= 0x00F6) || (c >= 0x00F8 && c <= 0x00FE)) return (char16_t)(c - 32);
    if (c == 0x00FF) return (char16_t)0x0178;
    return c;
}

inline bool isIgnoreCase(StringComparison c) {
    return c == StringComparison::CurrentCultureIgnoreCase
        || c == StringComparison::InvariantCultureIgnoreCase
        || c == StringComparison::OrdinalIgnoreCase;
}

bool eqChars(const char16_t* a, const char16_t* b, size_t n, bool ignoreCase) {
    if (!ignoreCase) return std::memcmp(a, b, n * sizeof(char16_t)) == 0;
    for (size_t i = 0; i < n; i++) {
        if (asciiFoldLower(a[i]) != asciiFoldLower(b[i])) return false;
    }
    return true;
}

inline bool isWhiteSpaceChar(char16_t c) {
    return c == u' ' || (c >= 9 && c <= 13) || c == 0xA0 || c == 0x85;
}

String* trimImpl(const std::u16string& s, const std::u16string* chars, bool doStart, bool doEnd) {
    auto isTrim = [&](char16_t c) -> bool {
        if (!chars || chars->empty()) return isWhiteSpaceChar(c);
        return chars->find(c) != std::u16string::npos;
    };
    size_t b = 0;
    size_t e = s.size();
    if (doStart) {
        while (b < e && isTrim(s[b])) b++;
    }
    if (doEnd) {
        while (e > b && isTrim(s[e - 1])) e--;
    }
    if (b == 0 && e == s.size()) return String::New(s);
    if (b == e) return String::get_Empty();
    return String::New(s.substr(b, e - b));
}

String* formatImpl(String* fmt, Object* const* args, int32_t argc) {
    if (!fmt) throwNullReference();
    const std::u16string& f = fmt->s;
    std::u16string out;
    out.reserve(f.size() + 16);

    size_t i = 0;
    while (i < f.size()) {
        char16_t ch = f[i];
        if (ch == u'{') {
            if (i + 1 < f.size() && f[i + 1] == u'{') {
                out.push_back(u'{');
                i += 2;
                continue;
            }
            i++;
            if (i >= f.size() || f[i] < u'0' || f[i] > u'9') {
                throw gc_new<FormatException>(String::Lit(u"Input string was not in a correct format.", 40));
            }
            int32_t index = 0;
            while (i < f.size() && f[i] >= u'0' && f[i] <= u'9') {
                index = index * 10 + (int32_t)(f[i] - u'0');
                i++;
            }
            int32_t align = 0;
            if (i < f.size() && f[i] == u',') {
                i++;
                while (i < f.size() && f[i] == u' ') i++;
                bool neg = false;
                if (i < f.size() && f[i] == u'-') { neg = true; i++; }
                if (i >= f.size() || f[i] < u'0' || f[i] > u'9') {
                    throw gc_new<FormatException>(String::Lit(u"Input string was not in a correct format.", 40));
                }
                while (i < f.size() && f[i] >= u'0' && f[i] <= u'9') {
                    align = align * 10 + (int32_t)(f[i] - u'0');
                    i++;
                }
                if (neg) align = -align;
                while (i < f.size() && f[i] == u' ') i++;
            }
            std::u16string spec;
            if (i < f.size() && f[i] == u':') {
                i++;
                while (i < f.size() && f[i] != u'}') {
                    spec.push_back(f[i++]);
                }
            }
            if (i >= f.size() || f[i] != u'}') {
                throw gc_new<FormatException>(String::Lit(u"Input string was not in a correct format.", 40));
            }
            i++; // consume '}'

            if (index < 0 || index >= argc) {
                throw gc_new<FormatException>(String::Lit(u"Index (zero based) must be greater than or equal to zero and less than the size of the argument list.", 101));
            }
            Object* arg = args[index];
            String* rendered = String::get_Empty();
            if (arg) {
                if (!spec.empty()) {
                    if (auto* bb = dynamic_cast<BoxedBase*>(arg)) {
                        if (dynamic_cast<Boxed<bool>*>(arg) || dynamic_cast<Boxed<char16_t>*>(arg)) {
                            rendered = arg->ToString();
                        } else if (dynamic_cast<Boxed<float>*>(arg) || dynamic_cast<Boxed<double>*>(arg)) {
                            rendered = FormatNumber(bb->__asDouble(), false, String::New(spec));
                        } else if (bb->__isIntegral()) {
                            rendered = FormatNumber((double)bb->__asInt(), true, String::New(spec));
                        } else {
                            rendered = arg->ToString();
                        }
                    } else {
                        rendered = arg->ToString();
                    }
                } else {
                    rendered = arg->ToString();
                }
            }
            if (!rendered) rendered = String::get_Empty();

            const std::u16string& rs = rendered->s;
            if (align > 0 && (int32_t)rs.size() < align) {
                out.append((size_t)(align - (int32_t)rs.size()), u' ');
                out += rs;
            } else if (align < 0 && (int32_t)rs.size() < -align) {
                out += rs;
                out.append((size_t)((-align) - (int32_t)rs.size()), u' ');
            } else {
                out += rs;
            }
        } else if (ch == u'}') {
            if (i + 1 < f.size() && f[i + 1] == u'}') {
                out.push_back(u'}');
                i += 2;
            } else {
                throw gc_new<FormatException>(String::Lit(u"Input string was not in a correct format.", 40));
            }
        } else {
            out.push_back(ch);
            i++;
        }
    }
    return out.empty() ? String::get_Empty() : String::New(std::move(out));
}

} // namespace

std::u16string utf16(const char* u8) {
    if (!u8) return {};
    return utf8ToUtf16(u8, std::strlen(u8));
}

// ================================================================ String
String* String::Empty = String::get_Empty();

String::String(Array<char16_t>* chars) {
    if (chars) s.assign(chars->data.begin(), chars->data.end());
}

String::String(Array<char16_t>* chars, int32_t start, int32_t len) {
    if (!chars) throwNullReference();
    if (start < 0 || len < 0 || start + len > chars->get_Length()) throwIndex();
    s.assign(chars->data.begin() + start, chars->data.begin() + start + len);
}

String* String::Lit(const char16_t* d, int32_t n) {
    if (!d || n <= 0) return get_Empty();
    auto* str = new String(std::u16string(d, (size_t)n));
    gc::registerObject(static_cast<Object*>(str), sizeof(String) + (size_t)n * sizeof(char16_t));
    gc::pin(static_cast<Object*>(str));
    return str;
}

String* String::FromUtf8(const char* u8, size_t n) {
    if (!u8 || n == 0) return get_Empty();
    return New(utf8ToUtf16(u8, n));
}

std::string String::utf8() const {
    return utf16ToUtf8(s);
}

String* String::get_Empty() {
    static String* emptyStr = [] {
        auto* str = new String();
        gc::registerObject(static_cast<Object*>(str), sizeof(String));
        gc::pin(static_cast<Object*>(str));
        return str;
    }();
    if (!Empty) Empty = emptyStr;
    return emptyStr;
}

char16_t String::get_Chars(int32_t i) const {
    if ((uint32_t)i >= s.size()) throwIndex();
    return s[(size_t)i];
}

bool String::IsNullOrWhiteSpace(String* a) {
    if (!a) return true;
    for (char16_t c : a->s) {
        if (!isWhiteSpaceChar(c)) return false;
    }
    return true;
}

namespace {
// [perf-strcache] Short concatenation results ("walk_" + dir, dialogId + "Animation",
// ...) are built every frame by game code. Strings are immutable and compared by
// value, so identical short results can share one pinned instance. Bounded: once
// full, new results are allocated as before.
String* internShort(std::u16string&& r) {
    constexpr size_t kMaxLen = 32, kMaxEntries = 4096;
    if (r.size() > kMaxLen) return String::New(std::move(r));
    static std::unordered_map<std::u16string, String*> s_cache;
    static std::mutex s_mtx;
    std::lock_guard<std::mutex> lk(s_mtx);
    auto it = s_cache.find(r);
    if (it != s_cache.end()) return it->second;
    if (s_cache.size() >= kMaxEntries) return String::New(std::move(r));
    String* str = String::New(r);
    gc::pin(str);
    s_cache.emplace(std::move(r), str);
    return str;
}
} // namespace

String* String::Concat(String* a, String* b) {
    bool ea = !a || a->s.empty();
    bool eb = !b || b->s.empty();
    if (ea && eb) return get_Empty();
    if (ea) return b;
    if (eb) return a;
    std::u16string r;
    r.reserve(a->s.size() + b->s.size());
    r += a->s;
    r += b->s;
    return internShort(std::move(r));
}

String* String::Concat(std::initializer_list<String*> parts) {
    size_t total = 0;
    for (String* p : parts) {
        if (p) total += p->s.size();
    }
    if (total == 0) return get_Empty();
    std::u16string r;
    r.reserve(total);
    for (String* p : parts) {
        if (p && !p->s.empty()) r += p->s;
    }
    return internShort(std::move(r));
}

String* String::Join(String* sep, Array<String*>* parts) {
    if (!parts) throw gc_new<ArgumentNullException>(Lit(u"values", 6));
    int32_t n = parts->get_Length();
    if (n <= 0) return get_Empty();
    const std::u16string& sv = sep ? sep->s : get_Empty()->s;
    std::u16string r;
    for (int32_t i = 0; i < n; i++) {
        if (i > 0 && !sv.empty()) r += sv;
        if (parts->data[i]) r += parts->data[i]->s;
    }
    return r.empty() ? get_Empty() : New(std::move(r));
}

String* String::Format(String* fmt, Array<Object*>* args) {
    if (!args) return formatImpl(fmt, nullptr, 0);
    return formatImpl(fmt, args->data.data(), args->get_Length());
}

String* String::Format(String* fmt, Object* a0) {
    Object* arr[1] = {a0};
    return formatImpl(fmt, arr, 1);
}

String* String::Format(String* fmt, Object* a0, Object* a1) {
    Object* arr[2] = {a0, a1};
    return formatImpl(fmt, arr, 2);
}

String* String::Format(String* fmt, Object* a0, Object* a1, Object* a2) {
    Object* arr[3] = {a0, a1, a2};
    return formatImpl(fmt, arr, 3);
}

int32_t String::Compare(String* a, String* b) {
    return CompareOrdinal(a, b);
}

int32_t String::CompareOrdinal(String* a, String* b) {
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    if (a->s < b->s) return -1;
    if (a->s > b->s) return 1;
    return 0;
}

bool String::Equals(Object* o) {
    auto* other = dynamic_cast<String*>(o);
    return other && s == other->s;
}

int32_t String::GetHashCode() {
    uint32_t h = 2166136261u;
    for (char16_t c : s) {
        h ^= (uint32_t)c;
        h *= 16777619u;
    }
    return (int32_t)h;
}

Type* String::GetType() {
    return TypeOf<String>();
}

bool String::Equals(String* o, StringComparison c) {
    return Equals(this, o, c);
}

bool String::Equals(String* a, String* b, StringComparison c) {
    if (a == b) return true;
    if (!a || !b) return false;
    if (a->s.size() != b->s.size()) return false;
    return eqChars(a->s.data(), b->s.data(), a->s.size(), isIgnoreCase(c));
}

bool String::StartsWith(String* v, StringComparison c) {
    if (!v) return false;
    if (s.size() < v->s.size()) return false;
    return eqChars(s.data(), v->s.data(), v->s.size(), isIgnoreCase(c));
}

bool String::EndsWith(String* v, StringComparison c) {
    if (!v) return false;
    if (s.size() < v->s.size()) return false;
    size_t off = s.size() - v->s.size();
    return eqChars(s.data() + off, v->s.data(), v->s.size(), isIgnoreCase(c));
}

int32_t String::IndexOf(String* v, StringComparison c) {
    if (!v) return -1;
    if (v->s.empty()) return 0;
    if (!isIgnoreCase(c)) {
        auto p = s.find(v->s);
        return p == std::u16string::npos ? -1 : (int32_t)p;
    }
    if (v->s.size() > s.size()) return -1;
    size_t limit = s.size() - v->s.size();
    for (size_t i = 0; i <= limit; i++) {
        if (eqChars(s.data() + i, v->s.data(), v->s.size(), true)) return (int32_t)i;
    }
    return -1;
}

String* String::Substring(int32_t start) {
    if (start < 0 || start > (int32_t)s.size()) throwIndex();
    if (start == 0) return this;
    if (start == (int32_t)s.size()) return get_Empty();
    return New(s.substr((size_t)start));
}

String* String::Substring(int32_t start, int32_t len) {
    if (start < 0 || len < 0 || start + len > (int32_t)s.size()) throwIndex();
    if (len == 0) return get_Empty();
    if (start == 0 && len == (int32_t)s.size()) return this;
    return New(s.substr((size_t)start, (size_t)len));
}

String* String::Insert(int32_t i, String* v) {
    if (i < 0 || i > (int32_t)s.size()) throwIndex();
    if (!v || v->s.empty()) return this;
    std::u16string r = s;
    r.insert((size_t)i, v->s);
    return New(std::move(r));
}

String* String::Remove(int32_t start) {
    if (start < 0 || start > (int32_t)s.size()) throwIndex();
    if (start == 0) return get_Empty();
    if (start == (int32_t)s.size()) return this;
    return New(s.substr(0, (size_t)start));
}

String* String::Remove(int32_t start, int32_t count) {
    if (start < 0 || count < 0 || start + count > (int32_t)s.size()) throwIndex();
    if (count == 0) return this;
    std::u16string r = s;
    r.erase((size_t)start, (size_t)count);
    return r.empty() ? get_Empty() : New(std::move(r));
}

String* String::Replace(String* a, String* b) {
    return Replace(a, b, StringComparison::Ordinal);
}

String* String::Replace(String* a, String* b, StringComparison c) {
    if (!a || a->s.empty()) return this;
    const std::u16string& needle = a->s;
    const std::u16string& rep = b ? b->s : get_Empty()->s;
    if (needle.size() > s.size()) return this;

    bool ic = isIgnoreCase(c);
    std::u16string r;
    size_t pos = 0;
    size_t limit = s.size() - needle.size();
    bool changed = false;

    if (!ic) {
        while (true) {
            size_t found = s.find(needle, pos);
            if (found == std::u16string::npos) break;
            if (!changed) { r.reserve(s.size()); changed = true; }
            r.append(s, pos, found - pos);
            r += rep;
            pos = found + needle.size();
        }
    } else {
        while (pos <= limit) {
            if (eqChars(s.data() + pos, needle.data(), needle.size(), true)) {
                if (!changed) { r.reserve(s.size()); changed = true; }
                r += rep;
                pos += needle.size();
            } else {
                if (changed) r.push_back(s[pos]);
                pos++;
            }
        }
    }

    if (!changed) return this;
    if (pos < s.size()) r.append(s, pos, s.size() - pos);
    return r.empty() ? get_Empty() : New(std::move(r));
}

String* String::Replace(char16_t a, char16_t b) {
    if (a == b) return this;
    if (s.find(a) == std::u16string::npos) return this;
    std::u16string r = s;
    for (char16_t& ch : r) {
        if (ch == a) ch = b;
    }
    return New(std::move(r));
}

String* String::ToLower() {
    std::u16string r = s;
    for (char16_t& ch : r) ch = asciiFoldLower(ch);
    return r.empty() ? get_Empty() : New(std::move(r));
}

String* String::ToUpper() {
    std::u16string r = s;
    for (char16_t& ch : r) ch = asciiFoldUpper(ch);
    return r.empty() ? get_Empty() : New(std::move(r));
}

String* String::Trim() { return trimImpl(s, nullptr, true, true); }
String* String::Trim(char16_t c) { std::u16string cs(1, c); return trimImpl(s, &cs, true, true); }
String* String::Trim(Array<char16_t>* cs) {
    if (!cs || cs->get_Length() == 0) return trimImpl(s, nullptr, true, true);
    std::u16string chars(cs->data.begin(), cs->data.end());
    return trimImpl(s, &chars, true, true);
}

String* String::TrimStart() { return trimImpl(s, nullptr, true, false); }
String* String::TrimStart(char16_t c) { std::u16string cs(1, c); return trimImpl(s, &cs, true, false); }
String* String::TrimStart(Array<char16_t>* cs) {
    if (!cs || cs->get_Length() == 0) return trimImpl(s, nullptr, true, false);
    std::u16string chars(cs->data.begin(), cs->data.end());
    return trimImpl(s, &chars, true, false);
}

String* String::TrimEnd() { return trimImpl(s, nullptr, false, true); }
String* String::TrimEnd(char16_t c) { std::u16string cs(1, c); return trimImpl(s, &cs, false, true); }
String* String::TrimEnd(Array<char16_t>* cs) {
    if (!cs || cs->get_Length() == 0) return trimImpl(s, nullptr, false, true);
    std::u16string chars(cs->data.begin(), cs->data.end());
    return trimImpl(s, &chars, false, true);
}

String* String::PadLeft(int32_t n, char16_t c) {
    if (n < 0) throwIndex();
    if ((int32_t)s.size() >= n) return this;
    std::u16string r((size_t)(n - (int32_t)s.size()), c);
    r += s;
    return New(std::move(r));
}

String* String::PadRight(int32_t n, char16_t c) {
    if (n < 0) throwIndex();
    if ((int32_t)s.size() >= n) return this;
    std::u16string r = s;
    r.append((size_t)(n - (int32_t)s.size()), c);
    return New(std::move(r));
}

Array<String*>* String::split(const std::vector<std::u16string>& seps, int32_t count, StringSplitOptions o) {
    if (count < 0) throwIndex();
    if (count == 0) return Array<String*>::New(0);

    bool removeEmpty = (((int32_t)o) & (int32_t)StringSplitOptions::RemoveEmptyEntries) != 0;
    bool trimEntries = (((int32_t)o) & (int32_t)StringSplitOptions::TrimEntries) != 0;

    std::vector<std::u16string> activeSeps;
    for (const auto& sp : seps) {
        if (!sp.empty()) activeSeps.push_back(sp);
    }
    bool splitOnWs = seps.empty();

    std::vector<std::u16string> rawTokens;
    auto pushToken = [&](std::u16string tok) {
        if (trimEntries) {
            size_t b = 0, e = tok.size();
            while (b < e && isWhiteSpaceChar(tok[b])) b++;
            while (e > b && isWhiteSpaceChar(tok[e - 1])) e--;
            tok = tok.substr(b, e - b);
        }
        if (removeEmpty && tok.empty()) return;
        rawTokens.push_back(std::move(tok));
    };

    size_t pos = 0;
    while (pos <= s.size()) {
        if ((int32_t)rawTokens.size() + 1 >= count) {
            pushToken(s.substr(pos));
            break;
        }
        if (splitOnWs) {
            size_t found = pos;
            while (found < s.size() && !isWhiteSpaceChar(s[found])) found++;
            if (found >= s.size()) {
                pushToken(s.substr(pos));
                break;
            }
            pushToken(s.substr(pos, found - pos));
            pos = found + 1;
        } else {
            if (activeSeps.empty()) {
                pushToken(s.substr(pos));
                break;
            }
            size_t bestPos = std::u16string::npos;
            size_t bestLen = 0;
            for (const auto& sp : activeSeps) {
                size_t f = s.find(sp, pos);
                if (f != std::u16string::npos && (bestPos == std::u16string::npos || f < bestPos)) {
                    bestPos = f;
                    bestLen = sp.size();
                }
            }
            if (bestPos == std::u16string::npos) {
                pushToken(s.substr(pos));
                break;
            }
            pushToken(s.substr(pos, bestPos - pos));
            pos = bestPos + bestLen;
        }
    }

    auto* res = Array<String*>::New((int32_t)rawTokens.size());
    for (size_t i = 0; i < rawTokens.size(); i++) {
        res->data[i] = rawTokens[i].empty() ? get_Empty() : New(std::move(rawTokens[i]));
    }
    return res;
}

Array<String*>* String::Split(Array<char16_t>* cs) {
    return Split(cs, INT32_MAX, StringSplitOptions::None);
}

Array<String*>* String::Split(Array<char16_t>* cs, int32_t n) {
    return Split(cs, n, StringSplitOptions::None);
}

Array<String*>* String::Split(Array<char16_t>* cs, StringSplitOptions o) {
    return Split(cs, INT32_MAX, o);
}

Array<String*>* String::Split(Array<char16_t>* cs, int32_t n, StringSplitOptions o) {
    std::vector<std::u16string> seps;
    if (cs) {
        seps.reserve(cs->data.size());
        for (char16_t c : cs->data) seps.emplace_back(1, c);
    }
    return split(seps, n, o);
}

Array<String*>* String::Split(Array<String*>* seps, StringSplitOptions o) {
    std::vector<std::u16string> list;
    if (seps) {
        for (String* p : seps->data) {
            if (p && !p->s.empty()) list.push_back(p->s);
        }
    }
    return split(list, INT32_MAX, o);
}

Array<char16_t>* String::ToCharArray() {
    return Array<char16_t>::From(std::vector<char16_t>(s.begin(), s.end()));
}

// ================================================================ StringComparer
bool StringComparer::Equals(String* a, String* b) {
    return String::Equals(a, b, ignoreCase ? StringComparison::OrdinalIgnoreCase : StringComparison::Ordinal);
}

int32_t StringComparer::GetHashCode(String* a) {
    if (!a) return 0;
    if (!ignoreCase) return a->GetHashCode();
    uint32_t h = 2166136261u;
    for (char16_t c : a->s) {
        h ^= (uint32_t)asciiFoldLower(c);
        h *= 16777619u;
    }
    return (int32_t)h;
}

int32_t StringComparer::Compare(String* a, String* b) {
    if (a == b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    if (!ignoreCase) return String::CompareOrdinal(a, b);
    size_t n = std::min(a->s.size(), b->s.size());
    for (size_t i = 0; i < n; i++) {
        char16_t ca = asciiFoldLower(a->s[i]);
        char16_t cb = asciiFoldLower(b->s[i]);
        if (ca < cb) return -1;
        if (ca > cb) return 1;
    }
    if (a->s.size() < b->s.size()) return -1;
    if (a->s.size() > b->s.size()) return 1;
    return 0;
}

StringComparer* StringComparer::get_OrdinalIgnoreCase() {
    static StringComparer* cmp = [] {
        auto* c = gc_alloc<StringComparer>();
        c->ignoreCase = true;
        gc::pin(static_cast<Object*>(c));
        return c;
    }();
    return cmp;
}

StringComparer* StringComparer::get_Ordinal() {
    static StringComparer* cmp = [] {
        auto* c = gc_alloc<StringComparer>();
        c->ignoreCase = false;
        gc::pin(static_cast<Object*>(c));
        return c;
    }();
    return cmp;
}

// ================================================================ Number & Enum formatting
String* IntToStr(int64_t v) {
    // [perf-strcache] "idle_" + dir and the like run every frame: small ints get
    // one shared, pinned string each (strings are immutable, compared by value).
    if (v >= -16 && v < 256) {
        static String* s_small[272] = {};
        static std::mutex s_mtx;
        std::lock_guard<std::mutex> lk(s_mtx);
        String*& slot = s_small[v + 16];
        if (!slot) {
            char b[8];
            int n = std::snprintf(b, sizeof(b), "%d", (int)v);
            slot = String::FromUtf8(b, n > 0 ? (size_t)n : 0);
            gc::pin(slot);
        }
        return slot;
    }
    char buf[32];
    int n = std::snprintf(buf, sizeof(buf), "%lld", (long long)v);
    return String::FromUtf8(buf, n > 0 ? (size_t)n : 0);
}

String* UIntToStr(uint64_t v) {
    char buf[32];
    int n = std::snprintf(buf, sizeof(buf), "%llu", (unsigned long long)v);
    return String::FromUtf8(buf, n > 0 ? (size_t)n : 0);
}

String* FloatToStr(double v, bool single) {
    if (std::isnan(v)) return String::Lit(u"NaN", 3);
    if (std::isinf(v)) return v > 0 ? String::Lit(u"Infinity", 8) : String::Lit(u"-Infinity", 9);
    if (v == 0.0) v = 0.0; // normalize -0.0
    char buf[64];
    int n = std::snprintf(buf, sizeof(buf), single ? "%.7G" : "%.15G", v);
    return String::FromUtf8(buf, n > 0 ? (size_t)n : 0);
}

namespace {

std::string insertThousands(const std::string& numStr) {
    size_t start = (!numStr.empty() && numStr[0] == '-') ? 1 : 0;
    size_t dot = numStr.find('.', start);
    size_t intEnd = (dot == std::string::npos) ? numStr.size() : dot;
    size_t intLen = intEnd - start;
    if (intLen <= 3) return numStr;

    std::string out;
    out.reserve(numStr.size() + intLen / 3);
    if (start) out.push_back('-');
    size_t firstGroup = intLen % 3;
    if (firstGroup == 0) firstGroup = 3;
    out.append(numStr, start, firstGroup);
    for (size_t pos = start + firstGroup; pos < intEnd; pos += 3) {
        out.push_back(',');
        out.append(numStr, pos, 3);
    }
    if (dot != std::string::npos) out.append(numStr, dot, numStr.size() - dot);
    return out;
}

std::string formatDecimalInt(int64_t val, int prec) {
    bool neg = val < 0;
    uint64_t uval = neg ? (uint64_t)(-(val + 1)) + 1ULL : (uint64_t)val;
    char buf[32];
    int n = std::snprintf(buf, sizeof(buf), "%llu", (unsigned long long)uval);
    std::string digits(buf, n > 0 ? (size_t)n : 0);
    std::string out;
    if (neg) out.push_back('-');
    if ((int)digits.size() < prec) out.append((size_t)(prec - (int)digits.size()), '0');
    out += digits;
    return out;
}

} // namespace

String* FormatNumber(double v, bool integral, String* fmt) {
    if (!fmt || fmt->s.empty()) {
        return integral ? IntToStr((int64_t)v) : FloatToStr(v, false);
    }
    if (!integral) {
        if (std::isnan(v)) return String::Lit(u"NaN", 3);
        if (std::isinf(v)) return v > 0 ? String::Lit(u"Infinity", 8) : String::Lit(u"-Infinity", 9);
    }

    std::string fs = fmt->utf8();
    char kind = fs[0];
    bool isStd = false;
    int prec = -1;
    if ((kind >= 'A' && kind <= 'Z') || (kind >= 'a' && kind <= 'z')) {
        bool digitsOnly = true;
        int p = 0;
        for (size_t i = 1; i < fs.size(); i++) {
            if (fs[i] < '0' || fs[i] > '9') { digitsOnly = false; break; }
            p = p * 10 + (fs[i] - '0');
        }
        if (digitsOnly) {
            isStd = true;
            if (fs.size() > 1) prec = p;
        }
    }

    if (isStd) {
        char uk = (kind >= 'a' && kind <= 'z') ? (char)(kind - 32) : kind;
        char buf[128];
        if (uk == 'D') {
            return String::FromUtf8(formatDecimalInt((int64_t)v, prec >= 0 ? prec : 1));
        }
        if (uk == 'X') {
            int64_t iv = (int64_t)v;
            uint64_t uv = (iv < 0 && iv >= INT32_MIN) ? (uint64_t)(uint32_t)(int32_t)iv : (uint64_t)iv;
            int minW = prec >= 0 ? prec : 1;
            int n = std::snprintf(buf, sizeof(buf), kind == 'X' ? "%0*llX" : "%0*llx", minW, (unsigned long long)uv);
            return String::FromUtf8(buf, n > 0 ? (size_t)n : 0);
        }
        if (uk == 'F') {
            int p = prec >= 0 ? prec : 2;
            if (v == 0.0) v = 0.0;
            int n = std::snprintf(buf, sizeof(buf), "%.*f", p, v);
            return String::FromUtf8(buf, n > 0 ? (size_t)n : 0);
        }
        if (uk == 'N') {
            int p = prec >= 0 ? prec : 2;
            if (v == 0.0) v = 0.0;
            int n = std::snprintf(buf, sizeof(buf), "%.*f", p, v);
            return String::FromUtf8(insertThousands(std::string(buf, n > 0 ? (size_t)n : 0)));
        }
        if (uk == 'E') {
            int p = prec >= 0 ? prec : 6;
            int n = std::snprintf(buf, sizeof(buf), kind == 'E' ? "%.*E" : "%.*e", p, v);
            return String::FromUtf8(buf, n > 0 ? (size_t)n : 0);
        }
        if (uk == 'G') {
            if (prec < 0) return integral ? IntToStr((int64_t)v) : FloatToStr(v, false);
            int n = std::snprintf(buf, sizeof(buf), kind == 'G' ? "%.*G" : "%.*g", prec, v);
            return String::FromUtf8(buf, n > 0 ? (size_t)n : 0);
        }
        if (uk == 'P') {
            int p = prec >= 0 ? prec : 2;
            int n = std::snprintf(buf, sizeof(buf), "%.*f", p, v * 100.0);
            std::string res = insertThousands(std::string(buf, n > 0 ? (size_t)n : 0)) + " %";
            return String::FromUtf8(res);
        }
        if (uk == 'C') {
            int p = prec >= 0 ? prec : 2;
            double av = v < 0 ? -v : v;
            int n = std::snprintf(buf, sizeof(buf), "%.*f", p, av);
            std::string res = (v < 0 ? "-$" : "$") + insertThousands(std::string(buf, n > 0 ? (size_t)n : 0));
            return String::FromUtf8(res);
        }
    }

    // Custom numeric format (e.g. "00", "0.00", "0.##", "#,##0.0")
    size_t dotPos = fs.find('.');
    std::string intPat = (dotPos == std::string::npos) ? fs : fs.substr(0, dotPos);
    std::string fracPat = (dotPos == std::string::npos) ? "" : fs.substr(dotPos + 1);

    int minInt = 0;
    bool hasComma = (intPat.find(',') != std::string::npos);
    for (char c : intPat) {
        if (c == '0') minInt++;
    }
    int minFrac = 0;
    int maxFrac = 0;
    for (char c : fracPat) {
        if (c == '0') { maxFrac++; minFrac = maxFrac; }
        else if (c == '#') { maxFrac++; }
    }

    if (maxFrac == 0 && minInt > 0 && integral) {
        std::string res = formatDecimalInt((int64_t)v, minInt);
        if (hasComma) res = insertThousands(res);
        return String::FromUtf8(res);
    }

    char buf[128];
    if (v == 0.0) v = 0.0;
    int n = std::snprintf(buf, sizeof(buf), "%.*f", maxFrac, v);
    std::string raw(buf, n > 0 ? (size_t)n : 0);

    size_t rdot = raw.find('.');
    std::string rint = (rdot == std::string::npos) ? raw : raw.substr(0, rdot);
    std::string rfrac = (rdot == std::string::npos) ? "" : raw.substr(rdot + 1);

    bool neg = !rint.empty() && rint[0] == '-';
    std::string rdigits = neg ? rint.substr(1) : rint;
    if ((int)rdigits.size() < minInt) {
        rdigits = std::string((size_t)(minInt - (int)rdigits.size()), '0') + rdigits;
    }
    while ((int)rfrac.size() > minFrac && !rfrac.empty() && rfrac.back() == '0') {
        rfrac.pop_back();
    }

    std::string out = (neg ? "-" : "") + rdigits;
    if (hasComma) out = insertThousands(out);
    if (!rfrac.empty()) {
        out.push_back('.');
        out += rfrac;
    }
    return String::FromUtf8(out);
}

String* EnumToString(int64_t v, int n, const char16_t* (*name)(int), int64_t (*value)(int), bool flags) {
    if (!flags) {
        for (int i = 0; i < n; i++) {
            if (value(i) == v) return String::New(name(i));
        }
        return IntToStr(v);
    }

    if (v == 0) {
        for (int i = 0; i < n; i++) {
            if (value(i) == 0) return String::New(name(i));
        }
        return String::Lit(u"0", 1);
    }

    std::vector<int> order;
    order.reserve((size_t)(n > 0 ? n : 0));
    for (int i = 0; i < n; i++) order.push_back(i);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return (uint64_t)value(a) > (uint64_t)value(b);
    });

    uint64_t rem = (uint64_t)v;
    std::vector<std::u16string> matched;
    for (int idx : order) {
        uint64_t fv = (uint64_t)value(idx);
        if (fv == 0) continue;
        if ((rem & fv) == fv) {
            rem &= ~fv;
            matched.emplace_back(name(idx));
        }
    }

    if (rem != 0 || matched.empty()) return IntToStr(v);
    std::u16string out;
    for (int i = (int)matched.size() - 1; i >= 0; i--) {
        if (!out.empty()) out += u", ";
        out += matched[(size_t)i];
    }
    return String::New(std::move(out));
}

// ================================================================ Prim<T> & parseBoxed<T>
namespace {

std::string trimmedUtf8(String* s) {
    if (!s) return {};
    size_t b = 0, e = s->s.size();
    while (b < e && isWhiteSpaceChar(s->s[b])) b++;
    while (e > b && isWhiteSpaceChar(s->s[e - 1])) e--;
    return utf16ToUtf8(s->s.substr(b, e - b));
}

// [perf-update] Plain "-?[0-9]{1,9}" (the bulk of map/animation data) is parsed
// directly; everything else takes the general path below. Same results.
inline bool fastPlainDecimal(String* s, long long& v) {
    if (!s) return false;
    const char16_t* b = s->s.data(); const char16_t* e = b + s->s.size();
    bool neg = false;
    if (b < e && *b == u'-') { neg = true; ++b; }
    size_t n = (size_t)(e - b);
    if (n == 0 || n > 9) return false;
    long long r = 0;
    for (; b < e; ++b) { if (*b < u'0' || *b > u'9') return false; r = r * 10 + (*b - u'0'); }
    v = neg ? -r : r;
    return true;
}

template<class T> bool tryParseSigned(String* s, T& out) {
    if (long long fv; fastPlainDecimal(s, fv) && fv >= (long long)std::numeric_limits<T>::min() && fv <= (long long)std::numeric_limits<T>::max()) { out = (T)fv; return true; }
    std::string str = trimmedUtf8(s);
    if (str.empty()) { out = 0; return false; }
    errno = 0;
    char* end = nullptr;
    long long v = std::strtoll(str.c_str(), &end, 10);
    if (end != str.c_str() + str.size() || errno == ERANGE) { out = 0; return false; }
    if (v < (long long)std::numeric_limits<T>::min() || v > (long long)std::numeric_limits<T>::max()) {
        out = 0; return false;
    }
    out = (T)v;
    return true;
}

template<class T> bool tryParseUnsigned(String* s, T& out) {
    std::string str = trimmedUtf8(s);
    if (str.empty() || str[0] == '-') { out = 0; return false; }
    errno = 0;
    char* end = nullptr;
    unsigned long long v = std::strtoull(str.c_str(), &end, 10);
    if (end != str.c_str() + str.size() || errno == ERANGE) { out = 0; return false; }
    if (v > (unsigned long long)std::numeric_limits<T>::max()) {
        out = 0; return false;
    }
    out = (T)v;
    return true;
}

template<class T> T parseOrThrow(String* s) {
    if constexpr (std::is_integral_v<T> && std::is_signed_v<T> && !std::is_same_v<T, char16_t>) {
        if (long long fv; fastPlainDecimal(s, fv) && fv >= (long long)std::numeric_limits<T>::min() && fv <= (long long)std::numeric_limits<T>::max()) return (T)fv;
    }
    if (!s) throw gc_new<ArgumentNullException>(String::Lit(u"s", 1));
    T out{};
    if (!Prim<T>::TryParse(s, out)) {
        throw gc_new<FormatException>(String::Concat(String::Lit(u"Input string was not in a correct format: ", 44), s));
    }
    return out;
}

bool eqAsciiIC(const std::string& a, const char* b) {
    size_t n = std::strlen(b);
    if (a.size() != n) return false;
    for (size_t i = 0; i < n; i++) {
        char ca = (a[i] >= 'A' && a[i] <= 'Z') ? (char)(a[i] + 32) : a[i];
        char cb = (b[i] >= 'A' && b[i] <= 'Z') ? (char)(b[i] + 32) : b[i];
        if (ca != cb) return false;
    }
    return true;
}

} // namespace

template<> bool Prim<bool>::TryParse(String* s, bool& out) {
    std::string str = trimmedUtf8(s);
    if (eqAsciiIC(str, "true")) { out = true; return true; }
    if (eqAsciiIC(str, "false")) { out = false; return true; }
    out = false;
    return false;
}
template<> bool Prim<bool>::Parse(String* s) { return parseOrThrow<bool>(s); }

template<> bool Prim<char16_t>::TryParse(String* s, char16_t& out) {
    if (!s || s->s.size() != 1) { out = 0; return false; }
    out = s->s[0];
    return true;
}
template<> char16_t Prim<char16_t>::Parse(String* s) { return parseOrThrow<char16_t>(s); }

template<> bool Prim<int8_t>::TryParse(String* s, int8_t& out) { return tryParseSigned(s, out); }
template<> int8_t Prim<int8_t>::Parse(String* s) { return parseOrThrow<int8_t>(s); }

template<> bool Prim<uint8_t>::TryParse(String* s, uint8_t& out) { return tryParseUnsigned(s, out); }
template<> uint8_t Prim<uint8_t>::Parse(String* s) { return parseOrThrow<uint8_t>(s); }

template<> bool Prim<int16_t>::TryParse(String* s, int16_t& out) { return tryParseSigned(s, out); }
template<> int16_t Prim<int16_t>::Parse(String* s) { return parseOrThrow<int16_t>(s); }

template<> bool Prim<uint16_t>::TryParse(String* s, uint16_t& out) { return tryParseUnsigned(s, out); }
template<> uint16_t Prim<uint16_t>::Parse(String* s) { return parseOrThrow<uint16_t>(s); }

template<> bool Prim<int32_t>::TryParse(String* s, int32_t& out) { return tryParseSigned(s, out); }
template<> int32_t Prim<int32_t>::Parse(String* s) { return parseOrThrow<int32_t>(s); }

template<> bool Prim<uint32_t>::TryParse(String* s, uint32_t& out) { return tryParseUnsigned(s, out); }
template<> uint32_t Prim<uint32_t>::Parse(String* s) { return parseOrThrow<uint32_t>(s); }

template<> bool Prim<int64_t>::TryParse(String* s, int64_t& out) { return tryParseSigned(s, out); }
template<> int64_t Prim<int64_t>::Parse(String* s) { return parseOrThrow<int64_t>(s); }

template<> bool Prim<uint64_t>::TryParse(String* s, uint64_t& out) { return tryParseUnsigned(s, out); }
template<> uint64_t Prim<uint64_t>::Parse(String* s) { return parseOrThrow<uint64_t>(s); }

template<> bool Prim<float>::TryParse(String* s, float& out) {
    std::string str = trimmedUtf8(s);
    if (str.empty()) { out = 0; return false; }
    if (eqAsciiIC(str, "nan")) { out = std::numeric_limits<float>::quiet_NaN(); return true; }
    if (eqAsciiIC(str, "infinity") || eqAsciiIC(str, "+infinity")) { out = std::numeric_limits<float>::infinity(); return true; }
    if (eqAsciiIC(str, "-infinity")) { out = -std::numeric_limits<float>::infinity(); return true; }
    if (str.find('x') != std::string::npos || str.find('X') != std::string::npos) { out = 0; return false; }
    errno = 0;
    char* end = nullptr;
    float v = std::strtof(str.c_str(), &end);
    if (end != str.c_str() + str.size() || (errno == ERANGE && std::isinf(v))) { out = 0; return false; }
    out = v;
    return true;
}
template<> float Prim<float>::Parse(String* s) { return parseOrThrow<float>(s); }

template<> bool Prim<double>::TryParse(String* s, double& out) {
    std::string str = trimmedUtf8(s);
    if (str.empty()) { out = 0; return false; }
    if (eqAsciiIC(str, "nan")) { out = std::numeric_limits<double>::quiet_NaN(); return true; }
    if (eqAsciiIC(str, "infinity") || eqAsciiIC(str, "+infinity")) { out = std::numeric_limits<double>::infinity(); return true; }
    if (eqAsciiIC(str, "-infinity")) { out = -std::numeric_limits<double>::infinity(); return true; }
    if (str.find('x') != std::string::npos || str.find('X') != std::string::npos) { out = 0; return false; }
    errno = 0;
    char* end = nullptr;
    double v = std::strtod(str.c_str(), &end);
    if (end != str.c_str() + str.size() || (errno == ERANGE && std::isinf(v))) { out = 0; return false; }
    out = v;
    return true;
}
template<> double Prim<double>::Parse(String* s) { return parseOrThrow<double>(s); }

template<> bool Prim<char16_t>::IsUpper(char16_t c) {
    return (c >= u'A' && c <= u'Z') || (c >= 0x00C0 && c <= 0x00D6) || (c >= 0x00D8 && c <= 0x00DE) || c == 0x0178;
}
template<> bool Prim<char16_t>::IsLower(char16_t c) {
    return (c >= u'a' && c <= u'z') || (c >= 0x00DF && c <= 0x00F6) || (c >= 0x00F8 && c <= 0x00FF);
}
template<> bool Prim<char16_t>::IsLetter(char16_t c) {
    return IsUpper(c) || IsLower(c) || (c >= 0x0100 && c <= 0x024F) || (c >= 0x0370 && c <= 0x04FF);
}
template<> char16_t Prim<char16_t>::ToUpper(char16_t c) { return asciiFoldUpper(c); }
template<> char16_t Prim<char16_t>::ToLower(char16_t c) { return asciiFoldLower(c); }

template<> Object* parseBoxed<bool>(String* s) { return box(Prim<bool>::Parse(s)); }
template<> Object* parseBoxed<char16_t>(String* s) { return box(Prim<char16_t>::Parse(s)); }
template<> Object* parseBoxed<int8_t>(String* s) { return box(Prim<int8_t>::Parse(s)); }
template<> Object* parseBoxed<uint8_t>(String* s) { return box(Prim<uint8_t>::Parse(s)); }
template<> Object* parseBoxed<int16_t>(String* s) { return box(Prim<int16_t>::Parse(s)); }
template<> Object* parseBoxed<uint16_t>(String* s) { return box(Prim<uint16_t>::Parse(s)); }
template<> Object* parseBoxed<int32_t>(String* s) { return box(Prim<int32_t>::Parse(s)); }
template<> Object* parseBoxed<uint32_t>(String* s) { return box(Prim<uint32_t>::Parse(s)); }
template<> Object* parseBoxed<int64_t>(String* s) { return box(Prim<int64_t>::Parse(s)); }
template<> Object* parseBoxed<uint64_t>(String* s) { return box(Prim<uint64_t>::Parse(s)); }
template<> Object* parseBoxed<float>(String* s) { return box(Prim<float>::Parse(s)); }
template<> Object* parseBoxed<double>(String* s) { return box(Prim<double>::Parse(s)); }

// ================================================================ Reflection (Type)
namespace {

struct TypeRegistry {
    std::mutex mtx;
    std::unordered_map<std::type_index, Type*> map;
};

TypeRegistry& typeRegistry() {
    static TypeRegistry reg;
    return reg;
}

const char16_t* builtinTypeName(const std::type_info& ti) {
    if (ti == typeid(Object)) return u"System.Object";
    if (ti == typeid(String)) return u"System.String";
    if (ti == typeid(bool)) return u"System.Boolean";
    if (ti == typeid(char16_t)) return u"System.Char";
    if (ti == typeid(int8_t)) return u"System.SByte";
    if (ti == typeid(uint8_t)) return u"System.Byte";
    if (ti == typeid(int16_t)) return u"System.Int16";
    if (ti == typeid(uint16_t)) return u"System.UInt16";
    if (ti == typeid(int32_t)) return u"System.Int32";
    if (ti == typeid(uint32_t)) return u"System.UInt32";
    if (ti == typeid(int64_t)) return u"System.Int64";
    if (ti == typeid(uint64_t)) return u"System.UInt64";
    if (ti == typeid(float)) return u"System.Single";
    if (ti == typeid(double)) return u"System.Double";
    return nullptr;
}

} // namespace

Type* makeType(const std::type_info& ti, int kind, const char16_t* name, Object* (*parse)(String*)) {
    auto& reg = typeRegistry();
    std::lock_guard<std::mutex> lk(reg.mtx);
    std::type_index key(ti);
    auto it = reg.map.find(key);
    if (it != reg.map.end()) {
        Type* t = it->second;
        if (t->kind == 0 && kind != 0) t->kind = kind;
        if (!t->boxParse && parse) t->boxParse = parse;
        if (name && !t->Name) {
            t->Name = __S_lit(name);
            if (!t->FullName) t->FullName = t->Name;
        }
        return t;
    }

    auto* t = gc_alloc<Type>();
    gc::pin(static_cast<Object*>(t));
    t->info = &ti;
    t->kind = kind;
    t->boxParse = parse;
    if (name) {
        t->Name = __S_lit(name);
        t->FullName = t->Name;
    } else if (const char16_t* bname = builtinTypeName(ti)) {
        t->FullName = __S_lit(bname);
        const char16_t* dot = nullptr;
        for (const char16_t* p = bname; *p; p++) {
            if (*p == u'.') dot = p;
        }
        t->Name = dot ? __S_lit(dot + 1) : t->FullName;
    } else {
        t->Name = String::FromUtf8(ti.name(), std::strlen(ti.name()));
    }
    reg.map.emplace(key, t);
    return t;
}

void Type::AddConstructor(std::initializer_list<Type*> params, Object* (*fn)(Array<Object*>*)) {
    auto* ci = gc_alloc<ConstructorInfo>();
    ci->fn = fn;
    ci->params = Array<ParameterInfo*>::New((int32_t)params.size());
    int32_t idx = 0;
    for (Type* pt : params) {
        auto* pi = gc_alloc<ParameterInfo>();
        pi->ParameterType = pt;
        ci->params->data[(size_t)idx++] = pi;
    }
    ctors.push_back(ci);
}

void Type::AddField(const char16_t* name, Type* ft, std::function<Object*(Object*)> g, std::function<void(Object*, Object*)> s, bool isStatic, bool isPublic) {
    auto* fi = gc_alloc<FieldInfo>();
    fi->Name = __S_lit(name);
    fi->FieldType = ft;
    fi->get = std::move(g);
    fi->set = std::move(s);
    fi->IsStatic = isStatic;
    fi->IsPublic = isPublic;
    fields.push_back(fi);
}

Array<ConstructorInfo*>* Type::GetConstructors() {
    return Array<ConstructorInfo*>::From(ctors);
}

FieldInfo* Type::GetField(String* name) {
    if (!name) return nullptr;
    for (Type* cur = this; cur; cur = cur->BaseType) {
        for (FieldInfo* f : cur->fields) {
            if (f && String::op_Equality(f->Name, name)) return f;
        }
    }
    return nullptr;
}

Array<FieldInfo*>* Type::GetFields() {
    std::vector<FieldInfo*> all;
    for (Type* cur = this; cur; cur = cur->BaseType) {
        for (FieldInfo* f : cur->fields) all.push_back(f);
    }
    return Array<FieldInfo*>::From(std::move(all));
}

void Type::__trace() {
    gc_mark(Name);
    gc_mark(FullName);
    gc_mark(BaseType);
    for (auto* c : ctors) gc_mark(c);
    for (auto* f : fields) gc_mark(f);
}

} // namespace System
