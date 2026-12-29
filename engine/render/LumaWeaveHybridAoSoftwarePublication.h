#pragma once
#include "LumaWeaveHybridAoSoftwareTrace.h"
#include "LumaWeaveHybridSdfBvhUpload.h"
namespace nemi::render::hybrid {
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
std::optional<HybridAoSoftwareScene> borrowHybridAoSoftwareScene(
 gfx::Device& dev,SdfBvhUpload& upload,const HybridAoSoftwareCertificate& cert,uint64_t currentView);
}
