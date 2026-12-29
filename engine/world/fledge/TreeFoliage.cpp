#include "engine/world/fledge/TreeFoliage.h"
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveArborGrowthMesh.h"

namespace nemi::fledge {
using detail::ThreadMemory;
using detail::items;
using terraweave::ArborMesh;
using terraweave::ArborSprigPlace;
using terraweave::ArborVertex;
using terraweave::GrownTierSettings;

static_assert(sizeof(ArborVertex) == sizeof(Skin) && offsetof(ArborVertex, nx) == offsetof(Skin, normal) && offsetof(ArborVertex, u) == offsetof(Skin, u) &&
              offsetof(ArborVertex, material) == offsetof(Skin, material) && offsetof(ArborVertex, owner) == offsetof(Skin, owner) &&
              offsetof(ArborVertex, color) == offsetof(Skin, colour));
static_assert(sizeof(ArborSprigPlace) == sizeof(Sprig) && offsetof(ArborSprigPlace, soft) == offsetof(Sprig, soft) &&
              offsetof(ArborSprigPlace, open) == offsetof(Sprig, open) && offsetof(ArborSprigPlace, variant) == offsetof(Sprig, picture) &&
              offsetof(ArborSprigPlace, fold) == offsetof(Sprig, fold));
static_assert(sizeof(GrownTierSettings) == sizeof(Detail) && offsetof(GrownTierSettings, sprigs) == offsetof(Detail, sprigs) &&
              offsetof(GrownTierSettings, cells) == offsetof(Detail, cells) && offsetof(GrownTierSettings, thinnestShare) == offsetof(Detail, share));

static GrownTierSettings settings(const Detail& d) {
    GrownTierSettings out;
    std::memcpy(static_cast<void*>(&out), &d, sizeof out);
    return out;
}
GrownTierSettings treeDetail(int32_t level, float sprigCm, size_t shoots) {
    return settings(nemi_fdg_tree_detail(level, sprigCm, int32_t(std::min(shoots, detail::kMost))));
}
GrownTierSettings bareTreeDetail(int32_t level, float trunkCm) {
    return settings(nemi_fdg_tree_bare(level, trunkCm));
}

std::vector<ArborSprigPlace> treeSprigs(const GrownTree& t, uint32_t pictures) {
    const ThreadMemory memory;
    return detail::copiedAs<ArborSprigPlace>(nemi_fdg_tree_sprigs(items(t.growth), items(t.form), t.seed, items(t.owner), int32_t(pictures)));
}

static fl_fn_TreeFace__void into(std::vector<uint32_t>& corners) {
    return {[](void* list, TreeFace f) {
                static_cast<std::vector<uint32_t>*>(list)->insert(static_cast<std::vector<uint32_t>*>(list)->end(), {uint32_t(f.a), uint32_t(f.b), uint32_t(f.c)});
            }, &corners};
}
ArborMesh dressedTree(const GrownTree& t, std::span<const ArborSprigPlace> sprigs, const GrownTierSettings& d) {
    const ThreadMemory memory;
    ArborMesh out;
    out.vertices = detail::copiedAs<ArborVertex>(nemi_fdg_tree_dressed(items(t.growth), items(t.form), t.seed, items(t.owner), items(sprigs), detail::value(d), into(out.indices)));
    return out;
}
ArborMesh treeWood(const GrownTree& t, const GrownTierSettings& d) {
    const ThreadMemory memory;
    ArborMesh out;
    out.vertices = detail::copiedAs<ArborVertex>(nemi_fdg_tree_wood(items(t.growth), items(t.form), t.seed, items(t.owner), detail::value(d), into(out.indices)));
    return out;
}
} // namespace nemi::fledge
