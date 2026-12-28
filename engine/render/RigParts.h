// For the .cpp files that call the rigs in Fledge (engine/fledge/rig_settings.fdg): the compiled settings, and the world around a model.
#pragma once
#include "AnimationRig.h"
#include "FullBodyIK.h"
#include "PoseCalls.h"
#include <cmath>

namespace nemi::render {
// The names say which parameter of the host gives a value for each update; an empty one: there is none.
struct TouchParts {
    TouchRules rules{};
    std::vector<TouchFoot> feet;
    std::vector<std::string> plants;
    std::vector<TouchRod> rods;
    std::vector<TouchThing> things;
    std::vector<std::string> places;
    std::vector<TouchMass> masses;
};

struct Skeleton {
    std::vector<int> parents, order;
};

struct BodyParts {
    struct Names { std::string target, angles, weight; };
    BodyRules rules{};
    std::vector<BodyJoint> joints;
    std::vector<BodyWish> wishes;
    std::vector<Names> names;
    std::shared_ptr<const Skeleton> skeleton;
    std::shared_ptr<TouchParts> touches;
};

struct WalkParts {
    WalkRules rules{};
    std::vector<WalkLeg> legs;
    std::vector<std::string> on;
    std::string velocity, holds, again, height, tilt;
    std::shared_ptr<const Skeleton> skeleton;
    TouchParts touches;
    std::shared_ptr<BodyParts> body;
};

struct MoveParts {
    RigMove move{};
    std::string weight, place, angles, size, target, pole;
    std::shared_ptr<BodyParts> body;
    std::shared_ptr<WalkParts> walk;
};

std::shared_ptr<const Skeleton> skeletonOf(const Model& model);

// The units of a rig, or with `walks` one walking body. Throws std::runtime_error.
std::vector<MoveParts> readRig(const Model& model, const std::shared_ptr<const Skeleton>& skeleton, const Json& settings,
                               const AnimationParameters& parameters, bool walks);

inline float3 engineVector(vec3 v) { return {v.x, v.y, v.z}; }

inline float valueOf(const AnimationParameters& p, const std::string& name, float other) {
    const auto i = p.values.find(name);
    return i == p.values.end() ? other : i->second;
}

inline float finiteValueOf(const AnimationParameters& p, const std::string& name, float other) {
    const float v = valueOf(p, name, other);
    return std::isfinite(v) ? v : other;
}

// Null: there is no such parameter, or it is not finite.
inline const float3* vectorOf(const AnimationParameters& p, const std::string& name) {
    const auto i = p.vectors.find(name);
    if (i == p.vectors.end() || !std::isfinite(i->second.x) || !std::isfinite(i->second.y) || !std::isfinite(i->second.z)) return nullptr;
    return &i->second;
}

inline vec3 vectorOf(const AnimationParameters& p, const std::string& name, vec3 other) {
    const float3* v = vectorOf(p, name);
    return v ? given(*v) : other;
}

// The things of the settings where they are now.
std::vector<TouchThing> thingsOf(const TouchParts& parts, const AnimationParameters& p);

// The questions to the host.
struct TouchCalls {
    const AnimationEnvironment* environment;
    explicit TouchCalls(const AnimationParameters& p) : environment(p.environment.get()) {}
    TouchHost host() const;
    fl_fn_vec3_vec3__TouchHit ray() const;
    fl_fn_vec3_f32__TouchHit ball() const;
    fl_fn_u64__TouchFrame surface() const;
};

static_assert(sizeof(AnimationContactState::Foot) == sizeof(Planted) && offsetof(AnimationContactState::Foot, planted) == offsetof(Planted, planted));
static_assert(sizeof(AnimationContactReport) == sizeof(TouchReport) && offsetof(AnimationContactReport, stable) == offsetof(TouchReport, steady));
} // namespace nemi::render
