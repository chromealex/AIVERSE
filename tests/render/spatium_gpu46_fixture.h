#pragma once
// SPATIUM stage 46 GPU twins (pathfinding completeness): every fixture checks
// the GPU result against the CPU reference named in its header.
#include "spatium_gpu_paths46_fixture.h"

namespace aiverse::spatial::test46 {
inline void runStage46(gfx::Device& d){
    runStage46Paths(d);
}
} // namespace aiverse::spatial::test46
