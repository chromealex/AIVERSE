#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/scene_draws.h"
#include "../gfx/metal/MetalOrderedRuns.h"
#include <vector>

namespace nemi::render {

// Both Hi-Z partitions keep their original sparse arguments for fallback.
// Ordered ICB commands and dense Inst rows occupy disjoint unused tails.
// The early buffer also retains the source rows for the second pass.
struct GpuLodRuns {
    static constexpr size_t capacity=65536u*20u;
    static constexpr uint32_t firstSlot(uint32_t count){return (count+3u)&~3u;}
    static constexpr size_t instanceOffset(uint32_t count,uint32_t n){
        return ((size_t(firstSlot(count))+n)*20+15)&~size_t(15);
    }
    static constexpr size_t sourceOffset(uint32_t n){return capacity-size_t(n)*144;}
    static bool fits(uint32_t count,uint32_t n){
        return count && n && n<=65536 && count<=65536 && instanceOffset(count,n)+size_t(n)*288<=capacity;
    }
    struct Page {
        uint32_t begin=0,end=0,first=0,slots=0,logical=0;
    };
    std::vector<uint32_t> items;
    std::vector<Page> pages;
    gfx::ComputeHandle pipeline{};
    uint32_t slots=0,early=0,late=0;
    uint32_t rowsPerLane=1;
    bool submitted=false;
    void reset(){items.clear();pages.clear();slots=early=late=0;submitted=false;}

    static bool pack(gfx::Device& d,gfx::ComputeHandle& pipeline,gfx::BufferHandle args,
                     gfx::BufferHandle source,uint32_t sparseCount,uint32_t slotCount,uint32_t width=1) {
        if(d.info().backend!=gfx::Backend::Metal || !args.valid() || !source.valid() ||
           (width!=1 && width!=4) || !fits(sparseCount,slotCount))return false;
        if(!pipeline.valid())pipeline=compute::createPipeline(d,compute::scene_draws::runs(),"GPU LOD ordered instance runs");
        if(!pipeline.valid() || !d.beginCompute(pipeline))return false;
        d.setComputeBuffer(0,args);d.setComputeBuffer(1,source);
        const uint32_t params[]={sparseCount,slotCount,firstSlot(sparseCount),
            uint32_t(instanceOffset(sparseCount,slotCount)/4),uint32_t(sourceOffset(slotCount)/4),width,0,0};
        d.setComputeUniforms(params,sizeof params);
        const bool dispatched=d.dispatchChecked((slotCount+width-1)/width);
        d.endCompute();
        return dispatched;
    }
};
}
