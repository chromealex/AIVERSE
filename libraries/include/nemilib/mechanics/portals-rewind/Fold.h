#pragma once
#include <engine/nav/OffMeshLinks.h>
#include <nemilib/mechanics/PortalsRewind.h>

namespace nemi::lib::mechanics {

// A point on a linked surface. Local x is right, y is up, z must be zero.
// The portal owner supplies current geometry and the open state on each call.
struct FoldPoint {
    int64_t surface = 0;
    Vec3 local{}, world{};
};

// The rules are in engine/fledge/portals.fdg.
namespace fold {
inline constexpr Real tolerance = Real::fromRatio(1, 1000);

// The seam and its other side; nothing if one of them is missing.
inline std::optional<fledge::SeamRows<Real>> rows(const PortalSet& portals, int64_t source) {
    const auto first = portals.find(source);
    if (first == portals.end()) return {};
    const auto second = portals.find(first->second.link);
    if (second == portals.end() || first->second.id != source || second->second.id != first->second.link) return {};
    fledge::SeamRows<Real> r{{}, portalDetail::both(first->second, second->second)};
    const auto a = portalDetail::words(source, first->second), b = portalDetail::words(second->first, second->second);
    std::ranges::copy(b, std::ranges::copy(a, r.words.begin()).out);
    return r;
}
template<class Resident> struct Around : fledge::SeamWorld<Real> {
    explicit Around(const Resident& r) : resident(&r) {
        this->world = this;
        this->loaded = [](void* self, int32_t) -> bool {
            const auto& w = *static_cast<Around*>(self);
            return (*w.resident)(Vec3{w.ask[0], w.ask[1], w.ask[2]});
        };
    }
    Around(const Around&) = delete;
    Around& operator=(const Around&) = delete;
    const Resident* resident;
};
inline Vec3 at(const Real* n) { return {n[0], n[1], n[2]}; }
} // namespace fold

// GPU-TWIN: exempt — validate one requested seam and its four corners.
// SIMD: exempt — early-out checks on a single linked pair.
[[nodiscard]] inline std::optional<FoldPoint> mapFoldPoint(
        const PortalSet& portals, int64_t source, Vec3 local) {
    const auto seam = fold::rows(portals, source);
    std::array<Real, 6> n{local.x, local.y, local.z};
    if (!seam || !fledge::beyondSeam<Real>(*seam, n)) return std::nullopt;
    return FoldPoint{seam->words[4], fold::at(n.data()), fold::at(n.data() + 3)};
}

// Keep one budget per travelling object or trace for the entire tick.
// Persist it alongside the owner's motion if a trace spans a save boundary.
struct FoldBudget {
    static constexpr uint8_t limit = 8;
    uint32_t tick = 0;
    uint8_t used = 0;
};
inline void io(Archive& ar, FoldBudget& budget) {
    ar(budget.tick, budget.used);
    if (budget.used > FoldBudget::limit) ar.fail();
}

struct FoldSegment { Vec3 start{}, end{}; };
namespace fold {
enum class Kind : int32_t { Ray, Projectile, Body };
struct Traveller {
    FoldSegment path;
    Vec3 velocity{}, facing{}, up{};
    Real radius{};
};

// GPU-TWIN: exempt — dispatch one crossing selected by the spatial owner.
// SIMD: exempt — serial admission and the existing portal frame operations.
inline bool traverse(const PortalSet& set, int64_t seam, Kind kind, Traveller& t,
        uint32_t tick, FoldBudget& budget, fledge::SeamWorld<Real>* world = nullptr) {
    const auto doors = rows(set, seam);
    if (!doors) return false;
    std::array<Real, 16> n{t.path.start.x, t.path.start.y, t.path.start.z, t.path.end.x, t.path.end.y, t.path.end.z,
        t.velocity.x, t.velocity.y, t.velocity.z, t.facing.x, t.facing.y, t.facing.z, t.up.x, t.up.y, t.up.z, t.radius};
    std::array<int64_t, 2> spent{budget.tick, budget.used};
    if (!fledge::passSeam<Real>(*doors, n, int32_t(kind), tick, spent, world)) return false;
    t = {{at(n.data()), at(n.data() + 3)}, at(n.data() + 6), at(n.data() + 9), at(n.data() + 12), t.radius};
    budget = {uint32_t(spent[0]), uint8_t(spent[1])};
    return true;
}
inline std::optional<FoldSegment> move(const PortalSet& set, int64_t seam, Vec3 start, PortalBody& body, Vec3& up,
        Real radius, uint32_t tick, FoldBudget& budget, fledge::SeamWorld<Real>* world = nullptr) {
    Traveller t{{start, body.position}, body.velocity, body.facing, up, radius};
    if (body.id <= 0 || !traverse(set, seam, Kind::Body, t, tick, budget, world)) return {};
    body.position = t.path.end;
    body.velocity = t.velocity;
    body.facing = t.facing;
    up = t.up;
    return t.path;
}
} // namespace fold

// The caller resolves the nearest seam before each step and queries the
// returned remaining segment again. No additional motion integration here.
[[nodiscard]] inline std::optional<FoldSegment> foldRay(const PortalSet& set,
        int64_t seam, FoldSegment ray, uint32_t tick, FoldBudget& budget) {
    fold::Traveller t{ray};
    if (!fold::traverse(set, seam, fold::Kind::Ray, t, tick, budget)) return {};
    return t.path;
}

[[nodiscard]] inline std::optional<FoldSegment> foldBody(const PortalSet& set,
        int64_t seam, Vec3 start, PortalBody& body, Vec3& up, Real radius,
        uint32_t tick, FoldBudget& budget) {
    return fold::move(set, seam, start, body, up, radius, tick, budget);
}

[[nodiscard]] inline std::optional<FoldSegment> foldProjectile(const PortalSet& set,
        int64_t seam, Vec3 start, ProjectileState& projectile, const ProjectileConfig& config,
        uint32_t tick, FoldBudget& budget) {
    if (!projectile.alive || !valid(projectile) || projectile.age >= config.lifetime ||
        config.radius > 2_fx) return {};
    fold::Traveller t{{start, projectile.position}, projectile.velocity, {}, {}, config.radius};
    if (!fold::traverse(set, seam, fold::Kind::Projectile, t, tick, budget)) return {};
    projectile.position = t.path.end;
    projectile.velocity = t.velocity;
    return t.path;
}

// Refresh at seam and residency changes, before navigation or visibility queries.
// The host supplies the same authoritative availability predicate as movement.
// A disabled link is opaque. Never keep a second visibility flag.
// GPU-TWIN: exempt — one host link update under exclusive world access.
// SIMD: exempt — one selected seam and a serial residency query.
template<class Resident>
[[nodiscard]] inline bool refreshFoldLink(const PortalSet& set, int64_t seam,
        nav::NavLink& link, const Resident& resident) {
    link.enabled = false;
    const auto doors = fold::rows(set, seam);
    std::array<Real, 6> ends{};
    fold::Around around(resident);
    if (!doors || !fledge::wayOfSeam<Real>(*doors, {link.id, link.traverseTicks}, {link.cost, link.arcHeight}, ends, around)) return false;
    link.from = fold::at(ends.data());
    link.to = fold::at(ends.data() + 3);
    link.kind = nav::LinkKind::Teleport;
    link.bidirectional = true;
    link.enabled = true;
    return true;
}

// Query through the same gate as navigation. Refresh before the visibility
// pass and reject a point if it lies outside the loaded part of the seam.
template<class Resident>
[[nodiscard]] inline std::optional<FoldPoint> visibleFoldPoint(
        const PortalSet& set, int64_t seam, const nav::NavLink& link,
        Vec3 local, const Resident& resident) {
    if (!link.enabled || link.kind != nav::LinkKind::Teleport) return {};
    const auto doors = fold::rows(set, seam);
    std::array<Real, 6> n{local.x, local.y, local.z};
    fold::Around around(resident);
    if (!doors || !fledge::seenBeyond<Real>(*doors, n, {link.from.x, link.from.y, link.from.z, link.to.x, link.to.y, link.to.z}, around)) return {};
    return FoldPoint{doors->words[4], fold::at(n.data()), fold::at(n.data() + 3)};
}

struct FoldRequest {
    // The host invalidates this revision on geometry, pairing or residency changes.
    uint64_t revision;
    int64_t seam, body;
    uint32_t tick;
    FoldBudget budget;
    FoldSegment path;
};

// Only the navigation/visibility gate may change on rejection. A missing
// destination, including the remaining displacement, cannot consume a crossing.
template<class Resident>
[[nodiscard]] inline std::optional<FoldSegment> confirmFoldBody(
        const PortalSet& set, int64_t seam, nav::NavLink& link, const Resident& resident,
        uint64_t revision, const FoldRequest& request, uint32_t tick,
        Vec3 start, PortalBody& body, Vec3& up, Real radius, FoldBudget& budget) {
    if (!refreshFoldLink(set, seam, link, resident) || !revision || request.revision != revision ||
        request.seam != seam || request.tick != tick || request.body != body.id ||
        request.budget.tick != budget.tick || request.budget.used != budget.used ||
        !(request.path.start == start) || !(request.path.end == body.position)) return {};
    fold::Around around(resident);
    return fold::move(set, seam, start, body, up, radius, tick, budget, &around);
}

} // namespace nemi::lib::mechanics
