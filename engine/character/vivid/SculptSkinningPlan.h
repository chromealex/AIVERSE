// Reusable VIVID editor-only skinning plan. Immutable model topology and
// palette resolution are validated once at candidate publication/first click.
// MotionWeave node matrices remain the single pose authority. This is a CPU
// reference, not a second animation scheduler or authoritative ECS state.
#pragma once
#include "SkinnedWeightPick.h"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace nemi::vivid {

class SculptSkinningPlan final {
    struct Hold { // the layout of skin_pick.fdg; all weights together are 1
        std::int32_t joints[4]={};
        float weights[4]={};
    };
    std::vector<Hold> vertices_;
    std::vector<std::uint8_t> included_;
    std::vector<render::mat4> transforms_; // reused per joint / click
    std::size_t mesh_=std::numeric_limits<std::size_t>::max();
    std::size_t owner_=std::numeric_limits<std::size_t>::max();
    std::size_t skin_=std::numeric_limits<std::size_t>::max();
    bool ready_=false;
public:
    void clear() noexcept;
    bool ready() const noexcept {return ready_;}
    std::size_t mesh() const noexcept {return mesh_;}
    std::size_t vertexCount() const noexcept {return vertices_.size();}
    std::size_t jointCount() const noexcept {return skin_==std::numeric_limits<std::size_t>::max()?0:transforms_.size();}

    // Must rebuild on a new published model or any in-place topology, skin
    // palette, inverse-bind or weights change. Failures never replace plan.
    bool build(const render::Model& model,std::size_t meshId);

    // Scratch and output must not alias. Every result is staged and
    // validated before swapping, so a bad pose never changes last-good
    // world coordinates. The plan must be rebuilt when model data changes.
    bool evaluate(const render::Model& model,
                  std::span<const render::mat4> nodeWorld,
                  std::span<const render::float3> bindPositions,
                  SkinnedWeightSurface& output,
                  SkinnedWeightSurface& staging);
};

} // namespace nemi::vivid
