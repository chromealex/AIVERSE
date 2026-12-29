#pragma once
#include "LumaWeaveHybridAoGpuSources.h"
#include "LumaWeaveHybridAoNativeOpaquePlan.h"
#include "LumaWeaveHybridAoAutoAlphaAtlas.h"
#include "RtScene.h"
#include <memory>
#include <functional>

namespace nemi::render::hybrid {
// Host chooses a complete AO region and certifies the numerical/material
// semantics. Automatic capture enumerates geometry, not world completeness.
// Call after beginScene/beginView and BEFORE any scene submission.
struct HybridAoAutomaticCaptureSettings {
 uint64_t sourceId{}; // unique world + renderer capture namespace
 HybridAoSoftwareCertificate certificate{};
 float origin[3]{};
 uint32_t arenaTriangles{},arenaNodes{},arenaInstances{};
 HybridAoGpuOrdering ordering{HybridAoGpuOrdering::Morton};
 uint32_t maxRefits{8},maxPrimitives{1024};
 uint64_t poseByteBudget{},poseVertexBudget{}; // per-view requested pose streams / vertices
 bool customSourcesCertified{}; // custom opaque geometry has matching RT source producers
 // A host can certify the complete current presentation list instead of
 // supplementing it with native RT's independently registered objects.
 bool includeRegisteredSources{true};
 // The host explicitly defines late, post-opaque debug/effect draws as
 // non-occluders for this opaque receiver effect.
 bool excludePostOpaqueOverlays{};
 bool excludeNonOpaque{}; // explicit AO policy: blended/water do not occlude
 HybridAoGpuQualityPolicy quality{}; // optional adaptive regional Morton rebuild
 std::shared_ptr<const HybridAoAlphaAtlas> alphaAtlas;
 std::function<std::optional<HybridAoAlphaPage>(const Model&,const Material&)> alphaPageResolver;
 HybridAoResourceAlphaPolicy resourceAlpha{}; // mutually exclusive with manual atlas/resolver
 bool trackStableSceneRevision{}; // exact immutable opaque source proof
 bool trackReactiveHistory{};
 bool trackDeformedHistory{}; // exact current GPU pose, never bind/culling bounds
 // Auto-mode preflight only. No native allocation or backend substitution.
 bool prepareNativeOpaquePlan{};
 uint64_t nativeStageBytes{},nativeStageWork{};
 float reactiveHalo{}; // includes finite ray support and correspondence/numerical slack
 HybridAoReceiverRegion receiverRegion{};
};
// Preserve the first refusal until begin/reset, without storing borrowed
// model pointers or allocating on the draw path.
enum class HybridAoCaptureRejection:uint8_t {
 None,Producer,CustomOpaque,ExternalProvider,LateDraw,ModelContract,Material,
 SourceContract,SourceBuffer,Pose,PoseBudget,Transform,Identity,GeometryBudget,
 Publication,Empty,Submission,AlphaAtlas,Invalidated,Exception
};
inline const char* hybridAoCaptureRejectionName(HybridAoCaptureRejection r) noexcept {
 switch(r){
 case HybridAoCaptureRejection::None:return "none";
 case HybridAoCaptureRejection::Producer:return "uncertified producer geometry";
 case HybridAoCaptureRejection::CustomOpaque:return "uncertified custom opaque callback";
 case HybridAoCaptureRejection::ExternalProvider:return "uncertified or already consumed external provider";
 case HybridAoCaptureRejection::LateDraw:return "uncertified late draw";
 case HybridAoCaptureRejection::ModelContract:return "unsupported model draw or geometry contract";
 case HybridAoCaptureRejection::Material:return "unsupported material coverage";
 case HybridAoCaptureRejection::SourceContract:return "invalid source descriptor or primitive limit";
 case HybridAoCaptureRejection::SourceBuffer:return "unreadable or invalid source buffer span";
 case HybridAoCaptureRejection::Pose:return "unsupported or invalid deformation";
 case HybridAoCaptureRejection::PoseBudget:return "pose budget exceeded";
 case HybridAoCaptureRejection::Transform:return "invalid affine instance transform";
 case HybridAoCaptureRejection::Identity:return "source identity unavailable or inconsistent";
 case HybridAoCaptureRejection::GeometryBudget:return "geometry arena capacity exceeded";
 case HybridAoCaptureRejection::Publication:return "invalid snapshot or source encoding";
 case HybridAoCaptureRejection::Empty:return "no certified opaque sources";
 case HybridAoCaptureRejection::Submission:return "stale or unhealthy GPU submission";
 case HybridAoCaptureRejection::AlphaAtlas:return "alpha atlas seal failed";
 case HybridAoCaptureRejection::Invalidated:return "model resources invalidated";
 case HybridAoCaptureRejection::Exception:return "capture exception";
 }
 return "unknown";
}
struct HybridAoAutomaticCaptureStats {
 uint32_t primitives{},uniqueGeometry{},deformed{},excluded{},alphaPrimitives{},transmissionPrimitives{};
 uint64_t poseBytes{},poseVertices{};
 uint32_t alphaAtlasTexels{},alphaAtlasPages{},alphaSpatialPages{};
 bool rejected{},published{};
 HybridAoCaptureRejection rejection{HybridAoCaptureRejection::None};
 uint64_t staticSceneRevision{};
 bool reusedStaticRevision{};
 uint64_t reactiveHistoryRevision{};
 uint32_t reactiveBoxes{},reactivePoseSources{};
 bool nativeOpaquePlanReady{};
 uint32_t nativeOpaqueTriangles{},nativeOpaqueInstances{};
};
struct HybridAoStaticMaterialIdentity {
 uint64_t modelRevision{},overrideOwner{},overrideRevision{};
 uint32_t materialIndex{},normalFlags{},roughnessBits{};
 bool valid()const{return modelRevision!=0;}
 bool operator==(const HybridAoStaticMaterialIdentity&)const=default;
};
// Single renderer-thread capture owner. No borrowed model/material pointers
// are dereferenced at publication. Static identities use full ordered keys,
// not a hash as proof of equality. IDs are never recycled even after eviction.
// engine/fledge/ao_capture.fdg
class HybridAoRendererCapture {
 struct Kept;
 std::unique_ptr<Kept> kept_;
 HybridAoAutomaticCaptureSettings config_{};
 HybridAoAutoAlphaAtlas autoAlpha_;
 RtDeform deform_;
public:
 HybridAoRendererCapture();
 ~HybridAoRendererCapture();
 HybridAoRendererCapture(const HybridAoRendererCapture&)=delete;
 HybridAoRendererCapture& operator=(const HybridAoRendererCapture&)=delete;
 bool active()const;
 bool enabled()const;
 bool failed()const;
 const HybridAoAutomaticCaptureSettings& config()const{return config_;}
 uint32_t alphaTexelCount()const;
 std::optional<HybridAoAlphaSource> resolveAlpha(gfx::Device& d,const Model& m,const Material& mat,bool fractional=false,float drawOpacity=1);
 HybridAoAutomaticCaptureStats stats()const;
 RtDeform& deform(){return deform_;}
 uint64_t drawOrdinal()const;
 uint64_t nextPoseKey()const;
 void reject(HybridAoCaptureRejection reason=HybridAoCaptureRejection::Producer) noexcept;
 void excluded();
 void resetScene();
 void invalidateModels();
 bool begin(gfx::Device& d,const HybridAoAutomaticCaptureSettings& cfg);
 bool beginDraw(uint64_t persistentId);
 bool drawn(uint64_t persistentId)const;
 // modelPrimitive: ownerRevision is the Model::geometryRevision contract;
 // dynamic raw meshes/custom streams are never treated as immutable.
 bool append(gfx::Device& d,const RtSourceItem& s,uint64_t persistentId,bool modelPrimitive,
             const HybridAoAlphaSource& alpha={},const HybridAoStaticMaterialIdentity& staticMaterial={},
             bool rigidBoundsCertified=false,bool poseBoundsCertified=false);
 bool publish(gfx::Device& d,uint64_t token,HybridAoGpuGeometrySnapshot& out);
 void shutdown(gfx::Device& d);
};
}
