#pragma once
// The rules of the LIQUA liquids, written in Fledge (liquid_*.fdg); engine/fluid is what other code uses. `S` is Fixed or FloatReal.
#include "engine/core/Fixed.h"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

// The lattice liquid. A cell has 19 numbers, x runs fastest; `next` gets the result and is as long as what it follows.
template <class S> struct LiquidLattice {
    std::array<uint32_t, 3> size;
    S omega;
    std::span<const uint32_t> solid;
    std::span<const S> cells;
    std::span<const S> smoke;       // may be empty
};
template <class S> void stepLattice(const LiquidLattice<S>& grid, std::span<S> next);
template <class S> void blowLattice(const LiquidLattice<S>& grid, std::span<S> next);
template <class S> void restLattice(S density, BasicVec3<S> speed, std::span<S, 19> cell);

// The particle liquid. `setup`, `counts` and `numbers` are the rows of numbers that liquid.fdg reads into Setup and Rules.
template <class S> struct LiquidSetup {
    std::array<S, 29 + 8 * 9> setup;
    std::array<int32_t, 4 + 8> counts;
};
inline constexpr size_t kLiquidNumbers = 38;
template <class S> bool liquidPossible(const LiquidSetup<S>& setup);
template <class S> std::array<S, kLiquidNumbers> liquidNumbers(const LiquidSetup<S>& setup, std::array<uint32_t, 3>& cells);
template <class S> std::array<S, 5> liquidZone(const LiquidSetup<S>& setup);
template <class S> BasicVec3<S> placeInLiquid(const LiquidSetup<S>& setup, std::span<const S, kLiquidNumbers> numbers, BasicVec3<S> world);
template <class S> void keepInLiquid(std::span<const S, kLiquidNumbers> numbers, std::span<BasicVec3<S>> places);
template <class S> std::vector<BasicVec3<S>> fillLiquid(const LiquidSetup<S>& setup, BasicVec3<S> low, BasicVec3<S> high, size_t most);
template <class S> std::vector<BasicVec3<S>> emitLiquid(const LiquidSetup<S>& setup, BasicVec3<S> at, BasicVec3<S> speed, S radius, S& travel);

template <class S> struct LiquidSolid {
    std::array<uint32_t, 3> dims{};
    std::array<S, 4> at{};              // origin and cells per kernel unit
    std::span<const S> values;
};
template <class S> bool liquidGround(const LiquidSolid<S>& solid, BasicVec3<S> k, S& distance, BasicVec3<S>& normal);

// What a step reads and writes, in the memory of the caller.
template <class S> struct LiquidStep {
    LiquidSetup<S> setup;
    std::span<const S, kLiquidNumbers> numbers;
    std::span<BasicVec3<S>> place, speed;
    std::span<const uint32_t> material;
    std::span<S> heat;
    std::span<BasicVec3<S>> next;
    std::span<const uint32_t> rows;     // of each particle: how many neighbours, then the neighbours
    LiquidSolid<S> solid;
    std::span<const uint32_t> shapes;   // of the bodies
    std::span<const BasicVec3<S>> bodies; // five of each: centre, halves, axes
    std::span<BasicVec3<S>> push;
    std::span<uint32_t> pushed;
    std::span<S> pressure, ratio, pairs, slopes;
};
// First where the particles go, with their points for the neighbour search, then, once `rows` is there, the step.
template <class S> void predictLiquid(const LiquidStep<S>& step, std::span<std::array<int32_t, 4>> points);
template <class S> void solveLiquid(const LiquidStep<S>& step, std::span<BasicVec3<S>> bodyPush); // two of each body: push, moment

} // namespace nemi::fledge
