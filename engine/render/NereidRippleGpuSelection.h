// Complete presentation event snapshot and native GLES GPU Top-K.
// This is a float32 experimental counterpart to the CPU double selector.
#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ripples.h"
#include "engine/gfx/Gfx.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>
namespace nemi::render {
inline constexpr uint32_t kRippleSelectionMaxEvents=256,kRippleSelectionMaxDraws=4096;
inline constexpr uint32_t kRippleSelectionWidth=256,kRippleSelectionRows=64;
struct alignas(16) NereidRippleSelectionEvent {
    std::array<float,4> ring{},shape{};
    std::array<uint32_t,4> body{}; // low/high 32 bits of generation-safe id
};
struct alignas(16) NereidRippleSelectionRow {
    std::array<float,4> bounds{}; // minX,minZ,maxX,maxZ, origin-relative
    std::array<uint32_t,4> bodyBudget{}; // body low/high, K, valid
};
static_assert(sizeof(NereidRippleSelectionEvent)==48&&sizeof(NereidRippleSelectionRow)==32);
inline std::array<uint32_t,2> rippleSelectionBody(uint64_t body){
    return {uint32_t(body),uint32_t(body>>32)};
}
struct NereidRippleExactEvent {
    double x=0,z=0,radius=0;
};
struct NereidRippleSelectionSource {
    std::vector<NereidRippleSelectionEvent> events;
    // CPU fallback keeps original world coordinates and double radius,
    // alongside the exact already-packed GPU payload. Never borrow ECS.
    std::vector<NereidRippleExactEvent> exact;
};
struct NereidDeferredRipplePacket {
    std::array<std::array<float,4>,16> rings{},shapes{};
};
struct NereidRippleSelectionQuery {
    std::shared_ptr<const NereidRippleSelectionSource> source;
    NereidRippleSelectionRow row{};
    std::array<double,4> exactBounds{}; // minX,minZ,maxX,maxZ, absolute world
    bool deferred=false;
    bool valid()const{
        if(!source||source->events.empty()||source->events.size()>kRippleSelectionMaxEvents||
           !row.bodyBudget[3]||!row.bodyBudget[2]||row.bodyBudget[2]>16)return false;
        const auto& b=row.bounds;
        for(float v:b)if(!std::isfinite(v)||std::abs(v)>16384.f)return false;
        return b[0]<=b[2]&&b[1]<=b[3]&&(row.bodyBudget[0]||row.bodyBudget[1]);
    }
    bool canDefer()const{
        if(!valid()||source->exact.size()!=source->events.size())return false;
        for(double v:exactBounds)if(!std::isfinite(v))return false;
        return exactBounds[0]<=exactBounds[2]&&exactBounds[1]<=exactBounds[3];
    }
};
// The choice of the kernel on the CPU with the exact places: engine/fledge/ripples.fdg, Ripples.cpp.
NereidDeferredRipplePacket resolveDeferredRipplePacket(const NereidRippleSelectionQuery& q);
inline bool validRippleSelectionSource(const NereidRippleSelectionSource& s){
    if(s.events.empty()||s.events.size()>kRippleSelectionMaxEvents)return false;
    for(const auto& e:s.events){
        for(float v:e.ring)if(!std::isfinite(v))return false;
        for(float v:e.shape)if(!std::isfinite(v))return false;
        if(std::abs(e.ring[0])>16384.f||std::abs(e.ring[1])>16384.f||
           e.ring[2]<0.f||e.ring[2]>1000.f||(!e.body[0]&&!e.body[1]))return false;
    }
    return true;
}
inline bool supportsNereidRippleSelection(gfx::Device& d){
    return d.info().backend==gfx::Backend::GLES3&&d.supportsCompute()&&
        d.supportsGlesComputeResources(2,0)&&d.maxFragmentTextureSlots()>=10&&
        d.supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D);
}
inline gfx::ComputeHandle createNereidRippleSelection(gfx::Device& d){
    if(!supportsNereidRippleSelection(d))return {};
    return compute::createPortablePicturePipeline(d,compute::ripples::nearest(),"NEREID full-source ripple Top-K");
}
inline bool dispatchNereidRippleSelection(gfx::Device& d,gfx::ComputeHandle kernel,
        gfx::BufferHandle events,gfx::BufferHandle rows,gfx::TextureHandle output,
        uint32_t rowCount,uint32_t eventCount){
    if(!kernel.valid()||!events.valid()||!rows.valid()||events==rows||!output.valid()||
       !rowCount||rowCount>kRippleSelectionMaxDraws||!eventCount||eventCount>kRippleSelectionMaxEvents||
       !d.gpuHealthy()||!d.beginCompute(kernel))return false;
    const std::array<uint32_t,4> params{rowCount,eventCount,0,0};
    d.setComputeBuffer(0,events);d.setComputeBuffer(1,rows);
    d.setComputeUniforms(params.data(),sizeof(params));
    const bool encoded=d.bindComputeStorageTexture(0,output)&&d.dispatchChecked(rowCount);
    d.endCompute();return encoded&&d.gpuHealthy();
}
}
