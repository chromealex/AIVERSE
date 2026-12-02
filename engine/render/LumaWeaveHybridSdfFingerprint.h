#pragma once
#include "LumaWeaveHybridSdfCertificateCache.h"
namespace aiverse::render::hybrid {
// Digest implements update(const uint8_t*,size_t) and finish() returning
// array<uint8_t,32>. Use a trusted SHA-256 implementation in the cook owner.
template<class Digest> void sdfDigestU64(Digest& d,uint64_t v){
 uint8_t b[8];for(unsigned i=0;i<8;++i)b[i]=uint8_t(v>>(8*i));d.update(b,8);
}
template<class Digest> bool sdfDigestDouble(Digest& d,double v){
 static_assert(sizeof(double)==8&&std::numeric_limits<double>::is_iec559);
 if(!std::isfinite(v))return false;
 if(v==0)v=0.0;
 uint64_t bits;std::memcpy(&bits,&v,8);sdfDigestU64(d,bits);return true;
}
template<class Digest>
std::optional<std::array<uint8_t,32>> fingerprintSdfGeometry(const std::vector<SdfTriangle>& triangles){
 Digest d;const uint8_t domain[]={'S','D','F','G',1};d.update(domain,sizeof(domain));
 sdfDigestU64(d,triangles.size());
 for(const auto& t:triangles)for(auto p:{t.a,t.b,t.c})
  if(!sdfDigestDouble(d,p.x)||!sdfDigestDouble(d,p.y)||!sdfDigestDouble(d,p.z))return std::nullopt;
 return d.finish();
}
template<class Digest>
std::optional<std::array<uint8_t,32>> fingerprintSdfPolicy(
 uint64_t algorithmVersion,double numericError,uint64_t frameConvention,
 uint64_t numericPolicyVersion){
 if(!algorithmVersion||!frameConvention||!numericPolicyVersion||numericError<0)return std::nullopt;
 Digest d;const uint8_t domain[]={'S','D','F','P',1};d.update(domain,sizeof(domain));
 sdfDigestU64(d,algorithmVersion);sdfDigestU64(d,frameConvention);sdfDigestU64(d,numericPolicyVersion);
 if(!sdfDigestDouble(d,numericError))return std::nullopt;
 return d.finish();
}
}
