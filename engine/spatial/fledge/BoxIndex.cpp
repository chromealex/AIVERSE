// The C++ side of the tree in engine/fledge/box_search.fdg.
#include "engine/spatial/BoxIndex.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <limits>
#include <new>
#include <stdexcept>

namespace nemi::spatial {
namespace {
using fledge::detail::InMemory;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;
using Object = decltype(nemi_fdg_box_index({}, 0, 0, {}));
constexpr BoxIndex::Box kAll{{INT64_MIN, INT64_MIN, INT64_MIN}, {INT64_MAX, INT64_MAX, INT64_MAX}};

static_assert(sizeof(BoxIndex::Item) == sizeof(::spatial_Item) && offsetof(BoxIndex::Item, box) == offsetof(::spatial_Item, box));
fl_arr_spatial_Item rows(std::span<const BoxIndex::Item> items) {
    return {const_cast<::spatial_Item*>(reinterpret_cast<const ::spatial_Item*>(items.data())), int64_t(items.size())};
}
// Fledge orders ids as numbers with a sign.
void unsignedOrder(std::span<uint64_t> ids) {
    std::rotate(ids.begin(), std::find_if(ids.begin(), ids.end(), [](uint64_t id) { return int64_t(id) >= 0; }), ids.end());
}
} // namespace

struct BoxIndex::State {
    State(std::span<const Item> items, int leaf, Tree tree) {
        if (!memory) throw std::bad_alloc();
        int32_t good = 0;
        {
            const InMemory here(memory);
            object = nemi_fdg_box_index(rows(items), int32_t(tree), leaf, {&good, 1});
        }
        if (good) return;
        nemi_fdg_memory_free(memory);
        throw std::invalid_argument("invalid boxes");
    }
    ~State() { nemi_fdg_memory_free(memory); }
    State(const State&) = delete;
    State& operator=(const State&) = delete;

    int64_t call(BoxDo what, uint64_t id, const Box& b, void* out = nullptr, size_t room = 0) const {
        return object.fn(object.ctx, what, int64_t(id), b.low[0], b.low[1], b.low[2], b.high[0], b.high[1], b.high[2], out,
                         int32_t(std::min<size_t>(room, std::numeric_limits<int32_t>::max())));
    }
    size_t list(BoxDo what, const Box& b, std::span<uint64_t> ids) const {
        const ThreadMemory here;
        const size_t count = size_t(call(what, 0, b, ids.data(), ids.size()));
        if (count <= ids.size()) unsignedOrder(ids.first(count));
        return count;
    }
    void list(BoxDo what, const Box& b, std::vector<uint64_t>& ids) const {
        ids.resize(std::max<size_t>(ids.capacity(), 32));
        size_t count = list(what, b, std::span(ids));
        if (count > ids.size()) ids.resize(count), count = list(what, b, std::span(ids));
        ids.resize(count);
    }

    fl_memory* memory = nemi_fdg_memory_new(0);
    Object object{};
    size_t moves = 0;
};

BoxIndex::BoxIndex(std::span<const Item> items, int leaf, Tree tree) : size_(items.size()), leaf_(leaf), tree_(tree) {
    if (!items.empty()) state_ = std::make_shared<State>(items, leaf, tree);
}
void BoxIndex::ask(const Box& box, std::vector<uint64_t>& ids) const {
    ids.clear();
    if (state_) state_->list(BoxDo_ASK, box, ids);
}
void BoxIndex::along(const Point& from, const Point& to, std::vector<uint64_t>& ids) const {
    ids.clear();
    if (state_) state_->list(BoxDo_ALONG, {from, to}, ids);
}
size_t BoxIndex::at(const Point& p, std::span<uint64_t> ids) const { return state_ ? state_->list(BoxDo_ASK, {p, p}, ids) : 0; }
bool BoxIndex::any(const Box& box) const {
    const SmallMemory memory;
    return state_ && state_->call(BoxDo_HAS, 0, box);
}
bool BoxIndex::boxOf(uint64_t id, Box& box) const {
    static_assert(sizeof(Box) == 6 * sizeof(int64_t));
    const SmallMemory memory;
    return state_ && state_->call(BoxDo_BOX, id, {}, &box, 6);
}
bool BoxIndex::move(uint64_t id, const Box& box) {
    Box old;
    if (!boxOf(id, old)) return false;
    for (size_t a = 0; a < 3; ++a)
        if (box.low[a] > box.high[a]) return false;
    // A move leaves a little behind in the memory of the tree: after as many moves as there are boxes it is made anew.
    if (state_.use_count() > 1 || state_->moves > size_ + 64) {
        std::vector<uint64_t> ids;
        ask(kAll, ids);
        std::vector<Item> items(ids.size());
        for (size_t i = 0; i < ids.size(); ++i) items[i].id = ids[i], boxOf(ids[i], items[i].box);
        state_ = std::make_shared<State>(items, leaf_, tree_);
    }
    ++state_->moves;
    const InMemory here(state_->memory);
    return state_->call(BoxDo_MOVE, id, box);
}
size_t BoxIndex::nodes() const {
    const SmallMemory memory;
    return state_ ? size_t(state_->call(BoxDo_NODES, 0, {})) : 0;
}

size_t mostInOneCell(std::span<const BoxIndex::Item> items, int64_t cell) {
    const ThreadMemory memory;
    return size_t(nemi_fdg_box_crowd(rows(items), cell));
}

} // namespace nemi::spatial
