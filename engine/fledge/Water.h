#pragma once
// Water of the simulation, written in Fledge: water.fdg (shapes, currents, seas), flood.fdg and shore.fdg say what the numbers in these lists
// are. engine/world/nereid is what other code uses. `S` is Fixed or FloatReal.
#include "engine/core/Fixed.h"
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace nemi::fledge {

template <class S> struct WaterRules {
    using Numbers = std::span<const S>;
    using Vector = BasicVec3<S>;

    static bool goodShape(Numbers nodes, bool river);
    static bool goodCurrent(Numbers nodes, Numbers currents, S fade);
    static bool goodEddies(Numbers eddies);
    static bool goodSlope(std::span<const S, 6> grade);
    static bool covers(Numbers nodes, bool river, S x, S z);
    static bool bank(Numbers nodes, bool river, S x, S z, S& out);
    static S boxBank(S x, S z, S halfX, S halfZ);
    static void current(Vector& flow, Numbers nodes, Numbers currents, S fade, S x, S z);
    static void swirl(Vector& flow, Numbers eddies, S x, S z);
    static void flowAt(Vector& flow, Numbers nodes, Numbers currents, S fade, Numbers eddies, S x, S z); // both
    static void slope(std::span<const S, 6> grade, Numbers nodes, bool river, bool flows, S x, S z, std::span<S, 2> level, Vector& flow);
    static void deflect(Vector& flow, std::span<const S, 3> at, uint32_t passes, uint32_t turns, uint64_t name, S x, S z);
    static S mouth(S dx, S dz, S radius, S blend);
    static void mix(Vector& flow, std::span<S> mouths, std::span<uint64_t> names);
    static bool goodFall(Numbers points, S axisX, S axisZ, S foam, S speed);
    static BasicVec2<S> heading(Numbers points, S axisX, S axisZ, bool foot);
    // The acceleration, then the share of the body in the water.
    static void push(S depth, S high, S lift, S drag, const Vector& up, const Vector& speed, const Vector& flow, std::span<S, 4> out);
    static int32_t sea(std::span<const S, 9> s, Numbers waves, const Vector& at, S seconds, std::span<S, 11> out);
};

struct FloodGrid {
    int32_t side;
    int64_t x, z;
    std::span<const int32_t> ports;
    int64_t store;
};
struct FloodReport {
    int64_t before, after, moved, supplied, drained, wet, dry, store, error; // error: the constants of flood.fdg from FINE on
};
using FloodResistance = std::function<uint32_t(int32_t index, int32_t generation, int64_t x, int64_t z, int32_t surface)>;
int32_t checkFlood(const FloodGrid& grid, std::span<const int32_t> cells);
struct FloodEdgeNumbers {
    int32_t x, z, toX, toZ, water, passes, dry;
};
// Without `resists` all water passes. Gives the edges.
std::vector<FloodEdgeNumbers> stepFlood(const FloodGrid& grid, std::span<int32_t> cells, uint32_t most, uint32_t share, uint32_t least, uint32_t ms, const FloodResistance& resists, FloodReport& report);

struct ShoreNumbers {
    int32_t waves, wet, slope, shield, mostCut, mostLaid, rate, ms;
};
uint32_t shoreSpeed(int64_t x, int64_t z);
bool goodShore(std::span<const int32_t, 7> place, const ShoreNumbers& force);
int32_t erodeShore(std::span<int32_t, 7> place, const ShoreNumbers& force, int64_t flowX, int64_t flowZ);
uint64_t leavingSediment(uint64_t amount, int64_t speed, uint32_t side, uint32_t ms, uint32_t& rest); // of a cell in one tick, `side` in cm
bool orderSediment(std::span<int64_t> cells, std::span<uint64_t> names, std::span<int32_t> from);
std::vector<int32_t> carrySediment(std::span<int64_t> cells, std::span<const uint64_t> names, std::span<const uint64_t> links, int32_t side, uint32_t ms, uint32_t most);

} // namespace nemi::fledge
