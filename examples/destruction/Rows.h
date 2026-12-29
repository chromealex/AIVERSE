// Lists for a call into the Fledge code of the examples of breaking things (fledge/nemi_wreck_fdg.fdg), and what it gives back.
#pragma once
#include "examples/destruction/fledge/generated/nemi_wreck_fdg.h"
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::wreck {
inline fl_arr_f64 row(const std::vector<double>& v) { return {const_cast<double*>(v.data()), std::int64_t(v.size())}; }
inline fl_arr_f32 row(std::vector<float>& v) { return {v.data(), std::int64_t(v.size())}; }
inline fl_arr_int row(const std::vector<std::int32_t>& v) { return {const_cast<std::int32_t*>(v.data()), std::int64_t(v.size())}; }
template <class T, class Rows> std::vector<T> list(const Rows& r) { return {r.ptr, r.ptr + r.len}; }
inline std::vector<std::string> lines(const fl_str& text) {
    std::vector<std::string> out{""};
    for (std::int64_t i = 0; i < text.len; ++i)
        if (text.ptr[i] == '\n') out.emplace_back();
        else out.back() += text.ptr[i];
    return out;
}
} // namespace nemi::wreck
