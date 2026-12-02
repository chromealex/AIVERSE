#pragma once
#include <string>
namespace aiverse::render::hybrid {
// 0 unresolved, 1 screen hit, 2 SDF approximate hit, 3 SDF clear.
// Low-confidence screen hits remain fallback when SDF is unknown.
inline std::string hybridHitSelectionSource(bool metal){
 return std::string(metal?"#define H4 float4\n":"#define H4 vec4\n")+R"S(
uint hybridSelectHit(H4 screen,H4 spatial,float threshold){
 if(screen.x==1.0&&screen.w>=threshold)return 1u;
 if(spatial.y==1.0)return 2u;
 if(screen.x==1.0&&screen.w>0.0)return 1u;
 if(spatial.y==2.0)return 3u;
 return 0u;
}
#undef H4
)S";
}
}
