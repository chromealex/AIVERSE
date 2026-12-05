#pragma once
#include "engine/world/TerraWeaveTreeColliders.h"

namespace aiverse::editor {

// A bounded Scene window. Tile identifiers use generator space, while both
// rendering and SpatialWorld receive the same filtered map-local placements.
class TerraWeaveForestTiles {
public:
    using Trees = std::vector<terraweave::FoliageInstance>;
    static constexpr int maxRadius = 8;

    void clear() {
        trees_.clear();
        spatial_.clear();
        publisher_ = {};
    }

    void retain(int64_t x, int64_t z, int radius) {
        if (radius < 0 || radius > maxRadius)
            throw std::invalid_argument("Scene forest tile radius");
        for (auto it = trees_.begin(); it != trees_.end();) {
            const auto cell = it->first;
            if (std::abs(x-cell.x) <= radius && std::abs(z-cell.z) <= radius) {
                ++it;
                continue;
            }
            publisher_.unload(spatial_, cell);
            it = trees_.erase(it);
        }
    }

    template<class Generate>
    const Trees& load(world::Cell cell, const terraweave::TreeTrunkShapes& shapes, Generate generate) {
        if (auto found = trees_.find(cell); found != trees_.end()) return found->second;
        auto trees = generate();
        std::vector<terraweave::TreeTrunkCollider> trunks;
        trunks.reserve(trees.size());
        for (const auto& tree : trees)
            if (auto trunk = terraweave::makeTreeTrunkCollider(tree, shapes.at(tree.speciesId), {}))
                trunks.push_back(*trunk);
        std::sort(trunks.begin(), trunks.end(), [](const auto& a, const auto& b) {
            return a.tree < b.tree;
        });
        // Modulo slots cannot alias within a retained 17x17 window. Evict
        // departing tiles first, including on teleports and negative origins.
        constexpr int side = 2*maxRadius + 1;
        const auto slot = [](int v) { return (v % side + side) % side; };
        constexpr uint32_t capacity = 65535;
        const auto first = 1u + capacity * (slot(cell.x) + side*slot(cell.z));
        auto it = trees_.emplace(cell, std::move(trees)).first;
        try {
            publisher_.publish(spatial_, cell, trunks, first, capacity);
        } catch (...) {
            trees_.erase(it);
            throw;
        }
        return it->second;
    }

    const world::SpatialWorld& spatial() const { return spatial_; }
    size_t resident() const { return trees_.size(); }

private:
    std::map<world::Cell, Trees> trees_;
    world::SpatialWorld spatial_;
    terraweave::TreeTrunkCollisionPublisher publisher_;
};
} // namespace aiverse::editor
