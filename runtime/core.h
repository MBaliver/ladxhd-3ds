// .NET runtime subset for the transpiled game: objects + GC, strings, arrays,
// boxing, delegates, nullable, tuples, exceptions, reflection basics.
#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <functional>
#include <initializer_list>
#include <type_traits>
#include <limits>
#include <utility>
#include <typeinfo>
#include <algorithm>

namespace System {

struct Type;
struct String;
template<class T> struct Array;

// ================================================================ GC
// Every reference type derives from Object. Objects are collected (mark & sweep)
// only between frames, when no game code is on the stack: the roots are the
// static fields, the string table and explicitly registered runtime roots.
struct Object {
    Object* __gc_next = nullptr;
    uint32_t __gc_mark = 0;
    virtual ~Object() {}
    virtual void __trace() {}
    virtual Type* GetType();
    virtual String* ToString();
    virtual bool Equals(Object* o) { return this == o; }
    virtual int32_t GetHashCode() { return (int32_t)(((uintptr_t)this) >> 3); }
    static bool ReferenceEquals(Object* a, Object* b) { return a == b; }
    static bool Equals(Object* a, Object* b) { return a == b || (a && b && a->Equals(b)); }
};

namespace gc {
    void registerObject(Object* o, size_t size);
    void mark(Object* o);
    void collect();
    void maybeCollect();
    // Ask for a collection at the end of the current frame (a big map was just
    // discarded: collect its garbage now, while indoors, not during the next load).
    void requestCollectSoon();
    size_t pendingDead();   // [drainbudget] dead objects not yet destroyed (lazy sweep)
    // Mid-frame collection for long loads (map changes). Managed references held
    // by native code are found by scanning the stack conservatively, so this may
    // only be called where the native stack is the only place such references
    // live: loop boundaries in generated code. `keep` lists locals of the caller
    // that must survive even if the optimizer only kept a derived pointer.
    void safePoint(std::initializer_list<Object*> keep = {});
    void setStackBase(void* highestFrame);
    void addRoot(Object** slot);
    void pin(Object* o);
    size_t liveBytes();
    size_t liveObjects();
    size_t totalAllocs();   // objects ever registered (profiling)
    size_t collections();   // number of collections so far (profiling)
    void memLogLine(const char* text);  // 3DS: sdmc:/3ds/ladxhd/memlog.txt; host: stderr
    int64_t nowUs();        // monotonic microseconds (profiling)
    // Map-load profile: time accumulated per stage, reported by the [maplod] line.
    enum PerfSlot { kPerfTileParse, kPerfObjParse, kPerfPools, kPerfCreate, kPerfAddToMap, kPerfSpawned, kPerfInit,
                    kPerfGc, kPerfFileIo, kPerfAnimParse, kPerfAnimClone, kPerfSafePoint, kPerfSlots };
    extern int64_t g_perfUs[kPerfSlots];
    extern uint32_t g_perfCount[kPerfSlots];
    struct PerfScope {
        int slot; int64_t t0;
        explicit PerfScope(int s) : slot(s), t0(nowUs()) {}
        ~PerfScope() { g_perfUs[slot] += nowUs() - t0; g_perfCount[slot]++; }
    };
    void perfReport(const char* what, int64_t totalUs);   // logs and resets the slots
}

template<class T> inline T* gc_alloc() {
    T* p = new T();
    gc::registerObject(static_cast<Object*>(p), sizeof(T));
    return p;
}
template<class T, class... A> inline T* gc_new(A&&... a) {
    T* p = new T(std::forward<A>(a)...);
    gc::registerObject(static_cast<Object*>(p), sizeof(T));
    return p;
}

template<class T> struct has_trace {
    template<class U> static auto test(const U* u) -> decltype(u->__trace(), std::true_type{});
    static std::false_type test(...);
    static constexpr bool value = decltype(test((const T*)nullptr))::value;
};
template<class T> inline void gc_mark(T* p) {
    if constexpr (std::is_base_of_v<Object, T>) { if (p) gc::mark(static_cast<Object*>(p)); }
}
template<class T> inline void gc_mark(const T& v) {
    if constexpr (std::is_pointer_v<T>) gc_mark(v);
    else if constexpr (has_trace<T>::value) v.__trace();
}

// ================================================================ misc helpers
[[noreturn]] void fatal(const char* msg);
template<class T> String* ToStr(const T& v);
template<class T> bool equals_(const T& a, const T& b);
template<class T> int32_t hash_(const T& v);
template<class T> int32_t compare_(const T& a, const T& b);
inline void unsupported() { fatal("unsupported construct reached"); }
template<class T> T unsupported_v() { unsupported(); }

struct Finally {
    std::function<void()> f;
    explicit Finally(std::function<void()> fn) : f(std::move(fn)) {}
    ~Finally() noexcept(false) { if (f) f(); }
};

template<class T> inline T& deref(T& v) { return v; }
template<class T> inline T& deref(T* v) { return *v; }

inline float fmod_(float a, float b) { return std::fmod(a, b); }
inline double fmod_(double a, double b) { return std::fmod(a, b); }
inline double fmod_(double a, float b) { return std::fmod(a, (double)b); }
inline double fmod_(float a, double b) { return std::fmod((double)a, b); }
template<class A, class B> inline auto fmod_(A a, B b) -> decltype(a % b) { return a % b; }

// ================================================================ collection interfaces (needed by strings & arrays)
namespace Collections {
    struct IEnumerable : virtual Object { virtual std::vector<Object*> __objs() = 0; };
}
template<class T> Object* box(const T& v);
namespace Collections::Generic {
    template<class T> struct IEnumerable : virtual ::System::Collections::IEnumerable {
        virtual std::vector<T> __vec() = 0;
        std::vector<Object*> __objs() override { std::vector<Object*> r; for (T e : __vec()) r.push_back(::System::box(e)); return r; }
    };
    template<class T> struct IReadOnlyCollection : virtual IEnumerable<T> { virtual int32_t get_Count() = 0; };
    template<class T> struct IReadOnlyList : virtual IReadOnlyCollection<T> { virtual T get_Item(int32_t i) = 0; };
}

struct Index {
    int32_t value = 0;
    bool fromEnd = false;
    Index() = default;
    Index(int32_t v, bool fe = false) : value(v), fromEnd(fe) {}
    int32_t GetOffset(int32_t len) const { return fromEnd ? len - value : value; }
};

// ================================================================ strings
enum class StringComparison : int32_t { CurrentCulture = 0, CurrentCultureIgnoreCase = 1, InvariantCulture = 2, InvariantCultureIgnoreCase = 3, Ordinal = 4, OrdinalIgnoreCase = 5 };
enum class StringSplitOptions : int32_t { None = 0, RemoveEmptyEntries = 1, TrimEntries = 2 };
struct String : virtual Object, virtual Collections::Generic::IEnumerable<char16_t> {
    std::u16string s;
    static String* Empty;
    String() {}
    explicit String(std::u16string v) : s(std::move(v)) {}
    String(char16_t c, int32_t n) : s((size_t)(n > 0 ? n : 0), c) {}
    explicit String(Array<char16_t>* chars);
    String(Array<char16_t>* chars, int32_t start, int32_t len);

    static String* Lit(const char16_t* d, int32_t n);       // pinned literal
    static String* New(std::u16string v) { return gc_new<String>(std::move(v)); }
    static String* FromUtf8(const char* u8, size_t n);
    static String* FromUtf8(const std::string& u8) { return FromUtf8(u8.data(), u8.size()); }
    std::string utf8() const;

    static String* get_Empty();
    int32_t get_Length() const { return (int32_t)s.size(); }
    char16_t get_Chars(int32_t i) const;

    static bool op_Equality(String* a, String* b) { return a == b || (a && b && a->s == b->s); }
    static bool IsNullOrEmpty(String* a) { return !a || a->s.empty(); }
    static bool IsNullOrWhiteSpace(String* a);
    static String* Concat(String* a, String* b);
    static String* Concat(std::initializer_list<String*> parts);
    static String* Join(String* sep, Array<String*>* parts);
    static String* Format(String* fmt, Array<Object*>* args);
    static String* Format(String* fmt, Object* a0);
    static String* Format(String* fmt, Object* a0, Object* a1);
    static String* Format(String* fmt, Object* a0, Object* a1, Object* a2);
    static int32_t Compare(String* a, String* b);
    static int32_t CompareOrdinal(String* a, String* b);

    String* ToString() override { return this; }
    bool Equals(Object* o) override;
    int32_t GetHashCode() override;
    Type* GetType() override;

    bool Equals(String* o) { return op_Equality(this, o); }
    bool Equals(String* o, StringComparison c);
    static bool Equals(String* a, String* b) { return op_Equality(a, b); }
    static bool Equals(String* a, String* b, StringComparison c);
    int32_t CompareTo(String* o) { return Compare(this, o); }
    bool Contains(String* v) { return s.find(v->s) != std::u16string::npos; }
    bool Contains(char16_t c) { return s.find(c) != std::u16string::npos; }
    bool StartsWith(String* v) { return s.size() >= v->s.size() && s.compare(0, v->s.size(), v->s) == 0; }
    bool StartsWith(String* v, StringComparison c);
    bool StartsWith(char16_t c) { return !s.empty() && s[0] == c; }
    bool EndsWith(String* v) { return s.size() >= v->s.size() && s.compare(s.size() - v->s.size(), v->s.size(), v->s) == 0; }
    bool EndsWith(String* v, StringComparison c);
    bool EndsWith(char16_t c) { return !s.empty() && s.back() == c; }
    int32_t IndexOf(char16_t c) { auto p = s.find(c); return p == std::u16string::npos ? -1 : (int32_t)p; }
    int32_t IndexOf(char16_t c, int32_t start) { auto p = s.find(c, start); return p == std::u16string::npos ? -1 : (int32_t)p; }
    int32_t IndexOf(String* v) { auto p = s.find(v->s); return p == std::u16string::npos ? -1 : (int32_t)p; }
    int32_t IndexOf(String* v, int32_t start) { auto p = s.find(v->s, start); return p == std::u16string::npos ? -1 : (int32_t)p; }
    int32_t IndexOf(String* v, StringComparison c);
    int32_t LastIndexOf(char16_t c) { auto p = s.rfind(c); return p == std::u16string::npos ? -1 : (int32_t)p; }
    int32_t LastIndexOf(String* v) { auto p = s.rfind(v->s); return p == std::u16string::npos ? -1 : (int32_t)p; }
    String* Substring(int32_t start);
    String* Substring(int32_t start, int32_t len);
    String* Substring(Index idx) { return Substring(idx.GetOffset(get_Length())); }
    String* Insert(int32_t i, String* v);
    String* Remove(int32_t start);
    String* Remove(int32_t start, int32_t count);
    String* Replace(String* a, String* b);
    String* Replace(String* a, String* b, StringComparison c);
    String* Replace(char16_t a, char16_t b);
    String* ToLower();
    String* ToUpper();
    String* ToLowerInvariant() { return ToLower(); }
    String* ToUpperInvariant() { return ToUpper(); }
    String* Trim();
    String* Trim(char16_t c);
    String* Trim(Array<char16_t>* cs);
    String* TrimStart();
    String* TrimStart(char16_t c);
    String* TrimStart(Array<char16_t>* cs);
    String* TrimEnd();
    String* TrimEnd(char16_t c);
    String* TrimEnd(Array<char16_t>* cs);
    String* PadLeft(int32_t n) { return PadLeft(n, u' '); }
    String* PadLeft(int32_t n, char16_t c);
    String* PadRight(int32_t n) { return PadRight(n, u' '); }
    String* PadRight(int32_t n, char16_t c);
    // all Split overloads funnel into one
    Array<String*>* split(const std::vector<std::u16string>& seps, int32_t count, StringSplitOptions o);
    Array<String*>* Split(char16_t c) { return split({std::u16string(1, c)}, INT32_MAX, StringSplitOptions::None); }
    Array<String*>* Split(char16_t c, StringSplitOptions o) { return split({std::u16string(1, c)}, INT32_MAX, o); }
    Array<String*>* Split(char16_t c, int32_t n, StringSplitOptions o) { return split({std::u16string(1, c)}, n, o); }
    Array<String*>* Split(Array<char16_t>* cs);
    Array<String*>* Split(Array<char16_t>* cs, int32_t n);
    Array<String*>* Split(Array<char16_t>* cs, StringSplitOptions o);
    Array<String*>* Split(Array<char16_t>* cs, int32_t n, StringSplitOptions o);
    Array<String*>* Split(String* sep, StringSplitOptions o) { return split({sep ? sep->s : u""}, INT32_MAX, o); }
    Array<String*>* Split(Array<String*>* seps, StringSplitOptions o);
    Array<char16_t>* ToCharArray();
    std::vector<char16_t> __vec() override { return std::vector<char16_t>(s.begin(), s.end()); }
    const char16_t* begin() const { return s.data(); }
    const char16_t* end() const { return s.data() + s.size(); }
};

std::u16string utf16(const char* u8);

// ================================================================ arrays
template<class T> struct Buf {
    T* ptr = nullptr;
    size_t len = 0, cap = 0;
    Buf() = default;
    Buf(const Buf& o) { assign(o.ptr, o.ptr + o.len); }
    Buf(Buf&& o) noexcept : ptr(o.ptr), len(o.len), cap(o.cap) { o.ptr = nullptr; o.len = o.cap = 0; }
    Buf& operator=(const Buf& o) { if (this != &o) assign(o.ptr, o.ptr + o.len); return *this; }
    Buf& operator=(Buf&& o) noexcept { if (this != &o) { delete[] ptr; ptr = o.ptr; len = o.len; cap = o.cap; o.ptr = nullptr; o.len = o.cap = 0; } return *this; }
    ~Buf() { delete[] ptr; }
    void reserve(size_t n) {
        if (n <= cap) return;
        T* np = new T[n]{};
        for (size_t i = 0; i < len; i++) np[i] = std::move(ptr[i]);
        delete[] ptr; ptr = np; cap = n;
    }
    void resize(size_t n) {
        if (n > cap) reserve(n);
        if (n > len) for (size_t i = len; i < n; i++) ptr[i] = T{};
        len = n;
    }
    void assign(const T* b, const T* e) {
        size_t n = (size_t)(e - b);
        if (n > cap) { delete[] ptr; ptr = new T[n]{}; cap = n; }
        for (size_t i = 0; i < n; i++) ptr[i] = b[i];
        len = n;
    }
    void assign(std::initializer_list<T> v) { assign(v.begin(), v.end()); }
    void assign_vec(const std::vector<T>& v) {
        size_t n = v.size();
        if (n > cap) { delete[] ptr; ptr = new T[n]{}; cap = n; }
        for (size_t i = 0; i < n; i++) ptr[i] = v[i];
        len = n;
    }
    void push_back(const T& v) {
        if (len == cap) reserve(cap ? cap * 2 : 4);
        ptr[len++] = v;
    }
    size_t size() const { return len; }
    T* data() { return ptr; }
    const T* data() const { return ptr; }
    T& operator[](size_t i) { return ptr[i]; }
    const T& operator[](size_t i) const { return ptr[i]; }
    T* begin() { return ptr; }
    T* end() { return ptr + len; }
    const T* begin() const { return ptr; }
    const T* end() const { return ptr + len; }
    std::vector<T> to_vec() const { return std::vector<T>(ptr, ptr + len); }
    operator std::vector<T>() const { return to_vec(); }
};
[[noreturn]] void throwIndex();
template<class T> struct Array;
struct ArrayBase : virtual Object {
    virtual int32_t get_Length() const = 0;
    virtual Object* Clone() = 0;
    virtual void __clear(int32_t i, int32_t n) = 0;
    virtual void __copyTo(int32_t si, ArrayBase* d, int32_t di, int32_t n) = 0;
    virtual uint8_t* __bytes() = 0;
    virtual size_t __byteLen() = 0;
    // System.Array statics
    static void Clear(ArrayBase* a, int32_t i, int32_t n) { if (i < 0 || n < 0 || i + n > a->get_Length()) throwIndex(); a->__clear(i, n); }
    static void Clear(ArrayBase* a) { a->__clear(0, a->get_Length()); }
    static void Copy(ArrayBase* s, ArrayBase* d, int32_t n) { Copy(s, 0, d, 0, n); }
    static void Copy(ArrayBase* s, int32_t si, ArrayBase* d, int32_t di, int32_t n) {
        if (n <= 0) return;
        if (si < 0 || di < 0 || si + n > s->get_Length() || di + n > d->get_Length()) throwIndex();
        s->__copyTo(si, d, di, n);
    }
    template<class T, class U> static int32_t IndexOf(Array<T>* a, U v);
    template<class T> static void Resize(Array<T>*& a, int32_t n);
    template<class T> static void Reverse(Array<T>* a);
    template<class T> static Array<T>* Empty();
};
template<class T, class Self> struct ArrayImpl : ArrayBase {
    Buf<T> data;
    int32_t get_Length() const override { return (int32_t)data.size(); }
    void __clear(int32_t i, int32_t n) override { for (int32_t k = 0; k < n; k++) data[i + k] = T{}; }
    void __copyTo(int32_t si, ArrayBase* d, int32_t di, int32_t n) override;
    uint8_t* __bytes() override { if constexpr (std::is_trivially_copyable_v<T>) return (uint8_t*)data.data(); else return nullptr; }
    size_t __byteLen() override { return data.size() * sizeof(T); }
    void __trace() override { for (auto& e : data) gc_mark(e); }
    Object* Clone() override { auto a = gc_alloc<Self>(); a->data = data; static_cast<Self*>(this)->__cloneDims(a); return a; }
    void __cloneDims(Self*) {}
    auto begin() { return data.begin(); }
    auto end() { return data.end(); }
};
template<class T> struct Array : ArrayImpl<T, Array<T>>, virtual Collections::Generic::IReadOnlyList<T> {
    using ArrayImpl<T, Array<T>>::data;
    static Array* New(int32_t n) { auto a = gc_alloc<Array>(); a->data.resize(n > 0 ? n : 0); return a; }
    static Array* Of(std::initializer_list<T> v) { auto a = gc_alloc<Array>(); a->data.assign(v); return a; }
    static Array* From(std::vector<T> v) { auto a = gc_alloc<Array>(); a->data.assign_vec(v); return a; }
    int64_t get_LongLength() const { return (int64_t)data.size(); }
    int32_t get_Rank() const { return 1; }
    int32_t GetLength(int32_t) const { return (int32_t)data.size(); }
    T& at(int32_t i) { if ((uint32_t)i >= data.size()) throwIndex(); return data[i]; }
    const T& at(int32_t i) const { if ((uint32_t)i >= data.size()) throwIndex(); return data[i]; }
    T& operator[](int32_t i) { return at(i); }
    int32_t get_Count() override { return (int32_t)data.size(); }
    T get_Item(int32_t i) override { return at(i); }
    std::vector<T> __vec() override { return data.to_vec(); }
    void __trace() override { ArrayImpl<T, Array<T>>::__trace(); }
};
template<class T> struct Array2 : ArrayImpl<T, Array2<T>> {
    using ArrayImpl<T, Array2<T>>::data;
    int32_t w = 0, h = 0;
    static Array2* New(int32_t a, int32_t b) { auto r = gc_alloc<Array2>(); r->w = a; r->h = b; r->data.resize((size_t)a * b); return r; }
    static Array2* Of(std::initializer_list<std::initializer_list<T>> rows) {
        auto r = gc_alloc<Array2>(); r->w = (int32_t)rows.size(); r->h = rows.size() ? (int32_t)rows.begin()->size() : 0;
        for (auto& row : rows) for (auto& e : row) r->data.push_back(e);
        return r;
    }
    int32_t GetLength(int32_t d) const { return d == 0 ? w : h; }
    int32_t get_Rank() const { return 2; }
    T& at(int32_t i, int32_t j) { if ((uint32_t)i >= (uint32_t)w || (uint32_t)j >= (uint32_t)h) throwIndex(); return data[(size_t)i * h + j]; }
    void __cloneDims(Array2* a) { a->w = w; a->h = h; }
};
template<class T> struct Array3 : ArrayImpl<T, Array3<T>> {
    using ArrayImpl<T, Array3<T>>::data;
    int32_t d0 = 0, d1 = 0, d2 = 0;
    static Array3* New(int32_t a, int32_t b, int32_t c) { auto r = gc_alloc<Array3>(); r->d0 = a; r->d1 = b; r->d2 = c; r->data.resize((size_t)a * b * c); return r; }
    int32_t GetLength(int32_t d) const { return d == 0 ? d0 : d == 1 ? d1 : d2; }
    T& at(int32_t i, int32_t j, int32_t k) { if ((uint32_t)i >= (uint32_t)d0 || (uint32_t)j >= (uint32_t)d1 || (uint32_t)k >= (uint32_t)d2) throwIndex(); return data[((size_t)i * d1 + j) * d2 + k]; }
    void __cloneDims(Array3* a) { a->d0 = d0; a->d1 = d1; a->d2 = d2; }
};

template<class T, class Self> void ArrayImpl<T, Self>::__copyTo(int32_t si, ArrayBase* d, int32_t di, int32_t n) {
    auto dd = dynamic_cast<ArrayImpl<T, Self>*>(d);
    if (!dd) { auto d1 = dynamic_cast<Array<T>*>(d); if (!d1) fatal("Array.Copy between different element types"); for (int32_t k = 0; k < n; k++) d1->data[di + k] = data[si + k]; return; }
    if (dd == this && si < di) for (int32_t k = n - 1; k >= 0; k--) dd->data[di + k] = data[si + k];
    else for (int32_t k = 0; k < n; k++) dd->data[di + k] = data[si + k];
}
template<class T, class U> int32_t ArrayBase::IndexOf(Array<T>* a, U v) { for (int32_t i = 0; i < a->get_Length(); i++) if (equals_<T>(a->data[i], (T)v)) return i; return -1; }
template<class T> void ArrayBase::Resize(Array<T>*& a, int32_t n) { auto b = Array<T>::New(n); if (a) for (int32_t i = 0; i < n && i < a->get_Length(); i++) b->data[i] = a->data[i]; a = b; }
template<class T> void ArrayBase::Reverse(Array<T>* a) { std::reverse(a->data.begin(), a->data.end()); }
template<class T> Array<T>* ArrayBase::Empty() { return Array<T>::New(0); }
struct Buffer {
    static void BlockCopy(ArrayBase* s, int32_t so, ArrayBase* d, int32_t doff, int32_t n) {
        if (n <= 0) return;
        if (so < 0 || doff < 0 || (size_t)(so + n) > s->__byteLen() || (size_t)(doff + n) > d->__byteLen()) throwIndex();
        std::memmove(d->__bytes() + doff, s->__bytes() + so, n);
    }
};

// ================================================================ boxing, cells
struct BoxedBase : Object {
    virtual bool __isIntegral() const { return false; }
    virtual int64_t __asInt() const { return 0; }
    virtual double __asDouble() const { return 0; }
};
template<class T> struct Boxed : BoxedBase {
    T v{};
    Boxed() {}
    explicit Boxed(const T& x) : v(x) {}
    void __trace() override { gc_mark(v); }
    Type* GetType() override;
    String* ToString() override { return ToStr(v); }
    bool Equals(Object* o) override { auto b = dynamic_cast<Boxed<T>*>(o); return b && equals_(v, b->v); }
    int32_t GetHashCode() override { return hash_(v); }
    bool __isIntegral() const override { return std::is_integral_v<T> || std::is_enum_v<T>; }
    int64_t __asInt() const override { if constexpr (std::is_integral_v<T> || std::is_enum_v<T>) return (int64_t)v; else return 0; }
    double __asDouble() const override { if constexpr (std::is_arithmetic_v<T>) return (double)v; else return 0; }
};
template<class T> inline Object* box(const T& v) { return gc_new<Boxed<T>>(v); }
inline Object* box(Object* o) { return o; }
[[noreturn]] void throwInvalidCast(const char* to);
[[noreturn]] void throwNullReference();
[[noreturn]] void throwKeyNotFound(String* key);
template<class T> inline T unbox(Object* o) {
    if (auto b = dynamic_cast<Boxed<T>*>(o)) return b->v;
    if constexpr (std::is_integral_v<T> || std::is_enum_v<T>)
        if (auto bb = dynamic_cast<BoxedBase*>(o); bb && bb->__isIntegral()) return (T)bb->__asInt();
    if (!o) throwNullReference();
    throwInvalidCast(typeid(T).name());
}
template<class T> inline bool is_boxed(Object* o) { return dynamic_cast<Boxed<T>*>(o) != nullptr; }
template<class T> inline bool try_unbox(Object* o, T& out) { if (auto b = dynamic_cast<Boxed<T>*>(o)) { out = b->v; return true; } return false; }
template<class T> inline bool boxed_equals(Object* o, const T& v) { auto b = dynamic_cast<Boxed<T>*>(o); return b && equals_(b->v, v); }

template<class T> struct Cell : Object {
    T v{};
    Cell() {}
    explicit Cell(const T& x) : v(x) {}
    void __trace() override { gc_mark(v); }
};

// ================================================================ casts
template<class T, class U> inline T* cast(U* p) {
    if (!p) return nullptr;
    if constexpr (std::is_base_of_v<T, U>) return static_cast<T*>(p);
    else {
        T* r = dynamic_cast<T*>(p);
        if (!r) throwInvalidCast(typeid(T).name());
        return r;
    }
}
template<class T> inline T* as(Object* p) { return dynamic_cast<T*>(p); }

// generic conversions inside templates: (T)x where T or x's type is a type parameter
template<class To, class From> inline To conv(const From& x) {
    if constexpr (std::is_same_v<To, From>) return x;
    else if constexpr (std::is_pointer_v<To> && std::is_pointer_v<From>) return cast<std::remove_pointer_t<To>>(x);
    else if constexpr (std::is_pointer_v<To>) return static_cast<To>(box(x));
    else if constexpr (std::is_pointer_v<From>) return unbox<To>(x);
    else return (To)x;
}

// ================================================================ nullable
template<class T> struct Nullable {
    bool HasValue = false;
    T Value{};
    Nullable() {}
    Nullable(const T& v) : HasValue(true), Value(v) {}
    template<class U, class = std::enable_if_t<!std::is_same_v<U, T> && std::is_convertible_v<U, T>>>
    Nullable(const Nullable<U>& o) : HasValue(o.HasValue), Value((T)o.Value) {}
    bool get_HasValue() const { return HasValue; }
    T get_Value() const;
    T GetValueOrDefault() const { return HasValue ? Value : T{}; }
    T GetValueOrDefault(T d) const { return HasValue ? Value : d; }
    void __trace() const { if (HasValue) gc_mark(Value); }
    bool operator==(const Nullable& o) const { return HasValue == o.HasValue && (!HasValue || equals_(Value, o.Value)); }
    bool operator!=(const Nullable& o) const { return !(*this == o); }
    bool operator<(const Nullable& o) const { return HasValue && o.HasValue && Value < o.Value; }
    bool operator<=(const Nullable& o) const { return HasValue && o.HasValue && Value <= o.Value; }
    bool operator>(const Nullable& o) const { return HasValue && o.HasValue && Value > o.Value; }
    bool operator>=(const Nullable& o) const { return HasValue && o.HasValue && Value >= o.Value; }
};
[[noreturn]] void throwInvalidOperation(const char* msg);
template<class T> T Nullable<T>::get_Value() const { if (!HasValue) throwInvalidOperation("Nullable object must have a value."); return Value; }
template<class T> inline Nullable<T> unbox_nullable(Object* o) { if (!o) return {}; return Nullable<T>(unbox<T>(o)); }
template<class T> inline Object* box(const Nullable<T>& v) { return v.HasValue ? box(v.Value) : nullptr; }
template<class T> inline bool nullable_eq(const Nullable<T>& a, const Nullable<T>& b) { return a == b; }
template<class T, class U> inline bool nullable_eq(const Nullable<T>& a, const U& b) { return a.HasValue && a.Value == b; }
template<class T, class U> inline bool nullable_eq(const U& b, const Nullable<T>& a) { return a.HasValue && a.Value == b; }
template<class T> inline bool nullable_eq(const Nullable<T>& a, std::nullptr_t) { return !a.HasValue; }

// ================================================================ tuples
template<class... T> struct ValueTuple;
template<class A, class B> struct ValueTuple<A, B> {
    A Item1{}; B Item2{};
    ValueTuple() {}
    ValueTuple(A a, B b) : Item1(a), Item2(b) {}
    template<class A2, class B2> ValueTuple(const ValueTuple<A2, B2>& o) : Item1((A)o.Item1), Item2((B)o.Item2) {}
    void __trace() const { gc_mark(Item1); gc_mark(Item2); }
    bool operator==(const ValueTuple& o) const { return equals_(Item1, o.Item1) && equals_(Item2, o.Item2); }
    bool operator!=(const ValueTuple& o) const { return !(*this == o); }
};
template<class A, class B, class C> struct ValueTuple<A, B, C> {
    A Item1{}; B Item2{}; C Item3{};
    ValueTuple() {}
    ValueTuple(A a, B b, C c) : Item1(a), Item2(b), Item3(c) {}
    void __trace() const { gc_mark(Item1); gc_mark(Item2); gc_mark(Item3); }
    bool operator==(const ValueTuple& o) const { return equals_(Item1, o.Item1) && equals_(Item2, o.Item2) && equals_(Item3, o.Item3); }
};
template<class A, class B, class C, class D> struct ValueTuple<A, B, C, D> {
    A Item1{}; B Item2{}; C Item3{}; D Item4{};
    ValueTuple() {}
    ValueTuple(A a, B b, C c, D d) : Item1(a), Item2(b), Item3(c), Item4(d) {}
    void __trace() const { gc_mark(Item1); gc_mark(Item2); gc_mark(Item3); gc_mark(Item4); }
    bool operator==(const ValueTuple& o) const { return equals_(Item1, o.Item1) && equals_(Item2, o.Item2) && equals_(Item3, o.Item3) && equals_(Item4, o.Item4); }
};
template<class A, class B, class C, class D, class E> struct ValueTuple<A, B, C, D, E> {
    A Item1{}; B Item2{}; C Item3{}; D Item4{}; E Item5{};
    ValueTuple() {}
    ValueTuple(A a, B b, C c, D d, E e) : Item1(a), Item2(b), Item3(c), Item4(d), Item5(e) {}
    void __trace() const { gc_mark(Item1); gc_mark(Item2); gc_mark(Item3); gc_mark(Item4); gc_mark(Item5); }
    bool operator==(const ValueTuple& o) const { return equals_(Item1, o.Item1) && equals_(Item2, o.Item2) && equals_(Item3, o.Item3) && equals_(Item4, o.Item4) && equals_(Item5, o.Item5); }
};

// ================================================================ delegates
template<class Sig> struct Delegate;
template<class R, class... A> struct Delegate<R(A...)> : Object {
    std::function<R(A...)> fn;
    std::vector<Object*> roots;           // captured cells / this, for the GC
    intptr_t method = 0;                  // method groups: identity for -= / ==
    Object* target = nullptr;
    std::vector<Delegate*> list;          // multicast: the invocation list (empty = single)

    static Delegate* New(std::initializer_list<Object*> r, std::function<R(A...)> f) {
        auto d = gc_alloc<Delegate>(); d->roots.assign(r.begin(), r.end()); d->fn = std::move(f); return d;
    }
    static Delegate* Method(intptr_t id, Object* tgt, std::function<R(A...)> f) {
        auto d = gc_alloc<Delegate>(); d->method = id; d->target = tgt; d->fn = std::move(f); return d;
    }
    R Invoke(A... a) {
        if (list.empty()) return fn(a...);
        // [perf-update] The invocation list of an existing delegate is never
        // modified (Combine/Remove build new delegates): no snapshot copy needed.
        const size_t n = list.size();
        Delegate* const* e = list.data();
        for (size_t i = 0; i + 1 < n; i++) e[i]->fn(a...);
        return e[n - 1]->fn(a...);
    }
    void __trace() override { for (auto o : roots) gc_mark(o); gc_mark(target); for (auto d : list) gc_mark(d); }
    bool same(Delegate* o) const { return o == this || (method && o->method == method && o->target == target); }
    std::vector<Delegate*> entries() { if (list.empty()) return {this}; return list; }
};
template<class D> inline D* Delegate_Combine(D* a, D* b) {
    if (!a) return b;
    if (!b) return a;
    auto r = gc_alloc<D>();
    for (auto e : a->entries()) r->list.push_back(e);
    for (auto e : b->entries()) r->list.push_back(e);
    return r;
}
template<class D> inline D* Delegate_Remove(D* a, D* b) {
    if (!a || !b) return a;
    auto ea = a->entries(); auto eb = b->entries();
    // remove the last occurrence of b's invocation list
    for (int i = (int)ea.size() - (int)eb.size(); i >= 0; i--) {
        bool m = true;
        for (size_t k = 0; k < eb.size() && m; k++) m = ea[i + k]->same(eb[k]);
        if (!m) continue;
        ea.erase(ea.begin() + i, ea.begin() + i + eb.size());
        if (ea.empty()) return nullptr;
        if (ea.size() == 1) return ea[0];
        auto r = gc_alloc<D>(); r->list = ea; return r;
    }
    return a;
}

// ================================================================ exceptions
struct Exception : Object {
    String* Message = nullptr;
    Exception* InnerException = nullptr;
    Exception() {}
    explicit Exception(String* m) : Message(m) {}
    Exception(String* m, Exception* inner) : Message(m), InnerException(inner) {}
    virtual String* get_Message() { return Message; }
    String* ToString() override;
    void __trace() override { gc_mark(Message); gc_mark(InnerException); }
};
#define SYS_EXCEPTION(Name, Base) struct Name : Base { using B_ = Base; using B_::B_; Name() {} };
SYS_EXCEPTION(SystemException, Exception)
struct ArgumentException : SystemException {
    String* ParamName = nullptr;
    using SystemException::SystemException;
    ArgumentException() {}
    ArgumentException(String* m, String* p) : SystemException(m), ParamName(p) {}
    void __trace() override { SystemException::__trace(); gc_mark(ParamName); }
};
SYS_EXCEPTION(ArgumentNullException, ArgumentException)
SYS_EXCEPTION(ArgumentOutOfRangeException, ArgumentException)
SYS_EXCEPTION(InvalidOperationException, SystemException)
SYS_EXCEPTION(NullReferenceException, SystemException)
SYS_EXCEPTION(IndexOutOfRangeException, SystemException)
SYS_EXCEPTION(InvalidCastException, SystemException)
SYS_EXCEPTION(NotImplementedException, SystemException)
SYS_EXCEPTION(NotSupportedException, SystemException)
SYS_EXCEPTION(PlatformNotSupportedException, NotSupportedException)
SYS_EXCEPTION(FormatException, SystemException)
SYS_EXCEPTION(OverflowException, SystemException)
SYS_EXCEPTION(MissingMemberException, SystemException)
SYS_EXCEPTION(UnauthorizedAccessException, SystemException)
SYS_EXCEPTION(OperationCanceledException, SystemException)
SYS_EXCEPTION(KeyNotFoundException, SystemException)
namespace Collections { namespace Generic { using KeyNotFoundException = ::System::KeyNotFoundException; } }
namespace Runtime { namespace CompilerServices { SYS_EXCEPTION(SwitchExpressionException, ::System::InvalidOperationException) } }
namespace IO {
    SYS_EXCEPTION(IOException, ::System::SystemException)
    SYS_EXCEPTION(FileNotFoundException, IOException)
    SYS_EXCEPTION(DirectoryNotFoundException, IOException)
    SYS_EXCEPTION(EndOfStreamException, IOException)
    SYS_EXCEPTION(InvalidDataException, ::System::SystemException)
}
template<class T> [[noreturn]] inline T throw_(Object* e) { throw e; }
struct ThrowExpr {
    [[noreturn]] explicit ThrowExpr(Object* e) { throw e; }
    template<class T> operator T() const { __builtin_unreachable(); }
};
inline ThrowExpr throw_expr(Object* e) { return ThrowExpr(e); }
template<class T> [[noreturn]] inline T switch_fail() { throw gc_new<Runtime::CompilerServices::SwitchExpressionException>(); }

// ================================================================ reflection (subset)
template<class T> struct EnumInfo { static constexpr int N = 0; static constexpr bool Flags = false; static const char16_t* name(int) { return u""; } static int value(int) { return 0; } };
struct ConstructorInfo;
struct FieldInfo;
struct Type : Object {
    String* Name = nullptr;
    String* FullName = nullptr;
    Type* BaseType = nullptr;
    const std::type_info* info = nullptr;
    int kind = 0;                                 // see TypeKind in core.cpp
    std::vector<ConstructorInfo*> ctors;
    std::vector<FieldInfo*> fields;
    Object* (*boxParse)(String*) = nullptr;       // primitive / enum types: parse text into a boxed value
    Array<int64_t>* (*enumValues)() = nullptr;    // enum types: get all enum values
    void AddConstructor(std::initializer_list<Type*> params, Object* (*fn)(Array<Object*>*));
    void AddField(FieldInfo* f) { fields.push_back(f); }
    void AddField(const char16_t* name, Type* ft, std::function<Object*(Object*)> g, std::function<void(Object*, Object*)> s, bool isStatic = false, bool isPublic = true);
    Array<ConstructorInfo*>* GetConstructors();
    FieldInfo* GetField(String* name);
    template<class F> FieldInfo* GetField(String* name, F) { return GetField(name); }
    Array<FieldInfo*>* GetFields();
    template<class F> Array<FieldInfo*>* GetFields(F) { return GetFields(); }
    String* get_Name() { return Name; }
    String* get_FullName() { return FullName; }
    Type* get_BaseType() { return BaseType; }
    bool get_IsEnum() { return kind == 2; }
    bool IsAssignableFrom(Type* t) { for (; t; t = t->BaseType) if (t == this) return true; return false; }
    bool IsSubclassOf(Type* t) { for (auto b = BaseType; b; b = b->BaseType) if (b == t) return true; return false; }
    static bool op_Equality(Type* a, Type* b) { return a == b; }
    String* ToString() override { return FullName ? FullName : Name; }
    void __trace() override;
};
Type* makeType(const std::type_info& ti, int kind, const char16_t* name, Object* (*parse)(String*));
template<class T> Object* parseBoxed(String* s);
template<> Object* parseBoxed<bool>(String* s);
template<> Object* parseBoxed<char16_t>(String* s);
template<> Object* parseBoxed<int8_t>(String* s);
template<> Object* parseBoxed<uint8_t>(String* s);
template<> Object* parseBoxed<int16_t>(String* s);
template<> Object* parseBoxed<uint16_t>(String* s);
template<> Object* parseBoxed<int32_t>(String* s);
template<> Object* parseBoxed<uint32_t>(String* s);
template<> Object* parseBoxed<int64_t>(String* s);
template<> Object* parseBoxed<uint64_t>(String* s);
template<> Object* parseBoxed<float>(String* s);
template<> Object* parseBoxed<double>(String* s);
template<class T> inline Type* TypeOf() {
    static Type* t = [] {
        int kind = std::is_enum_v<T> ? 2 : std::is_arithmetic_v<T> ? 1 : 0;
        Object* (*p)(String*) = nullptr;
        if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) p = &parseBoxed<T>;
        Type* r = makeType(typeid(T), kind, nullptr, p);
        if constexpr (std::is_enum_v<T>) {
            r->enumValues = []() -> Array<int64_t>* {
                auto a = Array<int64_t>::New(EnumInfo<T>::N);
                for (int i = 0; i < EnumInfo<T>::N; i++) a->at(i) = (int64_t)EnumInfo<T>::value(i);
                return a;
            };
        }
        return r;
    }();
    return t;
}
struct ParameterInfo : Object {
    Type* ParameterType = nullptr;
    Type* get_ParameterType() { return ParameterType; }
};
struct ConstructorInfo : Object {
    Array<ParameterInfo*>* params = nullptr;
    Object* (*fn)(Array<Object*>*) = nullptr;
    Array<ParameterInfo*>* GetParameters() { return params; }
    Object* Invoke(Array<Object*>* args) { return fn(args); }
    void __trace() override { gc_mark(params); }
};
struct FieldInfo : Object {
    String* Name = nullptr;
    Type* FieldType = nullptr;
    bool IsStatic = false;
    bool IsPublic = true;
    std::function<Object*(Object*)> get;
    std::function<void(Object*, Object*)> set;
    String* get_Name() { return Name; }
    Type* get_FieldType() { return FieldType; }
    Object* GetValue(Object* o) { return get ? get(o) : nullptr; }
    void SetValue(Object* o, Object* v) { if (set) set(o, v); }
    void __trace() override { gc_mark(Name); }
};

// ================================================================ value semantics helpers

template<class T> bool equals_(const T& a, const T& b) {
    if constexpr (std::is_pointer_v<T>) {
        using P = std::remove_pointer_t<T>;
        if constexpr (std::is_same_v<P, String>) return String::op_Equality(a, b);
        else if constexpr (std::is_base_of_v<Object, P>) return Object::Equals(static_cast<Object*>(a), static_cast<Object*>(b));
        else return a == b;
    } else if constexpr (requires { a == b; }) return a == b;
    else if constexpr (std::is_trivially_copyable_v<T>) return std::memcmp(&a, &b, sizeof(T)) == 0;
    else return false;
}
template<class T> int32_t hash_(const T& v) {
    if constexpr (std::is_pointer_v<T>) {
        using P = std::remove_pointer_t<T>;
        if constexpr (std::is_base_of_v<Object, P>) return v ? static_cast<Object*>(v)->GetHashCode() : 0;
        else return (int32_t)(uintptr_t)v;
    } else if constexpr (std::is_enum_v<T>) return (int32_t)v;
    else if constexpr (std::is_integral_v<T>) return (int32_t)v ^ (int32_t)((int64_t)v >> 32);
    else if constexpr (std::is_floating_point_v<T>) { float f = (float)v; int32_t i; std::memcpy(&i, &f, 4); return i; }
    else {
        // structs: hash the bytes (fields are value-initialized, so padding is zero)
        const uint8_t* p = (const uint8_t*)&v; uint32_t h = 2166136261u;
        for (size_t i = 0; i < sizeof(T); i++) h = (h ^ p[i]) * 16777619u;
        return (int32_t)h;
    }
}
template<class T> inline bool Obj_Equals(const T& a, Object* o) { auto b = dynamic_cast<Boxed<T>*>(o); return b && equals_(a, b->v); }
template<class T> inline int32_t Obj_GetHashCode(const T& a) { return hash_(a); }
template<class T> inline Type* Obj_GetType(const T&) { return TypeOf<T>(); }
template<class T> inline String* Obj_ToString(const T& v) { return ToStr(v); }
template<class T> inline bool Obj_HasFlag(const T& v, Object* flag) { auto f = (int64_t)unbox<T>(flag); return ((int64_t)v & f) == f; }
template<class E, std::enable_if_t<std::is_enum_v<E>, int> = 0>
inline bool Obj_HasFlag(E v, E flag) { auto f = (int64_t)flag; return ((int64_t)v & f) == f; }

// ================================================================ enums
String* EnumToString(int64_t v, int n, const char16_t* (*name)(int), int64_t (*value)(int), bool flags);

// ================================================================ ToString
String* FloatToStr(double v, bool single);
String* IntToStr(int64_t v);
String* UIntToStr(uint64_t v);
String* FormatNumber(double v, bool integral, String* fmt);
template<class T> String* ToStr(const T& v) {
    if constexpr (std::is_pointer_v<T>) {
        using P = std::remove_pointer_t<T>;
        if constexpr (std::is_base_of_v<Object, P>) { if (!v) return String::get_Empty(); return static_cast<Object*>(v)->ToString(); }
        else return String::get_Empty();
    }
    else if constexpr (std::is_same_v<T, bool>) return String::New(v ? u"True" : u"False");
    else if constexpr (std::is_same_v<T, char16_t>) return String::New(std::u16string(1, v));
    else if constexpr (std::is_enum_v<T>) {
        using U = std::underlying_type_t<T>;
        return EnumToString((int64_t)(U)v, EnumInfo<T>::N, &EnumInfo<T>::name,
            [](int i) -> int64_t { return (int64_t)EnumInfo<T>::value(i); }, EnumInfo<T>::Flags);
    }
    else if constexpr (std::is_floating_point_v<T>) return FloatToStr((double)v, std::is_same_v<T, float>);
    else if constexpr (std::is_integral_v<T> && std::is_signed_v<T>) return IntToStr((int64_t)v);
    else if constexpr (std::is_integral_v<T>) return UIntToStr((uint64_t)v);
    else if constexpr (requires { v.ToString(); }) return v.ToString();
    else return TypeOf<T>()->ToString();
}
template<class T> inline String* ToStrF(const T& v, String* fmt, int32_t align) {
    String* s;
    if (fmt && !fmt->s.empty()) {
        if constexpr (std::is_arithmetic_v<T> && !std::is_same_v<T, bool> && !std::is_same_v<T, char16_t>) s = FormatNumber((double)v, std::is_integral_v<T>, fmt);
        else if constexpr (std::is_pointer_v<T> || std::is_enum_v<T> || std::is_same_v<T, bool> || std::is_same_v<T, char16_t>) s = ToStr(v);
        else if constexpr (requires { v.ToString(fmt); }) s = v.ToString(fmt);
        else s = ToStr(v);
    } else s = ToStr(v);
    if (align > 0) return s->PadLeft(align);
    if (align < 0) return s->PadRight(-align);
    return s;
}

// ================================================================ primitives
struct CultureInfo;
struct NumberStyles_ {};
template<class T> struct Prim {
    static T Parse(String* s);
    static T Parse(String* s, Object*) { return Parse(s); }
    static T Parse(String* s, int32_t, Object*) { return Parse(s); }
    static bool TryParse(String* s, T& out);
    static bool TryParse(String* s, int32_t style, Object* culture, T& out) { return TryParse(s, out); }
    template<class S, class C> static bool TryParse(String* s, S, C*, T& out) { return TryParse(s, out); }
    static String* ToString(T v) { return ToStr(v); }
    static String* ToString(T v, String* fmt) { return ToStrF(v, fmt, 0); }
    static String* ToString(T v, Object*) { return ToStr(v); }
    static String* ToString(T v, String* fmt, Object*) { return ToStrF(v, fmt, 0); }
    static int32_t CompareTo(T a, T b) { return a < b ? -1 : a > b ? 1 : 0; }
    static int32_t CompareTo(T a, Object* b) { return CompareTo(a, unbox<T>(b)); }
    static bool Equals(T a, T b) { return a == b; }
    static int32_t GetHashCode(T a) { return hash_(a); }
    static bool IsNaN(T v) { return std::isnan((double)v); }
    static bool IsInfinity(T v) { return std::isinf((double)v); }
    static bool IsPositiveInfinity(T v) { return std::isinf((double)v) && v > 0; }
    static bool IsNegativeInfinity(T v) { return std::isinf((double)v) && v < 0; }
    static bool IsFinite(T v) { return std::isfinite((double)v); }
    // char
    static bool IsControl(char16_t c) { return c < 32 || (c >= 127 && c < 160); }
    static bool IsDigit(char16_t c) { return c >= u'0' && c <= u'9'; }
    static bool IsLetter(char16_t c);
    static bool IsLetterOrDigit(char16_t c) { return IsDigit(c) || IsLetter(c); }
    static bool IsWhiteSpace(char16_t c) { return c == u' ' || (c >= 9 && c <= 13) || c == 0xA0 || c == 0x85; }
    static bool IsUpper(char16_t c);
    static bool IsLower(char16_t c);
    static char16_t ToUpper(char16_t c);
    static char16_t ToLower(char16_t c);
    static bool IsSurrogate(char16_t c) { return c >= 0xD800 && c <= 0xDFFF; }
    static bool IsHighSurrogate(char16_t c) { return c >= 0xD800 && c <= 0xDBFF; }
};
struct Single { static constexpr float NaN = std::numeric_limits<float>::quiet_NaN(); static constexpr float PositiveInfinity = std::numeric_limits<float>::infinity(); static constexpr float NegativeInfinity = -std::numeric_limits<float>::infinity(); };
struct Double { static constexpr double NaN = std::numeric_limits<double>::quiet_NaN(); static constexpr double PositiveInfinity = std::numeric_limits<double>::infinity(); static constexpr double NegativeInfinity = -std::numeric_limits<double>::infinity(); };

template<class T> inline Type* Boxed<T>::GetType() { return TypeOf<T>(); }
template<class T> inline Object* parseBoxed(String* s) {
    if constexpr (std::is_enum_v<T>) {
        using U = std::underlying_type_t<T>;
        if (s) {
            for (int i = 0; i < EnumInfo<T>::N; i++)
                if (s->s == EnumInfo<T>::name(i)) return box<T>((T)EnumInfo<T>::value(i));
        }
        return box<T>((T)Prim<U>::Parse(s));
    } else {
        return nullptr;
    }
}

// for (x : iter(collection)) - collections expose begin()/end(); IEnumerable<T> via snapshot
template<class C> inline decltype(auto) iter(C& c) {
    if constexpr (requires { c.begin(); c.end(); }) return (c);
    else if constexpr (requires { c.__vec(); }) return c.__vec();
    else return c.__objs();
}

} // namespace System

// Enum bitwise/arithmetic operators in global namespace so ADL finds them for enums in any namespace.
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E operator|(E a, E b) { using U = std::underlying_type_t<E>; return (E)((U)a | (U)b); }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E operator&(E a, E b) { using U = std::underlying_type_t<E>; return (E)((U)a & (U)b); }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E operator^(E a, E b) { using U = std::underlying_type_t<E>; return (E)((U)a ^ (U)b); }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E operator~(E a) { using U = std::underlying_type_t<E>; return (E)(~(U)a); }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E& operator|=(E& a, E b) { return a = a | b; }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E& operator&=(E& a, E b) { return a = a & b; }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E& operator^=(E& a, E b) { return a = a ^ b; }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E operator+(E a, int32_t b) { using U = std::underlying_type_t<E>; return (E)((U)a + b); }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr E operator-(E a, int32_t b) { using U = std::underlying_type_t<E>; return (E)((U)a - b); }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> constexpr int32_t operator-(E a, E b) { using U = std::underlying_type_t<E>; return (int32_t)((U)a - (U)b); }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> E& operator++(E& a) { return a = a + 1; }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> E& operator--(E& a) { return a = a - 1; }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> E operator++(E& a, int) { E o = a; a = a + 1; return o; }
template<class E, class = std::enable_if_t<std::is_enum_v<E>>> E operator--(E& a, int) { E o = a; a = a - 1; return o; }
