// VIVID CPU reference for deforming authored closed scalp proxies.
// Presentation-only: uses MotionWeave-owned node matrices, no ECS scheduler. The arithmetic is Fledge: engine/fledge/people_motion.fdg.
#pragma once
#include "engine/render/Model.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::vivid {
class ScalpSkinning {
public:
    // sourceIds maps compact proxy vertices to Model::vertices indices.
    // The selected mesh must have exactly one owning skinned node. Throws std::invalid_argument.
    static ScalpSkinning compile(const render::Model& model,
                                 std::size_t meshId,std::size_t nodeId,
                                 std::span<const std::uint32_t> sourceIds);

    std::size_t vertices() const noexcept {return points_.size();}

    // Output is in the local rigid-head groom coordinate system.
    // On invalid matrices or output sizes no output element is written.
    bool evaluate(std::span<const render::mat4> nodeWorld,
                  const render::mat4& headRigidWorld,
                  std::span<render::float3> output) const;
private:
    struct Hold {
        std::int32_t joints[4];
        float weights[4];
    };
    std::vector<render::float3> points_;
    std::vector<Hold> holds_;
    std::vector<std::int32_t> nodes_;  // of each joint of the skin
    std::vector<std::uint8_t> used_;   // joints that hold something
    std::vector<render::mat4> back_;
};
} // namespace nemi::vivid
