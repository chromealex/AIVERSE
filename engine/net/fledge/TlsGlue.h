// What the TLS engines of C++ (engine/grpc/TlsOpenSsl.cpp, TlsWindows.cpp) give to the calls of the library in this folder.
#pragma once
#include "engine/net/fledge/Memory.h"
#include <string>
#include <vector>

namespace nemi::net::fledge {

inline fl_str given(const std::string& s) { return {s.c_str(), int64_t(s.size())}; }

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

} // namespace nemi::net::fledge
