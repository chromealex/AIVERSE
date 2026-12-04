#pragma once

namespace aiverse::render {

// Match GpuPrimitiveDrawRecord (176 bytes), DrawIndexedIndirectCommand
// (20 bytes) and GpuCompactedDrawRecord (24 bytes) in std430. Vulkan's
// camera matrix is GL-style, before the vertex translator remaps clip Z.
inline constexpr char kGpuSceneDrawVulkan[] = R"GLSL(#version 450
layout(local_size_x=64) in;
struct Args {
    uint indexCount, instanceCount, firstIndex;
    int baseVertex;
    uint firstInstance;
};
struct LodLevel { uint firstIndex, indexCount; float maxPixels; };
struct Record {
    mat4 world;
    vec4 lo, hi;
    Args draw;
    uint enabled, lodFirst, lodCount;
    Args alternate;
    float maxPixels, error;
    uint lodEnabled;
    float fadeWidth;
    uint part;
    float scale, shadowPixels;
};
struct Dense { Args args; uint source; };
layout(std430,set=0,binding=0) readonly buffer Records { Record records[]; };
layout(std430,set=0,binding=1) writeonly buffer Commands { Args commands[]; };
layout(std430,set=0,binding=2) writeonly buffer Compacted { Dense dense[]; };
layout(std430,set=0,binding=3) buffer Visible { uint visible; LodLevel levels[]; };
layout(push_constant) uniform Params {
    mat4 viewProjection;
    uint count, compactEnabled, pad0, pad1;
    uint width, height, unused0, unused1;
} params;

bool finiteScalar(float x) { return !isnan(x) && !isinf(x); }
void main() {
    uint idx=gl_GlobalInvocationID.x;
    if (idx>=params.count) return;
    Record r=records[idx];
    Args args=r.draw;
    if (r.enabled==0u || args.indexCount==0u) {
        args.instanceCount=0u;
        commands[idx]=args;
        return;
    }
    mat4 clip=params.viewProjection*r.world;
    uint outside=63u;
    float minW=1.0e30, maxX=0.0, maxY=0.0;
    bool safe=true;
    for (uint i=0u;i<8u;++i) {
        vec3 p=vec3((i&1u)!=0u?r.hi.x:r.lo.x,(i&2u)!=0u?r.hi.y:r.lo.y,(i&4u)!=0u?r.hi.z:r.lo.z);
        vec4 v=clip*vec4(p,1.0);
        uint mask=0u;
        if (v.x < -v.w) mask|=1u;
        if (v.x >  v.w) mask|=2u;
        if (v.y < -v.w) mask|=4u;
        if (v.y >  v.w) mask|=8u;
        if (v.z < -v.w) mask|=16u;
        if (v.z >  v.w) mask|=32u;
        outside&=mask;
        if (r.lodEnabled!=0u) {
            if (any(isnan(v)) || any(isinf(v)) || v.w<=0.0 || v.z < -v.w) safe=false;
            minW=min(minW,v.w);
            maxX=max(maxX,abs(v.x));
            maxY=max(maxY,abs(v.y));
        }
    }
    float selected=uintBitsToFloat(0x7f800000u);
    if (r.lodEnabled!=0u && params.width!=0u && params.height!=0u &&
        r.maxPixels>0.0 && outside==0u && safe) {
        float xNorm=length(vec3(clip[0].x,clip[1].x,clip[2].x));
        float yNorm=length(vec3(clip[0].y,clip[1].y,clip[2].y));
        float wNorm=length(vec3(clip[0].w,clip[1].w,clip[2].w));
        float delta=wNorm*r.error;
        if (minW>delta) {
            float pixels=0.5*max(float(params.width)*r.error*(xNorm*minW+maxX*wNorm),
                                 float(params.height)*r.error*(yNorm*minW+maxY*wNorm))
                                 /(minW*(minW-delta));
            if (finiteScalar(pixels) && finiteScalar(r.scale) && r.scale>0.0 && finiteScalar(r.shadowPixels))
                selected=max(pixels*r.scale,r.shadowPixels);
        }
    }
    // Midpoints partition the chain into adjacent pairs, matching
    // selectModelLod even when neighboring fade intervals overlap.
    float upperCap=uintBitsToFloat(0x7f800000u), lowerCap=0.0;
    if (r.lodEnabled!=0u && r.lodCount!=0u) {
        uint lo=0u, hi=r.lodCount-1u;
        while (lo<hi) {
            uint mid=lo+(hi-lo)/2u;
            uint j=r.lodFirst+mid;
            float boundary=(levels[j].maxPixels+levels[j+1u].maxPixels)*0.5;
            if (selected<boundary) lo=mid+1u;
            else hi=mid;
        }
        uint i=r.lodFirst+lo;
        LodLevel coarse=levels[i];
        r.maxPixels=coarse.maxPixels;
        r.alternate=args;
        r.alternate.firstIndex=coarse.firstIndex;
        r.alternate.indexCount=coarse.indexCount;
        if (lo!=0u) {
            LodLevel fine=levels[i-1u];
            args.firstIndex=fine.firstIndex;
            args.indexCount=fine.indexCount;
            upperCap=(fine.maxPixels+coarse.maxPixels)*0.5;
        }
        if (lo+1u<r.lodCount)
            lowerCap=(levels[i+1u].maxPixels+coarse.maxPixels)*0.5;
    }
    if (r.lodEnabled!=0u && r.part!=0u) {
        float width=clamp(r.fadeWidth,0.0,0.49);
        float upper=min(upperCap,r.maxPixels*(1.0+width)), lower=max(lowerCap,r.maxPixels*(1.0-width));
        float progress=selected<r.maxPixels ? 1.0 : 0.0;
        if (finiteScalar(selected) && finiteScalar(upper) && upper>lower)
            progress=clamp((upper-selected)/(upper-lower),0.0,1.0);
        uint coverage=uint(clamp(ceil(progress*16.0-0.5),0.0,16.0));
        bool farPart=r.part==2u;
        if (farPart) args=r.alternate;
        if (farPart ? coverage==0u : coverage==16u) args.instanceCount=0u;
        args.firstInstance=r.draw.firstInstance+(farPart ? 18u : 1u)+coverage;
    } else if (r.lodEnabled!=0u && selected<r.maxPixels) {
        args=r.alternate;
    }
    if (outside!=0u) args.instanceCount=0u;
    commands[idx]=args;
    if (params.compactEnabled!=0u && args.instanceCount!=0u) {
        uint pos=atomicAdd(visible,1u);
        dense[pos].args=args;
        dense[pos].source=idx;
    }
}
)GLSL";

} // namespace aiverse::render
