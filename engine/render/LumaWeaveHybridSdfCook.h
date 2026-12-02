#pragma once
#include "LumaWeaveHybridSdfFingerprint.h"
#include "LumaWeaveHybridSdfCertificateStore.h"
namespace aiverse::render::hybrid {
struct SdfCookResult {
 SdfBvh tree;
 double sourceError{};
 bool proxyUsed{},cacheHit{},cacheSaved{};
};
// Inputs are immutable surfaces in the final certified coordinate frame.
// Offline/worker only. buildBudget is per tree, not peak process memory.
template<class Digest>
std::optional<SdfCookResult> cookSdfProxy(
 const std::vector<SdfTriangle>& original,const std::vector<SdfTriangle>& proxy,
 const SdfCertificateStore& store,uint64_t algorithmVersion,uint64_t frameConvention,
 uint64_t numericPolicyVersion,double tolerance,double numericError,
 uint64_t buildBudget,uint64_t sampleBudget,uint32_t visits){
 if(!std::isfinite(tolerance)||tolerance<0||!std::isfinite(numericError)||numericError<0)return std::nullopt;
 SdfCookResult out;
 if(!out.tree.build(original,buildBudget))return std::nullopt;
 auto a=fingerprintSdfGeometry<Digest>(original);
 auto b=fingerprintSdfGeometry<Digest>(proxy);
 auto p=fingerprintSdfPolicy<Digest>(algorithmVersion,numericError,frameConvention,numericPolicyVersion);
 if(!a||!b||!p||proxy.empty())return out;
 SdfCertificateKey key{*a,*b,*p};
 SdfBvh candidate;
 if(!candidate.build(proxy,buildBudget))return out;
 auto cached=store.load(key);
 std::optional<SdfSurfaceCertificate> cert;
 if(cached&&cached->certificate.upperBound<=tolerance){
  cert=cached->certificate;out.cacheHit=true;
 }else{
  cert=certifySdfSurface(original,out.tree,proxy,candidate,tolerance,numericError,sampleBudget,visits);
  if(cert)out.cacheSaved=store.save({key,*cert});
 }
 if(cert){out.tree=std::move(candidate);out.sourceError=cert->upperBound;out.proxyUsed=true;}
 return out;
}
}
