// Universal deterministic scene hierarchy for ECS entities (game-module/native games). Written in Fledge
// (engine/fledge/scene_tree.fdg). Standalone, no render matrices or floating point in the simulation.
// Existing Transform remains an independent world-space legacy component.
#pragma once
#include "CommonComponents.h"
#include <cstdint>
#include <vector>

namespace nemi {
namespace hierarchy_detail {
// The place in the world of something without a parent. The rotation has to be a unit quaternion.
WorldTransform root(const LocalTransform& local);
inline AffineTransform localAffine(const LocalTransform& local) { return root(local).affine; }
} // namespace hierarchy_detail

// Parent and LocalTransform are the authoritative components. WorldTransform
// is a derived cache, NOT serialized game state; rebuild after load/rollback.
// Structural mutations should go through SceneHierarchy to maintain indices.
class SceneHierarchy {
public:
    struct Node {
        Entity entity;
        int32_t parent = -1, child = -1, next = -1, before = -1, marks = 0;
    };

    size_t size() const { return size_t(state_[0]); }
    size_t lastUpdated() const { return size_t(state_[1]); }
    size_t lastVisited() const { return size_t(state_[2]); }
    bool contains(Entity e) const {
        return e.valid() && e.index < nodes_.size() && (nodes_[e.index].marks & 1) && nodes_[e.index].entity == e;
    }
    // Register an entity with default local transform, without a parent.
    bool attach(World& w, Entity entity, LocalTransform local = {});
    // Keep local values when changing parent. No implicit floating-point
    // matrix inverse; preserve-world reparent is a separate authoring operation.
    bool setParent(World& w, Entity child, Entity parent = kNullEntity);
    bool setLocal(World& w, Entity entity, LocalTransform local);
    void invalidate(Entity entity);
    // Detach direct children to scene roots. Destroying the Entity itself is
    // caller-owned; invoke before World::destroy()/flush().
    bool detach(World& w, Entity entity);
    // Rebuild derived indices from ECS components after save/load/rollback.
    // Invalid/cyclic parent links become roots, preserving valid local data.
    void rebuild(World& w);
    // Top-down update. Clean branches are left out; no recursion, so any depth of nesting is fine.
    size_t update(World& w);

private:
    std::vector<Node> nodes_;            // for each index of an entity
    std::vector<int32_t> queue_, rows_;  // tops with something dirty; the places that the last update wrote
    int32_t state_[5] = {};              // nodes, updated, visited, waiting in the queue, without a place
};
} // namespace nemi
