#pragma once
#include "LumaWeaveHybridAoAlphaAbi.h"
#include "HybridAoReactiveHistory.h"
#include <cstdint>
#include <string>

namespace nemi::render::hybrid {
// Presentation-only policy, independent of ECS game, editor, JSON and RHI.
// Certification is an explicit producer/author contract, not inferred from
// enabling an effect or from the existence of a renderer draw list.
enum class SceneAoMode:uint8_t { Off,Auto,Software };
enum class SceneAoAlpha:uint8_t { Opaque,Cutout,Transmission };
struct SceneAoPolicy {
 SceneAoMode mode{SceneAoMode::Off};
 SceneAoAlpha alpha{SceneAoAlpha::Opaque};
 bool certified{},customSourcesCertified{};
 uint32_t divisor{4},samples{2},maxVisits{128};
 uint32_t triangles{65536},nodes{65536},instances{2048};
 uint32_t geometryMiB{64},scratchMiB{32},targetMiB{64},poseMiB{16};
 uint32_t traceMegaWork{128},buildMegaWork{64},maxPrimitives{1024};
 float radius{2},bias{.01f},epsilon{.001f};
 float boundsPadding{.005f},distanceError{.005f},barycentricGuard{1e-5f},parallelGuard{1e-6f};
 float strength{1};
 bool temporal{};
 uint32_t historyMiB{16},historyMegaWork{8},historyFrames{16};
 float historyWeight{.85f};
 bool secondaryViews{};
 uint32_t secondaryMaxViews{2};
 bool regionalWorld{},planetaryWorld{};
 bool reactiveTemporal{}; // optional local invalidation of moving rigid occluders
 bool deformedTemporal{}; // actual GPU posed support; effective only with both history switches
 uint32_t regionHalfExtent{32},regionHalfHeight{8};
 bool nativeValidation{}; // diagnostic only; primary Auto mode
 bool nativeAssist{}; // experimental nearest-prefix proof; validation takes priority
 bool nativeAssistAdaptive{true}; // measured selection within the explicit assist opt-in
 uint32_t nativeValidationGeometryMiB{128},nativeValidationScratchMiB{32};
 uint32_t nativeValidationBuildMegaWork{64},nativeValidationMegaWork{8};
 bool valid()const; // engine/fledge/ao_policy.fdg
 bool operator==(const SceneAoPolicy&)const=default;
 bool cutout()const{return alpha!=SceneAoAlpha::Opaque;}
 bool transmission()const{return alpha==SceneAoAlpha::Transmission;}
};
enum class SceneAoAdmission:uint8_t { Disabled,Uncertified,Unsupported,Invalid,TargetBudget,TraceBudget,GeometryBudget,Ready };
inline constexpr uint64_t sceneAoMiB(uint32_t n){return uint64_t(n)*1024*1024;}
struct SceneAoPlan {
 SceneAoAdmission status{SceneAoAdmission::Invalid};
 uint32_t width{},height{},divisor{};
 uint64_t geometryBytes{},scratchBytes{},targetBytes{},traceWork{},buildWork{},poseBytes{};
 uint64_t historyBytes{},historyWork{}; // independent optional temporal stage
 bool ready()const{return status==SceneAoAdmission::Ready;}
};
SceneAoPlan planSceneAo(const SceneAoPolicy& p,uint32_t width,uint32_t height,
                        bool backendReady,bool coverageReady,bool reflectionReplay=false);
inline const char* sceneAoAdmissionName(SceneAoAdmission s){
 switch(s){
 case SceneAoAdmission::Disabled:return "off";
 case SceneAoAdmission::Uncertified:return "coverage not certified";
 case SceneAoAdmission::Unsupported:return "backend unavailable";
 case SceneAoAdmission::Invalid:return "invalid settings or viewport";
 case SceneAoAdmission::TargetBudget:return "HDR target budget exceeded";
 case SceneAoAdmission::TraceBudget:return "ray work/scratch budget exceeded";
 case SceneAoAdmission::GeometryBudget:return "geometry arena budget exceeded";
 case SceneAoAdmission::Ready:return "admitted";
 }return "invalid";
}
// Camera of the last view. A large jump or another projection resets history.
struct SceneAoEye {
 float eye[3]{},target[3]{};
 bool ortho{},known{};
};
enum class SceneAoEyeMove:int32_t { Lost,Jumped,Near };
SceneAoEyeMove sceneAoEyeMove(const SceneAoEye& last,const SceneAoEye& now,float radius);
// Facts about a finished view for the status line, in the order of AoTold in ao_policy.fdg.
struct SceneAoTold {
 bool native{};
 uint8_t backend{};
 bool regional{},assist{},assistEncoded{},assistScene{},assistRequested{},assistAdaptive{},assistComparable{},assistSelected{};
 bool assistCounts{},validation{},validationSubmitted{},validationScene{},validationRequested{},validationCounts{},validationGeometry{};
 bool temporal{},temporalConsumed{},historyUsed{},deformed{};
 uint32_t width{},height{},softwareSamples{},assistSamples{};
 double softwareMs{},assistMs{};
 uint64_t view{},fence{},prefix{},noPrefixFallback{},prefixFallback{},invalid{};
 uint64_t validationView{},validationFence{},hits{},misses{},conflicts{},unknown{};
 uint64_t reactiveRevision{},reactiveBoxes{},poseSources{};
};
std::string sceneAoStatus(const SceneAoTold& told);
}
