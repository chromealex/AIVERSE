#pragma once
#include "Carry.h"

namespace aiverse::lib::mechanics {

// Camera parameters admitted by the simulation owner. Angles in turns,
// position and axial depth in metres. Rendering resolution is irrelevant.
struct ParallaxView {
    Vec3 eye{};
    Real yaw{}, pitch{}, verticalFov = Real::fromRatio(1, 4);
};
struct ParallaxLimits {
    Real minDepth = Real::fromRatio(1, 10), maxDepth = 1000_fx;
    Real minScale = Real::fromRatio(1, 10), maxScale = 10_fx;
};
struct ParallaxPlacement {
    int64_t object = 0;
    Vec3 center{}, half{};
    Real scale{};
};

inline bool valid(const ParallaxView& view) {
    constexpr auto quarter = Real::fromRatio(1, 4);
    return physBounded(view.eye) && view.yaw >= -1_fx && view.yaw <= 1_fx &&
        view.pitch >= -quarter && view.pitch <= quarter &&
        view.verticalFov >= Real::fromRatio(1, 36) && view.verticalFov <= Real::fromRatio(4, 9);
}
inline bool valid(const ParallaxLimits& l) {
    return l.minDepth >= Real::fromRatio(1, 100) && l.minDepth <= l.maxDepth &&
           l.maxDepth <= kPhysCoordLimit && l.minScale > Real{} &&
           l.minScale <= l.maxScale && l.maxScale <= 1000_fx;
}

// GPU-TWIN: exempt — one admitted placement proposal per command.
// SIMD: exempt — scalar validation of one carried object.
// Preserve the apparent height of a camera-facing slice at the prop's centre.
// This is a geometric proposal. Occupancy, sight and rights still require
// checks by the host at the tick of the eventual placement.
[[nodiscard]] inline std::optional<ParallaxPlacement> previewParallax(
        const CarryableDef& prop, const CarryObjectPose& current,
        const ParallaxView& from, const ParallaxView& to, Real depth,
        const ParallaxLimits& limits = {}) {
    if (!valid(prop) || current.id != prop.id || !physBounded(current.position) ||
        !valid(from) || !valid(to) || !valid(limits)) return std::nullopt;
    const auto sourceRay = physForward(from.yaw, from.pitch);
    const auto targetRay = physForward(to.yaw, to.pitch);
    const auto sourceDepth = (current.position - from.eye).dot(sourceRay);
    auto inRange = [&](Real d) { return d >= limits.minDepth && d <= limits.maxDepth; };
    if (!inRange(sourceDepth) || !inRange(depth)) return std::nullopt;
    auto radius = [](Vec3 ray, Vec3 half) {
        return fxAbs(ray.x)*half.x + fxAbs(ray.y)*half.y + fxAbs(ray.z)*half.z;
    };
    if (sourceDepth <= radius(sourceRay, prop.half)) return std::nullopt;
    const auto oldSpan = sourceDepth * fxTanTurns(from.verticalFov / 2_fx);
    const auto newSpan = depth * fxTanTurns(to.verticalFov / 2_fx);
    if (!(oldSpan > Real{} && newSpan > Real{})) return std::nullopt;
    const auto scale = newSpan / oldSpan;
    if (!(scale >= limits.minScale && scale <= limits.maxScale)) return std::nullopt;
    const auto center = to.eye + targetRay * depth;
    const auto half = prop.half * scale;
    if (!physHalf(half) || depth <= radius(targetRay, half) ||
        !physBounded(center - half) || !physBounded(center + half)) return std::nullopt;
    return ParallaxPlacement{prop.id, center, half, scale};
}

} // namespace aiverse::lib::mechanics
