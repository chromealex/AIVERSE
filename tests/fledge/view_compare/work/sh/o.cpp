#define OLD
#define WATER "old/GameWater.cpp"
#define SHORE "old/GameShoreView.cpp"
#define SIDE oldSide
#define finalize finalizeNone
#include "engine/render/Model.h"
namespace nemi::render{
void generateTangents(std::vector<ModelVertex>& vs,const std::vector<uint32_t>& ix,uint32_t from,uint32_t count){std::vector<float3>al(vs.size(),float3{0,0,0}),ac(vs.size(),float3{0,0,0});for(uint32_t i=from;i+2<from+count;i+=3){auto&a=vs[ix[i]];auto&b=vs[ix[i+1]];auto&c=vs[ix[i+2]];float3 e1=b.pos-a.pos,e2=c.pos-a.pos;float u1=b.uv.x-a.uv.x,v1=b.uv.y-a.uv.y,u2=c.uv.x-a.uv.x,v2=c.uv.y-a.uv.y,d=u1*v2-u2*v1;if(std::fabs(d)<1e-12f)continue;float k=1/d;float3 t=(e1*v2-e2*v1)*k,s=(e2*u1-e1*u2)*k;for(int j=0;j<3;++j){al[ix[i+j]]+=t;ac[ix[i+j]]+=s;}}
 for(uint32_t i=from;i<from+count;++i){auto&v=vs[ix[i]];float3 n=v.nrm,t=al[ix[i]]-n*dot(n,al[ix[i]]);if(dot(t,t)<1e-12f)t=std::fabs(n.x)<.9f?cross(n,float3{1,0,0}):cross(n,float3{0,1,0});t=normalize(t);v.tangent={t.x,t.y,t.z,dot(cross(n,t),ac[ix[i]])<0?-1.f:1.f};}}
}
#include "side.inc"
