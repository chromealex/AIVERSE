#pragma once
#include <bit>
#include <cstdint>
#include <string>
namespace lab {
inline std::string* to; inline int own, lost, files; inline std::uint32_t last;
inline const char* effects[8] = {"physis_flame", "physis_smoke", "physis_tornado", "physis_tornado_debris", "physis_tornado_fire", "physis_tornado_spray", "physis_tornado_ember", "physis_tornado_scar"};
inline void raw(std::uint64_t v, int n) { for (int i = 0; i < n; ++i) to->push_back(char(v >> 8 * i)); }
inline void tag(int t) { raw(t, 1); }
inline void whole(std::int64_t v) { raw(std::uint64_t(v), 4); }
inline void f(float v) { raw(std::bit_cast<std::uint32_t>(v), 4); }
inline void d(double v) { raw(std::bit_cast<std::uint64_t>(v), 8); }
inline void text(const std::string& s) { raw(s.size(), 4); *to += s; }
inline std::uint32_t handle() { ++last; return last % 13 == 0 ? 0 : last; }
}
