// VIVID reusable topology BVH for editor-only deformed mesh ray picking.
// Build once per published Model/mesh; refit bounds for each new animated
// world-space surface. The source render::Model and ECS are never modified.
#pragma once
#include "SkinnedWeightPick.h"
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace nemi::vivid {

struct SculptPickBvhStats {
    std::size_t triangles=0;
    std::size_t visitedNodes=0;
    std::size_t testedTriangles=0;
};

class SculptPickBvh final {
    // The layout of near_surface.fdg: with count 0 the nodes first and first+1 are below, else these are triangles.
    struct Node {
        render::float3 lo{},hi{};
        std::int32_t first=0,count=0;
    };
    std::vector<std::uint32_t> triangles_,corners_; // three for each: in the order of the mesh, of the leaves
    std::vector<std::int32_t> ids_;                 // of the triangles in the leaves; the first of equally near ones wins
    std::vector<Node> nodes_;
    std::size_t mesh_=std::numeric_limits<std::size_t>::max();
    std::size_t vertices_=0;
    SculptPickBvhStats stats_{};

public:
    void clear() noexcept;
    bool ready() const noexcept {return !nodes_.empty();}
    std::size_t mesh() const noexcept {return mesh_;}
    std::size_t vertices() const noexcept {return vertices_;}
    const SculptPickBvhStats& stats() const noexcept {return stats_;}

    // Keep all mesh triangle faces, even those referencing non-authorable
    // LODs. Source IDs are checked AFTER ray visibility, same as the CPU
    // brute-force reference's optional author-map filtering.
    bool build(const render::Model& model,std::size_t meshId);

    // Refit all boxes from the *actual* morph+skin world positions. The
    // topology partition persists while animation changes positions.
    // A newly published model or changed topology requires clear()/build().
    bool refit(const SkinnedWeightSurface& surface) noexcept;

    // Source map returns original IDs for seam clones; non-authorable LOD
    // triangles are ignored exactly like the brute-force reference.
    SculptPick pick(const SkinnedWeightSurface& surface,
                    render::float3 origin,render::float3 direction,
                    std::size_t sourceVertexCount,
                    std::span<const std::uint32_t> authorIds={});
};

} // namespace nemi::vivid
