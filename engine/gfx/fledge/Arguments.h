// The arguments of an operation of a backend in Fledge: numbers, pointers and floats, 8 bytes each.
#pragma once
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace nemi::gfx {

template<size_t N> struct Row {
    std::array<int64_t, N> v{};

    template<class T> static int64_t cell(T value) {
        if constexpr (std::is_same_v<T, float>) return int64_t(std::bit_cast<uint32_t>(value));
        else if constexpr (std::is_null_pointer_v<T>) return 0;
        else if constexpr (std::is_pointer_v<T>) return reinterpret_cast<intptr_t>(value);
        else return int64_t(value);
    }
    Row() = default;
    template<class... T> requires(sizeof...(T) > 0) explicit Row(T... values) : v{cell(values)...} { static_assert(sizeof...(T) <= N); }
    template<class T> void set(size_t i, T value) { v[i] = cell(value); }
    template<class T> void put(size_t& at, T value) { v[at++] = cell(value); }
    void* data() { return v.data(); }
    int64_t operator[](size_t i) const { return v[i]; }
};
template<class... T> Row(T...) -> Row<sizeof...(T)>;

inline void* given(const void* p) { return const_cast<void*>(p); }   // Fledge only reads it
inline int64_t pair(int64_t low, int64_t high) { return int64_t(uint64_t(uint32_t(low)) | uint64_t(high) << 32); }

} // namespace nemi::gfx
