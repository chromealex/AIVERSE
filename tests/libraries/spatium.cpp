#include <aiverselib/algorithms/AdaptiveSpatial.h>
#include <cstdlib>
#include <iostream>

using Index = aiverse::lib::algorithms::AdaptiveSpatial3D<>;
using Backend = Index::Backend;

static void check(bool ok) {
    if (!ok) {
        std::cerr << "SPATIUM parity failure\n";
        std::exit(1);
    }
}

int main() {
    std::vector<Index::Entry> entries;
    for (uint64_t id = 0; id < 600; ++id) {
        const auto x = int64_t(id % 31) * 17 - 250;
        const auto y = int64_t(id / 31) * 19 - 180;
        const auto z = int64_t(id % 7) * 11 - 30;
        entries.push_back({id, {{x,y,z},{x+3,y+4,z+5}}});
    }
    const auto lo = std::numeric_limits<int64_t>::min();
    const auto hi = std::numeric_limits<int64_t>::max();
    entries.push_back({700, {{lo, -1, -1}, {hi, 1, 1}}});
    std::reverse(entries.begin(), entries.end());
    Index baseline;
    Index::Config config;
    config.backend = Backend::Flat;
    baseline.build(entries, config);
    std::vector<uint64_t> expected, actual;
    for (auto backend : {Backend::Flat, Backend::HashGrid, Backend::Bvh, Backend::Auto}) {
        Index index;
        config.backend = backend;
        config.localQueries = true;
        index.build(entries, config);
        check(index.size() == entries.size());
        check(index.backend() == (backend == Backend::Auto ? Backend::Bvh : backend));
        for (int64_t x = -300; x < 300; x += 13) {
            Index::Bounds q{{x,-22,-9},{x+21,66,33}};
            baseline.query(q, expected);
            index.query(q, actual);
            check(actual == expected);
        }
        Index::Bounds all{{lo,lo,lo},{hi,hi,hi}};
        baseline.query(all, expected);
        index.query(all, actual);
        check(actual == expected && actual.size() == entries.size());
        index.queryPoint({lo,0,0}, actual);
        check(actual == std::vector<uint64_t>{700});
        std::vector<Index::Bounds> queries{all, {{0,0,0},{0,0,0}}};
        std::vector<size_t> expectedOffsets, offsets;
        baseline.queryBatch(queries, expectedOffsets, expected);
        index.queryBatch(queries, offsets, actual);
        check(actual == expected && offsets == expectedOffsets);
        auto invalid = entries;
        invalid.push_back(entries.front());
        bool rejected = false;
        try { index.build(invalid, config); }
        catch (const std::invalid_argument&) { rejected = true; }
        check(rejected && index.size() == entries.size());
        index.query(all, actual);
        baseline.query(all, expected);
        check(actual == expected);
    }
    Index index;
    config.backend = Backend::Auto;
    index.build(std::span<const Index::Entry>{}, config);
    check(index.backend() == Backend::Flat && index.size() == 0);
    index.queryPoint({0,0,0}, actual);
    check(actual.empty());
    entries.erase(entries.begin()); // oversized object was first after reversal
    index.build(entries, config);
    check(index.backend() == Backend::HashGrid);
    config.localQueries = false;
    index.build(entries, config);
    check(index.backend() == Backend::Bvh);
    std::cout << "SPATIUM CPU backend parity PASS\n";
}
