#pragma once
// anatomy-damage: deterministic per-tick SPATIUM broadphase over multi-body
// anatomy AABBs (quantized Q47.16 integer coordinates, exact 128-bit rational slab test).
// Derived cache only — rebuild at each publication barrier; never serialize across COW rollback.
// GPU-TWIN: exempt — CPU-authoritative dynamic BVH with exact 128-bit rational slab predicates (ExactRatio) and ordered CPU results (~0.9-1.1 ms/tick for 256 bodies).

#include "AnatomyGeometry.h"
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4456)
#endif
#include "engine/spatial/Bvh.h"
#ifdef _MSC_VER
#pragma warning(pop)
#endif
#include "engine/spatial/ExactIntegerMetric.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <span>
#include <utility>
#include <vector>

namespace nemi::lib::mechanics {

struct AnatomySpatialBodyEntry {
    uint64_t bodyId = 0;
    const AnatomyProfileDef* profile = nullptr;
    const AnatomyBodyState* state = nullptr;
    CombatPose pose{};
    const AnatomyBoxBases* zoneBoxBases = nullptr;
};

class AnatomySpatialIndex final {
public:
    using Tree = algorithms::Bvh<3, uint64_t>;
    using Bounds = Tree::Bounds;
    using Point = Tree::Point;
    using Entry = Tree::Entry;

    void clear() {
        bvh_.build(std::span<const Entry>{}, kLeafMaxEntries, algorithms::BvhBuildPolicy::Sah);
    }

    std::size_t size() const noexcept { return bvh_.size(); }
    std::size_t nodeCount() const noexcept { return bvh_.nodeCount(); }

    // Computes merged inclusive world AABB across all alive shaped zones of one body (anatomy_hits.fdg).
    static bool computeBodyBounds(const AnatomySpatialBodyEntry& entry, Bounds& outBounds) noexcept {
        std::array<int64_t, 6> corners{};
        if (!entry.profile || !entry.state || !anatomyBounds(*entry.profile, *entry.state, entry.pose, entry.zoneBoxBases, corners)) return false;
        outBounds = {{corners[0], corners[1], corners[2]}, {corners[3], corners[4], corners[5]}};
        return true;
    }

    // Rebuilds the SPATIUM integer SAH BVH from all valid alive bodies.
    bool rebuild(std::span<const AnatomySpatialBodyEntry> entries,
                 algorithms::BvhBuildPolicy policy = algorithms::BvhBuildPolicy::Sah) {
        std::vector<Entry> bvhEntries;
        bvhEntries.reserve(entries.size());
        for (const auto& item : entries) {
            if (item.bodyId == 0) return false;
            Bounds b{};
            if (computeBodyBounds(item, b)) {
                bvhEntries.push_back({item.bodyId, b});
            }
        }
        std::sort(bvhEntries.begin(), bvhEntries.end(),
                  [](const Entry& a, const Entry& b) { return a.id < b.id; });
        for (std::size_t i = 1; i < bvhEntries.size(); ++i) {
            if (bvhEntries[i - 1].id == bvhEntries[i].id) return false;
        }
        bvh_.build(bvhEntries, kLeafMaxEntries, policy);
        return true;
    }

    // Sparse incremental update for a single moved body already present in the BVH.
    // Returns false if the body is absent or has no alive shaped zones (leaving its prior
    // broadphase leaf intact until the next rebuild(); callers must filter narrow-phase liveness).
    bool refitBody(const AnatomySpatialBodyEntry& entry) {
        if (entry.bodyId == 0 || bvh_.boundsOf(entry.bodyId) == nullptr) {
            return false;
        }
        Bounds b{};
        if (!computeBodyBounds(entry, b)) {
            return false;
        }
        const Entry update{entry.bodyId, b};
        (void)bvh_.refitChanged(std::span<const Entry>(&update, 1));
        return true;
    }

    // Queries sorted unique bodyIds overlapping an inclusive world Q47.16 AABB.
    void queryAabb(Vec3 minPt, Vec3 maxPt, std::vector<uint64_t>& outBodyIds) const {
        outBodyIds.clear();
        if (bvh_.size() == 0) return;
        const Point lo = toQuantizedPoint(minPt);
        const Point hi = toQuantizedPoint(maxPt);
        const Bounds box{
            {std::min(lo[0], hi[0]), std::min(lo[1], hi[1]), std::min(lo[2], hi[2])},
            {std::max(lo[0], hi[0]), std::max(lo[1], hi[1]), std::max(lo[2], hi[2])}
        };
        bvh_.query(box, outBodyIds);
    }

    // Queries sorted unique bodyIds whose AABB overlaps a radial blast sphere's AABB.
    void queryBlastCandidates(Vec3 blastCenter,
                              Real radius,
                              std::vector<uint64_t>& outBodyIds) const {
        outBodyIds.clear();
        if (bvh_.size() == 0 || radius <= Real{} || !policyBounded(blastCenter)) {
            return;
        }
        const int64_t r = toQuantizedCoord(radius);
        const Point c = toQuantizedPoint(blastCenter);
        bvh_.query({{c[0] - r, c[1] - r, c[2] - r}, {c[0] + r, c[1] + r, c[2] + r}}, outBodyIds);
    }

    // Queries sorted unique bodyIds intersected by Q47.16 segment [rayOrigin, rayEnd]
    // using exact 128-bit rational slab comparisons (spatial::ExactRatio).
    void queryRayCandidates(Vec3 rayOrigin,
                            Vec3 rayEnd,
                            std::vector<uint64_t>& outBodyIds) const {
        outBodyIds.clear();
        if (bvh_.size() == 0 || !policyBounded(rayOrigin) || !policyBounded(rayEnd)) {
            return;
        }
        const Point p0 = toQuantizedPoint(rayOrigin);
        const Point p1 = toQuantizedPoint(rayEnd);
        auto classify = [&](const Bounds& box) noexcept -> algorithms::RegionClass {
            return segmentIntersectsBoundsExact(p0, p1, box)
                ? algorithms::RegionClass::Partial
                : algorithms::RegionClass::Outside;
        };
        bvh_.visitVisible(classify, [&](uint64_t id) { outBodyIds.push_back(id); });
        std::sort(outBodyIds.begin(), outBodyIds.end());
    }

private:
    static constexpr uint32_t kLeafMaxEntries = 4u;

    static int64_t toQuantizedCoord(Real v) noexcept { return q16(v); }

    static Point toQuantizedPoint(Vec3 p) noexcept {
        return {toQuantizedCoord(p.x), toQuantizedCoord(p.y), toQuantizedCoord(p.z)};
    }

    static bool segmentIntersectsBoundsExact(const Point& p0,
                                             const Point& p1,
                                             const Bounds& box) noexcept {
        spatial::ExactRatio tMin{false, 0u, 1u};
        spatial::ExactRatio tMax{false, 1u, 1u};
        for (std::size_t a = 0; a < 3; ++a) {
            if (p0[a] == p1[a]) {
                if (p0[a] < box.min[a] || p0[a] > box.max[a]) return false;
                continue;
            }
            const bool neg = p1[a] < p0[a];
            const uint64_t denom = spatial::exactAbsDiff(p1[a], p0[a]);
            spatial::ExactRatio r0 = spatial::ExactRatio::of(box.min[a], p0[a], neg, denom);
            spatial::ExactRatio r1 = spatial::ExactRatio::of(box.max[a], p0[a], neg, denom);
            if (r1 < r0) std::swap(r0, r1);
            if (tMin < r0) tMin = r0;
            if (r1 < tMax) tMax = r1;
            if (tMax < tMin) return false;
        }
        return true;
    }

    Tree bvh_;
};

} // namespace nemi::lib::mechanics
