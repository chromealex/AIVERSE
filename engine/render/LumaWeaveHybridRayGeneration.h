#pragma once
namespace aiverse::render::hybrid {
// Shared GLSL/MSL body. MSL caller aliases vec2/3/4, mat4 and defines
// HYBRID_FN as static; GLSL defines HYBRID_FN empty.
// Matrices operate in the same camera-relative coordinate system.
// N is a decoded world normal; xi is a supplied uniform random pair.
inline constexpr char rayGenerationBody[]=R"SHADER(
HYBRID_FN vec3 hybridDirection(vec3 P,vec3 N,vec3 eye,vec3 lightDir,
 float roughness,vec2 xi,uint mode){
 vec3 V=normalize(eye-P);
 if(dot(N,V)<0.0) N=-N;
 if(mode==2u) return normalize(lightDir);
 vec3 T=normalize(cross(abs(N.z)<0.999?vec3(0,0,1):vec3(0,1,0),N));
 vec3 B=cross(N,T);
 float phi=6.28318530718*xi.x;
 float r=sqrt(clamp(xi.y,0.0,1.0));
 vec3 H=normalize(T*(r*cos(phi))+B*(r*sin(phi))+N*sqrt(max(0.0,1.0-r*r)));
 if(mode==1u) return H;
 vec3 R=reflect(-V,N);
 vec3 D=normalize(mix(R,H,clamp(roughness*roughness,0.0,1.0)));
 return dot(D,N)>0.0?D:R;
}
HYBRID_FN vec4 hybridProject(vec3 P,mat4 vp,vec2 extent,bool zeroToOne,bool flipY,bool reversedZ){
 vec4 h=vp*vec4(P,1.0);
 if(h.w<=1e-6) return vec4(0.0);
 vec3 q=h.xyz/h.w;
 vec2 uv=q.xy*0.5+vec2(0.5);
 if(flipY) uv.y=1.0-uv.y;
 float z=zeroToOne?q.z:q.z*0.5+0.5;
 if(reversedZ) z=1.0-z;
 return vec4(uv*extent,z,1.0);
}
HYBRID_FN vec4 hybridUnproject(vec2 pixel,float deviceZ,mat4 invVP,vec2 extent,bool zeroToOne,bool flipY){
 vec2 uv=pixel/extent;
 if(flipY) uv.y=1.0-uv.y;
 vec4 h=invVP*vec4(uv*2.0-vec2(1.0),zeroToOne?deviceZ:deviceZ*2.0-1.0,1.0);
 if(abs(h.w)<=1e-6) return vec4(0.0);
 return vec4(h.xyz/h.w,1.0);
}
)SHADER";
enum class RayMode : unsigned { Reflection=0, Indirect=1, ContactShadow=2 };
}
