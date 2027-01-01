#!/usr/bin/env python3
"""Compare the actual Script.cpp wrapper with its pre-port C++ scanner."""
import os
from pathlib import Path
import random
import shutil
import struct
import subprocess
import tempfile

from fledge_legacy_lab import materialize

ROOT = Path(__file__).resolve().parents[2]
SOURCE = "engine/game/Script.cpp"
BASE = "e00e9b4c43"


def scanner(source):
    start = source.index("std::string findFloatLiteral(")
    return source[start:source.index("bool loadChunk(", start)]


def samples():
    with tempfile.TemporaryDirectory() as temp:
        scripts = materialize(Path(temp) / "legacy_lab") / "scripts"
        real = [path.read_bytes() for path in sorted(scripts.rglob("*.lua"))]
    assert real
    real.append((ROOT / "tests/livepatch/twins/income.twin.lua").read_bytes())
    rng = random.Random(818)
    pieces = [b".25", b"0x7P-9", b"2.", b"44..2", b"7e+3", b"0xdead", b"0X.8",
              b"0xfee.1", b"1E", b"9P", b"--[==[1.2\n", b"]==]", b"[[", b"]]",
              b".", b"...", b"\0", b" ", b"\r", b"\n", b"\r\n", b"--comment\n",
              b"'abc\\\n.4'", b"[=[", b"]=]", b"'", b'"', b"\\", b"x1e4", b"_",
              b"=", b"(", b"-", b"+", b"1", b"--", b"[", b"]", b"\xff"]
    cases = [b"", bytes(range(256)), b"--\n" * 4096 + b".125"]
    for _ in range(30000):
        cases.append(b"".join(rng.choices(pieces, k=rng.randrange(1, 25))))
    return real, cases


HARNESS = r"""
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include "scan.h"
namespace before {
OLD_CODE
}
namespace after {
NEW_CODE
}
int main() {
    uint32_t count, n;
    std::cin.read(reinterpret_cast<char*>(&count), 4);
    std::vector<std::string> corpus;
    size_t index = 0, bytes = 0;
    while (std::cin.read(reinterpret_cast<char*>(&n), 4)) {
        std::string s(n, '\0');
        if (!std::cin.read(s.data(), n)) return 2;
        const auto old = before::findFloatLiteral(s);
        if (old != after::findFloatLiteral(s)) {
            std::cerr << "difference at case " << index << '\n';
            return 1;
        }
        if (index++ < count && old.empty()) {
            corpus.push_back(s);
            bytes += n;
        }
    }
    if (bytes == 0) return 3;
    size_t sink = 0;
    const auto measure = [&](auto scan) {
        auto start = std::chrono::steady_clock::now();
        for (size_t j = 0; j < (4u<<20); j += bytes)
            for (const auto& text : corpus) sink += scan(text).size();
        return std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - start).count();
    };
    double timings[2][9];
    for (int i = 0; i < 9; ++i)
        for (int j = 0; j < 2; ++j) {
            int side = (i+j)%2;
            timings[side][i] = measure(side ? after::findFloatLiteral : before::findFloatLiteral);
        }
    for (auto& row : timings) std::sort(row, row+9);
    std::cout << index << " equal, " << corpus.size() << " accepted scripts, median ms C++ "
              << timings[0][4] << ", Fledge " << timings[1][4] << '\n';
    return sink != 0;
}
"""


def main():
    old = subprocess.check_output(["git", "show", f"{BASE}:{SOURCE}"], cwd=ROOT, text=True)
    code = HARNESS.replace("OLD_CODE", scanner(old)).replace("NEW_CODE", scanner((ROOT / SOURCE).read_text()))
    real, cases = samples()
    packet = struct.pack("=I", len(real)) + b"".join(
        struct.pack("=I", len(data)) + data for data in real + cases)
    with tempfile.TemporaryDirectory() as folder:
        d = Path(folder)
        (d / "game").mkdir()
        shutil.copy(ROOT / "engine/fledge/game/lua_tokens.fdg", d / "game")
        (d / "scan.fdg").write_text(
            "use game/lua_tokens\n@export(nemi_game_fdg_float_literal) "
            "fn float_literal(text:str) -> str = lua_tokens.float_literal(text)\n")
        (d / "probe.cpp").write_text(code)
        env = dict(os.environ, TMPDIR=folder, FLEDGE_CACHE=str(d / "cache"))
        subprocess.run([os.environ.get("FLEDGE", "fledge"), "build", "--release", "--lib",
                        "static", "scan.fdg", "-o", "libscan.a", "--emit-c", "scan.c"],
                       cwd=d, env=env, check=True, stdout=subprocess.DEVNULL)
        subprocess.run([os.environ.get("CXX", "c++"), "-std=c++20", "-O3",
                        "probe.cpp", "libscan.a", "-o", "probe"], cwd=d, env=env, check=True)
        subprocess.run(["./probe"], cwd=d, env=env, input=packet, check=True)


if __name__ == "__main__":
    main()
