#pragma once
#include "LumaWeaveHybridNativeQuery.h"
#include <cmath>
namespace aiverse::render::hybrid {
enum class HybridNativeMaterialDecision {Unknown,Opaque,AlphaAccepted,AlphaRejected,Transmissive};
struct HybridNativeCertificate {
 bool snapshotMatches=false;
 bool opaqueGeometryOnly=false;
 bool completeCoverage=false;
 bool nearestMaterialAware=false;
};
struct HybridNativeVisibility {
 bool known=false,occluded=false,nearest=false,needsMaterialTraversal=false;
 float distance=0;
};
template<class Classify>
HybridNativeVisibility certifyHybridNativeHit(const HybridNativeHit& hit,float maxDistance,
 const HybridNativeCertificate& cert,Classify classify){
 HybridNativeVisibility out{};
 if(!cert.snapshotMatches||!std::isfinite(maxDistance)||maxDistance<=0)return out;
 if(hit.status[0]==2){
  out.known=cert.completeCoverage&&(cert.opaqueGeometryOnly||cert.nearestMaterialAware);
  return out;
 }
 if(hit.status[0]!=1)return out;
 float t=hit.distanceBary[0],u=hit.distanceBary[1],v=hit.distanceBary[2];
 if(!std::isfinite(t)||!std::isfinite(u)||!std::isfinite(v)||t<0||t>maxDistance||u<0||v<0||u+v>1.00001f)return out;
 auto material=classify(hit.status[1],hit.status[2],u,v);
 if(material!=HybridNativeMaterialDecision::Opaque&&material!=HybridNativeMaterialDecision::AlphaAccepted){
  out.needsMaterialTraversal=true;return out;
 }
 out.known=true;out.occluded=true;out.distance=t;
 out.nearest=cert.completeCoverage&&(cert.opaqueGeometryOnly||cert.nearestMaterialAware);
 return out;
}
// Classify must validate the current RtScene table row, primitive and material
// revision and evaluate the existing RT alpha rule at the hit UV.
// Rejected alpha is NOT a miss: a farther opaque surface may exist.
// Do not advance tMin past a rejected triangle without resolving coincident
// candidates. Use material-aware traversal for that case.
// This is a CPU reference contract, not a GPU alpha traversal implementation.
}
