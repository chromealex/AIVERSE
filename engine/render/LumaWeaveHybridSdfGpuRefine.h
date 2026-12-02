#pragma once
#include <string>
namespace aiverse::render::hybrid {
// Inputs are conservative signed intervals, including interpolation error.
// Unknown interval uses lo > hi. No unsigned interval may enter refinement.
inline constexpr char sdfGpuRefineMath[]=R"S(
bool sdfRefineValid(vec2 v){
 return v.x<=v.y&&v.x>=-3.402823e38&&v.y<=3.402823e38;
}
int sdfRefineSign(vec2 v){
 if(!sdfRefineValid(v))return 0;
 return v.x>0.0?1:(v.y<0.0?-1:0);
}
bool sdfRefineBracket(vec2 a,vec2 b){
 int x=sdfRefineSign(a),y=sdfRefineSign(b);
 return x!=0&&y==-x;
}
// 0: invalid/uncertain, 1: replace left, 2: replace right.
uint sdfRefineDecision(vec2 a,vec2 b,vec2 midpoint){
 if(!sdfRefineBracket(a,b))return 0u;
 int m=sdfRefineSign(midpoint);
 if(m==0)return 0u;
 return m==sdfRefineSign(a)?1u:2u;
}
bool sdfRefineNormal(vec2 xp,vec2 xm,vec2 yp,vec2 ym,vec2 zp,vec2 zm,
 float relativeError,OUT_VEC3 normal){
 normal=vec3(0.0);
 if(!sdfRefineValid(xp)||!sdfRefineValid(xm)||!sdfRefineValid(yp)||
 !sdfRefineValid(ym)||!sdfRefineValid(zp)||!sdfRefineValid(zm)||
 !(relativeError>=0.0&&relativeError<1.0))return false;
 vec3 lo=vec3(xp.x-xm.y,yp.x-ym.y,zp.x-zm.y);
 vec3 hi=vec3(xp.y-xm.x,yp.y-ym.x,zp.y-zm.x);
 vec3 center=lo*0.5+hi*0.5,err=hi*0.5-lo*0.5;
 float magnitude=length(center),uncertainty=length(err);
 if(!(magnitude>0.0&&magnitude<3.402823e38&&uncertainty<=relativeError*magnitude))return false;
 normal=center/magnitude;return true;
}
)S";
inline std::string sdfGpuRefineGLSL(){
 return std::string("#define OUT_VEC3 out vec3\n")+sdfGpuRefineMath+"\n#undef OUT_VEC3\n";
}
inline std::string sdfGpuRefineMetal(){
 return std::string("#define vec2 float2\n#define vec3 float3\n#define OUT_VEC3 thread float3&\n")+sdfGpuRefineMath+"\n#undef OUT_VEC3\n#undef vec2\n#undef vec3\n";
}
// Equal spacing on all axes. Error bound describes sampled finite differences,
// not analytic derivative. Caller supplies arithmetic error and samples.
}
