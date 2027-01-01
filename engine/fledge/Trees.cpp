#include "Trees.h"
#include "Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::copiedAs;
using detail::items;

TreeSpecies treeSpecies() {
    const ThreadMemory memory;
    return {detail::texts(nemi_fdg_tree_species_texts()), copiedAs<int32_t>(nemi_fdg_tree_species_numbers()),
            copiedAs<float>(nemi_fdg_tree_species_tints())};
}
bool soundTreeForm(Ints form) {
    const ThreadMemory memory;
    return nemi_fdg_tree_sound(items(form));
}
std::vector<int32_t> sizedTreeForm(Ints form, int64_t low, int64_t high, int64_t trunk, int64_t crown, uint32_t kind, uint64_t seed) {
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_tree_sized(items(form), low, high, trunk, crown, kind, seed));
}
std::vector<int32_t> growTree(Ints form, uint64_t seed) {
    const ThreadMemory memory;
    return copiedAs<int32_t>(nemi_fdg_tree_grow(items(form), seed));
}

static detail::Items branches(const TreeWood& w) { return {w.branches, w.branchCount, sizeof(Bough)}; }
static detail::Items leaves(const TreeWood& w) { return {w.leaves, w.leafCount, sizeof(Tuft)}; }

int32_t grownTreeSkeleton(Ints form, uint64_t seed, int32_t most, const TreeWood& out) {
    const ThreadMemory memory;
    return nemi_fdg_tree_skeleton(items(form), seed, most, branches(out), leaves(out));
}
int32_t thickTreeBranches(Ints growth, uint64_t seed, int32_t most, std::span<int32_t> owner, const TreeWood& out) {
    const ThreadMemory memory;
    return nemi_fdg_tree_thick(items(growth), seed, most, items(owner), branches(out), leaves(out));
}
TreeSize treeRecipeSize(Ints recipe, uint32_t kind, uint64_t seed, int32_t detail) {
    const SmallMemory memory;
    const auto size = nemi_fdg_tree_recipe_size(items(recipe), kind, seed, detail);
    return {size.height, size.crown, size.branches, size.leaves};
}
void treeFromRecipe(Ints recipe, uint32_t kind, uint64_t seed, int32_t detail, const TreeWood& out) {
    const SmallMemory memory;
    nemi_fdg_tree_recipe(items(recipe), kind, seed, detail, branches(out), leaves(out));
}
int32_t ageTree(const TreeWood& tree, uint64_t seed, int32_t dead) {
    const SmallMemory memory;
    return nemi_fdg_tree_age(branches(tree), leaves(tree), seed, dead);
}
} // namespace nemi::fledge
