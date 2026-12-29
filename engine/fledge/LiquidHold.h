#pragma once
// What the owner of a LIQUA liquid does with it between the steps, written in Fledge (liquid_hold.fdg); engine/fluid is what other code uses.
#include "engine/fledge/Liquid.h"
#include <functional>
#include <optional>

namespace nemi::fledge {

// The rows of a liquid in the memory of its owner. Functions that take particles away write to them and say how many stay.
template <class S> struct LiquidRows {
    std::span<const BasicVec3<S>> place, speed;
    std::span<const uint32_t> material;
    std::span<const S> heat;
    std::span<const std::array<S, 9>> twist; // empty without APIC
};

// From where: the order of the constants in liquid_hold.fdg, with their numbers.
enum class LiquidRegion : int32_t { All, Box, PastLimit, Buried, Round, Waters };
struct LiquidWaters {
    std::vector<int32_t> shapes;
    std::vector<Real> numbers; // of each: x, z, halves along both, radius, bottom, surface
};
template <class S>
size_t removeLiquid(const LiquidSetup<S>& setup, const LiquidSolid<S>& solid, const LiquidRows<S>& rows, LiquidRegion region, std::span<const S> numbers = {},
                    std::span<const int32_t> shapes = {});
// Places in metres and speeds in metres per second become those of the solver.
template <class S> void settleLiquid(const LiquidSetup<S>& setup, std::span<const S, kLiquidNumbers> numbers, std::span<BasicVec3<S>> places, std::span<BasicVec3<S>> speeds);

// The zone of particles: `numbers` are x, z, radius, margin; x, z, top, bottom of the last filling; top, bottom of the water.
enum class LiquidZoneEnd : int32_t { Off, Full, NoRoom };
template <class S> struct LiquidZoneStep {
    LiquidZoneEnd end;
    size_t stay;
    std::vector<BasicVec3<S>> added; // places in metres
};
template <class S>
LiquidZoneStep<S> stepLiquidZone(const LiquidSetup<S>& setup, const LiquidSolid<S>& solid, const LiquidRows<S>& rows, const std::array<S, 10>& numbers, bool on, bool filled, size_t most);

// The trade with a flood: a link, its cell and what is outside of the grid, as liquid_hold.fdg reads them.
struct LiquidFlood {
    int64_t x, z, lip, intake, jet, kept, wide, fromX, fromZ, ground, water, flowX, flowZ, store;
};
struct LiquidTrade { int64_t kept, store; };
bool liquidLinkOk(int64_t lip, int64_t intake, int64_t jet, uint64_t kept);
template <class S> bool liquidHolds(BasicVec3<S> place, BasicVec3<S> low, BasicVec3<S> high);
template <class S> std::array<BasicVec3<S>, 2> liquidFloodBox(const LiquidFlood& flood);
template <class S> bool liquidFloodReady(const LiquidSetup<S>& setup, const LiquidFlood& flood);
template <class S> std::optional<std::array<BasicVec3<S>, 2>> liquidFloodGives(const LiquidSetup<S>& setup, const LiquidFlood& flood, LiquidTrade& left); // place, speed
template <class S> size_t liquidFloodTakes(const LiquidSetup<S>& setup, const LiquidFlood& flood, const LiquidRows<S>& rows, std::span<const uint32_t> marks, LiquidTrade& left);

// The ground: `at` is its origin and the size of a cell; in the units of the solver there is one by that size too.
template <class S> std::array<S, 5> liquidGroundIn(const LiquidSetup<S>& setup, const std::array<S, 4>& at, std::span<S> values);
template <class S> std::array<S, 4> liquidGroundOut(const LiquidSetup<S>& setup, const std::array<S, 4>& at, std::span<S> values);
template <class S> struct LiquidHeightGround {
    std::array<uint32_t, 3> size{};
    std::array<S, 4> at{};
    std::vector<S> values;
};
template <class S> LiquidHeightGround<S> liquidHeightGround(const LiquidSetup<S>& setup, const std::function<S(S, S)>& height);
template <class S> std::array<BasicVec3<S>, 2> liquidLimits(const LiquidSetup<S>& setup, S wide, S deep);

// Bodies: centres and halves, two of each body; three axes of a turn; centre, halves and axes from place, halves and turn in floats.
template <class S> void liquidBodiesIn(const LiquidSetup<S>& setup, std::span<BasicVec3<S>> places);
template <class S> std::array<BasicVec3<S>, 3> liquidAxes(S x, S y, S z, S w);
template <class S> std::array<BasicVec3<S>, 5> liquidBodyFromPose(const std::array<double, 10>& pose);
template <class S> S liquidMass(const LiquidSetup<S>& setup); // of one particle
template <class S> BasicVec3<S> liquidShove(const LiquidSetup<S>& setup, S perSecond, BasicVec3<S> sum, bool moment);

template <class S> std::array<S, 10> liquidPreset(uint32_t kind); // the nine numbers of a material, 1 if it goes hard
uint32_t liquidTable(size_t count, uint32_t most);
template <class S> uint64_t liquidDigest(const LiquidRows<S>& rows);
// How many are hard, mean and highest y, fastest, least and most x and z, mean temperature.
template <class S> std::array<double, 9> liquidReport(const LiquidSetup<S>& setup, const LiquidRows<S>& rows);

// The surface for pictures: a grid around a box; the vertices that the cells use, and the triangles as places among them.
LiquidMeshGrid liquidMeshAround(std::array<float, 3> low, std::array<float, 3> high, float spacing);
bool liquidMeshUsed(std::span<const float> vertices, std::span<const uint32_t> cells, std::vector<uint32_t>& used, std::vector<uint32_t>& corners);

} // namespace nemi::fledge
