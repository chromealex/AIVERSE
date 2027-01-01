#pragma once
// anatomy-damage: deterministic per-tick SPATIUM broadphase over multi-body
// anatomy AABBs (quantized Q47.16 integer coordinates, exact 128-bit rational slab test).
// Derived cache only — rebuild at each publication barrier; never serialize across COW rollback.
// GPU-TWIN: exempt — CPU-authoritative dynamic BVH with exact questions and ordered CPU results (~0.9-1.1 ms/tick for 256 bodies).

#include "AnatomyGeometry.h"
#include "engine/spatial/BoxIndex.h"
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
    using Bounds = spatial::BoxIndex::Box;
    using Point = spatial::BoxIndex::Point;
    using Entry = spatial::BoxIndex::Item;
    using Tree = spatial::BoxIndex::Tree;

    void clear() { boxes_ = {}; }

    std::size_t size() const noexcept { return boxes_.size(); }
    std::size_t nodeCount() const { return boxes_.nodes(); }

    // Computes merged inclusive world AABB across all alive shaped zones of one body (anatomy_hits.fdg).
    static bool computeBodyBounds(const AnatomySpatialBodyEntry& entry, Bounds& outBounds) noexcept {
        std::array<int64_t, 6> corners{};
        if (!entry.profile || !entry.state || !anatomyBounds(*entry.profile, *entry.state, entry.pose, entry.zoneBoxBases, corners)) return false;
        outBounds = {{corners[0], corners[1], corners[2]}, {corners[3], corners[4], corners[5]}};
        return true;
    }

    // Rebuilds the tree from all valid alive bodies.
    bool rebuild(std::span<const AnatomySpatialBodyEntry> entries, Tree tree = Tree::Surface) {
        std::vector<Entry> items;
        items.reserve(entries.size());
        for (const auto& item : entries) {
            if (item.bodyId == 0) return false;
            Bounds b{};
            if (computeBodyBounds(item, b)) {
                items.push_back({item.bodyId, b});
            }
        }
        std::sort(items.begin(), items.end(),
                  [](const Entry& a, const Entry& b) { return a.id < b.id; });
        for (std::size_t i = 1; i < items.size(); ++i) {
            if (items[i - 1].id == items[i].id) return false;
        }
        boxes_ = spatial::BoxIndex(items, kLeafMaxEntries, tree);
        return true;
    }

    // Sparse incremental update for a single moved body already present in the BVH.
    // Returns false if the body is absent or has no alive shaped zones (leaving its prior
    // broadphase leaf intact until the next rebuild(); callers must filter narrow-phase liveness).
    bool refitBody(const AnatomySpatialBodyEntry& entry) {
        if (entry.bodyId == 0) return false;
        Bounds b{};
        return computeBodyBounds(entry, b) && boxes_.move(entry.bodyId, b);
    }

    // Queries sorted unique bodyIds overlapping an inclusive world Q47.16 AABB.
    void queryAabb(Vec3 minPt, Vec3 maxPt, std::vector<uint64_t>& outBodyIds) const {
        outBodyIds.clear();
        if (boxes_.size() == 0) return;
        const Point lo = toQuantizedPoint(minPt);
        const Point hi = toQuantizedPoint(maxPt);
        const Bounds box{
            {std::min(lo[0], hi[0]), std::min(lo[1], hi[1]), std::min(lo[2], hi[2])},
            {std::max(lo[0], hi[0]), std::max(lo[1], hi[1]), std::max(lo[2], hi[2])}
        };
        boxes_.ask(box, outBodyIds);
    }

    // Queries sorted unique bodyIds whose AABB overlaps a radial blast sphere's AABB.
    void queryBlastCandidates(Vec3 blastCenter,
                              Real radius,
                              std::vector<uint64_t>& outBodyIds) const {
        outBodyIds.clear();
        if (boxes_.size() == 0 || radius <= Real{} || !policyBounded(blastCenter)) {
            return;
        }
        const int64_t r = toQuantizedCoord(radius);
        const Point c = toQuantizedPoint(blastCenter);
        boxes_.ask({{c[0] - r, c[1] - r, c[2] - r}, {c[0] + r, c[1] + r, c[2] + r}}, outBodyIds);
    }

    // Queries sorted unique bodyIds intersected by Q47.16 segment [rayOrigin, rayEnd]
    // exactly.
    void queryRayCandidates(Vec3 rayOrigin,
                            Vec3 rayEnd,
                            std::vector<uint64_t>& outBodyIds) const {
        outBodyIds.clear();
        if (boxes_.size() == 0 || !policyBounded(rayOrigin) || !policyBounded(rayEnd)) {
            return;
        }
        const Point p0 = toQuantizedPoint(rayOrigin);
        const Point p1 = toQuantizedPoint(rayEnd);
        boxes_.along(p0, p1, outBodyIds);
    }

private:
    static constexpr int kLeafMaxEntries = 4;

    static int64_t toQuantizedCoord(Real v) noexcept { return q16(v); }

    static Point toQuantizedPoint(Vec3 p) noexcept {
        return {toQuantizedCoord(p.x), toQuantizedCoord(p.y), toQuantizedCoord(p.z)};
    }

    spatial::BoxIndex boxes_;
};

} // namespace nemi::lib::mechanics
