// The C++ side of engine/fledge/scene_tree.fdg.
#include "engine/sim/SceneHierarchy.h"
#include "engine/core/Columns.h"
#include "engine/fledge/Call.h"
#include <type_traits>

namespace nemi {
namespace {
using fledge::detail::SmallMemory;
using Node = SceneHierarchy::Node;
constexpr bool kWhole = std::is_same_v<Real, Fixed>;
using Number = std::conditional_t<kWhole, ::Fix, ::Float>;
using Numbers = std::conditional_t<kWhole, fl_arr_Fix, fl_arr_Float>;

static_assert(sizeof(LocalTransform) == 10 * sizeof(Number) && sizeof(WorldTransform) == 22 * sizeof(Number));
static_assert(sizeof(Node) == sizeof(::TreeNode) && offsetof(Node, parent) == offsetof(::TreeNode, parent) &&
              offsetof(Node, marks) == offsetof(::TreeNode, marks));

fl_arr_TreeNode view(std::vector<Node>& v) { return {reinterpret_cast<::TreeNode*>(v.data()), int64_t(v.size())}; }
fl_arr_int view(std::vector<int32_t>& v) { return {v.data(), int64_t(v.size())}; }
fl_arr_int state(int32_t (&v)[5]) { return {v, 5}; }
template <class T> Numbers numbers(std::span<T> rows) {
    return {reinterpret_cast<Number*>(const_cast<std::remove_const_t<T>*>(rows.data())), int64_t(rows.size_bytes() / sizeof(Number))};
}
// For either number of the simulation.
[[maybe_unused]] void place(fl_arr_Fix from, fl_arr_Fix to) { nemi_fdg_tree_place(from, to); }
[[maybe_unused]] void place(fl_arr_Float from, fl_arr_Float to) { nemi_fdg_tree_place_float(from, to); }
[[maybe_unused]] void place(fl_arr_TreeNode nodes, fl_arr_int queue, fl_arr_int state, fl_arr_int gens, fl_arr_u8 alive, fl_arr_int slot, fl_arr_Fix local,
           fl_arr_int at, fl_arr_Fix places, fl_arr_int rows) {
    nemi_fdg_tree_update(nodes, queue, state, gens, alive, slot, local, at, places, rows);
}
[[maybe_unused]] void place(fl_arr_TreeNode nodes, fl_arr_int queue, fl_arr_int state, fl_arr_int gens, fl_arr_u8 alive, fl_arr_int slot, fl_arr_Float local,
           fl_arr_int at, fl_arr_Float places, fl_arr_int rows) {
    nemi_fdg_tree_update_float(nodes, queue, state, gens, alive, slot, local, at, places, rows);
}
} // namespace

WorldTransform hierarchy_detail::root(const LocalTransform& local) {
    WorldTransform out;
    const SmallMemory memory;
    const auto from = numbers(std::span<const LocalTransform>(&local, 1));
    const auto to = numbers(std::span<WorldTransform>(&out, 1));
    place(from, to);
    return out;
}

bool SceneHierarchy::attach(World& w, Entity entity, LocalTransform local) {
    if (!w.alive(entity)) return false;
    if (entity.index >= nodes_.size()) {
        nodes_.resize(entity.index + 1);
        queue_.resize(entity.index + 1);
    }
    {
        const SmallMemory memory;
        if (!nemi_fdg_tree_attach(view(nodes_), view(queue_), state(state_), fledge::entity(entity))) return false;
    }
    w.add<LocalTransform>(entity, local);
    w.add<WorldTransform>(entity, hierarchy_detail::root(local));
    return true;
}

bool SceneHierarchy::setParent(World& w, Entity child, Entity parent) {
    if (!w.alive(child) || (parent.valid() && !w.alive(parent))) return false;
    ::Hung hung;
    {
        const SmallMemory memory;
        hung = nemi_fdg_tree_hang(view(nodes_), view(queue_), state(state_), fledge::entity(child), fledge::entity(parent));
    }
    if (hung != ::Hung_CHANGED) return hung == ::Hung_SAME;
    if (parent.valid()) w.add<Parent>(child, Parent{parent});
    else w.remove<Parent>(child);
    return true;
}

bool SceneHierarchy::setLocal(World& w, Entity entity, LocalTransform local) {
    if (!contains(entity) || !w.alive(entity)) return false;
    w.add<LocalTransform>(entity, local);
    invalidate(entity);
    return true;
}

void SceneHierarchy::invalidate(Entity entity) {
    const SmallMemory memory;
    nemi_fdg_tree_dirty(view(nodes_), view(queue_), state(state_), fledge::entity(entity));
}

bool SceneHierarchy::detach(World& w, Entity entity) {
    if (!contains(entity)) return false;
    std::vector<uint32_t> children;
    {
        const fledge::detail::ThreadMemory memory;
        children = fledge::detail::copied(nemi_fdg_tree_children(view(nodes_), fledge::entity(entity)));
    }
    for (const uint32_t child : children) setParent(w, nodes_[child].entity);
    {
        const SmallMemory memory;
        nemi_fdg_tree_detach(view(nodes_), view(queue_), state(state_), fledge::entity(entity));
    }
    if (w.alive(entity)) {
        w.remove<Parent>(entity);
        w.remove<LocalTransform>(entity);
        w.remove<WorldTransform>(entity);
    }
    return true;
}

void SceneHierarchy::rebuild(World& w) {
    nodes_.resize(w.generations().size());
    queue_.resize(nodes_.size());
    std::vector<Entity> wrong;
    {
        const fledge::detail::ThreadMemory memory;
        const auto* local = w.readColumn<LocalTransform>();
        const auto* parent = w.readColumn<Parent>();
        static_assert(sizeof(Parent) == sizeof(Entity));
        const auto parents = parent ? parent->values() : std::span<const Parent>();
        const auto list = nemi_fdg_tree_rebuild(view(nodes_), view(queue_), state(state_), fledge::owners(local), fledge::owners(parent),
                                                fledge::entities({&parents.data()->value, parents.size()}));
        for (int64_t i = 0; i < list.len; ++i) wrong.push_back(fledge::entity(list.ptr[i]));
    }
    for (const Entity child : wrong) w.remove<Parent>(child);
}

size_t SceneHierarchy::update(World& w) {
    if (state_[3] == 0) {
        state_[1] = state_[2] = 0;
        return 0;
    }
    int32_t updated = 0, visited = 0;
    for (;;) {
        const auto* local = w.readColumn<LocalTransform>();
        (void)w.readColumn<WorldTransform>(); // a child is placed by the place of its parent: this column is read as well as written
        auto* places = w.writeColumn<WorldTransform>();
        const auto from = numbers(local ? local->values() : std::span<const LocalTransform>());
        const auto to = numbers(places ? places->values() : std::span<WorldTransform>());
        rows_.resize(places ? places->size() : 0);
        {
            const fledge::detail::ThreadMemory memory;
            place(view(nodes_), view(queue_), state(state_), fledge::detail::view(w.generations()), fledge::flags(w.livingFlags()),
                  fledge::slots(local), from, fledge::slots(places), to, view(rows_));
        }
        w.columnTouched<WorldTransform>({rows_.data(), size_t(state_[1])});
        updated += state_[1];
        visited += state_[2];
        if (state_[4] == 0) break;
        // Somebody took a place away: all that lack one get it by index, whatever the history of the pool.
        std::vector<Entity> lacking;
        {
            const fledge::detail::ThreadMemory memory;
            const auto list = nemi_fdg_tree_lacking(view(nodes_), fledge::detail::view(w.generations()), fledge::flags(w.livingFlags()),
                                                    fledge::slots(local), fledge::slots(places));
            for (int64_t i = 0; i < list.len; ++i) lacking.push_back(fledge::entity(list.ptr[i]));
        }
        for (const Entity e : lacking) w.add<WorldTransform>(e);
    }
    state_[1] = updated;
    state_[2] = visited;
    return size_t(updated);
}
} // namespace nemi
