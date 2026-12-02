#pragma once
#include <string>
namespace aiverse::render::hybrid {
// Tile layout: interior resolution, padded stride, columns, probe count.
// Explicit bilinear reads preserve confidence and avoid neighboring tiles.
inline std::string ddgiAtlasSamplingSource(bool metal){
 return std::string(metal?R"S(
#define A2 float2
#define A4 float4
#define AU2 uint2
#define AU4 uint4
#define AF static
#define ATLAS_ARG texture2d<float,access::read> atlas,
#define FETCH(p) atlas.read(p)
)S":R"S(
#define A2 vec2
#define A4 vec4
#define AU2 uvec2
#define AU4 uvec4
#define AF
#define ATLAS_ARG sampler2D atlas,
#define FETCH(p) texelFetch(atlas,ivec2(p),0)
)S")+R"S(
AF A4 ddgiAtlasSample(ATLAS_ARG AU4 tile,uint probe,A2 uv){
 if(probe>=tile.w)return A4(0.0);
 A2 f=clamp(uv,A2(0.0),A2(1.0))*float(tile.x)+A2(0.5);
 AU2 p=AU2(floor(f));A2 t=f-A2(p);
 AU2 base=AU2(probe%tile.z,probe/tile.z)*tile.y;
 A4 a=FETCH(base+p),b=FETCH(base+p+AU2(1u,0u));
 A4 c=FETCH(base+p+AU2(0u,1u)),d=FETCH(base+p+AU2(1u,1u));
 a.xyz*=a.w;b.xyz*=b.w;c.xyz*=c.w;d.xyz*=d.w;
 A4 v=mix(mix(a,b,t.x),mix(c,d,t.x),t.y);
 if(v.w<=1e-6)return A4(0.0);
 return A4(v.xyz/v.w,v.w);
}
// Fine-to-coarse blend; fineEdge is smooth spatial containment weight.
AF A4 ddgiBlendCascades(A4 fine,A4 coarse,float fineEdge){
 float a=clamp(fineEdge,0.0,1.0)*clamp(fine.w,0.0,1.0);
 float b=(1.0-a)*clamp(coarse.w,0.0,1.0);
 if(a+b<=1e-6)return A4(0.0);
 return A4((fine.xyz*a+coarse.xyz*b)/(a+b),clamp(a+b,0.0,1.0));
}
#undef A2
#undef A4
#undef AU2
#undef AU4
#undef AF
#undef ATLAS_ARG
#undef FETCH
)S";
}
}
