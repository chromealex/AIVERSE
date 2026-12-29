#pragma once
// Files with one thing spoilt: what the readers of rules make of them, as
// digests.
#include "engine/core/FixedMath.h"
#include "engine/data/Json.h"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <vector>
// Every number, text and list of a struct, one after another.
namespace told {
using namespace nemi;
struct Any {
  template <class T> operator T() const;
};
template <class T, class... A>
concept Makes = requires { T{A{}...}; };
template <class T, size_t... I> constexpr bool fits(std::index_sequence<I...>) {
  return requires { T{((void)I, Any{})...}; };
}
template <class T, size_t N> constexpr size_t arity() {
  if constexpr (N == 0)
    return 0;
  else if constexpr (fits<T>(std::make_index_sequence<N>{}))
    return N;
  else
    return arity<T, N - 1>();
}
struct Told {
  uint64_t h = 1469598103934665603ull;
  void n(int64_t v) {
    h = (h ^ uint64_t(v)) * 1099511628211ull;
    h ^= h >> 29;
  }
  template <class T> void operator()(const T &x) {
    if constexpr (std::is_same_v<T, Real>) {
      if constexpr (std::is_same_v<Real, Fixed>)
        n(q16(x));
      else
        n(std::bit_cast<int64_t>(double(x.v)));
    } else if constexpr (std::is_enum_v<T> || std::is_integral_v<T>)
      n(int64_t(x));
    else if constexpr (std::is_same_v<T, Vec2>) {
      (*this)(x.x);
      (*this)(x.y);
    } else if constexpr (std::is_same_v<T, Vec3>) {
      (*this)(x.x);
      (*this)(x.y);
      (*this)(x.z);
    } else if constexpr (std::is_same_v<T, std::string>) {
      n(int64_t(x.size()));
      for (char c : x)
        n(c);
    } else if constexpr (requires { x.has_value(); }) {
      n(x.has_value());
      if (x)
        (*this)(*x);
    } else if constexpr (requires {
                           x.begin();
                           x.size();
                         }) {
      n(int64_t(x.size()));
      for (const auto &i : x)
        (*this)(i);
    } else if constexpr (requires {
                           x.first;
                           x.second;
                         }) {
      (*this)(x.first);
      (*this)(x.second);
    } else {
      constexpr size_t N = arity<T, 40>();
      fields<N>(x);
    }
  }
  template <size_t N, class T> void fields(const T &x) {
    if constexpr (N == 1) {
      const auto &[a0] = x;
      (*this)(a0);
    }
    if constexpr (N == 2) {
      const auto &[a0, a1] = x;
      (*this)(a0);
      (*this)(a1);
    }
    if constexpr (N == 3) {
      const auto &[a0, a1, a2] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
    }
    if constexpr (N == 4) {
      const auto &[a0, a1, a2, a3] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
    }
    if constexpr (N == 5) {
      const auto &[a0, a1, a2, a3, a4] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
    }
    if constexpr (N == 6) {
      const auto &[a0, a1, a2, a3, a4, a5] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
    }
    if constexpr (N == 7) {
      const auto &[a0, a1, a2, a3, a4, a5, a6] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
    }
    if constexpr (N == 8) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
    }
    if constexpr (N == 9) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
    }
    if constexpr (N == 10) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
    }
    if constexpr (N == 11) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
    }
    if constexpr (N == 12) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
    }
    if constexpr (N == 13) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
    }
    if constexpr (N == 14) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13] =
          x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
    }
    if constexpr (N == 15) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
    }
    if constexpr (N == 16) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
    }
    if constexpr (N == 17) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
    }
    if constexpr (N == 18) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
    }
    if constexpr (N == 19) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
    }
    if constexpr (N == 20) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
    }
    if constexpr (N == 21) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
    }
    if constexpr (N == 22) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
    }
    if constexpr (N == 23) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
    }
    if constexpr (N == 24) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
    }
    if constexpr (N == 25) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
    }
    if constexpr (N == 26) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25] =
          x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
    }
    if constexpr (N == 27) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
    }
    if constexpr (N == 28) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
    }
    if constexpr (N == 29) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
    }
    if constexpr (N == 30) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
    }
    if constexpr (N == 31) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
    }
    if constexpr (N == 32) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
    }
    if constexpr (N == 33) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31, a32] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
      (*this)(a32);
    }
    if constexpr (N == 34) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31, a32, a33] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
      (*this)(a32);
      (*this)(a33);
    }
    if constexpr (N == 35) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31, a32, a33, a34] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
      (*this)(a32);
      (*this)(a33);
      (*this)(a34);
    }
    if constexpr (N == 36) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31, a32, a33, a34, a35] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
      (*this)(a32);
      (*this)(a33);
      (*this)(a34);
      (*this)(a35);
    }
    if constexpr (N == 37) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
      (*this)(a32);
      (*this)(a33);
      (*this)(a34);
      (*this)(a35);
      (*this)(a36);
    }
    if constexpr (N == 38) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37] =
          x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
      (*this)(a32);
      (*this)(a33);
      (*this)(a34);
      (*this)(a35);
      (*this)(a36);
      (*this)(a37);
    }
    if constexpr (N == 39) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                   a38] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
      (*this)(a32);
      (*this)(a33);
      (*this)(a34);
      (*this)(a35);
      (*this)(a36);
      (*this)(a37);
      (*this)(a38);
    }
    if constexpr (N == 40) {
      const auto &[a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13,
                   a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25,
                   a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37,
                   a38, a39] = x;
      (*this)(a0);
      (*this)(a1);
      (*this)(a2);
      (*this)(a3);
      (*this)(a4);
      (*this)(a5);
      (*this)(a6);
      (*this)(a7);
      (*this)(a8);
      (*this)(a9);
      (*this)(a10);
      (*this)(a11);
      (*this)(a12);
      (*this)(a13);
      (*this)(a14);
      (*this)(a15);
      (*this)(a16);
      (*this)(a17);
      (*this)(a18);
      (*this)(a19);
      (*this)(a20);
      (*this)(a21);
      (*this)(a22);
      (*this)(a23);
      (*this)(a24);
      (*this)(a25);
      (*this)(a26);
      (*this)(a27);
      (*this)(a28);
      (*this)(a29);
      (*this)(a30);
      (*this)(a31);
      (*this)(a32);
      (*this)(a33);
      (*this)(a34);
      (*this)(a35);
      (*this)(a36);
      (*this)(a37);
      (*this)(a38);
      (*this)(a39);
    }
  }
};
} // namespace told
namespace spoilt {
using namespace nemi;
struct Rng {
  uint64_t s;
  uint64_t next() {
    s += 0x9e3779b97f4a7c15ull;
    uint64_t z = s;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return z ^ (z >> 31);
  }
  size_t below(size_t n) { return size_t(next() % n); }
  bool one(size_t n) { return below(n) == 0; }
};
inline Json raw(const std::string &text) {
  auto j = Json::parse("[" + text + "]");
  return j[size_t(0)];
}
// ---- Ways to spoil a file.
inline std::vector<std::string> words;
inline void walk(const Json &j, std::vector<const Json *> &all) {
  all.push_back(&j);
  if (j.isObject()) {
    for (auto &[k, v] : j.members())
      walk(v, all);
  } else if (j.isArray())
    for (auto &v : j.items())
      walk(v, all);
}
inline Json number(Rng &r, const Json *old) {
  static const char *odd[] = {"0",
                              "1",
                              "-1",
                              "2",
                              "3",
                              "1000",
                              "1001",
                              "-1000",
                              "999999999",
                              "1000000000000",
                              "9223372036854775807",
                              "9223372036854775808",
                              "-9223372036854775808",
                              "1.5",
                              "-0.25",
                              "1e3",
                              "1.0",
                              "-0",
                              "0.0312",
                              "65536",
                              "4096",
                              "256",
                              "16",
                              "0.00001",
                              "140737488355328"};
  if (r.one(2))
    return raw(odd[r.below(std::size(odd))]);
  if (old && old->isNumber()) {
    double v = std::atof(old->numberLiteral().c_str());
    bool whole = old->numberLiteral().find('.') == std::string::npos;
    double k = (r.below(2000)) / 1000.0;
    double x = r.one(3) ? v + double(r.below(5)) - 2 : v * k;
    char b[64];
    if (whole)
      std::snprintf(b, 64, "%lld", (long long)x);
    else
      std::snprintf(b, 64, "%.4f", x);
    return raw(b);
  }
  return raw(std::to_string(int64_t(r.below(2000)) - 500));
}
inline Json any(Rng &r, const Json *old, const std::vector<const Json *> &all) {
  switch (r.below(9)) {
  case 0:
    return Json();
  case 1:
    return Json::fromBool(r.one(2));
  case 2:
  case 3:
    return number(r, old);
  case 4:
    return Json::string(words[r.below(words.size())]);
  case 5:
    return Json::array();
  case 6:
    return Json::object();
  default:
    return *all[r.below(all.size())];
  }
}
inline Json change(const Json &j, const Json *target, Rng &r,
                   const std::vector<const Json *> &all) {
  if (&j == target) {
    if (j.isNumber() && !r.one(5))
      return number(r, &j);
    if (j.isString() && !r.one(4))
      return Json::string(words[r.below(words.size())]);
    if (j.type() == Json::Type::Bool && !r.one(4))
      return Json::fromBool(!j.boolean());
    if (j.isArray() && !r.one(5)) {
      Json a = Json::array();
      const size_t n = j.size(), k = n ? r.below(n) : 0;
      const auto how = r.below(4);
      for (size_t i = 0; i < n; ++i) {
        if (how == 0 && i == k)
          continue;
        a.push(how == 1 && i == k ? j[n - 1 - k] : j[i]);
        if (how == 2 && i == k)
          a.push(j[i]);
      }
      if (how == 3)
        a.push(any(r, nullptr, all));
      return a;
    }
    if (j.isObject() && !r.one(6)) {
      Json o = Json::object();
      const auto &m = j.members();
      const size_t k = m.empty() ? 0 : r.below(m.size());
      const auto how = r.below(5);
      for (size_t i = 0; i < m.size(); ++i) {
        if (how <= 2 && i == k)
          continue;
        o.set(m[i].first, m[i].second);
      }
      if (how == 3) {
        const auto name = words[r.below(words.size())];
        o.set(name, any(r, nullptr, all));
      }
      if (how == 4 && !m.empty())
        o.set(m[k].first, any(r, &m[k].second, all));
      return o;
    }
    return any(r, &j, all);
  }
  if (j.isObject()) {
    Json o = Json::object();
    for (auto &[k, v] : j.members())
      o.set(k, change(v, target, r, all));
    return o;
  }
  if (j.isArray()) {
    Json a = Json::array();
    for (auto &v : j.items())
      a.push(change(v, target, r, all));
    return a;
  }
  return j;
}
inline Json spoil(Json j, Rng &r, int times) {
  for (; times > 0; --times) {
    std::vector<const Json *> all;
    walk(j, all);
    const Json *t = all[r.below(all.size())];
    j = change(j, t, r, all);
  }
  return j;
}
struct Kind {
  const char *name;
  std::function<void(const Json &, told::Told &)> read;
};
using Files = std::map<std::string, std::vector<Json>>;
// {"files":{name:[examples]},"words":[what a text may turn into]}
inline Files load(const char *text) {
  const Json all = Json::parse(text);
  Files files;
  for (auto &[k, x] : all["files"].members())
    for (auto &y : x.items())
      files[k].push_back(y);
  for (auto &x : all["words"].items())
    words.push_back(x.str());
  return files;
}
// The examples as they are and then 400 less them with one fault each: what was
// read, or what the fault says.
inline int run(const char *name, Files &files, std::span<const Kind> kinds,
               std::span<const uint64_t> expected) {
  int failed = 0, k = 0;
  for (auto &kind : kinds) {
    const auto &base = files[kind.name];
    Rng r{77777 + uint64_t(k)};
    told::Told sum;
    for (int i = 0; i < 400; ++i) {
      const size_t at = size_t(i);
      const Json j =
          at < base.size() ? base[at] : spoil(base[r.below(base.size())], r, 1);
      told::Told t;
      std::string fault;
      try {
        kind.read(j, t);
      } catch (const std::exception &e) {
        t = {};
        fault = e.what();
      }
      sum.n(int64_t(t.h));
      sum(fault);
    }
    if (sum.h != expected[size_t(k)]) {
      std::printf("%s %d: %016llx instead of %016llx\n", kind.name, k,
                  (unsigned long long)sum.h,
                  (unsigned long long)expected[size_t(k)]);
      ++failed;
    }
    ++k;
  }
  std::printf("%s: %d failed\n", name, failed);
  return failed;
}
} // namespace spoilt
