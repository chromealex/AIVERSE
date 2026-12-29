// Grown trees (TreeProfile::grownForm) -> render::Model: three merged levels, leaves with their own pictures.
// Wind rigs use the vertex colours, so the light inside the crown travels in the atlas: every sprig is there
// once per step of light, with that light as occlusion. Material 0 bark, 1 foliage; the foliage brings its
// textures (near grey: the season gives the colour), the bark a painted tile
// that a project's own bark replaces (applyBotanicalTexture).
#pragma once
#include "engine/render/Model.h"
#include "engine/render/Subsurface.h"
#include "engine/world/TerraWeaveArborGrownTree.h"
#include "engine/world/TerraWeaveCardSprig.h"
#include "engine/world/TerraWeaveArborGrowthMesh.h"
#include "engine/world/TerraWeavePlantMacro.h"
#include "engine/world/TerraWeaveSprigAtlas.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <tuple>

namespace nemi::terraweave {

struct GrownTreeModelSettings {
    int sprigPixels = 384;     // a sprig in the foliage colour; relief and surface take half
    float reducedPixels = 420, minimalPixels = 130; // whole-tree projected size
    TreeLOD finest = TreeLOD::High; // Medium leaves out the closest detail: less to grow, load and draw
    bool smallBark = false;         // bark pictures of 256 px
};

// Made in engine/fledge/tree_model.fdg and what it uses, called by engine/render/fledge/TreeModel.cpp.
std::unique_ptr<render::Model> makeGrownTreeModel(const TreeProfile& profile, uint64_t seed,
        const GrownTreeModelSettings& settings = {}, std::vector<int32_t>* vertexOwners = nullptr);

// The same tree without leaves: only wood, with the fine branches that the foliage hides in summer.
std::unique_ptr<render::Model> makeBareGrownTreeModel(const TreeProfile& profile, uint64_t seed,
        const GrownTreeModelSettings& settings = {}, std::vector<int32_t>* vertexOwners = nullptr);

} // namespace nemi::terraweave
