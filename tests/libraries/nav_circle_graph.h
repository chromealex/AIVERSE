#pragma once
// The tangents of CircleNavigation as a plain graph, so that tests can search them in other ways.
#include "engine/nav/CircleNavigation.h"
#include "engine/nav/GraphSearch.h"
#include <algorithm>
#include <array>

namespace nemi::nav {

inline uint32_t circlePairIndex(uint32_t i, uint32_t j, uint32_t n) { return i * n - i * (i + 1) / 2 + (j - i - 1); }   // i < j
inline bool insideAny(const std::vector<NavCircle>& cs, Vec2 p, Real skin) {
    for (const auto& c : cs) {
        const Real rr = c.r - skin;
        if (rr > Real{} && (p - c.c).lengthSq() < rr * rr) return true;
    }
    return false;
}
inline bool segmentClear(const std::vector<NavCircle>& cs, Vec2 a, Vec2 b, Real skin) {
    const Vec2 d = b - a;
    const Real dd = d.lengthSq();
    for (const auto& c : cs) {
        const Real rr = c.r - skin;
        if (rr <= Real{}) continue;
        Real t{};
        if (dd > Real{}) t = fxClamp((c.c - a).dot(d) / dd, Real{}, Real::fromInt(1));
        const Vec2 q = a + d * t;
        if ((c.c - q).lengthSq() < rr * rr) return false;
    }
    return true;
}

// Graph over the valid node slots (GraphSearch.h contract) with CSR edges.
class CircleGraph {
public:
    void assemble(const CircleTables& T) {
        slots_.clear(); id_.assign(T.nodeCount(), kCircleNone);
        for (uint32_t s = 0; s < T.nodeCount(); ++s) if (T.valid[s]) { id_[s] = uint32_t(slots_.size()); slots_.push_back(s); }
        std::vector<std::array<uint32_t, 3>> e;   // from, to, cost
        auto both = [&](uint32_t a, uint32_t b, uint32_t c) {
            if (!c || id_[a] == kCircleNone || id_[b] == kCircleNone) return;
            e.push_back({id_[a], id_[b], c}); e.push_back({id_[b], id_[a], c});
        };
        const uint32_t P = T.pairs();
        for (uint32_t c = 0; c < 4 * P; ++c) both(2 * c, 2 * c + 1, T.segCost[c]);
        for (uint32_t t = 0; t < 2 * T.n * T.m; ++t) both(T.freeBase() + t / 2 / T.n, T.pointNodeBase() + t, T.segCost[T.pointSegBase() + t]);
        for (uint32_t p = 0; p < T.m; ++p)
            for (uint32_t q = p + 1; q < T.m; ++q) both(T.freeBase() + p, T.freeBase() + q, T.segCost[T.freeSegBase() + circlePairIndex(p, q, T.m)]);
        for (uint32_t s = 0; s < T.nodeCount(); ++s) if (T.arcNext[s] != kCircleNone) both(s, T.arcNext[s], T.arcCost[s]);
        std::stable_sort(e.begin(), e.end(), [](const auto& a, const auto& b) { return a[0] != b[0] ? a[0] < b[0] : a[1] < b[1]; });
        first_.assign(slots_.size() + 1, 0);
        edges_.clear();
        for (const auto& x : e) { ++first_[x[0] + 1]; edges_.push_back({x[1], x[2]}); }
        for (size_t i = 1; i < first_.size(); ++i) first_[i] += first_[i - 1];
        pos_.clear();
        for (uint32_t s : slots_) pos_.push_back(T.pos[s]);
    }
    size_t size() const { return slots_.size(); }
    bool passable(uint32_t) const { return true; }
    template <class Edges> void neighbors(uint32_t n, Edges& out) const {
        out.clear();
        for (uint32_t k = first_[n]; k < first_[n + 1]; ++k) out.push_back(edges_[k]);
    }
    uint32_t idOfSlot(uint32_t s) const { return s < id_.size() ? id_[s] : kCircleNone; }
    uint32_t slotOf(uint32_t id) const { return slots_[id]; }
    Vec2 pos(uint32_t id) const { return pos_[id]; }
    // floor of the straight distance in cost units (admissible)
    uint32_t base(uint32_t a, uint32_t b) const { return uint32_t(q16((pos_[a] - pos_[b]).length()) >> 8); }
    uint32_t edgeCost(uint32_t a, uint32_t b) const {
        uint32_t best = 0;
        for (uint32_t k = first_[a]; k < first_[a + 1]; ++k) if (edges_[k].to == b && (!best || edges_[k].cost < best)) best = edges_[k].cost;
        return best;
    }
private:
    std::vector<uint32_t> slots_, id_, first_;
    std::vector<GraphEdge> edges_;
    std::vector<Vec2> pos_;
};

} // namespace nemi::nav
