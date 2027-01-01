#include "VolumeField.h"
#include "engine/fledge/Call.h"
#include <stdexcept>

namespace nemi::fledge {
using namespace detail;

namespace {
Vec3 spot(render::float3 v) { return {v.x, v.y, v.z}; }

struct Packed {
    std::vector<FieldOp> ops;
    std::vector<uint8_t> bytes;
    std::vector<float> samples;
    explicit Packed(const SdfProgram& program) {
        for (const SdfOp& f : program.ops) {
            const auto& r = f.rotation;
            ops.push_back({.kind = int32_t(f.kind), .left = f.left, .right = f.right, .dimension = f.dimension, .seed = f.seed, .mirror = f.mirror,
                           .turned = f.rotated, .first = int32_t(f.kind == SdfKind::Density ? bytes.size() : samples.size()), .centre = spot(f.center),
                           .size = spot(f.size), .radius = f.radius, .radius2 = f.radius2, .frequency = f.frequency, .amplitude = f.amplitude,
                           .threshold = f.threshold, .soft = f.k, .x = {r[0], r[1], r[2]}, .y = {r[3], r[4], r[5]}, .z = {r[6], r[7], r[8]},
                           .apart = spot(f.repeatSpacing), .times_x = f.repeatCount[0], .times_y = f.repeatCount[1], .times_z = f.repeatCount[2],
                           .twist = f.twist, .bend = f.bend, .low = spot(f.gridOrigin), .step = f.gridSpacing});
            bytes.insert(bytes.end(), f.texels.begin(), f.texels.end());
            samples.insert(samples.end(), f.grid.begin(), f.grid.end());
        }
    }
};
} // namespace

std::vector<float> sampleSdfLattice(const SdfProgram& program, render::float3 origin, render::float3 step, std::array<uint32_t, 3> dims, uint32_t first,
                                    uint32_t count, bool closeBoundary) {
    std::vector<float> out(count);
    Packed p(program);
    const ThreadMemory memory;
    if (nemi_fdg_volume_lattice(items(std::span(p.ops)), items(std::span(p.bytes)), items(std::span(p.samples)), {origin.x, origin.y, origin.z},
                                {step.x, step.y, step.z}, int32_t(dims[0]), int32_t(dims[1]), int32_t(dims[2]), int32_t(first), closeBoundary,
                                items(std::span(out))))
        throw std::runtime_error(std::string("modeling: ") + nemi_fdg_error());
    return out;
}

float evaluateSdf(const SdfProgram& program, render::float3 p) { return sampleSdfLattice(program, p, {}, {1, 1, 1}, 0, 1)[0]; }

float cubeValue(std::span<const float> values, int side, float x, float y, float z) {
    const SmallMemory memory;
    return nemi_fdg_volume_between(items(values), side, x, y, z);
}

} // namespace nemi::fledge
