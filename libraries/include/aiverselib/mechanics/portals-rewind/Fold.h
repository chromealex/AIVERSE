#pragma once
#include <aiverselib/mechanics/PortalsRewind.h>

namespace aiverse::lib::mechanics {

// A point on a linked surface. Local x is right, y is up, z must be zero.
// The portal owner supplies current geometry and the open state on each call.
struct FoldPoint {
    int64_t surface = 0;
    Vec3 local{}, world{};
};

namespace fold {
inline constexpr Real tolerance = Real::fromRatio(1, 1000);

inline bool surface(const Portal& p) {
    constexpr auto smallest = Real::fromRatio(1, 100);
    constexpr auto unitError = Real::fromRatio(1, 4096);
    return p.open && p.speedScale == 1_fx && p.halfWidth >= smallest && p.halfWidth <= 1000_fx &&
           p.halfHeight >= smallest && p.halfHeight <= 1000_fx &&
           policyBounded(p.up, 1_fx) && policyBounded(p.normal, 1_fx) && valid(p) &&
           fxAbs(p.normal.lengthSq() - 1_fx) <= unitError && fxAbs(p.up.lengthSq() - 1_fx) <= unitError &&
           fxAbs(p.normal.dot(p.up)) <= unitError;
}

// Use the portal owner's point mapping and reject a frame when either
// direction disagrees with the rectangular seam by more than one millimetre.
inline bool matches(const Portal& a, const Portal& b, Vec3 pointA, Vec3 pointB) {
    return policyBounded(portalTransformPoint(a, b, pointA) - pointB, tolerance) &&
           policyBounded(portalTransformPoint(b, a, pointB) - pointA, tolerance);
}
inline Vec3 opposite(Vec3 local) { return {-local.x, local.y, {}}; }
inline Vec3 position(const Portal& p, Vec3 local) { return p.center + fromPortalLocal(p, local); }
} // namespace fold

// GPU-TWIN: exempt — validate one requested seam and its four corners.
// SIMD: exempt — early-out checks on a single linked pair.
[[nodiscard]] inline std::optional<FoldPoint> mapFoldPoint(
        const PortalSet& portals, int64_t source, Vec3 local) {
    const auto first = portals.find(source);
    if (first == portals.end()) return std::nullopt;
    const auto& a = first->second;
    if (a.id != source || !fold::surface(a) || local.z != Real{} ||
        !(local.x >= -a.halfWidth && local.x <= a.halfWidth &&
          local.y >= -a.halfHeight && local.y <= a.halfHeight)) return std::nullopt;
    const auto second = portals.find(a.link);
    if (second == portals.end()) return std::nullopt;
    const auto& b = second->second;
    if (b.id != a.link || b.link != a.id || !fold::surface(b) ||
        a.halfWidth != b.halfWidth || a.halfHeight != b.halfHeight ||
        policyBounded(a.center - b.center, fold::tolerance)) return std::nullopt;
    for (auto x : {-a.halfWidth, a.halfWidth}) {
        for (auto y : {-a.halfHeight, a.halfHeight}) {
            const Vec3 left = fold::position(a, {x, y, {}});
            const Vec3 right = fold::position(b, {-x, y, {}});
            if (!policyBounded(left) || !policyBounded(right) ||
                !fold::matches(a, b, left, right)) return std::nullopt;
        }
    }
    const auto here = fold::position(a, local);
    const auto exitLocal = fold::opposite(local);
    const auto there = fold::position(b, exitLocal);
    if (!policyBounded(here) || !policyBounded(there) ||
        !fold::matches(a, b, here, there)) return std::nullopt;
    return FoldPoint{b.id, exitLocal, there};
}

} // namespace aiverse::lib::mechanics
