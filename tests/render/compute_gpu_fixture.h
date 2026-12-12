#pragma once
#include "compute_gpu_noise_fixture.h"
#include "compute_gpu_grid_fixture.h"
#include "compute_gpu_bc_fixture.h"
#include "compute_gpu_gen_fixture.h"

// GPU twins of engine/library compute algorithms outside SPATIUM and NAV.
// Each fixture compares bit for bit with the CPU reference.
namespace aiverse::computegpu::test {
inline int run(gfx::Device& d){
    try{
        runNoise(d);
        runGridFields(d);
        runBc(d);
        runGen(d);
    }catch(const std::exception& e){
        std::cout<<"COMPUTE GPU FAIL: "<<e.what()<<'\n';
        return 1;
    }
    std::cout<<"COMPUTE GPU twins PASS\n";
    return 0;
}
} // namespace aiverse::computegpu::test
