#pragma once
// For .cpp files whose Fledge functions work on the memory of C++ objects in place.
#include "Asked.h"
#include "Call.h"
#include <array>

namespace nemi::fledge::detail {

// Memory that Fledge reads and writes in place, as numbers of the size that a parameter has.
struct Raw {
    const void* data;
    size_t bytes;
    template <class Array> operator Array() const {
        using Item = std::remove_pointer_t<decltype(Array::ptr)>;
        return {static_cast<Item*>(const_cast<void*>(data)), int64_t(bytes / sizeof(Item))};
    }
};
template <class T> inline Raw raw(const T& object) { return {&object, sizeof(T)}; }
template <class T> inline Raw list(const std::vector<T>& from) { return {from.data(), from.size() * sizeof(T)}; }
template <class T, size_t N> inline Raw list(std::span<T, N> from) { return {from.data(), from.size() * sizeof(T)}; }
template <class T, size_t N> inline Raw list(const std::array<T, N>& from) { return {from.data(), sizeof(from)}; }
// The part of an object before its lists.
template <class T, class M> inline Raw head(const T& object, const M& member) {
    return {&object, size_t(reinterpret_cast<const char*>(&member) - reinterpret_cast<const char*>(&object))};
}
// A callback of the C code.
struct Call {
    Asked asked;
    template <class Fn> operator Fn() const {
        Fn out{};
        out.fn = asked.fn;
        out.ctx = asked.self;
        return out;
    }
};

} // namespace nemi::fledge::detail
