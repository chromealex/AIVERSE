// Nemi MotionWeave — game-independent compiled facial Control Rig.
// Runs AFTER the sole host-owned Graph/Animator pose evaluation and BEFORE
// worldMatrices/Renderer3D. No new animation clock or gameplay authority.
#pragma once
#include "engine/render/AnimationRig.h"
#include "ModelPoseRetarget.h"
#include "engine/animation/fledge/FaceControls.h"
#include "engine/animation/fledge/Sections.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace nemi::lib::animation {

// One state PER character. Neither the compiled program nor this state
// owns the Model/GPU cache or an authoritative Simulation/World.
struct FacialControlState {
    std::vector<float> smoothed;
    render::AnimationRigState ik;
    bool initialized=false;
    void reset() {
        smoothed.clear();
        ik=render::AnimationRigState{};
        initialized=false;
    }
};

struct FacialControlProgram {
    enum class Blend : uint8_t { Override, Additive };
    struct Binding {
        std::string parameter;
        std::string nodeName;
        std::string morphName;
        int node=-1;
        int channel=-1;
        float gain=1.f;
        float bias=0.f;
        float halfLife=0.f; // 0 = immediate; seconds for 50% exponential decay
        Blend blend=Blend::Override;
    };

    const std::vector<Binding>& bindings() const noexcept{return bindings_;}
    bool hasIk() const noexcept{return bool(ik_);}

private:
    friend class FacialControlRig;
    const render::Model* model_=nullptr; // borrowed until host releases GPU owner
    view::ModelMorphChannelNames names_;
    std::vector<std::string> nodeNames_;
    std::vector<int> nodeParents_,nodeMeshes_,channelCounts_;
    std::vector<render::float3> bindTranslations_,bindScales_;
    std::vector<render::quat> bindRotations_;
    std::vector<Binding> bindings_;
    std::vector<fledge::FaceRule> rules_; // the numbers of the bindings
    std::set<std::string> requiredVectors_,requiredFloats_;
    std::shared_ptr<const render::AnimationRig> ik_;
};

class FacialControlRig final {
public:
    using Blend = FacialControlProgram::Blend;
    using Binding = FacialControlProgram::Binding;
    // v1 document:
    // {"version":1,"morphs":[{"parameter":"jawOpen",
    // "node":"Face","target":"jawOpen","gain":1,
    // "bias":0,"halfLife":0.07,"blend":"override"}],
    // "rig":[{"bone":"Jaw","op":"transform",
    //         "rotationParameter":"jawEuler"}]}
    // The optional "rig" is the EXISTING AnimationRig program (Aim,
    // TwoBoneIK, FullBodyIK, AngularLimit, etc), not another solver.
    // Only exact importer-authored mesh-local morph names are accepted.
    static FacialControlProgram compile(
        const render::Model& model,const Json& authored,
        const render::AnimationParameters& defaults) {
        const fledge::FaceControls file(authored);
        FacialControlProgram out;
        out.model_=&model;
        out.names_=view::importedModelMorphChannelNames(model);
        out.nodeNames_.reserve(model.nodes.size());
        out.nodeParents_.reserve(model.nodes.size());
        out.nodeMeshes_.reserve(model.nodes.size());
        for(std::size_t i=0;i<model.nodes.size();++i) {
            const auto& node=model.nodes[i];
            out.nodeNames_.push_back(node.name);
            out.nodeParents_.push_back(node.parent);
            out.nodeMeshes_.push_back(node.mesh);
            out.bindTranslations_.push_back(node.t);
            out.bindRotations_.push_back(node.r);
            out.bindScales_.push_back(node.s);
        }
        // Validate morph-name metadata against actual GPU channel counts
        // before using it to index NodePose::w.
        std::vector<int> channelCount(model.nodes.size(),0);
        for(std::size_t i=0;i<model.nodes.size();++i) {
            const int mesh=model.nodes[i].mesh;
            if(mesh<0)continue;
            if(std::size_t(mesh)>=model.meshes.size())
                throw std::invalid_argument("facial node references invalid mesh");
            for(const auto& prim:model.meshes[std::size_t(mesh)].primitives) {
                if(prim.morphTargets<0 ||
                   prim.morphTargets>render::kMaxMorphTargets)
                    throw std::invalid_argument("facial mesh morph count invalid");
                channelCount[i]=std::max(channelCount[i],prim.morphTargets);
            }
        }
        out.channelCounts_=channelCount;
        std::vector<std::string> usable;
        for(const auto& [name,value]:defaults.values)
            if(std::isfinite(value))usable.push_back(name);
        for(auto& c:file.read(out.nodeNames_,out.names_,channelCount,usable)) {
            out.rules_.push_back(c.rule);
            out.bindings_.push_back({std::move(c.parameter),std::move(c.part),std::move(c.shape),c.node,c.channel,
                c.rule.gain,c.rule.bias,c.rule.half,c.rule.adds?Blend::Additive:Blend::Override});
        }
        // Execute all facial bone/eye/jaw IK using the existing battle-
        // tested AnimationRig, including its explicit parameter validation.
        if(authored["rig"].isArray() && authored["rig"].size()) {
            out.ik_=render::AnimationRig::compile(model,authored["rig"],defaults);
            for(const auto& unit:out.ik_->units()) {
                for(const auto& name:{
                    unit.target,unit.pole,unit.translation,
                    unit.rotation,unit.scale})
                    if(!name.empty())out.requiredVectors_.insert(name);
                if(!unit.weightParameter.empty())
                    out.requiredFloats_.insert(unit.weightParameter);
            }
        }
        if(out.bindings_.empty() && !out.ik_)
            throw std::invalid_argument("facial Control Rig has no work");
        return out;
    }

    static bool matches(const FacialControlProgram& program, const render::Model& model) {
        if(&model!=program.model_ || model.nodes.size()!=program.nodeNames_.size())
            return false;
        // Reject source reimports that reuse the same Model pointer and
        // reorder bones/mesh assignments or rename/reorder morph channels.
        static const std::vector<std::string> noMorphs;
        for(std::size_t i=0;i<model.nodes.size();++i) {
            const auto& bone=model.nodes[i];
            if(bone.name!=program.nodeNames_[i] ||
               bone.parent!=program.nodeParents_[i] ||
               bone.mesh!=program.nodeMeshes_[i] ||
               bone.t.x!=program.bindTranslations_[i].x ||
               bone.t.y!=program.bindTranslations_[i].y ||
               bone.t.z!=program.bindTranslations_[i].z ||
               bone.r.x!=program.bindRotations_[i].x ||
               bone.r.y!=program.bindRotations_[i].y ||
               bone.r.z!=program.bindRotations_[i].z ||
               bone.r.w!=program.bindRotations_[i].w ||
               bone.s.x!=program.bindScales_[i].x ||
               bone.s.y!=program.bindScales_[i].y ||
               bone.s.z!=program.bindScales_[i].z)
                return false;
            int count=0;
            if(bone.mesh>=0) {
                if(std::size_t(bone.mesh)>=model.meshes.size())
                    return false;
                for(const auto& prim:
                    model.meshes[std::size_t(bone.mesh)].primitives)
                    count=std::max(count,prim.morphTargets);
            }
            if(count!=program.channelCounts_[i])return false;
            const auto& morphNames=bone.mesh<0
                ?noMorphs:model.meshes[std::size_t(bone.mesh)].morphTargetNames;
            if(morphNames!=program.names_[i])return false;
        }
        return true;
    }

    // Transactional: a rejected frame leaves last-good pose and smoothing
    // state untouched. Caller supplies its independently evaluated pose.
    static bool apply(const FacialControlProgram& program, const render::Model& model,
               const render::AnimationParameters& parameters,
               render::Pose& pose,FacialControlState& state,
               float dt,float globalWeight=1.f,
               std::string* error=nullptr) {
        if(error)error->clear();
        try {
            if(!matches(program,model) || pose.size()!=model.nodes.size())
                throw std::invalid_argument("stale facial rig/model or incompatible pose");
            if(!std::isfinite(dt) || dt<0.f ||
               !std::isfinite(globalWeight) ||
               globalWeight<0.f || globalWeight>1.f)
                throw std::invalid_argument("invalid facial dt or weight");
            if(state.initialized && state.smoothed.size()!=program.bindings_.size())
                throw std::invalid_argument("stale facial instance state");
            for(const auto& [name,value]:parameters.values) {
                (void)name;
                if(!std::isfinite(value))
                    throw std::invalid_argument("nonfinite facial/IK float parameter");
            }
            for(const auto& [name,value]:parameters.vectors) {
                (void)name;
                if(!std::isfinite(value.x) || !std::isfinite(value.y) ||
                   !std::isfinite(value.z))
                    throw std::invalid_argument("nonfinite facial/IK vector parameter");
            }
            for(const auto& name:program.requiredVectors_)
                if(!parameters.vectors.contains(name))
                    throw std::invalid_argument("missing facial IK vector: "+name);
            for(const auto& name:program.requiredFloats_)
                if(!parameters.values.contains(name))
                    throw std::invalid_argument("missing facial IK float: "+name);
            render::Pose candidate=pose;
            FacialControlState next=state;
            if(!next.initialized) {
                next.smoothed.resize(program.bindings_.size(),0.f);
                next.initialized=true;
            }
            const std::size_t many=program.bindings_.size();
            std::vector<float> told(many),shape(many);
            for(std::size_t i=0;i<many;++i) {
                const auto& b=program.bindings_[i];
                const auto input=parameters.values.find(b.parameter);
                if(input==parameters.values.end() ||
                   !std::isfinite(input->second))
                    throw std::invalid_argument("facial parameter missing or nonfinite: "+b.parameter);
                told[i]=input->second;
                shape[i]=candidate[std::size_t(b.node)].w[b.channel];
                if(!std::isfinite(shape[i]))
                    throw std::invalid_argument("nonfinite incoming facial morph pose");
            }
            fledge::faceShapes(program.rules_,told,next.smoothed,shape,!state.initialized,dt,globalWeight);
            for(std::size_t i=0;i<many;++i)
                candidate[std::size_t(program.bindings_[i].node)].w[program.bindings_[i].channel]=shape[i];
            if(program.ik_ && globalWeight>0.f) {
                // No second Animator/Graph evaluation: only the existing
                // post-pose AnimationRig solve, reusing its Aim/IK/limits.
                std::vector<render::mat4> scratch;
                next.ik.pendingTime=dt;
                program.ik_->execute(model,parameters,candidate,scratch,&next.ik);
                if(globalWeight<1.f) {
                    for(std::size_t i=0;i<candidate.size();++i) {
                        candidate[i].t=render::lerp(pose[i].t,candidate[i].t,globalWeight);
                        candidate[i].r=render::nlerp(pose[i].r,candidate[i].r,globalWeight);
                        candidate[i].s=render::lerp(pose[i].s,candidate[i].s,globalWeight);
                    }
                }
            }
            pose=std::move(candidate);
            state=std::move(next);
            return true;
        }catch(const std::exception& ex) {
            if(error)*error=ex.what();
            return false;
        }catch(...) {
            if(error)*error="unknown facial Control Rig evaluation failure";
            return false;
        }
    }
};

} // namespace nemi::lib::animation
