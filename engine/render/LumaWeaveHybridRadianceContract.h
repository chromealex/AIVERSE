#pragma once
#include <cmath>
#include <cstdint>
namespace aiverse::render::hybrid {
enum class SpatialRadianceSource:uint32_t { Unknown,Environment,Probe,Cache,Surface };
struct SpatialRadianceQuery {
 uint64_t grid{};
 double position[3]{};
 float normal[3]{},outgoing[3]{};
 float roughness{};
 uint64_t geometryRevision{};
};
struct SpatialRadianceSample {
 float radiance[3]{}; // linear HDR outgoing radiance, not receiver BRDF weighted
 float confidence{};
 SpatialRadianceSource source{SpatialRadianceSource::Unknown};
};
class SpatialRadianceProvider {
public:
 virtual ~SpatialRadianceProvider()=default;
 virtual SpatialRadianceSample sample(const SpatialRadianceQuery&)const=0;
};
inline bool validSpatialRadiance(const SpatialRadianceSample& s){
 if(s.source==SpatialRadianceSource::Unknown||!std::isfinite(s.confidence)||s.confidence<=0||s.confidence>1)return false;
 for(float v:s.radiance)if(!std::isfinite(v)||v<0)return false;
 return true;
}
// Premultiplied confidence, receiver BRDF applied later by composite.
inline SpatialRadianceSample resolveSpatialRadiance(const SpatialRadianceQuery& q,const SpatialRadianceProvider* const* providers,uint32_t count){
 if(!providers)return {};
 for(uint32_t i=0;i<count;++i){
  if(!providers[i])continue;
  auto s=providers[i]->sample(q);
  if(validSpatialRadiance(s))return s;
 }
 return {};
}
inline void packSpatialRadiance(const SpatialRadianceSample& s,float (&out)[4]){
 for(int i=0;i<4;++i)out[i]=0;
 if(!validSpatialRadiance(s))return;
 for(int i=0;i<3;++i)out[i]=s.radiance[i]*s.confidence;
 out[3]=s.confidence;
}
}
