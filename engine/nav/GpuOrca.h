#pragma once
#include "engine/compute/shaders/generated/orca.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "Orca.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU kernel scaffolding shared with SPATIUM (engine/spatial/GpuComputeKernel.h).
using spatial::GpuKernelBinding;
using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;
namespace gpu_query_detail = spatial::gpu_query_detail;

// GPU twin of ORCA (Orca.h, SPATIUM stage 46): one thread per agent builds the
// half-plane of every listed neighbour with orcaAgentLine and solves RVO2's
// linear program (orcaSolve: lp2, then lp3 when infeasible) in the same Q47.16
// fixed point as the CPU (GpuFixedPoint.h), so the new velocities are
// bit-identical to the simulation's.
// Inputs per agent (4 x uvec4, Fixed raw values as lo/hi words):
//   position (x, y), velocity (x, y), (radius, max speed), preferred velocity.
// Neighbour list per agent: K + 1 uints (count, then index | 0x80000000 for
// reciprocal responsibility 1/2; without the bit the agent takes it all (1),
// as for static or non-reacting obstacles).
// Output per agent: 2 x uvec4: new velocity, (index lp2 failed at, line count, 0, 0).
struct GpuOrcaAgent {std::array<uint32_t,4> position,velocity,radiusSpeed,preferred;};
struct alignas(16) GpuOrcaParams {
    std::array<uint32_t,4> info{};    // agents, K (max neighbours, <= 32), 0, 0
    std::array<uint32_t,4> horizon{}; // invTimeHorizon lo/hi, invDt lo/hi (Fixed raw)
};
inline std::array<uint32_t,2> gpuFixedWords(Real f){return {uint32_t(uint64_t(q16(f))),uint32_t(uint64_t(q16(f))>>32)};}
inline Real gpuFixedFromWords(uint32_t lo,uint32_t hi){return fromQ16(int64_t(uint64_t(lo)|(uint64_t(hi)<<32)));}
inline std::array<uint32_t,4> gpuFixedVec(Vec2 v){const auto x=gpuFixedWords(v.x),y=gpuFixedWords(v.y);return {x[0],x[1],y[0],y[1]};}
inline GpuOrcaAgent packGpuOrcaAgent(Vec2 pos,Vec2 vel,Real radius,Real speed,Vec2 preferred){
    const auto r=gpuFixedWords(radius),s=gpuFixedWords(speed);
    return {gpuFixedVec(pos),gpuFixedVec(vel),{r[0],r[1],s[0],s[1]},gpuFixedVec(preferred)};
}
inline constexpr uint32_t kGpuOrcaMaxNeighbours=32;

struct GpuOrcaBuffers {
    gfx::BufferHandle agents;      // 4 x uvec4 per agent (GpuOrcaAgent)
    gfx::BufferHandle neighbours;  // K + 1 uint per agent
    gfx::BufferHandle lines;       // 4 * K uvec4 per agent (lines + lp3 projection)
    gfx::BufferHandle velocities;  // 2 x uvec4 per agent
};
class GpuOrca {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    // Results read back asynchronously only (OrcaGpuBatch::submit): also WebGPU in the web game.
    static bool residentSupported(const gfx::Device& d){return gpuKernelSupported(d,4,true);}
    bool initialize(gfx::Device& d,bool resident=false){
        if(!(resident?residentSupported(d):supported(d)))return false;
        return set_.initialize(d,{compute::orca::velocities()},"SPATIUM GPU ORCA");
    }
    bool encode(gfx::Device& d,const GpuOrcaBuffers& b,const GpuOrcaParams& p){
        if(!p.info[0]||!p.info[1]||p.info[1]>kGpuOrcaMaxNeighbours||p.info[0]>kMaxGpuQueryEntries)return false;
        if(!gpuBuffersDistinct({b.agents,b.neighbours,b.lines,b.velocities}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,b.agents,size_t(p.info[0])*64)||!bufferFits(d,b.neighbours,size_t(p.info[0])*(p.info[1]+1)*4)||
           !bufferFits(d,b.lines,size_t(p.info[0])*p.info[1]*64)||!bufferFits(d,b.velocities,size_t(p.info[0])*32))return false;
        return set_.encode(d,0,{b.agents,b.neighbours,b.lines,b.velocities},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::nav
