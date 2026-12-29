// Fields of the same type that follow each other in a struct, as the list that Fledge reads and writes in place.
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>

namespace nemi::fledge {

template <class T, size_t N, class First> std::span<T, N> inPlace(First& first) {
    return std::span<T, N>(reinterpret_cast<T*>(&first), N);
}

} // namespace nemi::fledge
