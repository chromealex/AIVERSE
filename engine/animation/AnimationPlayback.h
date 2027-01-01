// Pure animation presentation policies: clip notifies and extract-only root motion.
// The numbers are in engine/fledge/root_motion.fdg.
// Never apply root deltas to authoritative gameplay transforms here.
#pragma once
#include "engine/animation/fledge/PoseChange.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi::lib::animation {

struct AnimationNotifyKey {
    float time = 0; // seconds in clip
    std::string name;
};
struct AnimationNotifyEvent {
    std::string name;
    double absoluteTime = 0; // unwrapped animation time
    int64_t cycle = 0;
    size_t keyIndex = 0;
};

// (from, to] crossing rule: an event fires once at the time crossed.
// Both clocks are UNWRAPPED seconds. For a newly started clip, use
// from=-epsilon if time-zero notifies should fire. Backwards seek emits none.
// Nullopt signals invalid keys, bad clock, or exceeding maxEvents (no partial
// delivery). Never drive authoritative hit/damage from these view events.
inline std::optional<std::vector<AnimationNotifyEvent>> clipNotifies(
        std::span<const AnimationNotifyKey> keys, float duration,
        double from, double to, bool loop, size_t maxEvents=4096) {
    if (maxEvents>1000000) return std::nullopt;
    thread_local std::vector<float> times;
    thread_local std::vector<fledge::PassedMark> marks(16);
    times.clear();
    // A mark without a name counts as one at no time: the whole list is refused if time goes on.
    for (const auto& key:keys)
        times.push_back(key.name.empty()?std::numeric_limits<float>::quiet_NaN():key.time);
    const int many=fledge::passedMarks(times,duration,from,to,loop,int(maxEvents),marks);
    if (many<0) return std::nullopt;
    std::vector<AnimationNotifyEvent> events;
    events.reserve(size_t(many));
    for (int i=0;i<many;++i) {
        const auto& m=marks[size_t(i)];
        events.push_back({keys[size_t(m.key)].name,m.time,m.cycle,size_t(m.key)});
    }
    return events;
}

// A rigid root transform expressed in MODEL space. Clients decide whether
// this is purely visual or a request sent to their authoritative motor.
struct RootMotionTransform {
    render::float3 position{};
    render::quat rotation{};
};
inline RootMotionTransform fromSpot(const fledge::RootSpot& a) { return {a.place,a.turn}; }
inline RootMotionTransform composeRoot(const RootMotionTransform& a,
                                       const RootMotionTransform& b) {
    return fromSpot(fledge::rootThen({a.position,a.rotation},{b.position,b.rotation}));
}
inline RootMotionTransform inverseRoot(const RootMotionTransform& a) {
    return fromSpot(fledge::rootUndone({a.position,a.rotation}));
}
inline RootMotionTransform rootPower(RootMotionTransform base,uint64_t n) {
    return fromSpot(fledge::rootTimes({base.position,base.rotation},n));
}
inline std::optional<RootMotionTransform> sampleRootAt(
        const render::Model& model, const render::AnimClip& clip,
        int bone, float seconds) {
    if (bone<0 || size_t(bone)>=model.nodes.size() ||
        model.order.size()!=model.nodes.size() || !std::isfinite(seconds))
        return std::nullopt;
    render::Pose pose;
    render::bindPose(model,pose);
    render::sampleClip(clip,seconds,pose);
    std::vector<render::mat4> matrices;
    render::worldMatrices(model,pose,matrices);
    const auto& m=matrices[size_t(bone)];
    const auto rotation=render::rotationOf(m);
    const render::float3 p{m.at(0,3),m.at(1,3),m.at(2,3)};
    for (float v:{p.x,p.y,p.z,rotation.x,rotation.y,rotation.z,rotation.w})
        if (!std::isfinite(v)) return std::nullopt;
    return RootMotionTransform{p,rotation};
}

// Unwraps a looping clip by composing its end/start rigid transform.
// Unlike naive subtraction of samples, this handles crossing arbitrary
// numbers of loop boundaries and accumulated root turns. Returns an
// entity-local delta; it is NEVER applied to Simulation automatically.
inline std::optional<RootMotionTransform> extractClipRootDelta(
        const render::Model& model, const render::AnimClip& clip,
        int rootNode, double from, double to, bool loop) {
    if (!std::isfinite(from) || !std::isfinite(to) ||
        from<0 || to<0 || from>1.e8 || to>1.e8 ||
        !std::isfinite(clip.duration) || clip.duration<=0)
        return std::nullopt;
    const auto at=[&](double t,int64_t& rounds)->std::optional<fledge::RootSpot> {
        rounds=loop?int64_t(std::floor(t/clip.duration)):0;
        const float local=loop
            ?std::clamp(float(t-double(rounds)*double(clip.duration)),0.f,clip.duration)
            :float(std::min(t,double(clip.duration)));
        const auto s=sampleRootAt(model,clip,rootNode,local);
        if (!s) return std::nullopt;
        return fledge::RootSpot{s->position,s->rotation};
    };
    int64_t before=0,after=0,none=0;
    const auto a=at(from,before),b=at(to,after);
    if (!a || !b) return std::nullopt;
    if (!loop) return fromSpot(fledge::rootThen(fledge::rootUndone(*a),*b));
    const auto first=at(0,none);
    const auto last=sampleRootAt(model,clip,rootNode,clip.duration);
    if (!first || !last) return std::nullopt;
    return fromSpot(fledge::rootMoved(*first,{last->position,last->rotation},before,*a,after,*b));
}
} // namespace nemi::lib::animation
