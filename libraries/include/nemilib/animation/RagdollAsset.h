// Ragdoll authoring from semantic humanoid bone links.
// Produces the physics::World scene JSON and an inverse-bind pose bridge.
// Physics simulation remains an optional host module (Box3D). The solids and the pose are made in engine/fledge/figure_fall.fdg.
#pragma once
#include "HumanoidRetarget.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>
namespace nemi::lib::animation {
struct RagdollBuildOptions {
    float radiusRatio=.17f,density=750.f,friction=.65f;
    float jointLimit=.85f;
    int collisionGroup=-1; // unique negative id per ragdoll disables self-collisions
    uint32_t tickRate=60;
    uint32_t substeps=4;
};
struct RagdollBodyPose {
    std::string id;
    render::float3 position{};
    render::quat rotation{};
};
class RagdollAsset {
public:
    struct Binding {
        std::string id;
        HumanoidBone role;
        int bone=-1;
        render::mat4 bodyToBone; // body rigid world -> bind bone rigid world
    };
    static RagdollAsset compile(const HumanoidAvatar& avatar,
        render::mat4 modelToWorld={},RagdollBuildOptions opt={}) {
        if(!avatar.model)throw std::invalid_argument("ragdoll: invalid authoring settings");
        auto made=fledge::figureFall(*avatar.model,avatar.nodes,modelToWorld,
            {opt.radiusRatio,opt.density,opt.friction,opt.jointLimit,opt.collisionGroup,
             int32_t(std::min(opt.tickRate,1000u)),int32_t(std::min(opt.substeps,1000u))});
        RagdollAsset r;r.model_=avatar.model;r.modelToWorld_=modelToWorld;
        r.scene_=std::move(made.scene);
        for(size_t i=0;i<made.roles.size();++i) {
            const auto role=HumanoidBone(made.roles[i]);
            r.bindings_.push_back({"bone_"+std::to_string(made.roles[i]),role,avatar.node(role),made.toBone[i]});
        }
        return r;
    }
    const Json& scene() const {return scene_;}
    const std::vector<Binding>& bindings() const{return bindings_;}
    // Host supplies current Box3D rigid-body world positions/quaternions
    // after fixed-step physics; convert back to model-space LOCAL bone pose.
    // Missing body poses preserve input animation (partial blend supported).
    void applyBodyPoses(const std::vector<RagdollBodyPose>& bodies,
                        render::Pose& pose) const {
        const auto& model=*model_;
        if(pose.size()!=model.nodes.size())
            throw std::invalid_argument("ragdoll: wrong target pose");
        std::vector<fledge::FallenBody> fallen;
        for(const auto& b:bodies) {
            if(!std::isfinite(b.position.x) || !std::isfinite(b.position.y) ||
               !std::isfinite(b.position.z) || !std::isfinite(b.rotation.w))
                throw std::invalid_argument("ragdoll: nonfinite physical transform");
            const auto known=std::find_if(bindings_.begin(),bindings_.end(),[&](const Binding& x){return x.id==b.id;});
            if(known!=bindings_.end())fallen.push_back({b.rotation,b.position,int32_t(known-bindings_.begin())});
        }
        std::vector<int> bones;
        std::vector<render::mat4> toBone;
        for(const auto& binding:bindings_){bones.push_back(binding.bone);toBone.push_back(binding.bodyToBone);}
        fledge::figureLie(model,pose,bones,toBone,fallen,modelToWorld_);
    }
private:
    const render::Model* model_=nullptr;
    render::mat4 modelToWorld_;
    Json scene_;
    std::vector<Binding> bindings_;
};
} // namespace nemi::lib::animation
