#!/usr/bin/env python3
"""Compare the generated script number exports to Script.cpp on an arm64 Mac.

Run after generating the game library. This builds a temporary probe only,
using the configured build volume. Requires the source commit in git history.
"""
import os
from pathlib import Path
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[2]
GENERATED = ROOT / "engine/game/fledge/generated"
BASE = "6f44f4c845"


def original():
    code = subprocess.check_output(
        ["git", "show", f"{BASE}:engine/game/Script.cpp"], cwd=ROOT, text=True)
    start = code.index("std::string fxText(Real v) {")
    fx = code[start:code.index("\n}", start)+2]
    # Keep the byte loop, sign, validation and modulo arithmetic verbatim.
    # Lua provides (s,len,base) and consumes either nil or one lua_Integer.
    start = code.index("if (!s || base < 2", code.index("int sbToNumber("))
    end = code.index("return 1;", code.index("lua_pushinteger(L, neg ?", start))
    parse = code[start:end].replace("lua_pushnil(L); return 1;", "return false;")
    parse = parse.replace("lua_pushinteger(L, ", "out = (")
    if parse.count("return false;") != 2 or parse.count("out = (") != 1:
        raise ValueError("unexpected sbToNumber source")
    return DRIVER.replace("FX_SOURCE", fx).replace("BASE_SOURCE", parse)


DRIVER = r"""
#include "engine/core/Fixed.h"
#include "nemi_game_fdg.h"
#include <algorithm>
#include <bit>
#include <charconv>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>

using namespace nemi;
using lua_Integer = int64_t;
struct Input { std::string text; int32_t base; };

FX_SOURCE

bool oldBase(const Input& x, int64_t& out) {
    const char* s = x.text.data();
    const size_t len = x.text.size();
    lua_Integer base = x.base;
    BASE_SOURCE
    return true;
}

bool newBase(const Input& x, int64_t& out) {
    return nemi_game_fdg_parse_base({reinterpret_cast<uint8_t*>(const_cast<char*>(x.text.data())), int64_t(x.text.size())}, x.base, {&out, 1});
}

std::string newText(Real x) {
    uint8_t bytes[24];
    const int first = nemi_game_fdg_fx_text(q16(x), {bytes, 24});
    if (first < 0 || first >= 24) {
        std::fprintf(stderr, "fx_text start %d for raw %lld\n", first, (long long)q16(x));
        std::exit(1);
    }
    return std::string(reinterpret_cast<const char*>(bytes + first), 24-first);
}

uint64_t sink = 0;
template<class Range, class A, class B>
void measure(const char* label, const Range& items, A before, B after) {
    using Clock = std::chrono::steady_clock;
    auto run = [&](auto fn) {
        uint64_t sum = 0;
        const auto start = Clock::now();
        for (int rep = 0; rep < 4; ++rep)
            for (const auto& item : items) sum += fn(item);
        const auto elapsed = Clock::now() - start;
        sink += sum;
        return std::chrono::duration<double, std::nano>(elapsed).count() / (4*items.size());
    };
    double ns[2][9];
    for (int r = 0; r < 9; ++r)
        for (int j = 0; j < 2; ++j) {
            const int side = (r+j)%2;
            ns[side][r] = side ? run(after) : run(before);
        }
    for (auto& row : ns) std::sort(row, row+9);
    std::printf("%s median ns/call C++ %.3f Fledge %.3f ratio %.3f\n",
                label, ns[0][4], ns[1][4], ns[1][4]/ns[0][4]);
}

int main() {
    std::mt19937_64 random(0x5ca1ab1e);
    size_t formatted = 0, parsed = 0, valid = 0;
    auto checkText = [&](int64_t raw) {
        const auto ref = fxText(fromQ16(raw));
        const auto got = newText(fromQ16(raw));
        if (ref != got) {
            std::fprintf(stderr, "raw=%lld before=[%s] after=[%s]\n",
                         (long long)raw, ref.c_str(), got.c_str());
            std::exit(1);
        }
        ++formatted;
    };
    // Sweep every possible fraction, including carries into the next whole digit.
    for (int64_t i = 0; i < kQ16One; ++i) {
        checkText(i);
        checkText(-i);
        checkText(INT64_MIN+i);
        checkText(INT64_MAX-i);
    }
    std::vector<Real> values;
    for (int i = 0; i < 65536; ++i) {
        const auto n = std::bit_cast<int64_t>(random());
        const int64_t raw = i%3==0 ? n : i%3==1 ? n%100000000 : (n%1000)*kQ16One;
        checkText(raw);
        values.push_back(fromQ16(raw));
    }
    auto checkBase = [&](const Input& x) {
        int64_t ref = 0, got = 0;
        const bool ok = oldBase(x, ref);
        const bool result = newBase(x, got);
        if (ok != result || (ok && ref != got)) {
            std::fprintf(stderr, "base=%d before=%d/%lld after=%d/%lld hex=",
                         x.base, ok, (long long)ref, result, (long long)got);
            for (unsigned char c : x.text) std::fprintf(stderr, "%02x", unsigned(c));
            std::fprintf(stderr, "\n");
            std::exit(1);
        }
        ++parsed;
        valid += ok;
    };
    const std::vector<std::string> cases{
        "", " ", "\t-", "+1", "-0", " -1\t", "1\n", "\r1", "1 0", "0x10", "0b1",
        "12.0", "aAzZ", "9223372036854775807", "-9223372036854775808",
        "18446744073709551615", "18446744073709551616", "-18446744073709551617",
        std::string("1\0f",3), std::string(4096, '1')
    };
    for (int base = -1; base <= 38; ++base) {
        for (const auto& text : cases) checkBase({text,base});
        for (int i = 0; i <= 255; ++i) checkBase({std::string("1")+char(i)+"\t",base});
    }
    checkBase({"1",INT32_MIN});
    checkBase({"1",INT32_MAX});
    std::vector<Input> inputs;
    for (int i = 0; i < 65536; ++i) {
        const int base = 2 + int(random()%35);
        char buffer[80];
        auto end = std::to_chars(buffer, buffer+sizeof buffer, std::bit_cast<int64_t>(random()), base);
        std::string text(buffer, end.ptr);
        if (i%2) for (char& c : text) if (c >= 'a' && c <= 'z') c -= 'a'-'A';
        if (i%3==0) text = "\t " + text + " ";
        if (i%5==0) text += '#';
        inputs.push_back({text,base});
        checkBase(inputs.back());
    }
    std::printf("matched %zu Q16 and %zu explicit-base results (%zu integers)\n", formatted, parsed, valid);
    auto use = [](const std::string& s) { return s.size()+s.front()+s.back(); };
    measure("fxText", values, [&](Real n){return use(fxText(n));}, [&](Real n){return use(newText(n));});
    measure("parseBase", inputs,
            [](const Input& x){int64_t y; return oldBase(x,y) ? uint64_t(y) : 0;},
            [](const Input& x){int64_t y; return newBase(x,y) ? uint64_t(y) : 0;});
    std::printf("sink=%llu\n", (unsigned long long)sink);
    nemi_game_fdg_thread_end();
}
"""


def main():
    source = original()
    header = (GENERATED / "nemi_game_fdg.h").read_text()
    for symbol in ("nemi_game_fdg_fx_text", "nemi_game_fdg_parse_base"):
        if symbol + "(" not in header:
            raise SystemExit(f"Regenerate nemi_game_fdg first, missing {symbol}")
    volume = subprocess.check_output(
        ["bash", "-c", "source tools/env/build_volume.sh && nemi_build_volume"],
        cwd=ROOT, text=True).strip()
    if not volume or not Path(volume).is_dir() or not os.access(volume, os.W_OK):
        raise SystemExit("A writable BUILD_VOLUME is required")
    root = Path(volume).resolve() / "AIVERSE-builds"
    root.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="script-numbers-", dir=root) as folder:
        d = Path(folder)
        (d / "numbers.cpp").write_text(source)
        env = dict(os.environ, TMPDIR=folder, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        flags = ["-Wno-parentheses-equality", "-Wno-pass-failed", "-O3", "-arch", "arm64", "-ffunction-sections", "-fdata-sections"]
        subprocess.run([os.environ.get("CC", "clang"), *flags, "-std=gnu11", "-c",
                        GENERATED / "nemi_game_fdg.c", "-o", "game.o"], cwd=d, env=env, check=True)
        subprocess.run([os.environ.get("CXX", "clang++"), *flags, "-std=c++20", "-iquote", ROOT,
                        "-iquote", GENERATED, "numbers.cpp", "game.o", "-Wl,-dead_strip", "-o", "numbers"],
                       cwd=d, env=env, check=True)
        subprocess.run(["./numbers"], cwd=d, env=env, check=True)


if __name__ == "__main__":
    main()
