// System.* subset: math, convert, IO, text, threading, globalization, reflection bits.
#pragma once
#include "collections.h"
#include <cstdio>
#include <mutex>
#include <atomic>

namespace System {

// 3DS port: false for languages whose localized textures/fonts are not shipped on the 3DS
// (see kSkipped3dsLangTags in system.cpp). Always true on the host.
bool Port3dsLanguageAvailable(const char* code);

enum class MidpointRounding : int32_t { ToEven = 0, AwayFromZero = 1, ToZero = 2, ToNegativeInfinity = 3, ToPositiveInfinity = 4 };
enum class Environment_SpecialFolder : int32_t { ApplicationData = 26, LocalApplicationData = 28, Personal = 5, MyDocuments = 5, UserProfile = 40 };

struct Math {
    static constexpr double PI = 3.14159265358979323846;
    static constexpr double E = 2.7182818284590452354;
    static int32_t Abs(int32_t v) { return v < 0 ? -v : v; }
    static int64_t Abs(int64_t v) { return v < 0 ? -v : v; }
    static float Abs(float v) { return std::fabs(v); }
    static double Abs(double v) { return std::fabs(v); }
    static int32_t Max(int32_t a, int32_t b) { return a > b ? a : b; }
    static int64_t Max(int64_t a, int64_t b) { return a > b ? a : b; }
    static float Max(float a, float b) { if (std::isnan(a)) return a; return a > b ? a : b; }
    static double Max(double a, double b) { if (std::isnan(a)) return a; return a > b ? a : b; }
    static int32_t Min(int32_t a, int32_t b) { return a < b ? a : b; }
    static int64_t Min(int64_t a, int64_t b) { return a < b ? a : b; }
    static float Min(float a, float b) { if (std::isnan(a)) return a; return a < b ? a : b; }
    static double Min(double a, double b) { if (std::isnan(a)) return a; return a < b ? a : b; }
    static int32_t Clamp(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }
    static float Clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }
    static double Clamp(double v, double lo, double hi) { return v < lo ? lo : v > hi ? hi : v; }
    static int32_t Sign(int32_t v) { return (v > 0) - (v < 0); }
    static int32_t Sign(int64_t v) { return (v > 0) - (v < 0); }
    static int32_t Sign(float v) { return (v > 0) - (v < 0); }
    static int32_t Sign(double v) { return (v > 0) - (v < 0); }
    static double Round(double v) { return std::nearbyint(v); }
    static double Round(double v, MidpointRounding m) { return m == MidpointRounding::AwayFromZero ? std::round(v) : std::nearbyint(v); }
    static double Round(double v, int32_t digits) { double p = std::pow(10.0, digits); return std::nearbyint(v * p) / p; }
    static double Floor(double v) { return std::floor(v); }
    static double Ceiling(double v) { return std::ceil(v); }
    static double Truncate(double v) { return std::trunc(v); }
    static double Sqrt(double v) { return std::sqrt(v); }
    static double Pow(double a, double b) { return std::pow(a, b); }
    static double Sin(double v) { return std::sin(v); }
    static double Cos(double v) { return std::cos(v); }
    static double Tan(double v) { return std::tan(v); }
    static double Asin(double v) { return std::asin(v); }
    static double Acos(double v) { return std::acos(v); }
    static double Atan(double v) { return std::atan(v); }
    static double Atan2(double y, double x) { return std::atan2(y, x); }
    static double Exp(double v) { return std::exp(v); }
    static double Log(double v) { return std::log(v); }
    static double Log10(double v) { return std::log10(v); }
};
struct MathF {
    static constexpr float PI = 3.14159265f;
    static constexpr float Tau = 6.28318530f;
    static constexpr float E = 2.71828183f;
    static float Abs(float v) { return std::fabs(v); }
    static float Max(float a, float b) { return Math::Max(a, b); }
    static float Min(float a, float b) { return Math::Min(a, b); }
    static float Round(float v) { return std::nearbyintf(v); }
    static float Floor(float v) { return std::floor(v); }
    static float Ceiling(float v) { return std::ceil(v); }
    static float Truncate(float v) { return std::trunc(v); }
    static float Sqrt(float v) { return std::sqrt(v); }
    static float Pow(float a, float b) { return std::pow(a, b); }
    static float Sin(float v) { return std::sin(v); }
    static float Cos(float v) { return std::cos(v); }
    static float Tan(float v) { return std::tan(v); }
    static float Asin(float v) { return std::asin(v); }
    static float Acos(float v) { return std::acos(v); }
    static float Atan(float v) { return std::atan(v); }
    static float Atan2(float y, float x) { return std::atan2(y, x); }
    static int32_t Sign(float v) { return (v > 0) - (v < 0); }
    static float IEEERemainder(float a, float b) { return std::remainder(a, b); }
};

struct Convert {
    static int32_t ToInt32(bool b) { return b ? 1 : 0; }
    static int32_t ToInt32(String* s) { return s ? Prim<int32_t>::Parse(s) : 0; }
    static int32_t ToInt32(double d) { return (int32_t)std::nearbyint(d); }
    static int32_t ToInt32(float d) { return (int32_t)std::nearbyint(d); }
    static int32_t ToInt32(int64_t d) { return (int32_t)d; }
    static bool ToBoolean(String* s);
    static Object* ChangeType(Object* v, Type* t, Object* provider);
};

struct Random : virtual Object {
    uint64_t state;
    Random();
    explicit Random(int32_t seed) : state((uint64_t)(uint32_t)seed * 6364136223846793005ULL + 1442695040888963407ULL) {}
    uint32_t next32() { state = state * 6364136223846793005ULL + 1442695040888963407ULL; return (uint32_t)(state >> 33); }
    int32_t Next() { return (int32_t)(next32() & 0x7fffffff); }
    int32_t Next(int32_t max) { return max <= 0 ? 0 : (int32_t)(NextDouble() * max); }
    int32_t Next(int32_t lo, int32_t hi) { return hi <= lo ? lo : lo + (int32_t)(NextDouble() * ((int64_t)hi - lo)); }
    double NextDouble() { return (next32() >> 1) * (1.0 / 2147483648.0); }
    float NextSingle() { return (float)NextDouble(); }
};

struct TimeSpan {
    int64_t ticks = 0;   // 100ns
    TimeSpan() {}
    explicit TimeSpan(int64_t t) : ticks(t) {}
    int64_t get_Ticks() const { return ticks; }
    int32_t get_Milliseconds() const { return (int32_t)((ticks / 10000) % 1000); }
    int32_t get_Seconds() const { return (int32_t)((ticks / 10000000) % 60); }
    double get_TotalMilliseconds() const { return ticks / 10000.0; }
    double get_TotalSeconds() const { return ticks / 10000000.0; }
    static TimeSpan FromMilliseconds(double ms) { return TimeSpan((int64_t)(ms * 10000)); }
    static TimeSpan FromSeconds(double s) { return TimeSpan((int64_t)(s * 10000000)); }
    static TimeSpan get_Zero() { return TimeSpan(); }
    bool operator==(const TimeSpan& o) const { return ticks == o.ticks; }
    bool operator!=(const TimeSpan& o) const { return ticks != o.ticks; }
    bool operator<(const TimeSpan& o) const { return ticks < o.ticks; }
    bool operator>(const TimeSpan& o) const { return ticks > o.ticks; }
    TimeSpan operator+(const TimeSpan& o) const { return TimeSpan(ticks + o.ticks); }
    TimeSpan operator-(const TimeSpan& o) const { return TimeSpan(ticks - o.ticks); }
    String* ToString() const;
};
struct DateTime {
    int64_t ticks = 0;
    static DateTime get_Now();
    static DateTime get_UtcNow() { return get_Now(); }
    bool operator<(const DateTime& o) const { return ticks < o.ticks; }
    bool operator>(const DateTime& o) const { return ticks > o.ticks; }
    bool operator==(const DateTime& o) const { return ticks == o.ticks; }
    TimeSpan operator-(const DateTime& o) const { return TimeSpan(ticks - o.ticks); }
    String* ToString() const;
};

struct HashCode {
    uint32_t h = 2166136261u;
    template<class T> void Add(const T& v) { h = (h ^ (uint32_t)hash_(v)) * 16777619u; }
    int32_t ToHashCode() const { return (int32_t)h; }
    template<class... T> static int32_t Combine(const T&... v) { HashCode c; (c.Add(v), ...); return c.ToHashCode(); }
};

struct Environment {
    static String* GetEnvironmentVariable(String* name);
    static String* GetFolderPath(Environment_SpecialFolder f);
    static String* get_NewLine();
    static int32_t get_TickCount();
};
struct AppContext { static String* get_BaseDirectory(); };

struct Enum {
    static Array<int64_t>* GetValuesRaw(Type* t);
    struct Values;
    static Values* GetValues(Type* t);
};
struct EnumVal {
    int64_t v;
    template<class E> operator E() const {
        if constexpr (std::is_same_v<E, Object*>) return ::System::box<int64_t>(v);
        else return (E)v;
    }
};
struct Enum::Values : ArrayImpl<int64_t, Enum::Values> {
    struct It {
        const int64_t* p;
        EnumVal operator*() const { return {*p}; }
        It& operator++() { ++p; return *this; }
        bool operator!=(const It& o) const { return p != o.p; }
    };
    It begin() { return {data.data()}; }
    It end() { return {data.data() + data.size()}; }
};

// lock(x) { } : striped recursive mutexes keyed by object address
struct Lock {
    std::recursive_mutex* m;
    explicit Lock(Object* o);
    ~Lock() { m->unlock(); }
};

namespace Diagnostics {
struct Debug {
    static void WriteLine(String* s);
    static void WriteLine(String* s, String* category);
    static void Assert(bool c) {}
    static void Assert(bool c, String*) {}
};
struct Stopwatch : virtual Object {
    int64_t start = 0, acc = 0; bool running = false;
    static int64_t nowTicks();
    static Stopwatch* StartNew() { auto s = gc_new<Stopwatch>(); s->Start(); return s; }
    void Start() { if (!running) { start = nowTicks(); running = true; } }
    void Stop() { if (running) { acc += nowTicks() - start; running = false; } }
    void Reset() { acc = 0; running = false; }
    void Restart() { acc = 0; running = false; Start(); }
    int64_t ticks() const { return acc + (running ? nowTicks() - start : 0); }
    TimeSpan get_Elapsed() const { return TimeSpan(ticks()); }
    int64_t get_ElapsedMilliseconds() const { return ticks() / 10000; }
};
}

namespace Globalization {
enum class NumberStyles : int32_t { None = 0, Integer = 7, Float = 167, Number = 111, Any = 511, AllowDecimalPoint = 32 };
struct CultureInfo : virtual IFormatProvider {
    static CultureInfo* get_InvariantCulture();
    static CultureInfo* get_CurrentCulture() { return get_InvariantCulture(); }
};
struct TextElementEnumerator : virtual Object {
    String* s; int32_t pos = -1, next = 0;
    explicit TextElementEnumerator(String* s) : s(s) {}
    bool MoveNext();
    int32_t get_ElementIndex() const { return pos; }
    void __trace() override { gc_mark(s); }
};
struct StringInfo { static TextElementEnumerator* GetTextElementEnumerator(String* s) { return gc_new<TextElementEnumerator>(s); } };
}

namespace Reflection {
enum class BindingFlags : int32_t { Default = 0, Instance = 4, Static = 8, Public = 16, NonPublic = 32 };
using ::System::FieldInfo;
using ::System::ConstructorInfo;
using ::System::ParameterInfo;
}

namespace Text {
struct Encoding : virtual Object { static Encoding* get_UTF8(); static Encoding* get_Default() { return get_UTF8(); } };
struct StringBuilder : virtual Object {
    std::u16string s;
    StringBuilder() {}
    explicit StringBuilder(int32_t cap) { s.reserve(cap > 0 ? cap : 0); }
    explicit StringBuilder(String* v) { if (v) s = v->s; }
    StringBuilder* Append(char16_t c) { s.push_back(c); return this; }
    StringBuilder* Append(String* v) { if (v) s += v->s; return this; }
    StringBuilder* Append(int32_t v) { s += ToStr(v)->s; return this; }
    StringBuilder* Append(float v) { s += ToStr(v)->s; return this; }
    StringBuilder* Append(Object* v) { if (v) s += v->ToString()->s; return this; }
    StringBuilder* AppendLine() { s.push_back(u'\n'); return this; }
    StringBuilder* AppendLine(String* v) { Append(v); s.push_back(u'\n'); return this; }
    StringBuilder* Clear() { s.clear(); return this; }
    StringBuilder* Insert(int32_t i, String* v) { s.insert(i, v->s); return this; }
    StringBuilder* Remove(int32_t i, int32_t n) { s.erase(i, n); return this; }
    int32_t get_Length() const { return (int32_t)s.size(); }
    void set_Length(int32_t n) { s.resize(n); }
    char16_t get_Chars(int32_t i) const { return s.at(i); }
    String* ToString() override { return String::New(s); }
};
namespace RegularExpressions {
enum class RegexOptions : int32_t { None = 0, IgnoreCase = 1, CultureInvariant = 512 };
struct Regex : virtual Object {
    struct Impl; Impl* impl;
    Regex(String* pattern, RegexOptions opt);
    explicit Regex(String* pattern) : Regex(pattern, RegexOptions::None) {}
    ~Regex();
    bool IsMatch(String* s);
};
}
}

namespace Threading {
using ThreadStart = Delegate<void()>;
using ParameterizedThreadStart = Delegate<void(Object*)>;
struct Thread : virtual Object {
    ThreadStart* start = nullptr;
    ParameterizedThreadStart* pstart = nullptr;
    Object* arg = nullptr;
    String* Name = nullptr;
    bool background = false;
    struct Impl; Impl* impl = nullptr;
    explicit Thread(ThreadStart* s) : start(s) {}
    explicit Thread(ParameterizedThreadStart* s) : pstart(s) {}
    ~Thread();
    void Start();
    void Start(Object* a) { arg = a; Start(); }
    void Join();
    bool Join(int32_t ms);
    bool get_IsAlive();
    void set_IsBackground(bool b) { background = b; }
    bool get_IsBackground() { return background; }
    void set_Name(String* n) { Name = n; }
    String* get_Name() { return Name; }
    static void Sleep(int32_t ms);
    void __trace() override { gc_mark(start); gc_mark(pstart); gc_mark(arg); gc_mark(Name); }
};
struct ThreadPool { static bool QueueUserWorkItem(Delegate<void(Object*)>* cb) { cb->Invoke(nullptr); return true; } };
struct Interlocked {
    static int32_t Increment(int32_t& v) { return __atomic_add_fetch(&v, 1, __ATOMIC_SEQ_CST); }
    static int32_t Decrement(int32_t& v) { return __atomic_sub_fetch(&v, 1, __ATOMIC_SEQ_CST); }
    static int32_t Exchange(int32_t& v, int32_t n) { return __atomic_exchange_n(&v, n, __ATOMIC_SEQ_CST); }
    static int32_t CompareExchange(int32_t& v, int32_t n, int32_t cmp) { __atomic_compare_exchange_n(&v, &cmp, n, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); return cmp; }
    static int32_t Add(int32_t& v, int32_t n) { return __atomic_add_fetch(&v, n, __ATOMIC_SEQ_CST); }
};
struct Volatile {
    static int32_t Read(const int32_t& v) { return __atomic_load_n(&v, __ATOMIC_SEQ_CST); }
    static void Write(int32_t& v, int32_t n) { __atomic_store_n(&v, n, __ATOMIC_SEQ_CST); }
    static bool Read(const bool& v) { return __atomic_load_n(&v, __ATOMIC_SEQ_CST); }
    static void Write(bool& v, bool n) { __atomic_store_n(&v, n, __ATOMIC_SEQ_CST); }
};
struct CancellationToken {
    std::atomic<bool>* flag = nullptr;
    bool get_IsCancellationRequested() const { return flag && flag->load(); }
};
struct CancellationTokenSource : virtual Object {
    std::atomic<bool> flag{false};
    void Cancel() { flag = true; }
    CancellationToken get_Token() { CancellationToken t; t.flag = &flag; return t; }
    void Dispose() {}
};
}

namespace Runtime::CompilerServices {
template<class K, class V> struct ConditionalWeakTable : virtual Object {
    std::unordered_map<K, V> m;
    void AddOrUpdate(K k, V v) { m[k] = v; }
    void Add(K k, V v) { m[k] = v; }
    bool TryGetValue(K k, V& out) { auto it = m.find(k); if (it == m.end()) { out = V{}; return false; } out = it->second; return true; }
    bool Remove(K k) { return m.erase(k) != 0; }
    void __trace() override { for (auto& e : m) gc_mark(e.second); }   // keys are weak
};
}

// ================================================================ IO
namespace IO {
enum class FileMode : int32_t { CreateNew = 1, Create = 2, Open = 3, OpenOrCreate = 4, Truncate = 5, Append = 6 };
enum class FileAccess : int32_t { Read = 1, Write = 2, ReadWrite = 3 };
enum class FileShare : int32_t { None = 0, Read = 1, Write = 2, ReadWrite = 3, Delete = 4 };
enum class SeekOrigin : int32_t { Begin = 0, Current = 1, End = 2 };

struct Stream : virtual IDisposable {
    virtual int32_t Read(Array<uint8_t>* buf, int32_t off, int32_t n) = 0;
    virtual void Write(Array<uint8_t>* buf, int32_t off, int32_t n) { throw gc_new<NotSupportedException>(); }
    virtual int64_t get_Length() = 0;
    virtual int64_t get_Position() = 0;
    virtual void set_Position(int64_t p) = 0;
    virtual int64_t Seek(int64_t off, SeekOrigin o);
    virtual void Flush() {}
    virtual bool get_CanRead() { return true; }
    virtual bool get_CanSeek() { return true; }
    virtual bool get_CanWrite() { return false; }
    virtual int32_t ReadByte() { uint8_t b; return readRaw(&b, 1) == 1 ? b : -1; }
    virtual void WriteByte(uint8_t b) { auto a = Array<uint8_t>::Of({b}); Write(a, 0, 1); }
    virtual int32_t readRaw(uint8_t* dst, int32_t n) = 0;
    void Dispose() override { Close(); }
    virtual void Close() {}
    void CopyTo(Stream* dst);
    std::vector<uint8_t> readAll();
};
struct MemoryStream : Stream {
    std::vector<uint8_t> buf; int64_t pos = 0; bool writable = true;
    MemoryStream() {}
    explicit MemoryStream(Array<uint8_t>* b) : buf(b->data), writable(false) {}
    explicit MemoryStream(std::vector<uint8_t> b) : buf(std::move(b)) {}
    int32_t Read(Array<uint8_t>* b, int32_t off, int32_t n) override { return readRaw(b->data.data() + off, n); }
    int32_t readRaw(uint8_t* dst, int32_t n) override;
    void Write(Array<uint8_t>* b, int32_t off, int32_t n) override;
    int64_t get_Length() override { return (int64_t)buf.size(); }
    int64_t get_Position() override { return pos; }
    void set_Position(int64_t p) override { pos = p; }
    bool get_CanWrite() override { return writable; }
    Array<uint8_t>* ToArray() { return Array<uint8_t>::From(buf); }
};
struct FileStream : Stream {
    FILE* f = nullptr; bool canWrite = false;
    // [lazyopen] Read-only streams open the SD file on first use, so a texture
    // served by textures.pak never pays the open (~95 ms on hardware).
    // [mappack] Files found in cache/maps.pak are read from it into `mem`.
    bool lazy = false;
    std::string lazyPath;
    std::vector<uint8_t> mem;
    FILE* file();
    FileStream(String* path, FileMode mode, FileAccess access);
    FileStream(String* path, FileMode mode, FileAccess access, FileShare) : FileStream(path, mode, access) {}
    FileStream(String* path, FileMode mode) : FileStream(path, mode, mode == FileMode::Open ? FileAccess::Read : FileAccess::ReadWrite) {}
    ~FileStream() { Close(); }
    int32_t Read(Array<uint8_t>* b, int32_t off, int32_t n) override { return readRaw(b->data.data() + off, n); }
    int32_t readRaw(uint8_t* dst, int32_t n) override;
    void Write(Array<uint8_t>* b, int32_t off, int32_t n) override;
    int64_t get_Length() override;
    int64_t get_Position() override;
    void set_Position(int64_t p) override;
    bool get_CanWrite() override { return canWrite; }
    void Flush() override;
    void Close() override;
};
struct TextReader : virtual IDisposable {
    virtual String* ReadLine() = 0;
    virtual String* ReadToEnd() = 0;
    virtual int32_t Peek() = 0;
    virtual int32_t Read() = 0;
    void Dispose() override { Close(); }
    virtual void Close() {}
};
struct StreamReader : TextReader {
    std::u16string text; size_t pos = 0;
    Stream* base = nullptr;
    explicit StreamReader(String* path);
    explicit StreamReader(Stream* s);
    StreamReader(Stream* s, Text::Encoding*, bool) : StreamReader(s) {}
    StreamReader(Stream* s, Text::Encoding*) : StreamReader(s) {}
    StreamReader(String* path, Text::Encoding*) : StreamReader(path) {}
    void load(const std::vector<uint8_t>& bytes);
    String* ReadLine() override;
    String* ReadToEnd() override;
    int32_t Peek() override { return pos < text.size() ? text[pos] : -1; }
    int32_t Read() override { return pos < text.size() ? text[pos++] : -1; }
    bool get_EndOfStream() const { return pos >= text.size(); }
    Stream* get_BaseStream() { return base; }
    void Close() override { if (base) base->Close(); }
    void __trace() override { gc_mark(base); }
};
struct TextWriter : virtual IDisposable {
    virtual void Write(String* s) = 0;
    void Write(char16_t c) { Write(String::New(std::u16string(1, c))); }
    void Write(int32_t v) { Write(ToStr(v)); }
    void Write(float v) { Write(ToStr(v)); }
    void Write(bool v) { Write(ToStr(v)); }
    void WriteLine() { Write(String::New(u"\n")); }
    void WriteLine(String* s) { if (s) Write(s); WriteLine(); }
    void WriteLine(int32_t v) { Write(v); WriteLine(); }
    void WriteLine(float v) { Write(v); WriteLine(); }
    void WriteLine(bool v) { Write(v); WriteLine(); }
    void WriteLine(Object* o) { if (o) Write(o->ToString()); WriteLine(); }
    void Dispose() override { Close(); }
    virtual void Close() {}
    virtual void Flush() {}
};
struct StreamWriter : TextWriter {
    Stream* out = nullptr; bool own = true; std::string pending;
    explicit StreamWriter(String* path);
    StreamWriter(String* path, bool append);
    explicit StreamWriter(Stream* s) : out(s) {}
    StreamWriter(Stream* s, Text::Encoding*) : out(s) {}
    ~StreamWriter() { Close(); }
    using TextWriter::Write;
    void Write(String* s) override { if (s) pending += s->utf8(); if (pending.size() > 65536) Flush(); }
    void Flush() override;
    void Close() override;
    void __trace() override { gc_mark(out); }
};
struct File {
    static bool Exists(String* p);
    static void Delete(String* p);
    static void Move(String* a, String* b);
    static void Move(String* a, String* b, bool overwrite);
    static void Copy(String* a, String* b, bool overwrite);
    static void Copy(String* a, String* b) { Copy(a, b, false); }
    static FileStream* Open(String* p, FileMode m, FileAccess a, FileShare s) { return gc_new<FileStream>(p, m, a); }
    static FileStream* Open(String* p, FileMode m, FileAccess a) { return gc_new<FileStream>(p, m, a); }
    static FileStream* Open(String* p, FileMode m) { return gc_new<FileStream>(p, m); }
    static FileStream* OpenRead(String* p) { return gc_new<FileStream>(p, FileMode::Open, FileAccess::Read); }
    static FileStream* Create(String* p) { return gc_new<FileStream>(p, FileMode::Create, FileAccess::Write); }
    static Array<String*>* ReadAllLines(String* p);
    // [perf-update] Changes every time System.IO writes, deletes, moves or copies over `p` (0 = never).
    static uint64_t __mutationStamp(String* p);
    // [perf-update] Atomic replace of a small text file (write `tempPath`, then
    // delete `filePath` and rename), as the save code does, with two savings:
    // nothing is written when `filePath` already holds exactly `text` (as last
    // written through here and not touched by System.IO since), and otherwise
    // the SD work runs on a background thread. Any later System.IO access to
    // the save area waits for pending writes first, so the game never observes
    // a half-done save. __flushDeferred() waits for all of them.
    static void __replaceTextFile(String* tempPath, String* filePath, const std::u16string& text);
    static void __flushDeferred();
    static String* ReadAllText(String* p);
    static Array<uint8_t>* ReadAllBytes(String* p);
    static void WriteAllText(String* p, String* s);
    static void WriteAllBytes(String* p, Array<uint8_t>* b);
    static void WriteAllLines(String* p, Array<String*>* lines);
    static StreamReader* OpenText(String* p) { return gc_new<StreamReader>(p); }
};
struct Directory {
    static bool Exists(String* p);
    static void CreateDirectory(String* p);
    static void Delete(String* p, bool recursive);
    static Collections::Generic::List<String*>* list(String* p, int what);   // 1 files, 2 dirs, 3 both
    static Collections::Generic::IEnumerable<String*>* EnumerateDirectories(String* p) { return list(p, 2); }
    static Collections::Generic::IEnumerable<String*>* EnumerateFiles(String* p) { return list(p, 1); }
    static Collections::Generic::IEnumerable<String*>* EnumerateFileSystemEntries(String* p) { return list(p, 3); }
    static Array<String*>* GetFileSystemEntries(String* p) { return list(p, 3)->ToArray(); }
    static Array<String*>* GetFiles(String* p) { return list(p, 1)->ToArray(); }
    static Array<String*>* GetDirectories(String* p) { return list(p, 2)->ToArray(); }
};
struct Path {
    static constexpr char16_t DirectorySeparatorChar = u'/';
    static constexpr char16_t AltDirectorySeparatorChar = u'/';
    static String* Combine(String* a, String* b);
    static String* Combine(String* a, String* b, String* c) { return Combine(Combine(a, b), c); }
    static String* Combine(String* a, String* b, String* c, String* d) { return Combine(Combine(Combine(a, b), c), d); }
    static String* GetDirectoryName(String* p);
    static String* GetFileName(String* p);
    static String* GetFileNameWithoutExtension(String* p);
    static String* GetExtension(String* p);
    static String* ChangeExtension(String* p, String* ext);
    static String* GetFullPath(String* p);
    static bool IsPathRooted(String* p);
    static String* GetTempPath();
};
} // namespace IO

} // namespace System
