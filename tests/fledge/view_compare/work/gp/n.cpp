#include "side.inc"
static size_t move(Twin&t,const F::SpectraFxEvolutionParams&p,std::vector<uint32_t>&h){std::array<uint32_t,512>q;size_t n=F::spectraFxMoveParticles(t.a,t.v,p,q);h.assign(q.begin(),q.begin()+n);return n;}
static size_t draw(Twin&t,R::float3 e,R::float3 f){return F::spectraFxDrawnParticles(t.a,t.v,e,f,t.order,t.to);}
extern const TSide newSide{births,twin,score,budget,routes,lod,timed};
