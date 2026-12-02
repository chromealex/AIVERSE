#pragma once
#include <string>
#include <cstdint>
namespace aiverse::render::hybrid {
struct alignas(16) GpuSpatialRadianceQuery {
 float position[4]{}; // xyz grid local, w validity
 float normal[4]{}; // xyz grid local, w normal validity
 float outgoing[4]{}; // xyz grid local, w receiver roughness
 uint32_t metadata[4]{}; // source pixel, grid slot, revision low/high
};
static_assert(sizeof(GpuSpatialRadianceQuery)==64);
// Shared helper for GPU providers. Inputs use the same rigid frame as SDF trace.
// Unknown normal is retained as invalid, not fabricated.
inline std::string spatialRadianceQuerySource(bool metal){
 return std::string(metal?
 "#define Q3 float3\n#define Q4 float4\n#define QU4 uint4\n#define QFN static\n":
 "#define Q3 vec3\n#define Q4 vec4\n#define QU4 uvec4\n#define QFN\n")+R"S(
struct SpatialQuery {Q4 position;Q4 normal;Q4 outgoing;QU4 metadata;};
QFN SpatialQuery makeSpatialQuery(Q4 origin,Q4 direction,Q4 trace,Q4 normal,
 Q4 row0,Q4 row1,Q4 row2,float roughness,QU4 metadata){
 SpatialQuery q;
 q.position=Q4(0.0);q.normal=Q4(0.0);q.outgoing=Q4(0.0);q.metadata=metadata;
 if(origin.w<=0.0||direction.w<=0.0||trace.y!=1.0||trace.x<0.0||trace.x>direction.w)return q;
 Q4 p=Q4(origin.xyz,1.0),v=Q4(direction.xyz,0.0);
 Q3 o=Q3(dot(row0,p),dot(row1,p),dot(row2,p));
 Q3 d=Q3(dot(row0,v),dot(row1,v),dot(row2,v));
 if(!(dot(d,d)>1e-8))return q;
 d=normalize(d);
 q.position=Q4(o+d*trace.x,1.0);
 q.normal=normal;
 q.outgoing=Q4(-d,clamp(roughness,0.0,1.0));
 return q;
}
#undef Q3
#undef Q4
#undef QU4
#undef QFN
)S";
}
}
