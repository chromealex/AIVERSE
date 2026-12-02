#pragma once
#include "LumaWeaveHybridAoSoftwareTrace.h"
#include "LumaWeaveHybridSdfBvhUpload.h"
namespace aiverse::render::hybrid {
// The scene producer supplies these facts for exactly one upload version and
// view. The SDF builder itself cannot certify AO coverage or material semantics.
// Geometry revision must change when occluders, origin or semantics change.
struct HybridAoSoftwareCertificate {
 uint64_t uploadVersion{},sceneToken{},geometryRevision{};
 uint32_t maxVisits{256};
 float boundsPadding{},distanceError{},barycentricGuard{1e-5f},parallelGuard{1e-6f};
 bool snapshotCertified{},opaqueTwoSided{},completeCoverage{},numericsCertified{};
 // Covered cutouts and optional fractional sheets are explicitly certified.
 bool alphaCutoutCertified{};
 bool transmissionCertified{}; // independent scalar per-crossing opacity, not refraction/volume
 float transmissionTolerance{0.02f}; // maximum admitted visibility interval width
 bool valid()const{
  return uploadVersion&&sceneToken&&geometryRevision&&maxVisits&&maxVisits<=65536&&
   snapshotCertified&&opaqueTwoSided&&completeCoverage&&numericsCertified&&
   (!transmissionCertified||(alphaCutoutCertified&&transmissionTolerance>=0&&transmissionTolerance<=1))&&
   boundsPadding>=0&&boundsPadding<=1e6f&&distanceError>=0&&distanceError<=1e6f&&
   barycentricGuard>=0&&barycentricGuard<=0.01f&&parallelGuard>0&&parallelGuard<=0.01f;
 }
};
// No second BVH allocation or GPU copy. Pinning is deliberately conservative:
// even a rejected view holds the borrowed upload until the submission completes.
inline std::optional<HybridAoSoftwareScene> borrowHybridAoSoftwareScene(
 gfx::Device& dev,SdfBvhUpload& upload,const HybridAoSoftwareCertificate& cert,uint64_t currentView){

 if(!cert.valid()||cert.alphaCutoutCertified||cert.transmissionCertified||cert.sceneToken!=currentView||!dev.supportsCompute()||
  !hybridAoTraceBackend(dev))return std::nullopt;
 auto view=upload.borrowForSubmission(dev,cert.uploadVersion);
 if(!view||view->coordinateError>double(cert.distanceError)||
  view->coordinateError>double(cert.boundsPadding))return std::nullopt;
 // The current shader subtracts a float world-space origin. Do not silently
 // round the exported double origin; use a representable snapped origin.
 const double o[]={view->origin.x,view->origin.y,view->origin.z};
 HybridAoSoftwareScene s{};
 for(unsigned i=0;i<3;++i){
  if(!std::isfinite(o[i])||std::abs(o[i])>1e6)return std::nullopt;
  s.origin[i]=float(o[i]);if(double(s.origin[i])!=o[i])return std::nullopt;
 }
 s.nodes={view->nodes,uint64_t(view->nodeCount)*sizeof(SdfGpuNode)};
 s.triangles={view->triangles,uint64_t(view->triangleCount)*sizeof(SdfGpuTriangle)};
 s.nodeCount=view->nodeCount;s.triangleCount=view->triangleCount;s.maxVisits=cert.maxVisits;
 s.sceneToken=cert.sceneToken;s.revision=cert.geometryRevision;s.submissionFence=view->submissionFence;
 s.boundsPadding=cert.boundsPadding;s.distanceError=cert.distanceError;
 s.barycentricGuard=cert.barycentricGuard;s.parallelGuard=cert.parallelGuard;
 s.snapshotCertified=cert.snapshotCertified;s.opaqueTwoSided=cert.opaqueTwoSided;
 s.completeCoverage=cert.completeCoverage;s.numericsCertified=cert.numericsCertified;
 if(!s.matchesView(currentView,dev.gpuSubmissionFence()))return std::nullopt;
 return s;
}
}
