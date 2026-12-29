#pragma once
// Walk start override (--start, web ?start=): parsed apart from Bench.h so a unit test can reach it. The rules are in
// engine/fledge/bench_walk.fdg. What is wrong comes as std::runtime_error.
#include "engine/fledge/BenchRules.h"
#include <string>
#include <vector>

namespace nemi::bench {
// "x,y,z[,yawDegrees[,pitchDegrees]]" (--start, web ?start=): 3 to 5 finite numbers.
inline std::vector<double> parseWalkStart(const std::string& text) { return fledge::benchStart(text); }
// Named regression pose (recipe walk.poses {"name": [x,y,z,yaw,pitch]}; --start name, web ?start=name):
// a letter or '_' first, then letters, digits, '_' or '-'. Numbers are never names.
inline bool isWalkPoseName(const std::string& text) { return fledge::benchPoseName(text); }
using WalkPoses=fledge::BenchPoses;
// --start value -> x,y,z[,yaw[,pitch]]: a pose name from walk.poses or the numbers themselves.
inline std::vector<double> resolveWalkStart(const std::string& text, const WalkPoses& poses) { return fledge::benchStart(text, poses); }
}  // namespace nemi::bench
