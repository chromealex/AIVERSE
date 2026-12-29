#pragma once
#include <string>
#include <vector>
#include <cstdint>
struct BIn{float rate,way;uint32_t burst;float life,speed,spread;uint32_t seed,most;int shape;float radius;int steps;float dt[12],p[12][3],d[3],share[12];};
struct TIn{int n;std::vector<float>a,v;float dt,keep,pull[3];bool ground;float h,bounce,slide;float eye[3],fwd[3];int steps;};
struct SIn{float c[5];float view[12],zoom;int w,h;float at[3],size,own;};
struct GIn{float c[5];std::vector<float>ms,dt;};
struct TSide{std::string(*births)(const BIn&);std::string(*twin)(const TIn&);std::string(*score)(const SIn&);std::string(*budget)(const GIn&);std::string(*routes)(const std::string&,bool);std::string(*lod)(const float*,bool);void(*timed)(int,int,const std::string&);};
extern const TSide oldSide,newSide;
