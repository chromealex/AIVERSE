// Explicit source-rig -> visual LOD pose mapping. Presentation-only.
// The source Animator/MotionWeave state is authoritative for the rendered pose;
// visual LOD remapping must never drive the source animation World or physics.
#pragma once
#include "engine/animation/fledge/PoseChange.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <span>
#include <utility>
#include <vector>

namespace nemi::view {

// Source index for each visual Model node. -1 preserves the target bind pose.
// The mapping is authored by the Model/LOD asset producer, never inferred by
// copying a source index into an unrelated target node layout.
struct ModelPoseRetarget {
    std::vector<int> sourceNodeForVisual;
    // Optional per-visual-node morph map: source morph channel for each target
    // channel. -1 preserves target bind weight. Empty means no morph transfer.
    std::vector<std::array<int,render::kMaxMorphTargets>> sourceMorphForVisual;
    float translationScale=1.f;
};

// Optional authoring convenience: builds an explicit mapping by exact
// model node names. Missing names become -1 (target bind pose), never
// silently match by array index. Do not create a morph map automatically:
// mesh-local morph channels have no stable index correspondence across LODs.
// Validate and compile the result at asset publication, not each draw.
inline ModelPoseRetarget makeNamedModelPoseRetarget(
        const render::Model& source,const render::Model& visual,
        float translationScale=1.f) {
    ModelPoseRetarget map;
    map.translationScale=translationScale;
    map.sourceNodeForVisual.reserve(visual.nodes.size());
    for(const auto& node:visual.nodes)
        map.sourceNodeForVisual.push_back(source.findNode(node.name));
    return map;
}

inline bool validModelPoseRetarget(const render::Model& source,
                                  const render::Model& visual,
                                  const ModelPoseRetarget& map);

// Explicit semantic morph names authored by the import pipeline. Indexed by
// Model node and then that node's *local* morph channel. Names are NOT inferred
// from different meshes, arbitrary index orders, or a source animation state.
using ModelMorphChannelNames=std::vector<std::vector<std::string>>;

// Read only importer-originated semantic metadata. This deliberately does
// NOT synthesize names for FBX/OBJ or unnamed glTF morph channels. Models
// with incomplete names will fail closed in compileNamedModelMorphRetarget.
inline ModelMorphChannelNames importedModelMorphChannelNames(
        const render::Model& model) {
    ModelMorphChannelNames result(model.nodes.size());
    for(size_t i=0;i<model.nodes.size();++i) {
        const int mesh=model.nodes[i].mesh;
        if(mesh>=0 && size_t(mesh)<model.meshes.size())
            result[i]=model.meshes[size_t(mesh)].morphTargetNames;
    }
    return result;
}

// One-time asset-publication helper. It compiles a name-based semantic map
// into the existing compact integer channel indices consumed by the cached
// CompiledModelPoseRetarget. Unknown target names preserve target bind weight.
// Fail on ambiguous names, incomplete source/target descriptions or invalid
// Model morph capacities instead of silently applying wrong expressions.
// The caller must pass the complete per-node channel names for every
// morph-bearing mapped source/target node; zero-channel nodes use {}.
inline bool compileNamedModelMorphRetarget(
        const render::Model& source,const render::Model& visual,
        const ModelMorphChannelNames& sourceNames,
        const ModelMorphChannelNames& visualNames,
        ModelPoseRetarget& inOut,std::string* error=nullptr) {
    if(error)error->clear();
    try {
        if(sourceNames.size()!=source.nodes.size() ||
           visualNames.size()!=visual.nodes.size() ||
           inOut.sourceNodeForVisual.size()!=visual.nodes.size())
            throw std::invalid_argument("morph name table / rig mapping size mismatch");
        // Transactional: never corrupt the previously authored mapping.
        std::vector<std::array<int,render::kMaxMorphTargets>> compiled(
            visual.nodes.size());
        for(auto& channels:compiled)channels.fill(-1);
        for(size_t target=0;target<visual.nodes.size();++target) {
            const int sourceIndex=inOut.sourceNodeForVisual[target];
            if(sourceIndex< -1 ||
               (sourceIndex>=0 && size_t(sourceIndex)>=source.nodes.size()))
                throw std::invalid_argument("invalid mapped morph source node");
            if(sourceIndex<0)continue;
            const size_t src=size_t(sourceIndex);
            const int sourceCount=fledge::shapesOf(source,src);
            const int targetCount=fledge::shapesOf(visual,target);
            if(sourceCount<0 || targetCount<0 ||
               sourceCount>render::kMaxMorphTargets ||
               targetCount>render::kMaxMorphTargets ||
               sourceNames[src].size()!=size_t(sourceCount) ||
               visualNames[target].size()!=size_t(targetCount))
                throw std::invalid_argument("incomplete morph names or channel count exceeds limit");
            if(!fledge::shapesByName(sourceNames[src],visualNames[target],
                std::span(compiled[target]).first(visualNames[target].size())))
                throw std::invalid_argument("empty or ambiguous morph name");
        }
        ModelPoseRetarget candidate=inOut;
        candidate.sourceMorphForVisual=std::move(compiled);
        if(!validModelPoseRetarget(source,visual,candidate))
            throw std::invalid_argument("semantic morph channels incompatible with rig");
        inOut=std::move(candidate);
        return true;
    }catch(const std::exception& ex) {
        if(error)*error=ex.what();
        return false;
    }
}

// Convenience for models carrying real glTF extras.targetNames. No
// importer-specific JSON headers leak into the universal visual LOD API.
inline bool compileImportedModelMorphRetarget(
        const render::Model& source,const render::Model& visual,
        ModelPoseRetarget& inOut,std::string* error=nullptr) {
    return compileNamedModelMorphRetarget(
        source,visual,importedModelMorphChannelNames(source),
        importedModelMorphChannelNames(visual),inOut,error);
}

inline fledge::PoseMap poseMapOf(const ModelPoseRetarget& map) {
    static_assert(sizeof(std::array<int,render::kMaxMorphTargets>)==render::kMaxMorphTargets*sizeof(int));
    const int* bends=map.sourceMorphForVisual.empty()?nullptr:map.sourceMorphForVisual.front().data();
    return {map.sourceNodeForVisual,{bends,map.sourceMorphForVisual.size()*render::kMaxMorphTargets},map.translationScale};
}
inline bool validModelPoseRetarget(const render::Model& source,
                                  const render::Model& visual,
                                  const ModelPoseRetarget& map) {
    return fledge::checkPoseMap(source,visual,poseMapOf(map)).fault==0;
}

// A validated, immutable plan for a particular pair of ASSET generations.
// Never infer generation from a Model pointer: allocators may reuse addresses
// after hot reload. The host owns the nonzero generation of each Model and
// publishes a NEW plan whenever source or visual assets are replaced.
//
// All source/target bind transforms and morph indices are copied at compile
// time. Runtime pose evaluation never traverses/validates the mapping and
// never allocates validation scratch, even for thousands of crowd instances.
// The output Pose and world matrices are still per-draw transient buffers.
// Cheap diagnostic for a compiled plan's *current* asset identity.
// This is a constant-time CPU comparison and does not dereference the
// plan's potentially retired source/visual Model pointers.
enum class CompiledRetargetStatus : uint8_t {
    Ready,
    MissingSourceGeneration,
    MissingVisualGeneration,
    SourceModelChanged,
    VisualModelChanged,
    SourceGenerationChanged,
    VisualGenerationChanged,
    InvalidPlanShape
};
inline const char* compiledRetargetStatusName(
        CompiledRetargetStatus status) noexcept {
    switch(status) {
        case CompiledRetargetStatus::Ready:return "ready";
        case CompiledRetargetStatus::MissingSourceGeneration:return "source asset generation missing";
        case CompiledRetargetStatus::MissingVisualGeneration:return "visual asset generation missing";
        case CompiledRetargetStatus::SourceModelChanged:return "source model identity changed";
        case CompiledRetargetStatus::VisualModelChanged:return "visual model identity changed";
        case CompiledRetargetStatus::SourceGenerationChanged:return "source asset generation changed";
        case CompiledRetargetStatus::VisualGenerationChanged:return "visual asset generation changed";
        case CompiledRetargetStatus::InvalidPlanShape:return "compiled map shape invalid";
    }
    return "compiled map status unavailable";
}

struct CompiledModelPoseRetarget final {
    const render::Model* sourceModel=nullptr; // identity only, never dereference until generation check
    const render::Model* visualModel=nullptr;
    uint64_t sourceGeneration=0,visualGeneration=0;
    float translationScale=1.f;
    render::Pose visualBind;
    std::vector<fledge::PoseStep> steps;
    std::vector<int> shapes; // pairs of the visual channel and the source one
    size_t mappedNodes=0;
    CompiledRetargetStatus status(const render::Model& source,
                 const render::Model& visual,uint64_t sourceGen,
                 uint64_t visualGen) const noexcept {
        if(!sourceGen)return CompiledRetargetStatus::MissingSourceGeneration;
        if(!visualGen)return CompiledRetargetStatus::MissingVisualGeneration;
        if(sourceModel!=&source)return CompiledRetargetStatus::SourceModelChanged;
        if(visualModel!=&visual)return CompiledRetargetStatus::VisualModelChanged;
        if(sourceGeneration!=sourceGen)
            return CompiledRetargetStatus::SourceGenerationChanged;
        if(visualGeneration!=visualGen)
            return CompiledRetargetStatus::VisualGenerationChanged;
        if(steps.size()!=visualBind.size() ||
           steps.size()!=visual.nodes.size())
            return CompiledRetargetStatus::InvalidPlanShape;
        return CompiledRetargetStatus::Ready;
    }
    bool matches(const render::Model& source,const render::Model& visual,
                 uint64_t sourceGen,uint64_t visualGen) const noexcept {
        return status(source,visual,sourceGen,visualGen)==
            CompiledRetargetStatus::Ready;
    }
};

// Compile only at an asset-publication boundary on the presentation owner
// thread. The returned shared const plan can be safely reused by many
// instances; it contains NO pointers into Model vectors. Null = rejected.
inline std::shared_ptr<const CompiledModelPoseRetarget>
compileModelPoseRetarget(const render::Model& source,
                         const render::Model& visual,
                         const ModelPoseRetarget& map,
                         uint64_t sourceGeneration,
                         uint64_t visualGeneration) {
    if(sourceGeneration==0 || visualGeneration==0)return {};
    auto compiled=std::make_shared<CompiledModelPoseRetarget>();
    // Malformed bind transforms fail here once, not for every member of a crowd.
    const auto report=fledge::makePoseSteps(source,visual,poseMapOf(map),compiled->steps,compiled->shapes);
    if(report.fault!=0)return {};
    compiled->sourceModel=&source;
    compiled->visualModel=&visual;
    compiled->sourceGeneration=sourceGeneration;
    compiled->visualGeneration=visualGeneration;
    compiled->translationScale=map.translationScale;
    render::bindPose(visual,compiled->visualBind);
    compiled->mappedNodes=size_t(report.mapped);
    return compiled;
}

// Authoring-only diagnostics for rejected LOD maps. Call only when
// compileModelPoseRetarget returned null; never from an actor draw.
// No gameplay/asset state is mutated; the first actionable problem
// and target node index let importers report useful authoring warnings.
enum class ModelPoseRetargetIssue : uint8_t {
    None,
    MissingAssetGeneration,
    InvalidMapShape,
    InvalidTranslationScale,
    UnmappedRig,
    InvalidSourceNode,
    DuplicateSourceNode,
    TargetHierarchyCycle,
    InvalidTargetParent,
    IncompatibleAncestry,
    InvalidMorphChannel,
    NonFiniteBindTransform,
    DegenerateSourceBindScale,
    Other
};

struct ModelPoseRetargetReport {
    ModelPoseRetargetIssue issue=ModelPoseRetargetIssue::None;
    size_t targetNode=0;
    size_t mappedNodes=0;
    size_t unboundNodes=0;
    bool valid() const noexcept{return issue==ModelPoseRetargetIssue::None;}
};

inline const char* modelPoseRetargetIssueName(
        ModelPoseRetargetIssue issue) noexcept {
    switch(issue) {
        case ModelPoseRetargetIssue::None:return "valid";
        case ModelPoseRetargetIssue::MissingAssetGeneration:return "missing asset publication generation";
        case ModelPoseRetargetIssue::InvalidMapShape:return "map length does not match visual rig";
        case ModelPoseRetargetIssue::InvalidTranslationScale:return "nonfinite or out-of-range translation scale";
        case ModelPoseRetargetIssue::UnmappedRig:return "no visual nodes reference source bones";
        case ModelPoseRetargetIssue::InvalidSourceNode:return "target node maps to an invalid source node";
        case ModelPoseRetargetIssue::DuplicateSourceNode:return "multiple visual nodes map to the same source bone";
        case ModelPoseRetargetIssue::TargetHierarchyCycle:return "visual skeleton hierarchy has a cycle";
        case ModelPoseRetargetIssue::InvalidTargetParent:return "visual skeleton parent index is invalid";
        case ModelPoseRetargetIssue::IncompatibleAncestry:return "source and visual mapped hierarchy disagree";
        case ModelPoseRetargetIssue::InvalidMorphChannel:return "morph map references unavailable channel";
        case ModelPoseRetargetIssue::NonFiniteBindTransform:return "source or visual bind has nonfinite transform";
        case ModelPoseRetargetIssue::DegenerateSourceBindScale:return "source bind scale is zero or degenerate";
        case ModelPoseRetargetIssue::Other:return "unsupported rig retarget mapping";
    }
    return "unsupported rig retarget mapping";
}

inline ModelPoseRetargetReport describeModelPoseRetarget(
        const render::Model& source,const render::Model& visual,
        const ModelPoseRetarget& map,uint64_t sourceGeneration,
        uint64_t visualGeneration) {
    static_assert(int(ModelPoseRetargetIssue::Other)==13); // Fault in engine/fledge/pose_other.fdg
    if(!sourceGeneration || !visualGeneration)
        return {ModelPoseRetargetIssue::MissingAssetGeneration,0,0,0};
    const auto r=fledge::checkPoseMap(source,visual,poseMapOf(map));
    return {ModelPoseRetargetIssue(r.fault),size_t(r.node),size_t(r.mapped),size_t(r.unbound)};
}

// O(visual nodes) transform only, with no per-instance map validation
// or heap-allocated visited flags. A stale plan fails BEFORE accessing
// any Model node. Host must keep each supplied Model alive through this
// call and synchronous submission; this API cannot extend borrowed life.
inline bool retargetCompiledModelPose(
        const render::Model& source,const render::Model& visual,
        uint64_t sourceGeneration,uint64_t visualGeneration,
        std::span<const render::NodePose> sourcePose,
        const CompiledModelPoseRetarget& plan,
        render::Pose& out,std::vector<render::mat4>& world) {
    if(!plan.matches(source,visual,sourceGeneration,visualGeneration) ||
       sourcePose.size()!=source.nodes.size())return false;
    // The plan's bind transforms, mapping bounds and morph channels were
    // checked once at publication time. Assignment reuses the output's vector
    // capacity from earlier draws; Renderer3D consumes it before the next one.
    thread_local render::Pose next;
    next=plan.visualBind;
    if(!fledge::followPose(plan.steps,plan.shapes,plan.translationScale,sourcePose,next))return false;
    std::swap(out,next);
    render::worldMatrices(visual,out,world);
    return true;
}

// Rebuilds a target-local pose using the authored target rest pose, applying
// ONLY the per-bone source animation delta. This intentionally does not copy
// source inverse-bind matrices or mesh-local morph slots. Source parents may
// be omitted by coarse LODs; the target hierarchy controls the new world
// matrices. Full rig retarget with twist constraints is a distinct feature.
// On failure outputs are untouched, allowing a bind-pose fallback.
inline bool retargetModelPose(const render::Model& source,
                             const render::Model& visual,
                             std::span<const render::NodePose> sourcePose,
                             const ModelPoseRetarget& map,
                             render::Pose& out,
                             std::vector<render::mat4>& world) {
    const auto plan=compileModelPoseRetarget(source,visual,map,1,1);
    return plan && retargetCompiledModelPose(source,visual,1,1,sourcePose,*plan,out,world);
}

} // namespace nemi::view
