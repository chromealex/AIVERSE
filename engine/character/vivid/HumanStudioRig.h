#pragma once
// The numbers of a studio rig as Fledge gives them (engine/fledge/people_studio.fdg).
#include "HumanStudioLighting.h"
#include "engine/render/PoseCalls.h"

#include <array>
#include <cstddef>
#include <span>

namespace nemi::vivid::studio {
// The numbers of a rig (StudioRig in engine/fledge/people_studio.fdg).
struct Rig {
    std::array<float, 37> n{};
    fl_arr_f32 list() { return fledge::detail::items(std::span(n)); }
    render::float3 three(std::size_t at) const { return {n[at], n[at + 1], n[at + 2]}; }
    render::PointLight lamp(std::size_t i) const {
        const std::size_t at = 13 + 8 * i;
        return {three(at), n[at + 3], three(at + 4), n[at + 7]};
    }
};

} // namespace nemi::vivid::studio
