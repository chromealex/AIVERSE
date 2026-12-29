// Fields of the same type that follow each other in a struct, as the list that Fledge reads and writes in place.
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

namespace nemi::fledge {

template <class T, size_t N, class First> std::span<T, N> inPlace(First& first) {
    return std::span<T, N>(reinterpret_cast<T*>(&first), N);
}

// Memory for up to N items that nobody clears before: numbers of the simulation start as zero, which costs more than a small call
// when the row is long. Write an item before it is read.
template <class T, size_t N> struct Room {
    static_assert(std::is_trivially_copyable_v<T> && std::is_trivially_destructible_v<T>);
    Room() {} // leaves `bytes` as they are
    T* data() { return reinterpret_cast<T*>(bytes); }
    const T* data() const { return reinterpret_cast<const T*>(bytes); }
    T& operator[](size_t i) { return data()[i]; }
    const T& operator[](size_t i) const { return data()[i]; }
    std::span<T> first(size_t n) { return {data(), n}; }
    std::span<const T> first(size_t n) const { return {data(), n}; }
private:
    alignas(T) std::byte bytes[N * sizeof(T)];
};

} // namespace nemi::fledge
