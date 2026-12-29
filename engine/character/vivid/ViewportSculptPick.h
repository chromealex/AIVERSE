// VIVID presentation-only CPU ray pick for imported facial sculpting.
// Uses exact authored triangle indices; does not mutate Model or ECS.
// The work of all pickers is done in Fledge: engine/fledge/skin_pick.fdg.
#pragma once
#include "engine/render/Model.h"
#include <cstdint>
#include <limits>
#include <span>

namespace nemi::vivid {
struct SculptPick {
    std::uint32_t vertex=0;
    render::float3 worldPosition{};
    float rayDistance=std::numeric_limits<float>::infinity();
    bool hit=false;
};

// Node world matrices are provided by MotionWeave + VIVID's facial overlay.
// Restrict to the selected mesh, so non-face surfaces cannot steal the click.
SculptPick pickSculptVertex(
        const render::Model& model,
        std::size_t meshId,
        std::span<const render::mat4> nodeWorld,
        render::float3 origin,
        render::float3 direction,
        std::size_t sourceVertexCount) noexcept;
} // namespace nemi::vivid
