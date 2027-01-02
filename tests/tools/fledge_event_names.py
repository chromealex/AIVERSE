#!/usr/bin/env python3
"""Check both Script.cpp event lookups against the original Lua event names."""
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
BASE = "f90c9f23ca"
SCRIPT = "engine/game/Script.cpp"
PROBE = """use game/script_event_names
@export(nemi_game_fdg_event_names) fn event_names() -> [str] = script_event_names.by_type()
"""
DRIVER = r"""
#include "nemi_game_fdg.h"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

EVENT_ENUM
namespace before {
BEFORE_CODE
}
namespace after {
AFTER_CODE
}

int main() {
    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();
    const auto* first = after::simEventName(kEvSpawned);
    const auto cold = Clock::now() - start;
    assert(first && std::strcmp(first, "spawned") == 0);
    nemi_game_fdg_thread_end();
    std::vector<std::string> labels;
    std::vector<uint16_t> ids;
    std::vector<const char*> pointers;
    for (int i = 0; i <= 65535; ++i) {
        const auto* old = before::simEventName(i);
        const auto* now = after::simEventName(i);
        if (!old) {
            assert(!now);
            continue;
        }
        assert(now && std::strcmp(old, now) == 0);
        labels.emplace_back(old);
        ids.push_back(i);
        pointers.push_back(now);
        assert(after::simEventType(old) == i && before::simEventType(old) == i);
        const auto nul = std::string(old) + '\0';
        assert(after::simEventType(nul) == -1 && before::simEventType(nul) == -1);
    }
    assert(ids.size() == 109 && first == after::simEventName(kEvSpawned));
    for (const char* unknown : {"", "event", "Damage", "attack_released"})
        assert(after::simEventType(unknown) == -1 && before::simEventType(unknown) == -1);
    // Invalidate all return buffers, including any from a second catalog call.
    (void)nemi_game_fdg_event_names();
    nemi_game_fdg_thread_end();
    for (size_t j = 0; j < ids.size(); ++j) {
        assert(pointers[j] == after::simEventName(ids[j]));
        assert(labels[j] == pointers[j]);
    }

    size_t sink = 0;
    auto measure = [&](auto lookup, const auto& keys, auto use) {
        const auto t = Clock::now();
        for (int rep = 0; rep < 4096; ++rep)
            for (const auto& k : keys) sink += use(lookup(k));
        return std::chrono::duration<double, std::milli>(Clock::now()-t).count();
    };
    double names[2][9], types[2][9];
    for (int i = 0; i < 9; ++i)
        for (int j = 0; j < 2; ++j) {
            const int side = (i+j)%2;
            names[side][i] = measure(side ? after::simEventName : before::simEventName,
                                      ids, [](const char* s) { return s[0]; });
            types[side][i] = measure(side ? after::simEventType : before::simEventType,
                                      labels, [](int id) { return id; });
        }
    for (auto& row : names) std::sort(row, row+9);
    for (auto& row : types) std::sort(row, row+9);
    std::cout << ids.size() << " names, 65536 IDs, cold us "
              << std::chrono::duration<double, std::micro>(cold).count()
              << ", median ms before/after for " << ids.size()*4096
              << " lookups: id " << names[0][4] << "/" << names[1][4]
              << ", name " << types[0][4] << "/" << types[1][4] << '\n';
    return sink == 0;
}
"""


def old(path):
    return subprocess.check_output(["git", "show", f"{BASE}:{path}"], cwd=ROOT, text=True)


def lookups(source):
    start = source.index("// Every simulation event by its Lua name")
    return source[start:source.index("bool protectedCall(", start)]


def main():
    components = old("engine/game/Components.h")
    start = components.index("enum GameEvent : uint16_t")
    enum = components[start:components.index("};", start)+2]
    code = DRIVER.replace("EVENT_ENUM", enum).replace("BEFORE_CODE", lookups(old(SCRIPT)))
    code = code.replace("AFTER_CODE", lookups((ROOT / SCRIPT).read_text()))
    with tempfile.TemporaryDirectory() as folder:
        d = Path(folder)
        game = ROOT / "engine/fledge/game"
        (d / "game").mkdir()
        shutil.copy(game / "script_event_names.fdg", d / "game")
        # Only the event constants are needed. Avoid linking the entire match.
        lines = (game / "components.fdg").read_text().splitlines()
        (d / "game/components.fdg").write_text("".join(
            line + "\n" for line in lines if line.startswith("const EV_")))
        (d / "nemi_game_fdg.fdg").write_text(PROBE)
        (d / "check.cpp").write_text(code)
        env = dict(os.environ, TMPDIR=folder, FLEDGE_CACHE=str(d / "cache"))
        subprocess.run([os.environ.get("FLEDGE", "fledge"), "build", "--release", "--lib",
                        "static", "nemi_game_fdg.fdg", "-o", "libevents.a", "--emit-c",
                        "nemi_game_fdg.c"], cwd=d, env=env, check=True, stdout=subprocess.DEVNULL)
        subprocess.run([os.environ.get("CXX", "c++"), "-std=c++20", "-O3",
                        "check.cpp", "libevents.a", "-o", "check"], cwd=d, env=env, check=True)
        subprocess.run(["./check"], cwd=d, env=env, check=True)


if __name__ == "__main__":
    main()
