#pragma once
// What the headers of the Fledge parts share to call the C functions. Only for .cpp files that wrap such functions.
#include "ThreadEnd.h"
#include "generated/nemi_fdg.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace nemi {
struct Fixed; // engine/core/Fixed.h brings a Vec3 that would hide the one of the generated header
}

namespace nemi::fledge::detail {

inline constexpr size_t kMost = size_t(std::numeric_limits<int32_t>::max());

// Frees what the calls of this thread gave, however the scope is left. Inside of another one (documents of Json, functions that
// Fledge calls) it keeps what the outer one got and leaves the memory to it.
struct ThreadMemory {
    ThreadMemory() {
        if (open++ > 0) nemi_fdg_keep();
    }
    ~ThreadMemory() {
        if (--open == 0) {
            kept = false;
            nemi_fdg_thread_end();
        }
    }
    ThreadMemory(const ThreadMemory&) = delete;
    ThreadMemory& operator=(const ThreadMemory&) = delete;

private:
    friend struct SmallMemory;
    static inline thread_local int open = 0;
    static inline thread_local bool kept = false; // by a call inside of a SmallMemory
};

// The same for calls that are made very often and leave next to nothing: that stays until the next call or the end of the thread,
// because giving it back would take longer than the call (about 50 ns). It counts as open while it is there, so that functions which such
// a call calls back leave its memory alone, and not a moment longer: else no ThreadMemory after it would ever give anything back.
// Only when such a function kept something does the end of the outer one free it all, else it would pile up.
struct SmallMemory {
    struct End {
        static void run() { nemi_fdg_thread_end(); }
        ~End() { run(); }
    };
    SmallMemory() {
        if (ThreadMemory::open++ > 0) {
            ThreadMemory::kept = true;
            nemi_fdg_keep();
        } else {
#ifdef _WIN32
            atThreadEnd<End>();
#else
            static thread_local const End end;
            (void)&end;
#endif
        }
    }
    ~SmallMemory() {
        if (--ThreadMemory::open > 0 || !ThreadMemory::kept) return;
        ThreadMemory::kept = false;
        nemi_fdg_thread_end();
    }
    SmallMemory(const SmallMemory&) = delete;
    SmallMemory& operator=(const SmallMemory&) = delete;
};
using BriefMemory = SmallMemory;

// While one lives the calls of this thread work in a memory that nemi_fdg_memory_new gave: what an object that Fledge made there
// keeps stays between calls, and goes with nemi_fdg_memory_free (docs/fledge-in-engine.md, "Objects with state").
struct InMemory {
    explicit InMemory(void* memory) : before_(nemi_fdg_memory_use(static_cast<fl_memory*>(memory))) {}
    ~InMemory() { nemi_fdg_memory_use(before_); }
    InMemory(const InMemory&) = delete;
    InMemory& operator=(const InMemory&) = delete;

private:
    fl_memory* before_;
};

// For calls that an object with a memory may ask for while it works: they use that of the thread, or the object would never let go of theirs.
struct OutsideMemory {
    const InMemory threads{nullptr};
    const SmallMemory memory;
};

// Fledge reads this memory in place; const goes only for functions that do not write to it.
inline fl_arr_int view(std::span<const uint32_t> list) {
    return {reinterpret_cast<int32_t*>(const_cast<uint32_t*>(list.data())), int64_t(list.size())};
}

inline fl_arr_f32 view(std::span<const float> list) {
    return {const_cast<float*>(list.data()), int64_t(list.size())};
}

inline std::vector<uint32_t> copied(const fl_arr_int& list) {
    std::vector<uint32_t> out(static_cast<size_t>(list.len));
    if (!out.empty()) std::memcpy(out.data(), list.ptr, out.size() * sizeof(uint32_t));
    return out;
}

template<class Out, class List> std::vector<Out> copiedAs(const List& list) {
    static_assert(std::is_trivially_copyable_v<Out> && sizeof(Out) == sizeof(*list.ptr));
    const auto* first = reinterpret_cast<const Out*>(list.ptr);
    return std::vector<Out>(first, first + list.len); // without filling the memory with zeros before
}

// Text for a call. A view without memory is the empty text, and what Fledge cannot take (2 GB) too.
inline fl_str given(std::string_view text) {
    return text.empty() || text.size() > kMost ? fl_str{"", 0} : fl_str{text.data(), int64_t(text.size())};
}

inline std::string text(const fl_str& from) {
    return from.ptr ? std::string(from.ptr, size_t(from.len)) : std::string();
}

inline std::vector<std::string> texts(const fl_arr_str& list) {
    std::vector<std::string> out;
    out.reserve(size_t(list.len));
    for (int64_t i = 0; i < list.len; ++i) out.push_back(text(list.ptr[i]));
    return out;
}

// Texts for a call; `list` keeps them alive.
struct GivenTexts {
    std::vector<fl_str> list;
    GivenTexts() = default;
    GivenTexts(const std::vector<std::string>& from) {
        list.reserve(from.size());
        for (const std::string& s : from) list.push_back(given(s));
    }
    operator fl_arr_str() { return {list.data(), int64_t(list.size())}; }
};

// Memory of the caller as the array type that a function takes. The generated header numbers the types of functions that
// exist for both numbers of the simulation (real.fdg), so code does not name them.
struct Items {
    void* data;
    size_t count, size;
    template <class Array> operator Array() const {
        using Item = std::remove_pointer_t<decltype(Array::ptr)>;
        if (sizeof(Item) != size) return {};
        return {static_cast<Item*>(data), int64_t(count)};
    }
};

template <class T, size_t N> inline Items items(std::span<T, N> list) {
    return {const_cast<std::remove_const_t<T>*>(list.data()), list.size(), sizeof(T)};
}

struct Value {
    const void* data;
    size_t size;
    template <class T> operator T() const {
        T out{};
        if (sizeof(T) == size) std::memcpy(&out, data, size);
        return out;
    }
};

template <class T> Value value(const T& from) {
    return {&from, sizeof(T)};
}

// The one of two functions that is for S: `fixed` for Fixed, `floating` for FloatReal.
template <class S, class A, class B> auto pick(A fixed, B floating) {
    if constexpr (std::is_same_v<S, Fixed>) return fixed;
    else return floating;
}

// Adds `width` numbers of each of `count` vertices, which are `stride` bytes apart.
inline void append(std::vector<float>& out, const float* data, size_t count, size_t stride, size_t width) {
    const size_t start = out.size();
    out.resize(start + count * width);
    const auto* bytes = reinterpret_cast<const unsigned char*>(data);
    for (size_t i = 0; i < count; ++i) std::memcpy(&out[start + i * width], bytes + i * stride, width * sizeof(float));
}

} // namespace nemi::fledge::detail
