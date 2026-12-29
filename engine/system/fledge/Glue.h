// What C++ gives to the calls of the library in this folder, and what it takes from them. Only for .cpp files.
#pragma once
#include "engine/system/fledge/Memory.h"
#include <string>
#include <vector>

namespace nemi::native {

inline fl_str given(const std::string& s) { return {s.c_str(), int64_t(s.size())}; }

inline std::string text(const fl_str& s) { return std::string(s.ptr, size_t(s.len)); }

inline fl_fn_str__void into(std::string& out) {
    return {[](void* to, fl_str s) { static_cast<std::string*>(to)->assign(s.ptr, size_t(s.len)); }, &out};
}

struct Names {
    std::vector<fl_str> list;
    explicit Names(const std::vector<std::string>& names) {
        for (const auto& n : names) list.push_back(given(n));
    }
    operator fl_arr_str() { return {list.data(), int64_t(list.size())}; }
};

} // namespace nemi::native
