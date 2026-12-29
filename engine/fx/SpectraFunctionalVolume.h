// Fields of fire and smoke that are calculated from formulas for any time. Nothing of the game depends on them. The numbers are laid out for
// engine/fledge/flame_rows.fdg, and engine/compute/shaders/flames.fdg is what they look like, on the GPU and on the processor.
#pragma once
#include "SpectraVolumeGrid.h"
#include <array>
#include <cmath>

namespace nemi::spectra::functional {
using volume::float3;
inline constexpr size_t kMaxParts = 64, kMaxMasks = 16;
inline constexpr float kMaxTime = 86400.f;

// Read and written in place by engine/fledge/volume_records.fdg, so the structs up to Definition hold only words of 4 bytes, in its order.
struct Curve {
    float begin = 1, peak = 1, end = 1, peakAt = .5f;
};
// Several masks multiply. Where `invert` is set the mask takes away what is inside; outside of its time a mask does nothing.
enum class MaskShape : uint32_t { Ellipsoid, Box };
struct Mask {
    MaskShape shape = MaskShape::Ellipsoid;
    float3 center{}, radius{1, 1, 1}, drift{};
    float start = 0, duration = 120, period = 120;
    Curve strength{1, 1, 1, .5f};
    float feather = .2f; // of the radius
    uint32_t invert = 0;
};
enum class PartShape : uint32_t { Ellipsoid, TaperedColumn, Sheet, Plume, BranchSheet, IsoFront };
struct SheetShape {
    float yaw = 0, thickness = .12f, folds = .35f, breakup = .55f, rise = 2.8f, twist = 0;
};
struct Part {
    float3 center{}, radius{1, 1, 1}, drift{}, acceleration{};
    float start = 0, duration = 1, period = 0; // 0: once
    Curve strength{0, 1, 0, .25f}, size{1, 1, 1, .5f};
    float density = 0, temperature = 0;
    float3 emission{}; // light per unit of the world
    float noise = 0, frequency = 3;
    PartShape shape = PartShape::Ellipsoid;
    SheetShape sheet{};
    float taper = .7f, bend = 0, warp = 0, edgePower = 2, cooling = 0;
    float thermalKelvin = 0; // 0: only the light above
    float isoNetwork = 0, plumeEdge = 0, thermalGain = 0, reactionContrast = 0, rootFade = 0;
    uint32_t seed = 0, minDetail = 0;
    uint32_t maskBits = 0; // of Definition::masks
};
// How the wind moves a field and how flame turns into smoke.
struct Transport {
    float amplitude = 0, frequency = 2.2f, rise = 1.5f, coupling = 0;
    float transitionHeight = .7f, transitionWidth = .35f, sootYield = 0, sootAbsorption = 0;
};
struct Definition {
    float3 origin{}, drift{};
    float scale = 1, timeScale = 1, timeOffset = 0;
    Curve strength{};
    float envelopeDuration = 1;
    Transport transport{};
    uint32_t globalMaskBits = 0;
    uint32_t count = 0;
    std::array<Part, kMaxParts> parts{};
    uint32_t maskCount = 0;
    std::array<Mask, kMaxMasks> masks{};
    bool valid() const;
};
struct Lighting {
    float3 ambient{}, pointPosition{}, pointColor{};
    float pointIntensity = 0, pointRadius = 1, albedo = .65f, anisotropy = 0;
    uint32_t shadowSteps = 0;
    float scatterFill = 0; // how much bright smoke fills its shadows
    float3 sunDirection{0, 1, 0}, sunColor{};
    float sunIntensity = 0, sunReach = 2;
    bool valid() const;
};
// How a gas and a field in it are put into one picture.
struct HybridSettings {
    float gasDensity = 1, gasEmission = .2f, functionDensity = .25f, functionEmission = 1;
    float heatCoupling = .65f, heatWidth = 1;
    float flowSeconds = .07f, maxFlowOffset = .16f;
    bool valid() const;
};

// A field at one time as the GPU reads it, the rows of flames.fdg.
struct GpuPart {
    render::float4 centerShape{}, radiusStrength{}, optical{}, emission{}, motion{}, sheet0{}, sheet1{}, flags{};
};
struct GpuMask {
    render::float4 centerShape{}, radiusFeather{}, controls{};
};
struct GpuProgram {
    render::float4 head{}, box{}; // {parts, masks, bits, time}, {detail, size}
    render::float4 transportOrigin{}, transportFlow{}, transportReaction{};
    std::array<GpuPart, kMaxParts> parts{};
    std::array<GpuMask, kMaxMasks> masks{};
    float3 lo{}, hi{};
    float minFeature = 0, time = 0, globalStrength = 0;
    uint32_t count = 0, maskCount = 0, globalMaskBits = 0;
    float detailLevel = 0;
};
// Parts that are not there at this time are left out. False, with an empty program, if the field or the numbers are not right.
bool compileGpuProgram(const Definition& definition, float seconds, float level, GpuProgram& out);

// Which parts are near each of 4*4*4 cells of the box: rows that go behind the parts.
inline constexpr unsigned kSpatialRows = 66;
struct SpatialIndex {
    std::array<render::float4, kSpatialRows> rows{};
    int parts = 0;           // of all cells together, 0 if there is no index
    bool worthwhile = false; // whether the cells save more than they cost
};
bool buildSpatialIndex(const GpuProgram& program, SpatialIndex& out);

// The steps of a ray only where something is, more where it glows. `exact` takes the ends of all parts, otherwise the ray is cut in 16 as on
// the GPU.
struct RaySegment {
    float lo = 0, hi = 0, importance = 1, steps = 0;
};
struct RayPlan {
    std::array<RaySegment, 2 * kMaxParts> segments{};
    size_t count = 0;
    float occupiedLength = 0;
    bool fallback = false; // more pieces than steps
};
bool planRay(const GpuProgram& program, float3 eye, float3 direction, float nearDistance, float farDistance, unsigned steps, float hotWeight, bool exact,
             RayPlan& out);

struct Sample {
    float density = 0, temperature = 0, scatteringDensity = 0;
    float3 emission{}, velocity{};
};
// A field on the processor, for tests and tools. It keeps the rows of the last time that was asked for, so each thread needs a field of its own.
class Field final {
public:
    enum class Detail { Mixed, Filtered }; // between two whole numbers: both pictures in part, or one with its finest noise in part
    // A definition that is not right changes nothing.
    bool compile(const Definition& definition, bool indexed = false);
    bool ready() const { return ready_; }
    bool sample(float3 world, float seconds, float level, Sample& out, Detail how = Detail::Mixed) const;
    bool march(float3 eye, float3 direction, float nearDistance, float farDistance, float seconds, float level, uint32_t steps, float extinction,
               volume::RayResult& out, const Lighting& light = {}, Detail how = Detail::Mixed) const;
    bool march(const RayPlan& plan, float3 eye, float3 direction, float seconds, float level, float extinction, volume::RayResult& out,
               const Lighting& light = {}, Detail how = Detail::Mixed) const;

private:
    void at(float seconds) const;
    Definition definition_{};
    mutable GpuProgram program_{};
    mutable std::vector<render::float4> rows_, more_;
    mutable float seconds_ = -1;
    bool ready_ = false, indexed_ = false;
};
} // namespace nemi::spectra::functional
