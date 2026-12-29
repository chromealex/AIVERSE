#include "side.inc"
static std::vector<float> remaining_;
static size_t move(Twin&t,const F::SpectraFxEvolutionParams&p,std::vector<uint32_t>&h){remaining_.resize(t.a.size());for(uint32_t i=0;i<t.a.size();++i){float r=0;bool hit=F::spectraFxEvolveParticle(t.a[i],t.v[i],p,r);remaining_[i]=r;if(hit&&h.size()<512)h.push_back(i);}return h.size();}
static size_t draw(Twin&t,R::float3 sortEye_,R::float3 sortForward_){auto&cpuVelocity_=t.v;auto&cpuPosition_=t.a;auto&order_=t.order;size_t count_=t.a.size();order_.clear();if(remaining_.size()!=count_)remaining_.assign(count_,0.f);
 for(uint32_t i=0;i<count_;++i){const auto&v=cpuVelocity_[i];const auto&a=cpuPosition_[i];if(v.w>0.0f&&a.w<v.w){remaining_[i]=std::clamp((v.w-a.w)/v.w,0.0f,1.0f);if(remaining_[i]>0.0f)order_.push_back(i);}}
 const float fl=R::length(sortForward_);
 if(fl>1e-6f&&order_.size()>1){const R::float3 f=sortForward_*(1.0f/fl);auto depth=[&](uint32_t i){const auto&a=cpuPosition_[i];return (a.x-sortEye_.x)*f.x+(a.y-sortEye_.y)*f.y+(a.z-sortEye_.z)*f.z;};std::stable_sort(order_.begin(),order_.end(),[&](uint32_t l,uint32_t r){return depth(l)>depth(r);});}
 for(uint32_t k=0;k<order_.size();++k){uint32_t i=order_[k];const auto&a=cpuPosition_[i];t.to[k]={a.x,a.y,a.z,remaining_[i]};}return order_.size();}
extern const TSide oldSide{births,twin,score,budget,routes,lod,timed};
