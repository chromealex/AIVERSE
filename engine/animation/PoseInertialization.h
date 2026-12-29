// Per-bone inertialization: decaying positional/angular offsets with initial
// relative velocity and zero residual/velocity at the end of the transition.
// The numbers are in engine/fledge/pose_change.fdg. Presentation-only: host provides source/target pose and optional velocities.
#pragma once
#include "engine/animation/fledge/PoseChange.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::lib::animation {
struct BonePoseVelocity {
    render::float3 translation{},angular{},scale{};
    std::array<float,render::kMaxMorphTargets> morph{};
};
struct PoseRecoveryState {
    struct Node {
        render::float3 translation{},vTranslation{},angular{},vAngular{},scale{},vScale{};
        std::array<float,render::kMaxMorphTargets> morph{},vMorph{};
    };
    std::vector<Node> nodes_;
    float duration_=0,time_=0;
};

static_assert(sizeof(PoseRecoveryState::Node)==fledge::kLeftNumbers*sizeof(float) && sizeof(BonePoseVelocity)==73*sizeof(float));

class PoseInertializer {
    PoseRecoveryState playback_;
    static std::span<const float> numbers(const std::vector<BonePoseVelocity>& list) {
        return {reinterpret_cast<const float*>(list.data()),list.size()*(sizeof(BonePoseVelocity)/sizeof(float))};
    }
public:
    void begin(const render::Pose& outgoing,const render::Pose& incoming,float duration,
               const std::vector<BonePoseVelocity>& fromVelocity={},
               const std::vector<BonePoseVelocity>& toVelocity={}) {
        begin(playback_,outgoing,incoming,duration,fromVelocity,toVelocity);
    }
    bool active() const { return active(playback_); }
    void advance(float dt) { advance(playback_,dt); }
    void apply(render::Pose& pose) const { apply(playback_,pose); }
    void reset() { reset(playback_); }

    // Velocities are in local bone space, units/radians per second.
    // Derived sampling velocities must come from the host's prior poses.
    static void begin(PoseRecoveryState& data, const render::Pose& outgoing,const render::Pose& incoming,
               float duration,
               const std::vector<BonePoseVelocity>& fromVelocity={},
               const std::vector<BonePoseVelocity>& toVelocity={}) {
        if (outgoing.size()!=incoming.size() || outgoing.empty() ||
            !std::isfinite(duration) || duration<=0 ||
            (!fromVelocity.empty() && fromVelocity.size()!=outgoing.size()) ||
            (!toVelocity.empty() && toVelocity.size()!=outgoing.size()))
            throw std::invalid_argument("inertialization: invalid pose/velocity");
        data.nodes_.resize(outgoing.size());
        fledge::leavePose(outgoing,incoming,numbers(fromVelocity),numbers(toVelocity),
            {reinterpret_cast<float*>(data.nodes_.data()),data.nodes_.size()*fledge::kLeftNumbers});
        data.duration_=duration;data.time_=0;
    }
    static bool active(const PoseRecoveryState& data) {return !data.nodes_.empty() && data.time_<data.duration_;}
    static void advance(PoseRecoveryState& data, float dt) {
        if (!std::isfinite(dt) || dt<0) return;
        data.time_=std::min(data.duration_,data.time_+dt);
    }
    // Applies decaying offset to an already-evaluated incoming graph pose.
    static void apply(const PoseRecoveryState& data, render::Pose& incoming) {
        if (data.nodes_.empty())return;
        if (incoming.size()!=data.nodes_.size())throw std::invalid_argument("inertialization: pose layout changed");
        fledge::settlePose({reinterpret_cast<const float*>(data.nodes_.data()),data.nodes_.size()*fledge::kLeftNumbers},
            data.time_,data.duration_,incoming);
    }
    static void reset(PoseRecoveryState& data){data.nodes_.clear();data.time_=data.duration_=0;}
};
} // namespace nemi::lib::animation
