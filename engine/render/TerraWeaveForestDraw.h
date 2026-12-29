// Numbers of the draws of a forest, for engine/render/TerraWeaveForestAdapter.h. In Fledge: engine/fledge/forest_draw.fdg, wind_sway.fdg,
// engine/render/fledge/ForestDraw.cpp.
#pragma once
#include "engine/render/Math3D.h"
#include "engine/render/SunShadowProjection.h"
#include "engine/render/WindRigShader.h"
#include "engine/world/TerraWeaveFlora.h"
#include "engine/world/TerraWeavePhenology.h"
#include "engine/world/TerraWeaveWindField.h"
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace nemi::terraweave {

// Render-origin rebasing in the same centimetre coordinate space as scatter.
// Renderer3D's camera and this origin must be in the same coordinate frame.
struct ForestRenderOriginCm {
    int64_t x = 0, y = 0, z = 0;
};
struct ForestCameraCm {
    int64_t x = 0, z = 0;
};

// Borrowed presentation-only snapshot. The forest owner supplies the complete
// authored occupied chunks independently of camera selection, and a current
// authoritative residency publication. Chunk IDs are scoped to this owner.
// Bounds are conservative render-world metres at origin, including every
// possible representation, wind, lean and placement in an unavailable chunk.
using ForestSunVsmPlacementKey = std::pair<uint32_t,uint64_t>;
struct ForestSunVsmChunkOccupancy {
    uint64_t chunkId=0;
    render::SunVsmWorldBounds bounds{};
    std::vector<ForestSunVsmPlacementKey> placements;
};
struct ForestSunVsmCoverage {
    uint64_t publication=0;
    ForestRenderOriginCm origin{};
    std::vector<ForestSunVsmChunkOccupancy> occupied;
    std::vector<uint64_t> residentChunks;
};
inline constexpr size_t kForestSunVsmMaxChunks=256;
inline constexpr size_t kForestSunVsmMaxOccupancy=65536; // as in forest_draw.fdg

// Validate exact membership, never infer residency from a camera-thinned
// batch list. All resident trees must be submitted exactly once. Unavailable
// chunks are excluded as whole conservative envelopes, not fake casters.
// The caller must obtain currentPublication from the actual owner and advance
// it on occupancy/residency/bounds changes, not from the borrowed snapshot.
std::optional<std::vector<render::SunVsmWorldBounds>> forestSunVsmOmittedBounds(
    const ForestSunVsmCoverage& coverage, uint64_t currentPublication, ForestRenderOriginCm origin, const std::vector<FloraBatch>& batches);

// One frame of a forest, as all its trees see it.
struct ForestDrawView {
    ForestRenderOriginCm origin;
    std::optional<ForestCameraCm> camera;
    ForestWindState wind, atEye; // of the caller, and of the field at the eye
    const ForestWindField* field = nullptr;
    int32_t fromCm = 0, endCm = 1; // in between the wind of a place goes over into the one at the eye
    uint64_t tick = 0;
    bool parts = false;  // the card bends trunk, branches and leaves
    bool crowns = false; // the card bends crowns
    float bends = 0;     // metres for a metre a second
};
struct ForestDrawNumbers {
    render::mat4 world;
    render::float4 vertexParameters;
    float maxVertexOffsetMetres;
    float brightness;
    bool useVertexParameters, blows, bare;
    ForestWindState wind; // at the tree
    uint64_t id, rootId;
};
// Draws of the trees of one kind and level.
struct ForestDrawList {
    std::vector<ForestDrawNumbers> draws;
    int fault = 0;
    void check() const; // throws what is wrong with the tree after the last one of `draws`
};
void planForestDraws(const FloraBatch& batch, const ForestDrawView& view, bool leaves, ForestDrawList& out);
// Where a tree stands without wind, for its roots.
render::mat4 forestTreeUpright(const FoliageInstance& tree, ForestRenderOriginCm origin);
// Poses of the branches of a tree. `order` has pairs of a branch and what it grows on, or -1; `starts` where each begins.
void poseForestBranches(std::span<const std::pair<int32_t, int32_t>> order, std::span<const render::float3> starts, const FoliageInstance& tree,
                        const ForestWindState& wind, uint64_t tick, TreeLOD lod, std::vector<render::mat4>& pose);
// 0 nothing shows, 3 all of it.
uint32_t shownRootTier(bool visible, uint32_t exposedCm, uint32_t depthCm);
// The leaves of a crown at a time of the year. True if some are missing, so that one sees through.
bool tintCanopy(render::float4& colour, const CanopyPhenology& season, uint32_t coverPermille);
// The eye in the world, from its place in the picture.
ForestCameraCm forestCameraCm(render::float3 camera, ForestRenderOriginCm origin);
std::optional<double> forestWorldWind(const render::wind::SceneWind& scene, const ForestWindState& wind, const ForestWindField* field, float bends);
std::optional<float> forestSpeciesRadius(std::span<const render::SunVsmWorldBounds> boxes);

} // namespace nemi::terraweave
