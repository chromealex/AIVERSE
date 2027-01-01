// Semantic humanoid retargeting with model-space bind orientation alignment.
// Native C++ policy shared by every game; no Unity muscle curves are assumed.
#pragma once
#include "GenericRetarget.h"
#include "engine/render/ModelClips.h"
#include <algorithm>
#include <array>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>
namespace nemi::lib::animation {
enum class HumanoidBone : uint8_t {
    Root,Hips,Spine,Chest,UpperChest,Neck,Head,
    LeftShoulder,LeftUpperArm,LeftLowerArm,LeftHand,
    RightShoulder,RightUpperArm,RightLowerArm,RightHand,
    LeftUpperLeg,LeftLowerLeg,LeftFoot,LeftToes,
    RightUpperLeg,RightLowerLeg,RightFoot,RightToes,Count
};
constexpr size_t kHumanoidBoneCount=size_t(HumanoidBone::Count);
struct HumanoidAvatar {
    const render::Model* model=nullptr;
    std::array<int,kHumanoidBoneCount> nodes{};
    std::vector<render::quat> bindWorld;
    static HumanoidAvatar compile(const render::Model& m,
                                  const std::map<HumanoidBone,std::string>& paths) {
        std::vector<int> roles;
        std::vector<std::string> names;
        for(const auto& [role,path]:paths){roles.push_back(int(role));names.push_back(path);}
        const auto found=fledge::figureAvatar(m,roles,names); // engine/fledge/figure_roles.fdg
        HumanoidAvatar a;a.model=&m;
        std::copy(found.begin(),found.end(),a.nodes.begin());
        render::Pose rest;render::bindPose(m,rest);
        a.bindWorld=fledge::figureTurns(m,rest);
        return a;
    }
    int node(HumanoidBone role) const {return nodes[size_t(role)];}
};
// Semantic shared roles are mapped regardless of asset-specific bone names.
// Intermediate unmapped joints retain destination bind transforms.
class HumanoidRetargeter {
public:
    static HumanoidRetargeter compile(HumanoidAvatar src,HumanoidAvatar dst) {
        if (!src.model || !dst.model)
            throw std::invalid_argument("humanoid retarget: missing avatar");
        HumanoidRetargeter r;
        r.src_=std::move(src);r.dst_=std::move(dst);
        for(size_t i=0;i<kHumanoidBoneCount;++i)
            if(r.src_.nodes[i]>=0 && r.dst_.nodes[i]>=0)
                r.pairs_.push_back({r.src_.nodes[i],r.dst_.nodes[i],HumanoidBone(i)});
        for(const auto& n:r.src_.model->nodes)r.sourceParents_.push_back(n.parent);
        for(const auto& n:r.dst_.model->nodes)r.targetParents_.push_back(n.parent);
        r.sourceForTarget_.assign(r.dst_.model->nodes.size(),-1);
        for(const auto& pair:r.pairs_)r.sourceForTarget_[size_t(pair.target)]=pair.source;
        r.heightScale_=fledge::figureGrowth(*r.src_.model,r.src_.nodes,*r.dst_.model,r.dst_.nodes);
        return r;
    }
    float heightScale() const {return heightScale_;}
    void evaluate(const render::Pose& source,render::Pose& destination,
                  bool copyRootTranslation=true,bool copyPelvisTranslation=true) const {
        const auto& sm=*src_.model;const auto& dm=*dst_.model;
        if(source.size()!=sm.nodes.size())
            throw std::invalid_argument("humanoid retarget: wrong source pose");
        render::bindPose(dm,destination);
        // Turns in the space of the model, so that children make up for what
        // their parents were given: engine/fledge/figure_map.fdg.
        fledge::actFigure({src_.bindWorld,sourceParents_,sm.order},{dst_.bindWorld,targetParents_,dm.order},
            sourceForTarget_,source,destination);
        for(const auto& pair:pairs_) {
            const bool root=pair.role==HumanoidBone::Root;
            const bool hips=pair.role==HumanoidBone::Hips;
            if((root && copyRootTranslation)||(hips && copyPelvisTranslation)) {
                const auto& s=source[size_t(pair.source)];
                const auto& sourceBind=sm.nodes[size_t(pair.source)];
                destination[size_t(pair.target)].t+=
                    (s.t-sourceBind.t)*heightScale_;
            }
        }
    }
    // Optional post-retarget stance correction via existing generic IK.
    // Reuses the same hip/knee/foot solver as other Nemi rigs.
    void placeFeet(render::Pose& pose,
        const std::map<HumanoidBone,render::float3>& targets,
        render::float3 leftPole={-1,0,0},
        render::float3 rightPole={1,0,0},
        float weight=1.f) const {
        const auto& m=*dst_.model;
        std::vector<render::mat4> world;
        render::worldMatrices(m,pose,world);
        for(auto side:{HumanoidBone::LeftFoot,HumanoidBone::RightFoot}) {
            auto target=targets.find(side);
            if(target==targets.end())continue;
            const bool left=side==HumanoidBone::LeftFoot;
            const int hip=dst_.node(left?HumanoidBone::LeftUpperLeg:HumanoidBone::RightUpperLeg);
            const int knee=dst_.node(left?HumanoidBone::LeftLowerLeg:HumanoidBone::RightLowerLeg);
            const int foot=dst_.node(side);
            if(hip<0||knee<0||foot<0)continue;
            if(m.nodes[size_t(knee)].parent!=hip || m.nodes[size_t(foot)].parent!=knee)
                continue; // only a direct chain is supported by this solver
            render::solveTwoBoneIK(m,pose,world,hip,knee,foot,target->second,
                                  left?leftPole:rightPole,weight);
        }
    }
private:
    struct Pair {int source,target;HumanoidBone role;};
    HumanoidAvatar src_,dst_;
    std::vector<Pair> pairs_;
    std::vector<int> sourceParents_,targetParents_,sourceForTarget_;
    float heightScale_=1.f;
};
} // namespace nemi::lib::animation
