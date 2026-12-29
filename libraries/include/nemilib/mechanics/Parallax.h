#pragma once
#include <engine/nav/OffMeshLinks.h>
#include "Carry.h"
#include "engine/mechanics/fledge/Portals.h"
#include "engine/core/ECS.h"
#include <utility>

namespace nemi::lib::mechanics {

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

// The rules are in engine/fledge/parallax.fdg.
namespace parallax {
inline std::array<Real, 6> row(const ParallaxView& v) { return {v.eye.x, v.eye.y, v.eye.z, v.yaw, v.pitch, v.verticalFov}; }
inline std::array<Real, 4> row(const ParallaxLimits& l) { return {l.minDepth, l.maxDepth, l.minScale, l.maxScale}; }
inline std::array<Real, 20> question(const CarryObjectPose& current, const ParallaxView& from,
        const ParallaxView& to, Real depth, const ParallaxLimits& limits) {
    return {current.position.x, current.position.y, current.position.z,
            from.eye.x, from.eye.y, from.eye.z, from.yaw, from.pitch, from.verticalFov,
            to.eye.x, to.eye.y, to.eye.z, to.yaw, to.pitch, to.verticalFov,
            depth, limits.minDepth, limits.maxDepth, limits.minScale, limits.maxScale};
}
inline ParallaxPlacement placement(int64_t object, const std::array<Real, 7>& n) {
    return {object, {n[0], n[1], n[2]}, {n[3], n[4], n[5]}, n[6]};
}
} // namespace parallax

inline bool valid(const ParallaxView& view) { return fledge::soundParallaxView(parallax::row(view)); }
inline bool valid(const ParallaxLimits& l) { return fledge::soundParallaxLimits(parallax::row(l)); }

// GPU-TWIN: exempt — one admitted placement proposal per command.
// SIMD: exempt — scalar validation of one carried object.
// Preserve the apparent height of a camera-facing slice at the prop's centre.
// This is a geometric proposal. Occupancy, sight and rights still require
// checks by the host at the tick of the eventual placement.
[[nodiscard]] inline std::optional<ParallaxPlacement> previewParallax(
        const CarryableDef& prop, const CarryObjectPose& current,
        const ParallaxView& from, const ParallaxView& to, Real depth,
        const ParallaxLimits& limits = {}) {
    std::array<Real, 7> out{};
    if (!fledge::previewPlacement(detail_carry::words(prop.id, prop), detail_carry::numbers(prop), current.id,
            parallax::question(current, from, to, depth, limits), out)) return std::nullopt;
    return parallax::placement(prop.id, out);
}

enum class ParallaxRefusal { None, InvalidProposal, StaleProp, Occupied, Obscured, Unsupported, OwnershipDenied, StaleSupport, PublishFailed };
struct ParallaxReview {
    ParallaxRefusal reason = ParallaxRefusal::InvalidProposal;
    std::optional<ParallaxPlacement> placement{};
    uint32_t support = 0;
    uint64_t supportGeneration = 0;
};

// GPU-TWIN: exempt — one placement query through the shared spatial owner.
// SIMD: exempt — ordered validation of a single command.
// The proposed volume must be free, both centres visible from their respective
// views, and the centre of the base supported by a walkable surface.
[[nodiscard]] inline ParallaxReview checkParallaxPlacement(
        const world::SpatialWorld& space, uint64_t generation, const CarryableDef& prop,
        const CarryObjectPose& current, const ParallaxView& from, const ParallaxView& to,
        Real depth, const ParallaxLimits& limits = {}, Real supportGap = Real::fromRatio(1, 100)) {
    struct Look : fledge::ParallaxWorld<Real> {
        const world::SpatialWorld& space;
        uint32_t prop;
        uint64_t generation;
        Look(const world::SpatialWorld& s, uint32_t p, uint64_t g) : space(s), prop(p), generation(g) {
            this->world = this;
            this->look = [](void* self, int32_t what) { return static_cast<Look*>(self)->answer(what); };
        }
        int64_t answer(int32_t what) {
            auto& a = this->ask;
            if (what == 0) {
                if (!generation || !space.isBoxCollider(prop) || space.colliderGeneration(prop) != generation) return -1;
                const auto box = space.colliders().at(prop).bounds;
                a[0] = box.min.x, a[1] = box.min.y, a[2] = box.min.z, a[3] = box.max.x, a[4] = box.max.y, a[5] = box.max.z;
                return 0;
            }
            const WorldCollision collision(space);
            const uint32_t ignore[]{prop};
            const Vec3 first{a[0], a[1], a[2]}, second{a[3], a[4], a[5]};
            if (what == 1) return collision.overlapping({first, second}, ignore).empty() ? -1 : 0;
            const auto hit = collision.sweep(first, second, {}, ignore);
            a[10] = hit.normal.x, a[11] = hit.normal.y, a[12] = hit.normal.z;
            return hit.hit ? int64_t(hit.id) : -1;
        }
    } look(space, prop.collider, generation);
    std::array<Real, 7> out{};
    const auto verdict = fledge::reviewPlacement(detail_carry::words(prop.id, prop), detail_carry::numbers(prop), current.id,
        parallax::question(current, from, to, depth, limits), out, supportGap, look);
    if (verdict.reason) return {ParallaxRefusal(verdict.reason)};
    const auto support = uint32_t(verdict.support);
    return {ParallaxRefusal::None, parallax::placement(prop.id, out), support, space.colliderGeneration(support)};
}


enum class ParallaxMass { KeepMass, KeepDensity };
struct ParallaxRequest {
    Entity entity;
    uint64_t generation;
    uint32_t support;
    uint64_t supportGeneration;
    Real depth;
};

// Exclusive host phase. Resolve the player's live views, rights (including
// carry/flight locks) and the dedicated top-surface navigation link locally.
// Only the free object's instance components may change, never asset defaults.
// GPU-TWIN: exempt — confirm one object placement through SpatialWorld.
// SIMD: exempt — serial arbitration of a single collider generation.
template<class Authorize>
[[nodiscard]] ParallaxReview confirmParallaxPlacement(
        World& ecs, world::SpatialWorld& space, const ParallaxRequest& request,
        const ParallaxView& from, const ParallaxView& to, const ParallaxLimits& limits,
        ParallaxMass policy, nav::NavLink& link, Authorize authorize) {
    using R = ParallaxRefusal;
    if (!ecs.alive(request.entity) || !authorize(std::as_const(ecs), request.entity))
        return {R::OwnershipDenied};
    auto* prop = ecs.tryGet<CarryableDef>(request.entity);
    auto* current = ecs.tryGet<CarryObjectPose>(request.entity);
    if (!prop || !current || space.colliderGeneration(prop->collider) != request.generation)
        return {R::StaleProp};
    const auto review = checkParallaxPlacement(space, request.generation, *prop, *current,
                                               from, to, request.depth, limits);
    if (!review.placement) return review;
    if (request.support != review.support || request.supportGeneration != review.supportGeneration)
        return {R::StaleSupport};
    const auto& plan = *review.placement;
    auto staged = *prop;
    staged.half = plan.half;
    if (policy == ParallaxMass::KeepDensity) {
        auto numbers = detail_carry::numbers(staged);
        if (!fledge::makeDenser(detail_carry::words(staged.id, staged), numbers, plan.scale)) return {};
        staged.mass = numbers[0];
    } else if (policy != ParallaxMass::KeepMass) return {};
    auto route = link;
    route.from = plan.center + Vec3{-plan.half.x, plan.half.y, {}};
    route.to = plan.center + Vec3{plan.half.x, plan.half.y, {}};
    route.enabled = true;
    if (!nav::valid(route)) return {};
    if (!space.applyBoxBatch({{prop->collider, request.generation, physBox(plan.center, plan.half)}}))
        return {R::PublishFailed};
    *prop = staged;
    current->position = plan.center;
    link = route;
    return review;
}

} // namespace nemi::lib::mechanics
