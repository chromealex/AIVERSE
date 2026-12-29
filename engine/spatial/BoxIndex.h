// Boxes with ids in a tree: which of them meet a box, a point or a straight way (box_search.fdg, package `spatial` of Fledge).
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace nemi::spatial {

// Whole coordinates; a flat world leaves the third at 0. Both corners belong to a box, answers are exact and in the order of ids.
// Places farther out than 2^62 count as if they were there. Any number of threads may ask at once while nobody moves a box.
class BoxIndex {
public:
    using Point = std::array<int64_t, 3>;
    struct Box { Point low{}, high{}; };
    struct Item { uint64_t id = 0; Box box; };
    // Quick to make; quick to ask when sizes differ or boxes stand in groups; often the quickest to ask.
    enum class Tree : uint8_t { Halves, Surface, Joined };

    BoxIndex() = default;
    // Throws std::invalid_argument if a box is not valid or an id comes twice.
    explicit BoxIndex(std::span<const Item> items, int leaf = 8, Tree tree = Tree::Halves);

    void ask(const Box& box, std::vector<uint64_t>& ids) const;
    void along(const Point& from, const Point& to, std::vector<uint64_t>& ids) const;
    bool any(const Box& box) const;
    bool boxOf(uint64_t id, Box& box) const;
    // Gives a box another place; false if there is no such id or the box is not valid.
    bool move(uint64_t id, const Box& box);
    size_t size() const noexcept { return size_; }
    size_t nodes() const;

    template <class Fn> void eachAt(const Point& p, Fn&& fn) const {
        std::array<uint64_t, 64> few;
        const size_t count = at(p, few);
        if (count > few.size()) {
            std::vector<uint64_t> ids;
            ask({p, p}, ids);
            for (const uint64_t id : ids) fn(id);
        } else {
            for (size_t i = 0; i < count; ++i) fn(few[i]);
        }
    }

private:
    struct State;
    size_t at(const Point& p, std::span<uint64_t> ids) const;
    std::shared_ptr<State> state_;   // copies share it until one of them moves a box
    size_t size_ = 0;
    int leaf_ = 8;
    Tree tree_ = Tree::Halves;
};

// The most boxes that one cell of a grid has.
size_t mostInOneCell(std::span<const BoxIndex::Item> items, int64_t cell);

} // namespace nemi::spatial
