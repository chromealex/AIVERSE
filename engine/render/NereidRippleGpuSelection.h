// Complete presentation event snapshot and native GLES GPU Top-K.
// This is a float32 experimental counterpart to the CPU double selector.
#pragma once
#include "engine/gfx/Gfx.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>
namespace aiverse::render {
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
inline NereidDeferredRipplePacket resolveDeferredRipplePacket(const NereidRippleSelectionQuery& q){
    NereidDeferredRipplePacket result;
    if(!q.canDefer())return result;
    struct Candidate {double score;size_t index;};
    std::array<Candidate,kRippleSelectionMaxEvents> candidates{};
    size_t count=0;
    const auto& b=q.exactBounds;
    const double cx=(b[0]+b[2])*0.5,cz=(b[1]+b[3])*0.5;
    for(size_t i=0;i<q.source->events.size();++i){
        const auto& e=q.source->events[i];const auto& p=q.source->exact[i];
        if(e.body[0]!=q.row.bodyBudget[0]||e.body[1]!=q.row.bodyBudget[1])continue;
        const double dx=std::max({b[0]-p.x,0.0,p.x-b[2]});
        const double dz=std::max({b[1]-p.z,0.0,p.z-b[3]});
        const double nearest=std::hypot(dx,dz);
        const double farthest=std::hypot(std::max(std::abs(b[0]-p.x),std::abs(b[2]-p.x)),
                                         std::max(std::abs(b[1]-p.z),std::abs(b[3]-p.z)));
        double outer=p.radius+2.5,inner=p.radius-2.5;
        if(e.shape[3]>0.5f){outer/=0.75;inner/=1.35;}
        if(nearest>outer||farthest<inner)continue;
        candidates[count++]={std::abs(std::hypot(p.x-cx,p.z-cz)-p.radius),i};
    }
    const size_t selected=std::min(count,size_t(q.row.bodyBudget[2]));
    std::partial_sort(candidates.begin(),candidates.begin()+selected,candidates.begin()+count,
        [](auto a,auto b){return a.score==b.score?a.index<b.index:a.score<b.score;});
    for(size_t i=0;i<selected;++i){
        const auto& e=q.source->events[candidates[i].index];
        result.rings[i]=e.ring;result.shapes[i]=e.shape;
    }
    return result;
}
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
inline constexpr const char* kNereidRippleSelectionCS=R"(
layout(local_size_x=64,local_size_y=1,local_size_z=1) in;
struct Event { vec4 ring; vec4 shape; uvec4 body; };
struct Query { vec4 bounds; uvec4 bodyBudget; };
layout(std430,binding=12) readonly buffer Events { Event events[]; };
layout(std430,binding=13) readonly buffer Queries { Query queries[]; };
layout(std140,binding=16) uniform Params { uvec4 info; };
layout(rgba16f,binding=0) writeonly uniform highp image2D selectedOut;
void main(){
    uint row=gl_GlobalInvocationID.x;
    if(row>=info.x)return;
    Query q=queries[row];
    uint ids[16];float scores[16];
    for(int k=0;k<16;++k){ids[k]=0u;scores[k]=3.402823e38;}
    uint budget=min(q.bodyBudget.z,16u);
    if(q.bodyBudget.w!=0u && budget>0u){
        vec2 lo=q.bounds.xy,hi=q.bounds.zw,center=(lo+hi)*0.5;
        for(uint i=0u;i<min(info.y,256u);++i){
            Event e=events[i];
            if(any(notEqual(e.body.xy,q.bodyBudget.xy)))continue;
            vec2 p=e.ring.xy;float radius=e.ring.z;
            float outer=radius+2.5,inner=radius-2.5;
            if(e.shape.w>0.5){outer/=0.75;inner/=1.35;}
            vec2 nd=max(max(lo-p,p-hi),vec2(0));
            vec2 fd=max(abs(lo-p),abs(hi-p));
            if(length(nd)>outer||length(fd)<inner)continue;
            float score=abs(length(p-center)-radius);
            // Ascending source index on exact ties. Keep the original
            // order for equal scores, including zero-amplitude events.
            for(uint k=0u;k<budget;++k){
                if(score<scores[k]){
                    for(int j=int(budget)-1;j>int(k);--j){scores[j]=scores[j-1];ids[j]=ids[j-1];}
                    scores[k]=score;ids[k]=i+1u;break;
                }
            }
        }
    }
    // Four texels per query; 0 sentinel, 1..256 exactly representable in half.
    for(uint k=0u;k<4u;++k){
        uint t=row*4u+k,j=k*4u;
        imageStore(selectedOut,ivec2(int(t%256u),int(t/256u)),
            vec4(float(ids[j]),float(ids[j+1u]),float(ids[j+2u]),float(ids[j+3u])));
    }
}
)";
inline bool supportsNereidRippleSelection(gfx::Device& d){
    return d.info().backend==gfx::Backend::GLES3&&d.supportsCompute()&&
        d.supportsGlesComputeResources(2,0)&&d.maxFragmentTextureSlots()>=10&&
        d.supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D);
}
inline gfx::ComputeHandle createNereidRippleSelection(gfx::Device& d){
    if(!supportsNereidRippleSelection(d))return {};
    gfx::ComputeDesc desc{};desc.glsl=kNereidRippleSelectionCS;
    desc.glesPortable=true;desc.glesBufferMask=3;desc.glesRgba16fOutput=true;
    desc.label="NEREID full-source ripple Top-K";return d.createCompute(desc);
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
