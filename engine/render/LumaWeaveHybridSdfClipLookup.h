#pragma once
#include "LumaWeaveHybridSdfClipmap.h"
#include <string>
namespace aiverse::render::hybrid {
struct alignas(16) SdfGpuClipLookupLevel {
 float originVoxel[4]; // regional origin of first brick, voxel size
 uint32_t layout[4]; // side, page offset, brick cells, reserved
};
static_assert(sizeof(SdfGpuClipLookupLevel)==32);
// Host certifies immutable page/slot ownership and expected revisions.
// Return finest valid page covering point; unknown if none.
inline constexpr char sdfClipLookupMath[]=R"S(
bool sdfLookupLevel(vec3 p,vec4 originVoxel,uvec4 layout,uint pageCount,OUT_UINT page,OUT_VEC3 local){
 page=0u;local=vec3(0.0);
 float span=originVoxel.w*float(layout.z);
 if(!(span>0.0)||layout.x<2u||layout.x>64u)return false;
 vec3 q=(p-originVoxel.xyz)/span;
 if(!(q.x>=0.0&&q.y>=0.0&&q.z>=0.0&&q.x<float(layout.x)&&q.y<float(layout.x)&&q.z<float(layout.x)))return false;
 uvec3 b=uvec3(floor(q));
 uint index=(b.z*layout.x+b.y)*layout.x+b.x;
 if(layout.y>=pageCount||index>=pageCount-layout.y)return false;
 page=layout.y+index;
 local=(q-vec3(b))*float(layout.z)+1.0;
 return true;
}
bool sdfLookupPageValid(uvec4 identity,uvec4 metadata,uvec2 revision,uint slots){
 return identity.x<slots&&(identity.y!=0u||identity.z!=0u)&&
 (identity.w==1u||identity.w==5u)&&
 (revision.x!=0u||revision.y!=0u)&&metadata.z==revision.x&&metadata.w==revision.y;
}
)S";
inline std::string sdfClipLookupGLSL(){
 return std::string("#define OUT_UINT out uint\n#define OUT_VEC3 out vec3\n")+sdfClipLookupMath+"\n#undef OUT_UINT\n#undef OUT_VEC3\n";
}
inline std::string sdfClipLookupMetal(){
 return std::string("#define vec3 float3\n#define vec4 float4\n#define uvec2 uint2\n#define uvec3 uint3\n#define uvec4 uint4\n#define OUT_UINT thread uint&\n#define OUT_VEC3 thread float3&\n")+sdfClipLookupMath+"\n#undef OUT_UINT\n#undef OUT_VEC3\n#undef vec3\n#undef vec4\n#undef uvec2\n#undef uvec3\n#undef uvec4\n";
}
}
