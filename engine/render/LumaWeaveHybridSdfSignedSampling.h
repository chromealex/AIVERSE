#pragma once
#include "LumaWeaveHybridSdfSignedPublish.h"
namespace aiverse::render::hybrid {
// Shared shader fragment. Caller validates page identity, slot range,
// ghost-inclusive coordinates and buffer bounds before loading words.
inline constexpr char sdfUnifiedSampleMath[]=R"S(
bool sdfDecodeSample(uint word,uint halfIndex,uint flags,float scale,OUT_FLOAT value){
 uint bits=(word>>(16u*halfIndex))&65535u;
 value=0.0;
 if(!(scale>0.0&&scale<3.402823e38))return false;
 if(flags==1u){
  if(bits>32767u)return false;
  value=float(bits)*scale;
 }else if(flags==5u){
  if(bits>32760u&&bits<32776u)return false;
  int q=bits>=32768u?int(bits)-65536:int(bits);
  value=float(q)*scale;
 }else return false;
 return abs(value)<3.402823e38;
}
float sdfTrilinear(float a,float b,float c,float d,float e,float f,float g,float h,vec3 t){
 return mix(mix(mix(a,b,t.x),mix(c,d,t.x),t.y),
            mix(mix(e,f,t.x),mix(g,h,t.x),t.y),t.z);
}
float sdfUnifiedSafeStep(float value,float error,float lipschitz,uint flags){
 if(!(abs(value)<3.402823e38&&error>=0.0&&error<3.402823e38&&lipschitz>0.0&&lipschitz<3.402823e38))return 0.0;
 if(flags==5u)return max(0.0,abs(value)-error)/lipschitz;
 if(flags==1u)return max(0.0,value-error)/lipschitz;
 return 0.0;
}
)S";
inline std::string sdfUnifiedSampleGLSL(){return std::string("#define OUT_FLOAT out float\n")+sdfUnifiedSampleMath+"\n#undef OUT_FLOAT\n";}
inline std::string sdfUnifiedSampleMetal(){return std::string("#define OUT_FLOAT thread float&\n#define vec3 float3\n")+sdfUnifiedSampleMath+"\n#undef OUT_FLOAT\n#undef vec3\n";}
}
