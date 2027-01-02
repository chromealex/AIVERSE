#!/usr/bin/env python3
"""Compare a standalone city server's project and file store to CityNet.cpp.

Pass a configured native reference build containing libnemi_engine and
libnemi_fledge. Reuses these libraries without regenerating the engine.
"""
import argparse
import json
import os
from pathlib import Path
import random
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
BASE = "d93f15bf88"
DRIVER = r"""
#include "engine/net/city/CityNet.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <iostream>

namespace nemi::net::city {
NATIVE_CODE
}
using namespace nemi;
using namespace nemi::net::city;
int main() {
    const auto cases = Json::parseFile("cases.json");
    for (const auto& c : cases.items()) {
        auto rules = c["rules"], world = c["world"];
        try {
            prepare(rules, world, int(c.getInt("seats")));
            std::cout << contentId(rules,world) << " " << rules.dump(-1) << " " << world.dump(-1) << "\n";
        } catch (const std::exception& e) { std::cout << "error " << e.what() << "\n"; }
    }
    int64_t tick=1700000000;
    auto clock=[&]{return tick;};
    FileAccounts accounts("cpp.json",clock);
    for (const auto& c : cases.items()) {
        const auto who=c.getStr("who");
        std::cout << accountId(who) << " " << accounts.enter(who).dump(-1) << "\n";
        accounts.save(who,c["account"],tick%3==0);
        ++tick;
    }
    FileAccounts restored("cpp.json",clock);
    for (const auto& [who,account] : restored.known())
        std::cout << who << " " << account.dump(-1) << "\n";
    for (const auto& who : restored.absent(9)) std::cout << who << "\n";
}
"""

FLEDGE = r'''
use fs
use game/city_project as city
use game_data as data
use data_fields as fields

fn main() {
    let cases=data.parse(fs.read("cases.json",0,fs.info("cases.json")?.size)?)?
    for c in cases.items {
        let rules=data.member(c,"rules")
        let world=data.member(c,"world")
        let seats=int(fields.whole_in(c,"seats",0)?)
        if let _=city.prepare(rules,world,seats) {
            print(str(city.content_id(rules,world))+" "+data.write(rules)+" "+data.write(world))
        } else why { print("error "+why) }
    }
    let tick:[long]=[1700000000]
    let accounts=city.open_at("fdg.json",()=>tick[0])?
    for c in cases.items {
        let who=data.text_in(c,"who","")
        print(str(city.account_id(who))+" "+data.write(city.enter(accounts,who)?))
        city.save(accounts,who,data.member(c,"account"),tick[0]%3==0)?
        tick[0]+=1
    }
    let restored=city.open_at("fdg.json",()=>tick[0])?
    for x in city.known(restored) { print(x.player+" "+data.write(x.value)) }
    for who in city.absent(restored,9)? { print(who) }
}
'''


def cases():
    rng = random.Random(1837)
    for i in range(256):
        def coord():
            return rng.randrange(-50000000, 50000000) / 100000

        rules = {"types": {"hero": {}, "tree": {}, "торг": {}}, "commerce": {"accounts": "seats"}}
        if i % 2:
            rules["resources"] = {"gold": {}, "water": {}}
        world = {"size": [40, 35], "players": [{"name": "a"}],
                 "entities": [{"owner": 1, "type": "hero"}],
                 "city": {"junctions": [{"x": coord(), "z": coord()} for _ in range(i % 9)]},
                 "premises": [{"at": [coord(), coord()]} for _ in range(i % 5)]}
        seats = i % 13
        if i == 1:
            del world["players"]
        if i == 2:
            world["entities"][0]["owner"] = 2
        if i == 3:
            world["players"] *= 249
        if i == 4:
            world["premises"] = []
            world["city"]["junctions"] = []
        if i == 5:
            world["city"]["junctions"][0]["x"] = 1e-8
        if i == 6:
            world["entities"][0]["owner"] = 0.999999
        if i == 7:
            world["entities"].append({"owner": 9223372036854775808})
        if i == 8:
            world["city"]["junctions"][0] = {"x": "none"}
            seats = -1
        yield {"rules": rules, "world": world, "seats": seats, "who": "Игрок " + str(i % 31),
               "account": {"career": {"level": i}, "commerce": [i, None, False, "tax\nrate"]}}


def native():
    cpp = subprocess.check_output(["git", "show", f"{BASE}:engine/net/city/CityNet.cpp"],
                                  cwd=ROOT, text=True)
    parts = [cpp[cpp.index("uint64_t contentId("):cpp.index("std::vector<uint8_t> ticket(")],
             cpp[cpp.index("uint64_t accountId("):cpp.index("// ====")],
             cpp[cpp.index("FileAccounts::FileAccounts("):cpp.rindex("}")]]
    return DRIVER.replace("NATIVE_CODE", "\n".join(parts))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    opt = parser.parse_args()
    build = opt.build.resolve()
    cache = (build / "CMakeCache.txt").read_text()
    floating = "NEMI_NUMERIC_MODE:STRING=float" in cache
    mode = "float" if floating else "deterministic"
    arch = subprocess.check_output(["lipo", "-archs", build / "libnemi_engine.a"], text=True).split()
    with tempfile.TemporaryDirectory(dir=build, prefix="city-compare-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d / "modules"))
        (d / "run.cpp").write_text(native())
        (d / "probe.fdg").write_text(FLEDGE)
        inputs = list(cases())
        (d / "cases.json").write_text(json.dumps(inputs, ensure_ascii=False))
        for p in (ROOT / "engine/fledge").iterdir():
            if p.suffix == ".fdg" or p.name in ("game", "fledge.toml", "fledge.lock"):
                (d / p.name).symlink_to(p)
        subprocess.run(["clang++", "-arch", arch[0], "-std=c++20", "-O2",
                        f"-DNEMI_NUMERIC_FLOAT={int(floating)}", "-iquote", ROOT, "run.cpp",
                        "-Wl,-dead_strip", build / "libnemi_engine.a", build / "libnemi_fledge.a",
                        "-o", "native"], cwd=d, env=env, check=True)
        reference = subprocess.check_output(["./native"], cwd=d, env=env)
        cmd = [os.environ.get("FLEDGE", "fledge"), "run"]
        if floating:
            cmd.extend(["--feature", "float"])
        current = subprocess.check_output([*cmd, "probe.fdg"], cwd=d, env=env)
        if reference != current:
            old, new = reference.splitlines(), current.splitlines()
            for i, (a, b) in enumerate(zip(old, new)):
                if a != b:
                    raise SystemExit(f"row {i}: native={a[:300]!r} Fledge={b[:300]!r}")
            raise SystemExit(f"output lengths differ {len(reference)} vs {len(current)}")
        saved = (d / "cpp.json").read_bytes()
        if saved != (d / "fdg.json").read_bytes():
            raise SystemExit("account file differs")
        print(f"{mode}: {len(inputs)} projects, {len(reference.splitlines())} rows, "
              f"{len(saved)} account bytes matched")


if __name__ == "__main__":
    main()
