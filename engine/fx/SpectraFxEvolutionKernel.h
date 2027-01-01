// The step of the particles of the GPU on the CPU, where there are no compute shaders or where an asset asks for it.
//
// ONE authored emitter asset (fx/gpu/<name>.json) runs either on the GPU
// compute kernel or, when compute is unavailable or the asset/host asks for
// the CPU, here. Both move a particle by the same module
// (engine/compute/shaders/particle_move.fdg), get the same CPU-generated seeds
// (SpectraFxGpuSpawnScheduler) and render through the same billboard
// renderer, so CPU and GPU results agree within float tolerance
// (tests/spectrafx_cpu_gpu_parity.mm checks this on a real Metal device).
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include "../render/Math3D.h"

namespace nemi::fx {

struct SpectraFxEvolutionParams {
    float dt = 0;
    float damping = 1;
    render::float3 acceleration{0, -9.81f, 0};
    bool collideGround = false;
    float groundHeight = 0;
    float restitution = 0.35f;
    float tangentRetention = 0.8f;
};

// A place is xyz and the age, a speed xyz and the lifetime. Gives how many particles hit the ground; their numbers go to `hits`, as
// many as it has room for, and only those are counted.
size_t spectraFxMoveParticles(std::span<render::float4> places, std::span<render::float4> speeds, const SpectraFxEvolutionParams& p,
                              std::span<uint32_t> hits);

// The living ones for the picture: places with the share of the life that is left, and their numbers; the farthest first if `forward`
// is not 0. Both have room for all. Gives how many.
size_t spectraFxDrawnParticles(std::span<const render::float4> places, std::span<const render::float4> speeds, render::float3 eye,
                               render::float3 forward, std::span<uint32_t> order, std::span<render::float4> to);

// One particle: true if it hit the ground. `remaining` is (life-age)/life, or 0 for a dormant slot.
bool spectraFxEvolveParticle(render::float4& place, render::float4& speed, const SpectraFxEvolutionParams& p, float& remaining);

} // namespace nemi::fx
