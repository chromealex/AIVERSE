#pragma once
// Shortest ways between round obstacles, written in Fledge (circle_ways.fdg). `S` is Fixed or FloatReal. engine/nav/CircleNavigation.h
// has the obstacles and links; GPU twin of the tables: engine/nav/GpuCircleNavigation.h.
#include "engine/core/Fixed.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

inline constexpr uint32_t kCircleNone = 0xffffffffu;

template <class S> struct RoundObstacle {
    BasicVec2<S> c;
    S r;
};

// The candidates: circle_ways.fdg says which one is where.
template <class S> struct CircleWayTables {
    uint32_t n = 0, m = 0; // circles, free points
    uint32_t pairs() const { return n * (n - 1) / 2; }
    uint32_t pointNodeBase() const { return 8 * pairs(); }
    uint32_t freeBase() const { return pointNodeBase() + 2 * n * m; }
    uint32_t nodeCount() const { return freeBase() + m; }
    uint32_t pointSegBase() const { return 4 * pairs(); }
    uint32_t freeSegBase() const { return pointSegBase() + 2 * n * m; }
    uint32_t segCount() const { return freeSegBase() + m * (m - 1) / 2; }
    std::vector<RoundObstacle<S>> circles; // grown by the radius of the agent
    std::vector<BasicVec2<S>> points;
    std::vector<BasicVec2<S>> pos;         // of each node
    std::vector<S> angle;                  // turns around its circle, above -0.5, up to 0.5
    std::vector<uint32_t> circle;          // kCircleNone: a free point
    std::vector<uint8_t> valid;
    std::vector<uint32_t> segCost;          // of each straight candidate, 0: closed
    std::vector<uint32_t> arcNext, arcCost; // of each node: the next one to the left on its circle, the cost of the arc, 0: closed
    std::vector<S> block;                   // two for each ordered pair (i, j): the angles on i where j crosses it
    std::vector<uint8_t> blockValid;
    void clear(); // gives all but circles and points their size
};
template <class S> void fillCircleTables(CircleWayTables<S>& tables, S skin); // from n, m, circles and points

// Free points 2 * i and 2 * i + 1 are the ends of link i, the last two those of the way.
struct RoundLink {
    int32_t cost;
    bool both, open;
};
struct RoundStep {
    int32_t from, to, circle, link; // two nodes; the circle of an arc, or -1; the link, or -1
    bool left;
};
struct RoundWay {
    std::vector<RoundStep> steps;
    uint32_t cost = 0;
    bool reached = false;
};
template <class S> RoundWay circleWay(const CircleWayTables<S>& tables, std::span<const RoundLink> links, uint32_t most);

} // namespace nemi::fledge
