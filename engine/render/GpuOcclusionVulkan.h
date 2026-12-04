#pragma once
namespace aiverse::render::occlusion_vk {
// Only the farthest opaque depth is needed. R32F storage is core Vulkan.
inline constexpr char depth[] = R"GLSL(
layout(local_size_x=8,local_size_y=8) in;
layout(binding=0,r32f) writeonly uniform image2D dst;
layout(binding=4) uniform sampler2D src;
layout(std140,binding=16) uniform Params { uvec4 flags; };
void main(){
    ivec2 p=ivec2(gl_GlobalInvocationID.xy);
    if(any(greaterThanEqual(p,imageSize(dst)))) return;
    ivec2 size=textureSize(src,0);
    int scale=flags.y==0u?1:2;
    float farthest=0.0;
    for(int y=0;y<scale;++y) for(int x=0;x<scale;++x){
        ivec2 q=p*scale+ivec2(x,y);
        if(any(greaterThanEqual(q,size)))continue;
        float z=texelFetch(src,q,0).r;
        farthest=max(farthest,(z>=0.0&&z<=1.0)?z:1.0);
    }
    imageStore(dst,p,vec4(farthest));
}
)GLSL";
inline constexpr char filter[] = R"GLSL(
layout(local_size_x=64) in;
struct Args {uint count,instances,first; int base; uint firstInstance;};
layout(std430,binding=12) readonly buffer Records { vec4 records[]; };
layout(std430,binding=13) readonly buffer Original { Args original[]; };
layout(std430,binding=14) writeonly buffer Early { Args early[]; };
layout(std430,binding=15) buffer Late { Args late[]; };
layout(std140,binding=16) uniform Params { mat4 vp; uint count,levels,stride,recheck; };
layout(binding=4) uniform sampler2D t0;
layout(binding=5) uniform sampler2D t1;
layout(binding=6) uniform sampler2D t2;
layout(binding=7) uniform sampler2D t3;
layout(binding=8) uniform sampler2D t4;
layout(binding=9) uniform sampler2D t5;
layout(binding=10) uniform sampler2D t6;
layout(binding=11) uniform sampler2D t7;
// Static bindings also work without descriptor indexing.
float depthAt(uint level,ivec2 p) {
    switch(level) {
    case 0u:return texelFetch(t0,p,0).r;
    case 1u:return texelFetch(t1,p,0).r;
    case 2u:return texelFetch(t2,p,0).r;
    case 3u:return texelFetch(t3,p,0).r;
    case 4u:return texelFetch(t4,p,0).r;
    case 5u:return texelFetch(t5,p,0).r;
    case 6u:return texelFetch(t6,p,0).r;
    default:return texelFetch(t7,p,0).r;
    }
}
bool hidden(uint r){
    mat4 m=vp*mat4(records[r],records[r+1],records[r+2],records[r+3]);
    vec3 low=records[r+4].xyz,high=records[r+5].xyz;
    if(!all(lessThanEqual(low,high)))return false;
    vec2 lo=vec2(1),hi=vec2(0);
    float nearest=1.0;
    for(int k=0;k<8;++k){
        vec4 q=m*vec4((k&1)!=0?high.x:low.x,(k&2)!=0?high.y:low.y,(k&4)!=0?high.z:low.z,1);
        if(any(isnan(q))||any(isinf(q))||q.w<=1e-5||any(greaterThanEqual(abs(q.xyz),vec3(q.w))))return false;
        // VkShaderCompiler translates clip Z from GL. The Vulkan viewport has positive height.
        vec3 uvz=q.xyz/q.w*0.5+0.5;
        lo=min(lo,uvz.xy); hi=max(hi,uvz.xy); nearest=min(nearest,uvz.z);
    }
    ivec2 size=textureSize(t0,0);
    ivec2 a=max(ivec2(floor(lo*vec2(size)))-1,ivec2(0));
    ivec2 b=min(ivec2(ceil(hi*vec2(size)))+1,size-1);
    uint level=0u;
    while(level+1u<levels&&any(greaterThan(b-a,ivec2(1)))){a>>=1;b>>=1;++level;}
    if(any(greaterThan(b-a,ivec2(3))))return false;
    for(int y=a.y;y<=b.y;++y)for(int x=a.x;x<=b.x;++x)
        if(!(nearest>depthAt(level,ivec2(x,y))+0.0001))return false;
    return true;
}
void main(){
    uint i=gl_GlobalInvocationID.x;
    if(i>=count)return;
    if(recheck!=0u&&late[i].instances==0u)return;
    Args cmd=original[i];
    bool occluded=cmd.instances!=0u&&hidden(i*stride);
    if(recheck==0u){
        early[i]=cmd;
        if(occluded)early[i].instances=0u;
        late[i]=cmd;
        if(!occluded)late[i].instances=0u;
    }else if(occluded)late[i].instances=0u;
}
)GLSL";
}
