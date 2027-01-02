// The f32 table of scripts, whose longer functions are Fledge (script_float.fdg), gives the same bits as the C++ before.
// With an argument: times.
#include "by_order.h"
#include "engine/game/ScriptIeee.h"
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <random>
#include <type_traits>

extern "C" {
#include "lauxlib.h"
#include "lua.h"
}

namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t v) { value = (value ^ uint64_t(v)) * 1099511628211ull; }
};
uint32_t bits(float f) { uint32_t b; std::memcpy(&b, &f, 4); return b; }

struct Script {
    lua_State* L = luaL_newstate();
    Script() { nemi::game::script::openIeee(L); lua_getglobal(L, "f32"); }
    ~Script() { lua_close(L); }
    // The numbers that f32.name gives, or an error.
    template <class... A> void call(Digest& out, const char* name, int results, A... a) {
        lua_getfield(L, 1, name);
        (lua_pushinteger(L, lua_Integer(a)), ...);
        finish(out, int(sizeof...(a)), results);
    }
    void finish(Digest& out, int given, int results) {
        if (lua_pcall(L, given, results, 0) != LUA_OK) {
            for (const char* c = lua_tostring(L, -1); *c; ++c) out.add(*c);
            lua_pop(L, 1);
            return;
        }
        for (int i = results; i > 0; --i) out.add(lua_isboolean(L, -i) ? lua_toboolean(L, -i) : int64_t(lua_tointeger(L, -i)));
        lua_pop(L, results);
    }
    void point(float x, float y) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, bits(x)); lua_setfield(L, -2, "x");
        lua_pushinteger(L, bits(y)); lua_setfield(L, -2, "y");
    }
};

// Reference: pre-switch ScriptIeee.cpp, one IEEE operation followed by
// NaN canonicalization. Keep both the Lua result type and every signed bit.
int64_t word(float value) { return std::isnan(value) ? 0x7fc00000 : int64_t(bits(value)); }
int64_t word(double value) { return std::isnan(value) ? INT64_C(0x7ff8000000000000) : std::bit_cast<int64_t>(value); }

template<class Result, class... Args>
bool scalar(lua_State* L, const char* op, Result expected, Args... args) {
    lua_getfield(L, 2, op);
    (lua_pushinteger(L, lua_Integer(args)), ...);
    const int status = lua_pcall(L, int(sizeof...(args)), LUA_MULTRET, 0);
    const bool match = status == LUA_OK && lua_gettop(L) == 3 &&
        (std::is_same_v<Result, bool> ? lua_isboolean(L, 3) && lua_toboolean(L, 3) == expected
                                      : lua_isinteger(L, 3) && lua_tointeger(L, 3) == expected);
    if (!match) {
        std::fprintf(stderr, "%s(", op);
        (std::fprintf(stderr, " %016llx", (unsigned long long)args), ...);
        std::fprintf(stderr, " ): expected %016llx, got %s %016llx\n", (unsigned long long)expected,
                     luaL_typename(L, 3), (unsigned long long)lua_tointeger(L, 3));
    }
    lua_settop(L, 2);
    return match;
}

template<class T, class U>
bool pairOf(lua_State* L, U left, U right) {
    const T a = std::bit_cast<T>(left), b = std::bit_cast<T>(right);
    const auto x = std::bit_cast<int64_t>(uint64_t(left)), y = std::bit_cast<int64_t>(uint64_t(right));
    if (!scalar(L, "add", word(a + b), x, y) || !scalar(L, "sub", word(a - b), x, y) ||
        !scalar(L, "mul", word(a * b), x, y) || !scalar(L, "div", word(a / b), x, y) ||
        !scalar(L, "lt", a < b, x, y) || !scalar(L, "le", a <= b, x, y) ||
        !scalar(L, "eq", a == b, x, y) || !scalar(L, "sqrt", word(std::sqrt(a)), x))
        return false;
    if constexpr (sizeof(T) == 4) return scalar(L, "tof64", word(double(a)), x);
    else return scalar(L, "tof32", word(float(a)), x);
}

template<class T, class U, size_t N>
bool scalars(lua_State* L, const char* table, const U (&special)[N]) {
    lua_getglobal(L, table);
    for (U a : special) for (U b : special) if (!pairOf<T>(L, a, b)) return false;
    const int64_t integers[] = {INT64_MIN, -9007199254740993LL, -16777217, -1, 0, 1, 16777217,
                                16777219, 9007199254740993LL, 9007199254740995LL, INT64_MAX};
    for (int64_t i : integers) if (!scalar(L, "fromint", word(T(i)), i)) return false;
    std::mt19937_64 random{137};
    for (int i = 0; i < 8192; ++i) {
        const U a = U(random()), b = U(random());
        const int64_t integer = std::bit_cast<int64_t>(random());
        if (!pairOf<T>(L, a, b) || !scalar(L, "fromint", word(T(integer)), integer)) return false;
    }
    lua_pop(L, 1);
    return true;
}

// Leave exactly one bad argument so the expected index is independent
// of C++ operand evaluation order. A missing argument is beyond the stack.
bool invalidScalars(lua_State* L, const char* table, bool single) {
    lua_getglobal(L, table);
    for (const char* op : {"add", "eq", "sqrt", "fromint"}) {
        const bool integer = std::strcmp(op, "fromint") == 0;
        const int arity = integer || std::strcmp(op, "sqrt") == 0 ? 1 : 2;
        for (int bad = 1; bad <= arity; ++bad) {
            char expected[128];
            if (integer) std::snprintf(expected, sizeof expected, "%s.fromint: argument 1 is not an integer", table);
            else std::snprintf(expected, sizeof expected, "%s: argument %d is not a %s", table, bad,
                               single ? "binary32 bit pattern (integer 0..0xffffffff)" : "binary64 bit pattern (integer)");
            for (int kind = 0; kind < (single && !integer ? 6 : 4); ++kind) {
                lua_getfield(L, 2, op);
                const int given = kind == 0 ? bad - 1 : arity;
                for (int i = 1; i <= given; ++i) {
                    if (i != bad) lua_pushinteger(L, 0);
                    else if (kind == 1) lua_pushnil(L);
                    else if (kind == 2) lua_pushstring(L, "1");
                    else if (kind == 3) lua_pushnumber(L, 1.0);
                    else lua_pushinteger(L, kind == 4 ? -1 : INT64_C(4294967296));
                }
                if (lua_pcall(L, given, 1, 0) != LUA_ERRRUN || lua_type(L, -1) != LUA_TSTRING ||
                    std::strcmp(lua_tostring(L, -1), expected) != 0) {
                    std::fprintf(stderr, "%s.%s invalid case %d: expected %s\n", table, op, kind, expected);
                    return false;
                }
                lua_pop(L, 1);
            }
        }
    }
    lua_pop(L, 1);
    return true;
}

bool scalarTables(lua_State* L) {
    // Both signs of zero, subnormal and normal boundaries, half ulps, infinities,
    // NaN payloads, and binary64 values on and around a binary32 midpoint.
    const uint32_t single[] = {0, 0x80000000, 1, 0x80000001, 0x007fffff, 0x00800000, 0x33800000,
        0x3f800000, 0xbf800000, 0x3f800001, 0x40000000, 0x7f7fffff, 0x7f800000, 0xff800000, 0x7f800001, 0xffc12345};
    const uint64_t wide[] = {0, 0x8000000000000000ULL, 1, 0x8000000000000001ULL, 0x000fffffffffffffULL,
        0x0010000000000000ULL, 0x3ca0000000000000ULL, 0x3ff0000000000000ULL, 0xbff0000000000000ULL,
        0x3ff0000000000001ULL, 0x3ff000000fffffffULL, 0x3ff0000010000000ULL, 0x3ff0000010000001ULL,
        0x4000000000000000ULL, 0x7fefffffffffffffULL, 0x7ff0000000000000ULL, 0xfff0000000000000ULL,
        0x7ff0000000000001ULL, 0xfff8123456789abcULL};
    return scalars<float>(L, "f32", single) && scalars<double>(L, "f64", wide) &&
           invalidScalars(L, "f32", true) && invalidScalars(L, "f64", false);
}

struct Numbers {
    std::mt19937_64 dice{77};
    uint32_t any() { return uint32_t(dice()); }
    float in(float low, float high) { return low + (high - low) * float(double(dice() >> 11) * 0x1p-53); }
    uint32_t mixed() { // all kinds: of every size, near each other, special ones
        static constexpr uint32_t kSpecial[] = {0, 0x80000000u, 1, 0x80000001u, 0x7f7fffffu, 0x7f800000u, 0xff800000u, 0x7fc00000u, 0x3f800000u, 0xbf800000u, 0x00800000u, 0x3f800001u, 0x33800001u};
        switch (dice() % 5) {
            case 0: return any();
            case 1: return kSpecial[dice() % std::size(kSpecial)];
            case 2: return bits(float(int(dice() % 33) - 16));
            default: return bits(in(-20, 20));
        }
    }
};

// A grid with walls and owners at the top of the stack: three tables from index 2 on.
void field(Script& s, Numbers& n, int size) {
    for (int t = 0; t < 3; ++t) {
        lua_createtable(s.L, size, 1);
        for (int c = 0; c < size; ++c) {
            const bool rare = n.dice() % (t == 0 ? 25 : 40) == 0;
            if (t == 0) lua_pushboolean(s.L, !rare);
            else if (t == 1) { if (rare) lua_pushboolean(s.L, 1); else lua_pushnil(s.L); }
            else lua_pushinteger(s.L, rare ? 3 : 1 + int64_t(n.dice() % 2));
            lua_rawseti(s.L, -2, c);
        }
    }
}
void segment(Script& s, Digest& out, int wide, int high, bool burning, bool second, float x, float y, float u, float v) {
    lua_getfield(s.L, 1, "segment");
    lua_pushvalue(s.L, 2);
    if (burning) lua_pushvalue(s.L, 3); else lua_pushnil(s.L);
    lua_pushvalue(s.L, 4);
    lua_pushinteger(s.L, wide); lua_pushinteger(s.L, high);
    lua_pushinteger(s.L, 1);
    if (second) lua_pushinteger(s.L, 2); else lua_pushnil(s.L);
    s.point(x, y); s.point(u, v);
    s.finish(out, 9, 1);
}

template <class F> double nanos(int64_t count, F&& f) {
    double best = 1e18;
    for (int again = 0; again < 5; ++again) {
        const auto start = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / double(count));
    }
    return best;
}
} // namespace

int main(int argc, char**) {
    Script s;
    Numbers n;
    Digest products, angles, lines;
    if (argc > 1) {
        uint32_t v[1024];
        for (uint32_t& x : v) x = bits(n.in(-20, 20));
        const auto each = [&](const char* name, int results, auto... at) {
            printf("f32.%s: %.0f ns\n", name, nanos(100000, [&] { for (int i = 0; i < 100000; ++i) s.call(products, name, results, v[(i + at) & 1023]...); }));
        };
        each("add", 1, 0, 1);
        each("dot2", 1, 0, 1, 2, 3);
        each("atan2", 1, 0, 1);
        each("sincos", 2, 0);
        field(s, n, 64 * 64);
        printf("f32.segment: %.0f ns\n", nanos(20000, [&] {
            Numbers same;
            for (int i = 0; i < 20000; ++i) {
                const float x = same.in(2, 62), y = same.in(2, 62);
                segment(s, lines, 64, 64, true, true, x, y, x + same.in(-20, 20), y + same.in(-20, 20));
            }
        }));
        return 0;
    }
    if (!scalarTables(s.L)) return 1;
    for (int i = 0; i < 400000; ++i) {
        s.call(products, "dot2", 1, n.mixed(), n.mixed(), n.mixed(), n.mixed());
        // sums near the middle of two floats
        const float a = n.in(1, 2), tiny = 0x1p-24f * float(1 + int(n.dice() % 5) - 2);
        s.call(products, "dot2", 1, bits(a), bits(1.0f), bits(tiny), bits(1.0f + 0x1p-23f * float(int(n.dice() % 3) - 1)));
        s.call(products, "fdot2", 1, n.mixed(), n.mixed(), n.mixed(), n.mixed());
    }
    for (int i = 0; i < 200000; ++i) {
        s.call(angles, "atan2", 1, n.mixed(), n.mixed());
        s.call(angles, "sincos", 2, n.mixed());
        s.call(angles, "sincos", 2, bits(n.in(-7, 7)));
        const uint32_t near = bits(n.in(-9, 9));
        s.call(angles, "atan2", 1, near, near + uint32_t(n.dice() % 5));
    }
    for (int round = 0; round < 40; ++round) {
        const int wide = 3 + int(n.dice() % 40), high = 3 + int(n.dice() % 40);
        field(s, n, wide * high);
        for (int i = 0; i < 2000; ++i) {
            const bool whole = n.dice() % 3 == 0; // lines through corners
            const auto at = [&](int size) { const float v = n.in(-0.5f, float(size) + 0.5f); return whole ? float(int(v)) + 0.5f : v; };
            const float x = at(wide), y = at(high), u = i % 9 == 0 ? x : at(wide), v = i % 7 == 0 ? y : at(high);
            segment(s, lines, wide, high, i % 2 == 0, i % 5 != 0, x, y, u, v);
            const float step = n.in(-3, 3);
            if (whole) segment(s, lines, wide, high, false, true, x, y, x + float(int(step)), y + float(int(step)));
        }
        lua_settop(s.L, 1);
    }
    printf("products %016llx, angles %016llx, lines %016llx\n", (unsigned long long)products.value, (unsigned long long)angles.value, (unsigned long long)lines.value);
    return products.value == 0xec90d752933e6e66 && angles.value == BY_ORDER(0x9e07fc3227ecd8b2, 0x15bb59c9e181fd23) && lines.value == 0xe59b621766409999 ? 0 : 1;   // of the C++ before
}
