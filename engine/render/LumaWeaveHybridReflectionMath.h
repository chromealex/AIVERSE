#pragma once
#include <string>
namespace aiverse::render::hybrid {
inline constexpr char hybridReflectionMath[]=R"S(
bool hybridSampleReflection(vec3 n,vec3 v,float roughness,vec2 xi,OUT_VEC3 ray,OUT_FLOAT pdf){
 ray=vec3(0.0);pdf=0.0;
 float nl=length(n),vl=length(v);
 if(!(nl>0.0&&nl<3.402823e38&&vl>0.0&&vl<3.402823e38&&roughness>=0.0&&roughness<=1.0&&xi.x>=0.0&&xi.x<1.0&&xi.y>=0.0&&xi.y<1.0))return false;
 n/=nl;v/=vl;
 if(dot(n,v)<=0.0)return false;
 float a=max(roughness*roughness,0.001),a2=a*a;
 float phi=6.28318530718*xi.x;
 float c=sqrt((1.0-xi.y)/(1.0+(a2-1.0)*xi.y));
 float s=sqrt(max(0.0,1.0-c*c));
 vec3 axis=abs(n.z)<0.999?vec3(0.0,0.0,1.0):vec3(1.0,0.0,0.0);
 vec3 t=normalize(cross(axis,n)),b=cross(n,t);
 vec3 h=normalize(t*(s*cos(phi))+b*(s*sin(phi))+n*c);
 float vh=dot(v,h),nh=max(dot(n,h),0.0);
 if(vh<=0.0)return false;
 ray=reflect(-v,h);
 if(dot(n,ray)<=0.0)return false;
 float den=(1.0-nh*nh)+nh*nh*a2;
 pdf=a2*nh/(3.14159265359*den*den*4.0*vh);
 return pdf>0.0&&pdf<3.402823e38;
}
)S";
inline std::string hybridReflectionGLSL(){
 return std::string("#define OUT_VEC3 out vec3\n#define OUT_FLOAT out float\n")+hybridReflectionMath+"\n#undef OUT_VEC3\n#undef OUT_FLOAT\n";
}
inline std::string hybridReflectionMetal(){
 return std::string("#define vec2 float2\n#define vec3 float3\n#define OUT_VEC3 thread float3&\n#define OUT_FLOAT thread float&\n")+hybridReflectionMath+"\n#undef OUT_VEC3\n#undef OUT_FLOAT\n#undef vec2\n#undef vec3\n";
}
// GGX NDF sampling, not VNDF. Rejected below-horizon samples contribute zero;
// do not resample without correcting the PDF. View points away from surface.
}
