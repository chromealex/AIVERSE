#pragma once
// The step around others of the game (ORCA) on a GPU against the CPU. The other kernels of navigation run here from the
// tests in tests/fledge/kernels (recorded_kernels.h).
#include "nav_gpu_orca_fixture.h"

namespace nemi::nav::test {
inline int run(gfx::Device& d){
    try{runOrca(d);return 0;}catch(const std::exception& e){std::cerr<<"NAV GPU FAIL (runOrca): "<<e.what()<<'\n';return 1;}
}
} // namespace nemi::nav::test
