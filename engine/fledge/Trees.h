#pragma once
// Skeletons of trees, written in Fledge: trees.fdg says what the numbers in these lists are. engine/world/TerraWeaveArbor*.h is what
// other code uses.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {
using Ints = std::span<const int32_t>;
inline constexpr size_t kTreeForm = 24, kTreeNode = 8;

struct TreeSpecies {
    std::vector<std::string> texts; // name, leaf, bark of each
    std::vector<int32_t> numbers;   // form, size of a sprig, sides and size of a bough
    std::vector<float> tints;       // of the bark: red, green, blue
};
TreeSpecies treeSpecies();

bool soundTreeForm(Ints form);
// These give an empty list for input that is not sound.
std::vector<int32_t> sizedTreeForm(Ints form, int64_t low, int64_t high, int64_t trunk, int64_t crown, uint32_t kind, uint64_t seed);
std::vector<int32_t> growTree(Ints form, uint64_t seed);

// The branches and the leaves of a skeleton: TreeBranch and LeafCluster of engine/world/TerraWeaveArbor.h.
struct TreeWood {
    void* branches;
    size_t branchCount;
    void* leaves;
    size_t leafCount;
};
struct TreeSize {
    int32_t height, crown, branches, leaves; // a height of 0: the recipe is not sound
};
// These two write at most one branch more than `most`, as many leaves, and give how many; -1 for a form that is not sound.
int32_t grownTreeSkeleton(Ints form, uint64_t seed, int32_t most, const TreeWood& out);
int32_t thickTreeBranches(Ints growth, uint64_t seed, int32_t most, std::span<int32_t> owner, const TreeWood& out);
TreeSize treeRecipeSize(Ints recipe, uint32_t kind, uint64_t seed, int32_t detail);
void treeFromRecipe(Ints recipe, uint32_t kind, uint64_t seed, int32_t detail, const TreeWood& out);
// Gives how many leaves are left, or -1 if a branch comes before its parent.
int32_t ageTree(const TreeWood& tree, uint64_t seed, int32_t dead);
} // namespace nemi::fledge
