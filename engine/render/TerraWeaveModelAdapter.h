// TerraWeave Arbor -> standard Nemi render::Model adapter.
// Render-only conversion. CPU-safe; call render::uploadModel(dev, model) on
// the owning render thread. Uses existing model LOD/instancing/RHI pipeline.
#pragma once
#include "engine/world/TerraWeaveArborMesh.h"
#include "engine/world/TerraWeaveBranchLod.h"
#include "engine/render/Model.h"
#include "engine/render/Subsurface.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>

namespace nemi::terraweave {

// The points and levels are made in engine/fledge/tree_model.fdg, called by engine/render/fledge/TreeModel.cpp.

// vertexOwners (optional): one structural-branch index per model vertex for
// hierarchical wind rigs (TerraWeaveArborWind.h); -1 where a tier's skeleton
// differs from the High-detail one.
std::unique_ptr<render::Model> makeArborModel(
        const TreeProfile& profile, uint64_t seed,
        ArborMeshSettings meshSettings = {},
        std::vector<int32_t>* vertexOwners = nullptr);

struct BranchLodSettings {
    ArborMeshSettings mesh{8, true};
    float reducedPixels = 96.0f; // per-branch projected screen diameter
    float minimalPixels = 30.0f; // lower threshold => simplest branch
};

// A model with one *render node per branch*, not one LOD chain for the
// entire tree. The renderer performs frustum culling and screen-space LOD
// selection for each node separately, including children of the same tree.
// Every leaf cluster belongs to exactly one parent branch. Trunk remains
// independently visible at all detail tiers (tree billboard uses a different
// single-quad model).
std::unique_ptr<render::Model> makeArborBranchLodModel(
        const TreeProfile& profile, uint64_t seed,
        BranchLodSettings settings = {},
        std::vector<int32_t>* vertexOwners = nullptr);

// Whole-tree LOD chain with every branch of a detail tier MERGED into one
// mesh: one node, three MeshDefs (Full -> Reduced -> Minimal), each with
// exactly two primitives (bark, foliage). All trees of a species and tier
// share one primitive, so Renderer3D draws a whole forest of that species
// with ONE instanced draw per material (per instance-limit chunk) instead of
// one draw per branch node. The renderer picks the tier per TREE by its
// projected size (MeshDef::lods). Use with GPU hierarchical wind
// (vertex owners -> rig parts); CPU per-branch poses need the BranchLOD model.
struct TreeLodSettings {
    ArborMeshSettings mesh{8, true};
    float reducedPixels = 260.0f; // whole-tree projected diameter
    float minimalPixels = 110.0f;
};

std::unique_ptr<render::Model> makeArborTreeLodModel(
        const TreeProfile& profile, uint64_t seed,
        TreeLodSettings settings = {},
        std::vector<int32_t>* vertexOwners = nullptr);

} // namespace nemi::terraweave
