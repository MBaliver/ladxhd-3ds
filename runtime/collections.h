// System.Collections.* subset + LINQ (eager: every operator returns a List).
#pragma once
#include "core.h"
#include <unordered_map>
#include <algorithm>
#include <deque>

namespace System {

struct IComparableNG : virtual Object { virtual int32_t CompareTo(Object* o) = 0; };
template<class T> struct IComparable : virtual Object { virtual int32_t CompareTo(T o) = 0; };
struct IDisposable : virtual Object { virtual void Dispose() = 0; };
struct IFormatProvider : virtual Object {};
struct EventArgs : virtual Object {};

// Comparer<T>.Default semantics
template<class T> int32_t compare_(const T& a, const T& b) {
    if constexpr (std::is_pointer_v<T>) {
        using P = std::remove_pointer_t<T>;
        if (a == b) return 0;
        if (!a) return -1;
        if (!b) return 1;
        if constexpr (std::is_same_v<P, String>) return String::Compare(a, b);
        else if constexpr (std::is_base_of_v<IComparable<T>, P>) return a->CompareTo(b);
        else if constexpr (std::is_base_of_v<IComparableNG, P>) return a->CompareTo(static_cast<Object*>(b));
        else {
            if (auto c = dynamic_cast<IComparable<T>*>(a)) return c->CompareTo(b);
            if (auto c = dynamic_cast<IComparableNG*>(static_cast<Object*>(a))) return c->CompareTo(static_cast<Object*>(b));
            fatal("compare_: type is not comparable");
        }
    } else if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) return a < b ? -1 : (b < a ? 1 : 0);
    else return a.CompareTo(b);
}

namespace Collections::Generic {
    template<class T> struct IEqualityComparer : virtual Object {
        virtual bool Equals(T a, T b) = 0;
        virtual int32_t GetHashCode(T a) = 0;
        using Object::Equals; using Object::GetHashCode;
    };
    template<class T> struct IComparer : virtual Object { virtual int32_t Compare(T a, T b) = 0; };
}

// index-based iterator: survives reallocation of the underlying vector
template<class C, class T> struct IndexIter {
    C* c; int32_t i;
    T operator*() const { return c->__at(i); }
    IndexIter& operator++() { ++i; return *this; }
    bool operator!=(const IndexIter& o) const { return i != o.i; }
};

} // namespace System

namespace System::Collections::Generic {

template<class T> struct List : virtual IReadOnlyList<T> {
    std::vector<T> items;
    List() {}
    List(std::initializer_list<T> v) : items(v.begin(), v.end()) {}
    explicit List(int32_t cap) { items.reserve(cap > 0 ? cap : 0); }
    explicit List(IEnumerable<T>* src) { items = src->__vec(); }
    int32_t get_Count() override { return (int32_t)items.size(); }
    int32_t get_Capacity() { return (int32_t)items.capacity(); }
    T get_Item(int32_t i) override { if ((uint32_t)i >= items.size()) throwIndex(); return items[i]; }
    void set_Item(int32_t i, T v) { if ((uint32_t)i >= items.size()) throwIndex(); items[i] = v; }
    T& __ref(int32_t i) { if ((uint32_t)i >= items.size()) throwIndex(); return items[i]; }
    T __at(int32_t i) { return items[i]; }
    void Add(T v) { items.push_back(v); }
    void AddRange(IEnumerable<T>* src) { auto v = src->__vec(); items.insert(items.end(), v.begin(), v.end()); }
    void Insert(int32_t i, T v) { if (i < 0 || i > (int32_t)items.size()) throwIndex(); items.insert(items.begin() + i, v); }
    void Clear() { items.clear(); }
    bool Contains(T v) { return IndexOf(v) >= 0; }
    int32_t IndexOf(T v) { for (size_t i = 0; i < items.size(); i++) if (equals_(items[i], v)) return (int32_t)i; return -1; }
    bool Remove(T v) { int32_t i = IndexOf(v); if (i < 0) return false; items.erase(items.begin() + i); return true; }
    void RemoveAt(int32_t i) { if ((uint32_t)i >= items.size()) throwIndex(); items.erase(items.begin() + i); }
    void RemoveRange(int32_t i, int32_t n) { if (i < 0 || n < 0 || i + n > (int32_t)items.size()) throwIndex(); items.erase(items.begin() + i, items.begin() + i + n); }
    template<class P> int32_t RemoveAll(P* pred) {
        size_t before = items.size();
        items.erase(std::remove_if(items.begin(), items.end(), [&](const T& e) { return pred->Invoke(e); }), items.end());
        return (int32_t)(before - items.size());
    }
    void Sort() { std::stable_sort(items.begin(), items.end(), [](const T& a, const T& b) { return compare_(a, b) < 0; }); }
    template<class D> void Sort(D* cmp) { std::stable_sort(items.begin(), items.end(), [&](const T& a, const T& b) { return cmp->Invoke(a, b) < 0; }); }
    void Sort(IComparer<T>* cmp) { std::stable_sort(items.begin(), items.end(), [&](const T& a, const T& b) { return cmp->Compare(a, b) < 0; }); }
    void Reverse() { std::reverse(items.begin(), items.end()); }
    Array<T>* ToArray() { return Array<T>::From(items); }
    std::vector<T> __vec() override { return items; }
    void __trace() override { if constexpr (std::is_pointer_v<T> || has_trace<T>::value) for (auto& e : items) gc_mark(e); }
    IndexIter<List, T> begin() { return {this, 0}; }
    IndexIter<List, T> end() { return {this, (int32_t)items.size()}; }
};

template<class K, class V> struct KeyValuePair {
    K Key{}; V Value{};
    KeyValuePair() {}
    KeyValuePair(K k, V v) : Key(k), Value(v) {}
    K get_Key() const { return Key; }
    V get_Value() const { return Value; }
    String* ToString() const { return String::Concat({String::New(u"["), ToStr(Key), String::New(u", "), ToStr(Value), String::New(u"]")}); }
    void __trace() const { gc_mark(Key); gc_mark(Value); }
    bool operator==(const KeyValuePair& o) const { return equals_(Key, o.Key) && equals_(Value, o.Value); }
};

template<class K> struct KeyOps {
    IEqualityComparer<K>* cmp = nullptr;
    size_t operator()(const K& k) const { return (size_t)(uint32_t)(cmp ? cmp->GetHashCode(k) : hash_(k)); }
    bool operator()(const K& a, const K& b) const { return cmp ? cmp->Equals(a, b) : equals_(a, b); }
};

// Insertion-ordered like .NET (freed slots are reused, as in .NET).
// [perf-update] Most dictionaries in the game hold a handful of entries (one per
// CPosition, per component...). Small ones are searched linearly; the hash
// index is only built once a dictionary grows past kLinearMax entries. Lookups
// use the same KeyOps equality either way, so results are unchanged.
template<class K, class V> struct Dictionary : virtual IReadOnlyCollection<KeyValuePair<K, V>> {
    struct Slot { K key{}; V val{}; bool used = false; };
    using Index = std::unordered_map<K, int32_t, KeyOps<K>, KeyOps<K>>;
    static constexpr int32_t kLinearMax = 8;
    std::vector<Slot> slots;
    std::vector<int32_t> freeList;
    Index* index = nullptr;               // built lazily (see above)
    IEqualityComparer<K>* comparer = nullptr;
    int32_t count = 0;

    struct KeyCollection : virtual IReadOnlyCollection<K> {
        Dictionary* d;
        explicit KeyCollection(Dictionary* d) : d(d) {}
        int32_t get_Count() override { return d->get_Count(); }
        std::vector<K> __vec() override { std::vector<K> r; for (auto& s : d->slots) if (s.used) r.push_back(s.key); return r; }
        std::vector<K> begin_() { return __vec(); }
        void __trace() override { gc_mark(d); }
    };
    struct ValueCollection : virtual IReadOnlyCollection<V> {
        Dictionary* d;
        explicit ValueCollection(Dictionary* d) : d(d) {}
        int32_t get_Count() override { return d->get_Count(); }
        std::vector<V> __vec() override { std::vector<V> r; for (auto& s : d->slots) if (s.used) r.push_back(s.val); return r; }
        void __trace() override { gc_mark(d); }
    };

    Dictionary() {}
    explicit Dictionary(int32_t cap) : Dictionary() {}
    explicit Dictionary(IEqualityComparer<K>* c) : comparer(c) {}
    explicit Dictionary(Dictionary* src) : Dictionary(src->comparer) { for (auto& s : src->slots) if (s.used) Add(s.key, s.val); }
    Dictionary(const Dictionary&) = delete;
    Dictionary& operator=(const Dictionary&) = delete;
    ~Dictionary() { delete index; }

    // Slot index of `k`, or -1.
    int32_t __find(const K& k) {
        if (index) { auto it = index->find(k); return it == index->end() ? -1 : it->second; }
        KeyOps<K> eq{comparer};
        for (size_t i = 0; i < slots.size(); i++) if (slots[i].used && eq(slots[i].key, k)) return (int32_t)i;
        return -1;
    }
    int32_t get_Count() override { return count; }
    [[noreturn]] void missing(const K& k);
    V get_Item(K k) { int32_t i = __find(k); if (i < 0) missing(k); return slots[i].val; }
    void set_Item(K k, V v) { int32_t i = __find(k); if (i >= 0) slots[i].val = v; else insert(k, v); }
    void Add(K k, V v) { if (__find(k) >= 0) throw gc_new<ArgumentException>(String::New(u"An item with the same key has already been added.")); insert(k, v); }
    bool TryAdd(K k, V v) { if (__find(k) >= 0) return false; insert(k, v); return true; }
    bool ContainsKey(K k) { return __find(k) >= 0; }
    bool ContainsValue(V v) { for (auto& s : slots) if (s.used && equals_(s.val, v)) return true; return false; }
    bool TryGetValue(K k, V& out) { int32_t i = __find(k); if (i < 0) { out = V{}; return false; } out = slots[i].val; return true; }
    bool Remove(K k) {
        int32_t i = __find(k); if (i < 0) return false;
        if (index) index->erase(k);
        slots[i] = Slot{}; freeList.push_back(i); count--;
        return true;
    }
    void Clear() { slots.clear(); freeList.clear(); if (index) index->clear(); count = 0; }
    KeyCollection* get_Keys() { return gc_new<KeyCollection>(this); }
    ValueCollection* get_Values() { return gc_new<ValueCollection>(this); }
    std::vector<KeyValuePair<K, V>> __vec() override { std::vector<KeyValuePair<K, V>> r; for (auto& s : slots) if (s.used) r.push_back({s.key, s.val}); return r; }
    void __trace() override { for (auto& s : slots) if (s.used) { gc_mark(s.key); gc_mark(s.val); } gc_mark(comparer); }

    struct It {
        Dictionary* d; size_t i;
        void skip() { while (i < d->slots.size() && !d->slots[i].used) i++; }
        KeyValuePair<K, V> operator*() const { auto& s = d->slots[i]; return {s.key, s.val}; }
        It& operator++() { i++; skip(); return *this; }
        bool operator!=(const It& o) const { return i != o.i; }
    };
    It begin() { It it{this, 0}; it.skip(); return it; }
    It end() { return It{this, slots.size()}; }
private:
    void insert(const K& k, const V& v) {
        int32_t i;
        if (!freeList.empty()) { i = freeList.back(); freeList.pop_back(); }
        else { i = (int32_t)slots.size(); slots.emplace_back(); }
        slots[i].key = k; slots[i].val = v; slots[i].used = true;
        count++;
        if (index) index->emplace(k, i);
        else if (count > kLinearMax) {
            index = new Index(32, KeyOps<K>{comparer}, KeyOps<K>{comparer});
            for (size_t j = 0; j < slots.size(); j++) if (slots[j].used) index->emplace(slots[j].key, (int32_t)j);
        }
    }
};
template<class K, class V> void Dictionary<K, V>::missing(const K& k) {
    if constexpr (std::is_same_v<K, String*>) ::System::throwKeyNotFound(k);
    else ::System::throwKeyNotFound(ToStr(k));
}

template<class T> struct HashSet : virtual IReadOnlyCollection<T> {
    std::vector<T> order;   // insertion order for enumeration
    std::unordered_map<T, int32_t, KeyOps<T>, KeyOps<T>> index;
    HashSet() : index(16, KeyOps<T>{}, KeyOps<T>{}) {}
    explicit HashSet(IEqualityComparer<T>* c) : index(16, KeyOps<T>{c}, KeyOps<T>{c}) {}
    explicit HashSet(IEnumerable<T>* src) : HashSet() { for (auto& e : src->__vec()) Add(e); }
    int32_t get_Count() override { return (int32_t)index.size(); }
    bool Add(T v) { if (index.count(v)) return false; index.emplace(v, 0); order.push_back(v); return true; }
    bool Contains(T v) { return index.count(v) != 0; }
    bool Remove(T v) {
        auto it = index.find(v); if (it == index.end()) return false;
        index.erase(it);
        KeyOps<T> eq = index.key_eq();
        for (size_t i = 0; i < order.size(); i++) if (eq(order[i], v)) { order.erase(order.begin() + i); break; }
        return true;
    }
    void Clear() { order.clear(); index.clear(); }
    void UnionWith(IEnumerable<T>* src) { for (auto& e : src->__vec()) Add(e); }
    std::vector<T> __vec() override { return order; }
    void __trace() override { for (auto& e : order) gc_mark(e); }
    auto begin() { return order.begin(); }
    auto end() { return order.end(); }
};

template<class T> struct Queue : virtual IReadOnlyCollection<T> {
    std::deque<T> q;
    int32_t get_Count() override { return (int32_t)q.size(); }
    void Enqueue(T v) { q.push_back(v); }
    T Dequeue() { if (q.empty()) throwInvalidOperation("Queue empty."); T v = q.front(); q.pop_front(); return v; }
    T Peek() { if (q.empty()) throwInvalidOperation("Queue empty."); return q.front(); }
    bool TryDequeue(T& out) { if (q.empty()) { out = T{}; return false; } out = Dequeue(); return true; }
    void Clear() { q.clear(); }
    bool Contains(T v) { for (auto& e : q) if (equals_(e, v)) return true; return false; }
    Array<T>* ToArray() { return Array<T>::From(std::vector<T>(q.begin(), q.end())); }
    std::vector<T> __vec() override { return std::vector<T>(q.begin(), q.end()); }
    void __trace() override { for (auto& e : q) gc_mark(e); }
    auto begin() { return q.begin(); }
    auto end() { return q.end(); }
};

template<class T> struct Stack : virtual IReadOnlyCollection<T> {
    std::vector<T> s;
    int32_t get_Count() override { return (int32_t)s.size(); }
    void Push(T v) { s.push_back(v); }
    T Pop() { if (s.empty()) throwInvalidOperation("Stack empty."); T v = s.back(); s.pop_back(); return v; }
    T Peek() { if (s.empty()) throwInvalidOperation("Stack empty."); return s.back(); }
    bool TryPop(T& out) { if (s.empty()) { out = T{}; return false; } out = Pop(); return true; }
    void Clear() { s.clear(); }
    std::vector<T> __vec() override { return std::vector<T>(s.rbegin(), s.rend()); }
    void __trace() override { for (auto& e : s) gc_mark(e); }
    auto begin() { return s.rbegin(); }
    auto end() { return s.rend(); }
};

} // namespace System::Collections::Generic

namespace System::Collections::Concurrent {
template<class T> struct ConcurrentQueue : ::System::Collections::Generic::Queue<T> {};
}

namespace System::Collections::ObjectModel {
template<class T> struct ReadOnlyCollection : virtual ::System::Collections::Generic::IReadOnlyList<T> {
    std::vector<T> items;
    ReadOnlyCollection() {}
    explicit ReadOnlyCollection(std::vector<T> v) : items(std::move(v)) {}
    int32_t get_Count() override { return (int32_t)items.size(); }
    T get_Item(int32_t i) override { if ((uint32_t)i >= items.size()) throwIndex(); return items[i]; }
    bool Contains(T v) { for (auto& e : items) if (equals_(e, v)) return true; return false; }
    std::vector<T> __vec() override { return items; }
    void __trace() override { if constexpr (std::is_pointer_v<T> || has_trace<T>::value) for (auto& e : items) gc_mark(e); }
    auto begin() { return items.begin(); }
    auto end() { return items.end(); }
};
template<class T> struct Collection : ReadOnlyCollection<T> { void Add(T v) { this->items.push_back(v); } };
}

namespace System {

// StringComparer
struct StringComparer : virtual Collections::Generic::IEqualityComparer<String*>, virtual Collections::Generic::IComparer<String*> {
    bool ignoreCase = false;
    bool Equals(String* a, String* b) override;
    int32_t GetHashCode(String* a) override;
    int32_t Compare(String* a, String* b) override;
    static StringComparer* get_OrdinalIgnoreCase();
    static StringComparer* get_Ordinal();
};

} // namespace System

namespace System::Linq {
using namespace ::System::Collections::Generic;
struct Enumerable {
    template<class T> static List<T>* ToList(IEnumerable<T>* e) { auto l = gc_new<List<T>>(); l->items = e->__vec(); return l; }
    template<class T> static Array<T>* ToArray(IEnumerable<T>* e) { return Array<T>::From(e->__vec()); }
    template<class T, class F> static List<T>* Where(IEnumerable<T>* e, F* f) { auto l = gc_new<List<T>>(); for (auto& x : e->__vec()) if (f->Invoke(x)) l->items.push_back(x); return l; }
    template<class T, class R, class F> static List<R>* Select(IEnumerable<T>* e, F* f) { auto l = gc_new<List<R>>(); for (auto& x : e->__vec()) l->items.push_back(f->Invoke(x)); return l; }
    template<class T> static T FirstOrDefault(IEnumerable<T>* e) { auto v = e->__vec(); return v.empty() ? T{} : v[0]; }
    template<class T, class F> static T FirstOrDefault(IEnumerable<T>* e, F* f) { for (auto& x : e->__vec()) if (f->Invoke(x)) return x; return T{}; }
    template<class T, class F> static int32_t Count(IEnumerable<T>* e, F* f) { int32_t n = 0; for (auto& x : e->__vec()) if (f->Invoke(x)) n++; return n; }
    template<class T> static int32_t Count(IEnumerable<T>* e) { return (int32_t)e->__vec().size(); }
    template<class T> static bool Contains(IEnumerable<T>* e, T v) { for (auto& x : e->__vec()) if (equals_(x, v)) return true; return false; }
    template<class T> static List<T>* Concat(IEnumerable<T>* a, IEnumerable<T>* b) { auto l = gc_new<List<T>>(); l->items = a->__vec(); auto v = b->__vec(); l->items.insert(l->items.end(), v.begin(), v.end()); return l; }
    template<class T, class F> static bool Any(IEnumerable<T>* e, F* f) { for (auto& x : e->__vec()) if (f->Invoke(x)) return true; return false; }
    template<class T> static bool Any(IEnumerable<T>* e) { return !e->__vec().empty(); }
    static double Average(IEnumerable<double>* e) { auto v = e->__vec(); if (v.empty()) throwInvalidOperation("Sequence contains no elements"); double s = 0; for (auto x : v) s += x; return s / v.size(); }
    template<class R> static List<R>* OfType(::System::Collections::IEnumerable* e) {
        auto l = gc_new<List<R>>();
        for (auto o : e->__objs()) {
            if constexpr (std::is_pointer_v<R>) { if (auto p = dynamic_cast<R>(o)) l->items.push_back(p); }
            else { R v; if (try_unbox<R>(o, v)) l->items.push_back(v); }
        }
        return l;
    }
    template<class T, class K, class F> static List<T>* OrderBy(IEnumerable<T>* e, F* key) {
        auto l = gc_new<List<T>>(); l->items = e->__vec();
        std::stable_sort(l->items.begin(), l->items.end(), [&](const T& a, const T& b) { return compare_<K>(key->Invoke(a), key->Invoke(b)) < 0; });
        return l;
    }
    template<class T, class K, class F> static List<T>* OrderBy(IEnumerable<T>* e, F* key, IComparer<K>* cmp) {
        auto l = gc_new<List<T>>(); l->items = e->__vec();
        std::stable_sort(l->items.begin(), l->items.end(), [&](const T& a, const T& b) { return cmp->Compare(key->Invoke(a), key->Invoke(b)) < 0; });
        return l;
    }
};
}
