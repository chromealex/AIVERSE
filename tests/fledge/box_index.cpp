// Boxes in a tree for C++ (box_search.fdg, engine/spatial/BoxIndex.h) against a look at every box.
#include "engine/spatial/BoxIndex.h"
#include <algorithm>
#include <cstdio>
#include <random>
#include <stdexcept>
#include <thread>
using namespace nemi::spatial;
using Box = BoxIndex::Box;
using Item = BoxIndex::Item;
using Ids = std::vector<uint64_t>;

static int faults = 0;
static void check(bool good, const char* what) {
    if (!good && ++faults < 20) std::printf("FAILED: %s\n", what);
}
static std::mt19937_64 dice(5);
static int64_t some(int64_t n) { return int64_t(dice() % uint64_t(n)); }
static Box box(int64_t apart, int64_t side, bool flat) {
    Box b;
    for (size_t a = 0; a < 3; ++a)
        if (a < 2 || !flat) b.low[a] = some(apart) - apart / 2, b.high[a] = b.low[a] + some(side);
    return b;
}
static bool meet(const Box& a, const Box& b) {
    for (size_t i = 0; i < 3; ++i)
        if (a.high[i] < b.low[i] || b.high[i] < a.low[i]) return false;
    return true;
}
static Ids slow(const std::vector<Item>& items, const Box& b) {
    Ids out;
    for (const Item& e : items)
        if (meet(e.box, b)) out.push_back(e.id);
    std::sort(out.begin(), out.end());
    return out;
}
static bool refused(const std::vector<Item>& items, int leaf = 8) {
    try { BoxIndex index(items, leaf); } catch (const std::invalid_argument&) { return true; }
    return false;
}

static void same(BoxIndex::Tree tree, bool flat, int leaf) {
    std::vector<Item> items;
    for (uint64_t i = 0; i < 700; ++i) items.push_back({(i % 3) << 62 | i, box(4000, i % 50 ? 60 : 3000, flat)});
    const Box everywhere{{INT64_MIN, INT64_MIN, INT64_MIN}, {INT64_MAX, INT64_MAX, INT64_MAX}};
    items.push_back({UINT64_MAX, everywhere});
    BoxIndex index(items, leaf, tree);
    check(index.size() == items.size() && index.nodes() > items.size() / size_t(leaf), "size");
    Ids got;
    for (int round = 0; round < 4; ++round) {
        for (int q = 0; q < 200; ++q) {
            const Box b = q % 20 ? box(5000, q % 3 ? 200 : 1, flat) : everywhere;
            const Ids want = slow(items, b);
            index.ask(b, got);
            check(got == want, "ask");
            check(index.any(b) == !want.empty(), "any");
            Ids at;
            index.eachAt(b.low, [&](uint64_t id) { at.push_back(id); });
            check(at == slow(items, {b.low, b.low}), "eachAt");
        }
        const BoxIndex before = index;
        const auto old = items;
        for (int i = 0; i < 300; ++i) {
            Item& e = items[size_t(some(int64_t(items.size())))];
            e.box = box(6000, 80, flat);
            check(index.move(e.id, e.box), "move");
            Box now;
            check(index.boxOf(e.id, now) && now.low == e.box.low && now.high == e.box.high, "boxOf");
        }
        const Box b = box(3000, 900, flat);
        before.ask(b, got);
        check(got == slow(old, b), "a copy stays as it was");
    }
    check(!index.move(12345678, box(10, 10, flat)) && !index.move(items[0].id, {{1, 0, 0}, {0, 0, 0}}), "a move that cannot be");
}

int main() {
    for (const auto tree : {BoxIndex::Tree::Halves, BoxIndex::Tree::Surface, BoxIndex::Tree::Joined})
        for (const bool flat : {false, true})
            for (const int leaf : {1, 4, 8}) same(tree, flat, leaf);

    // Straight ways: what they touch, ends and edges too.
    const BoxIndex few(std::vector<Item>{{1, {{0, 0, 0}, {10, 10, 10}}}, {2, {{20, 0, 0}, {30, 10, 10}}}, {3, {{0, 20, 0}, {10, 30, 10}}}});
    const auto along = [&](BoxIndex::Point a, BoxIndex::Point b) { Ids out; few.along(a, b, out); return out; };
    check(along({-5, 5, 5}, {40, 5, 5}) == Ids{1, 2}, "along x");
    check(along({-5, 5, 5}, {-1, 5, 5}).empty() && along({-5, 5, 5}, {0, 5, 5}) == Ids{1}, "it ends at a side");
    check(along({15, 0, 0}, {0, 15, 0}) == Ids{1} && along({21, 0, 0}, {0, 21, 0}) == (Ids{2, 3}), "past an edge");
    check(along({20, 20, 0}, {20, 20, 0}).empty() && along({10, 10, 10}, {10, 10, 10}) == Ids{1}, "a point");
    check(along({INT64_MIN, 5, 5}, {INT64_MAX, 5, 5}) == (Ids{1, 2}), "a long way");

    check(refused({{1, {{1, 0, 0}, {0, 0, 0}}}}) && refused({{1, {}}, {1, {}}}) && refused({{1, {}}}, 0), "refused");
    BoxIndex none;
    Ids got{1};
    none.ask({}, got);
    check(got.empty() && !none.any({}) && !none.nodes() && !none.move(1, {}) && !none.size(), "empty");

    std::vector<Item> stack;
    for (uint64_t i = 0; i < 200; ++i) stack.push_back({i, {{0, 0, 0}, {9, 9, 0}}});
    stack.push_back({200, {{100, 0, 0}, {120, 0, 0}}});
    check(mostInOneCell(stack, 10) == 200 && mostInOneCell({}, 10) == 0, "most in one cell");
    const BoxIndex deep(stack);
    size_t count = 0;
    deep.eachAt({3, 3, 0}, [&](uint64_t id) { count += id == count; });
    check(count == 200, "many at one point");

    std::vector<std::thread> many;
    std::vector<int> good(4);
    for (int t = 0; t < 4; ++t)
        many.emplace_back([&, t] {
            Ids out;
            bool all = true;
            for (int i = 0; i < 20000; ++i) deep.ask({{i % 130, 0, 0}, {i % 130, 0, 0}}, out), all = all && out.size() == (i % 130 < 10 ? 200u : i % 130 < 100 || i % 130 > 120 ? 0u : 1u);
            good[size_t(t)] = all;
        });
    for (auto& t : many) t.join();
    check(good == std::vector<int>(4, 1), "many threads");

    std::printf("box_index: %d faults\n", faults);
    return faults != 0;
}
