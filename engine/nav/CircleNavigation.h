#pragma once
// Circles algorithm: shortest paths among circular obstacles (NAV, docs/nav.md "Circles"). The search over the tangents is
// engine/fledge/circle_ways.fdg; this file holds the obstacles, the off-mesh links and the route in world points.
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>
#include "engine/core/Fixed.h"
#include "engine/fledge/CircleWays.h"

namespace nemi::nav {

using fledge::kCircleNone;
using NavCircle = fledge::RoundObstacle<Real>;
using CircleTables = fledge::CircleWayTables<Real>;
struct CircleLink { Vec2 from, to; Real cost; bool bidirectional = false, enabled = true; };   // cost 0: straight length
struct CircleNavConfig {
    Real agentRadius;
    Real skin = Real::fromRatio(1, 64);   // a point or segment closer than R - skin to a centre is inside
};
inline constexpr uint32_t kCircleMaxCircles = 256, kCircleMaxPoints = 64;
// Costs are 1/256 of a world unit, rounded up.
inline uint32_t circleCost(Real length) { return uint32_t(std::max<int64_t>(1, (q16(length) + 255) >> 8)); }

struct CircleStep {
    Vec2 from, to;
    uint32_t circle = kCircleNone;   // arc around this circle (else straight)
    bool ccw = false;                // arc direction
    uint32_t link = kCircleNone;     // off-mesh link step
};
struct CircleRoute { std::vector<CircleStep> steps; uint32_t cost = 0; bool reached = false; };

class CircleNavigation {
public:
    bool build(std::vector<NavCircle> circles, const CircleNavConfig& cfg, std::vector<CircleLink> links = {}, std::string* err = nullptr) {
        if (circles.size() > kCircleMaxCircles || links.size() * 2 + 2 > kCircleMaxPoints) { if (err) *err = "circles: too many circles or links"; return false; }
        for (auto& c : circles) { if (c.r < Real{}) { if (err) *err = "circles: negative radius"; return false; } c.r = c.r + cfg.agentRadius; }
        circles_ = std::move(circles); cfg_ = cfg; links_ = std::move(links);
        return true;
    }
    void setLinkEnabled(uint32_t i, bool on) { if (i < links_.size()) links_[i].enabled = on; }
    const std::vector<NavCircle>& circles() const { return circles_; }
    // Free points: link ends (from, to per link), then the extra points (path ends).
    CircleTables tables(const std::vector<Vec2>& extra) const {
        CircleTables T;
        T.n = uint32_t(circles_.size());
        T.circles = circles_;
        for (const auto& l : links_) { T.points.push_back(l.from); T.points.push_back(l.to); }
        T.points.insert(T.points.end(), extra.begin(), extra.end());
        T.m = uint32_t(T.points.size());
        fledge::fillCircleTables(T, cfg_.skin);
        return T;
    }
    CircleRoute findPath(Vec2 start, Vec2 goal, uint32_t maxVisits = 1u << 20) const { return route(tables({start, goal}), maxVisits); }
    // Search over tables built by tables({start, goal}) here or by the GPU twin (GpuCircleNavigation.h).
    CircleRoute route(const CircleTables& T, uint32_t maxVisits = 1u << 20) const {
        if (T.n != circles_.size()) return {};
        std::vector<fledge::RoundLink> links;
        for (const auto& l : links_)
            links.push_back({int32_t(circleCost(l.cost > Real{} ? l.cost : (l.to - l.from).length())), l.bidirectional, l.enabled});
        const fledge::RoundWay way = fledge::circleWay<Real>(T, links, maxVisits);
        CircleRoute out{{}, way.cost, way.reached};
        for (const auto& s : way.steps) out.steps.push_back({T.pos[size_t(s.from)], T.pos[size_t(s.to)], uint32_t(s.circle), s.left, uint32_t(s.link)});
        return out;
    }
private:
    std::vector<NavCircle> circles_;
    CircleNavConfig cfg_;
    std::vector<CircleLink> links_;
};

} // namespace nemi::nav
