#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/triangle_pairs.h"
#include "engine/gfx/Gfx.h"

namespace nemi::physics {
// Triangle pairs on the GPU (engine/compute/shaders/triangle_pairs.fdg), in vectors of four floats:
// Separate: A[3], B[3] in B's frame and the centre delta give the oriented axis.xyz and the signed separation.w.
// Meet: six start and six end positions (skin in the first w) give the last axis and the impact fraction, 1 for no crossing.
// Bounce: relative velocity and inverse mass, axis, both arms with their inverse inertia, {bounce, friction} give the impulse.
enum class MeshPairKernel { Separate, Meet, Bounce };

inline gfx::ComputeHandle createMeshPairAxes(gfx::Device& dev,MeshPairKernel kernel){
    namespace pairs=compute::triangle_pairs;
    return compute::createPipeline(dev,kernel==MeshPairKernel::Separate?pairs::separate():
        kernel==MeshPairKernel::Meet?pairs::meet():pairs::bounce(),"Mesh pairs");
}
inline bool dispatchMeshPairAxes(gfx::Device& dev,gfx::ComputeHandle pipeline,MeshPairKernel kernel,
        gfx::BufferHandle input,gfx::BufferHandle output,uint32_t count){
    gfx::BufferInfo src{},dst{};
    const uint64_t bytes=kernel==MeshPairKernel::Separate?112:kernel==MeshPairKernel::Meet?192:80;
    if(!pipeline.valid()||!input.valid()||!output.valid()||input==output||!count||
       !dev.bufferInfo(input,src)||!dev.bufferInfo(output,dst)||
       count*bytes>src.logicalBytes||uint64_t(count)*16>dst.logicalBytes||!dev.beginCompute(pipeline))return false;
    dev.setComputeBuffer(0,input);dev.setComputeBuffer(1,output);
    const uint32_t params[]={count,0,0,0};
    dev.setComputeUniforms(params,sizeof params);
    const bool ok=dev.dispatchChecked(count);
    dev.endCompute();return ok;
}
} // namespace nemi::physics
