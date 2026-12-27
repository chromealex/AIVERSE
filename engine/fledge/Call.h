#pragma once
// What the headers of the Fledge parts share to call the C functions. Only for the .cpp files of this folder.
#include "generated/nemi_fdg.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <span>
#include <vector>

namespace nemi::fledge::detail {

inline constexpr size_t kMost = size_t(std::numeric_limits<int32_t>::max());

// Frees what the calls of this thread gave, however the scope is left. Every call needs one: a thread_local that frees at
// the end of the thread would run after nemi_fdg.dll has given up its memory for the thread.
struct ThreadMemory {
    ~ThreadMemory() { nemi_fdg_thread_end(); }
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

// Adds `width` numbers of each of `count` vertices, which are `stride` bytes apart.
inline void append(std::vector<float>& out, const float* data, size_t count, size_t stride, size_t width) {
    const size_t start = out.size();
    out.resize(start + count * width);
    const auto* bytes = reinterpret_cast<const unsigned char*>(data);
    for (size_t i = 0; i < count; ++i) std::memcpy(&out[start + i * width], bytes + i * stride, width * sizeof(float));
}

} // namespace nemi::fledge::detail
