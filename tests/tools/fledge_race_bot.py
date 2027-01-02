#!/usr/bin/env python3
"""Compare RaceBot.h with the standalone game wrapper using a built native library."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ENGINE = ROOT / "engine/fledge"
PROBE = """use game/race_bot as bot
use game/num
use game/vec
fn p(x,y,z:long) -> vec.V3 = vec.V3 { x:num.of(x), y:num.of(y), z:num.of(z) }
fn add(sum,v:u64) -> u64 = unchecked((sum^v)*1099511628211)
@export(sample_race) fn sample(count:int) -> u64 = _run(count)??0
fn _run(count:int) -> u64? {
	let line = bot.make_race_line([p(0,0,0),p(0,4,64),p(48,2,64),p(48,0,0)])?
	let cfg = bot.usual()
	cfg.skill_milli = 925
	cfg.rubber_band_milli = 125
	let prepared = bot.prepare(cfg,line)
	let s = bot.new_race_bot_state()
	let car = bot.RaceBotOpponent { id:7, position:p(0,0,0), velocity:p(0,0,2) }
	let view = bot.RaceBotView { position:p(0,0,0), velocity:p(0,0,0), yaw:num.zero(), place:2, racers:2, opponents:[car] }
	let hint:[long] = [4294967295]
	var sum = num.bits(line.length)
	for i in 0..count {
		view.position = p(i%5-2,0,i%64)
		view.velocity = p(0,0,i%45)
		car.position = p(0,0,i%64+4)
		view.place = 1+i%2
		let out = bot.step_prepared(prepared,s,i+1,view)?
		let far = bot.progress(prepared.line,view.position,hint,i%8)
		let spot = bot.point(prepared.line,far-num.of(i%93))
		sum = add(sum,num.bits(out.input.throttle))
		sum = add(sum,num.bits(out.input.brake))
		sum = add(sum,num.bits(out.input.steer))
		sum = add(sum,num.bits(out.target_.x))
		sum = add(sum,num.bits(out.target_.y))
		sum = add(sum,num.bits(out.target_.z))
		sum = add(sum,num.bits(out.target_speed))
		sum = add(sum,num.bits(s.lane))
		sum = add(sum,num.bits(s.lane_target))
		sum = add(sum,num.bits(far))
		sum = add(sum,num.bits(spot.point.x))
		sum = add(sum,num.bits(spot.point.y))
		sum = add(sum,num.bits(spot.point.z))
		sum = add(sum,num.bits(spot.side.x))
		sum = add(sum,num.bits(spot.side.y))
		sum = add(sum,u64(s.segment))
		sum = add(sum,u64(s.overtaking))
		sum = add(sum,u64(hint[0]))
		sum = add(sum,out.input.handbrake ? 1 : 0)
	}
	return sum
}
"""
DRIVER = r"""
#include "probe.h"
extern "C" const char* nemi_fdg_error(void);
#include "engine/bots/RaceBot.h"
#include <algorithm>
#include <chrono>
#include <iostream>

using namespace nemi;
using namespace nemi::lib::bots;
Vec3 p(int x, int y, int z) { return {Real::fromInt(x),Real::fromInt(y),Real::fromInt(z)}; }
uint64_t sample_native(int count) {
    Vec3 points[] = {p(0,0,0),p(0,4,64),p(48,2,64),p(48,0,0)};
    const auto line = makeRaceLine(points);
    if (!line) return 0;
    RaceBotConfig cfg;
    cfg.skillMilli = 925;
    cfg.rubberBandMilli = 125;
    RaceBotState s;
    RaceBotOpponent car{7,{},p(0,0,2)};
    RaceBotView view{{},{},{},2,2,{&car,1}};
    uint32_t hint = UINT32_MAX;
#ifdef LEGACY_HINT
    // Exercise the old overflow once, then compare valid equivalent C++ inputs.
    static bool checked = false;
    if (!checked) {
        (void)raceLineProgress(*line,view.position,hint,1);
        const char* error = nemi_fdg_error();
        if (!error || std::string(error).find("FDG1017") == std::string::npos) return 0;
        checked = true;
    }
    hint %= line->points.size();
#endif
    uint64_t sum = line->length.bits();
    auto add = [&](uint64_t v) { sum = (sum^v)*1099511628211ull; };
    for (int i = 0; i < count; ++i) {
        view.position = p(i%5-2,0,i%64);
        view.velocity = p(0,0,i%45);
        car.position = p(0,0,i%64+4);
        view.place = 1+i%2;
        const auto out = stepRaceBot(cfg,*line,s,i+1,view);
        if (!out) return 0;
        auto far = raceLineProgress(*line,view.position,hint,i%8);
        if (i==0 && nemi_fdg_error()) return 0;
        const auto [pos,side] = raceLinePoint(*line,far-Real::fromInt(i%93));
        for (auto v : {out->input.throttle,out->input.brake,out->input.steer,out->target.x,out->target.y,
                       out->target.z,out->targetSpeed,s.lane,s.laneTarget,far,pos.x,pos.y,pos.z,side.x,side.y})
            add(v.bits());
        add(s.segment); add(s.overtaking); add(hint); add(out->input.handbrake);
    }
    return sum;
}
int main() {
    constexpr int ticks = 1024;
    const auto expected = sample_native(ticks);
    const auto actual = sample_race(ticks);
    std::cout << std::hex << expected << " / " << actual << std::dec << '\n';
    if (!expected || expected != actual) return 1;
    double results[2][9];
    for (int i=0; i<9; ++i) for (int j=0; j<2; ++j) {
        const int side = (i+j)%2;
        const auto start = std::chrono::steady_clock::now();
        auto sum = side ? sample_race(ticks) : sample_native(ticks);
        results[side][i] = std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        if (sum != expected) return 2;
    }
    for (auto& row : results) std::sort(row,row+9);
    std::cout << "median ms for " << ticks << " steps including progress and point, RaceBot.h "
              << results[0][4] << ", standalone " << results[1][4] << '\n';
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path, help="directory with libnemi_fledge.a")
    parser.add_argument("--legacy-hint", action="store_true", help="expect FDG1017 from a pre-fix libnemi_fledge")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        d = Path(tmp)
        game = d / "game"
        game.mkdir()
        for name in ["cube_sphere", "fog_sight", "map_steps", "map_ways", "match_rules",
                     "planet_sight", "race_driver", "real", "space", "vehicle"]:
            shutil.copy(ENGINE / f"{name}.fdg", d)
        for name in ["num", "vec", "race_bot"]:
            shutil.copy(ENGINE / f"game/{name}.fdg", game)
        # Extract the real ABI record declarations without pulling in the match.
        for name, parts in [("vehicle_controllers", ["struct VehicleInput", "fn new_vehicle_input(", "fn vehicle_nonneg("]),
                            ("race_driver", ["struct RaceDriverRules", "struct RaceTrack"])]:
            source = (ENGINE / f"game/{name}.fdg").read_text()
            lines = ["use game/num"]
            for part in parts:
                start = source.index(part)
                lines.append(source[start:source.index("\n}", start)+2])
            (game / f"{name}.fdg").write_text("\n".join(lines)+"\n")
        (d / "probe.fdg").write_text(PROBE)
        (d / "check.cpp").write_text(DRIVER)
        env = dict(os.environ, TMPDIR=tmp, FLEDGE_CACHE=str(d / "cache"))
        for mode in [0, 1]:
            feature = ["--feature", "float"] if mode else []
            subprocess.run([os.environ.get("FLEDGE", "fledge"), "build", "--release", *feature, "--lib",
                            "static", "probe.fdg", "-o", "libprobe.a", "--emit-c", "probe.c"],
                           cwd=d, env=env, check=True)
            subprocess.run([os.environ.get("CXX", "c++"), "-std=c++20", "-O3", "-ffp-contract=off",
                            *(["-DLEGACY_HINT"] if args.legacy_hint else []), f"-DNEMI_NUMERIC_FLOAT={mode}", "-I", ROOT, "-I", ROOT / "engine",
                            "-I", ROOT / "libraries/include", "check.cpp", "libprobe.a",
                            args.build.resolve() / "libnemi_fledge.a", "-o", "check"],
                           cwd=d, env=env, check=True)
            subprocess.run(["./check"], cwd=d, env=env, check=True)


if __name__ == "__main__":
    main()
