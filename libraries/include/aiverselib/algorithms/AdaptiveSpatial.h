#pragma once
#include "Bvh.h"
#include <variant>

namespace aiverse::lib::algorithms {

// CPU snapshot facade. The automatic policy is deterministic, not a measured
// performance guarantee. This index owns only derived bounds and IDs.
template<std::size_t N, class Id = uint64_t>
class AdaptiveSpatial {
public:
    using Tree = Bvh<N, Id>;
    using Grid = SpatialHash<N, Id>;
    using Point = typename Tree::Point;
    using Bounds = typename Tree::Bounds;
    using Entry = typename Tree::Entry;
    enum class Backend { Auto, Flat, HashGrid, Bvh };
    struct Config {
        Backend backend = Backend::Auto;
        int64_t cellSize = 64;
        std::size_t flatLimit = 64;
        std::size_t leafSize = 8;
        bool localQueries = false;
    };

private:
    using Flat = std::vector<Entry>;
    using Storage = std::variant<Flat, Grid, Tree>;
    Storage storage_;
    std::size_t size_ = 0;
    Backend backend_ = Backend::Flat;

    static void validate(const Bounds& b) {
        for (std::size_t i = 0; i < N; ++i)
            if (b.min[i] > b.max[i])
                throw std::invalid_argument("invalid spatial bounds");
    }

    static bool overlap(const Bounds& a, const Bounds& b) {
        for (std::size_t i = 0; i < N; ++i)
            if (a.max[i] < b.min[i] || b.max[i] < a.min[i])
                return false;
        return true;
    }

    static int64_t cell(int64_t x, int64_t size) {
        return x / size - (x % size < 0);
    }

    // Bound replication for Auto. Explicit HashGrid remains available even
    // for large entries; the existing grid handles its oversized fallback.
    static bool cheapGrid(const Flat& entries, int64_t cellSize) {
        constexpr uint64_t maxCells = 8;
        for (const auto& entry : entries) {
            uint64_t count = 1;
            for (std::size_t i = 0; i < N; ++i) {
                const auto lo = cell(entry.bounds.min[i], cellSize);
                const auto hi = cell(entry.bounds.max[i], cellSize);
                const auto span = uint64_t(hi) - uint64_t(lo);
                if (span >= maxCells || count > maxCells / (span + 1))
                    return false;
                count *= span + 1;
            }
        }
        return true;
    }

public:
    // Rebuild is transactional for validation errors. No writes may overlap
    // queries; const readers may use independent output buffers concurrently.
    void build(std::span<const Entry> input, Config config = {}) {
        if (config.cellSize <= 0 || !config.leafSize)
            throw std::invalid_argument("invalid spatial configuration");
        Flat sorted(input.begin(), input.end());
        for (const auto& e : sorted) validate(e.bounds);
        std::sort(sorted.begin(), sorted.end(),
                  [](const Entry& a, const Entry& b) { return a.id < b.id; });
        for (std::size_t i = 1; i < sorted.size(); ++i)
            if (sorted[i - 1].id == sorted[i].id)
                throw std::invalid_argument("duplicate spatial id");
        auto selected = config.backend;
        if (selected == Backend::Auto) {
            if (sorted.size() <= config.flatLimit)
                selected = Backend::Flat;
            else if (config.localQueries && cheapGrid(sorted, config.cellSize))
                selected = Backend::HashGrid;
            else
                selected = Backend::Bvh;
        }
        const auto count = sorted.size();
        Storage next;
        switch (selected) {
        case Backend::Flat:
            next.template emplace<Flat>(std::move(sorted));
            break;
        case Backend::HashGrid: {
            auto& grid = next.template emplace<Grid>(config.cellSize);
            for (const auto& e : sorted) grid.upsert(e.id, e.bounds);
            break;
        }
        case Backend::Bvh:
            next.template emplace<Tree>().build(sorted, config.leafSize);
            break;
        default:
            throw std::invalid_argument("invalid spatial backend");
        }
        storage_ = std::move(next);
        size_ = count;
        backend_ = selected;
    }

    // Inclusive integer AABB; sorted, unique IDs for every backend.
    void query(const Bounds& bounds, std::vector<Id>& out) const {
        validate(bounds);
        if (const auto* flat = std::get_if<Flat>(&storage_)) {
            out.clear();
            for (const auto& e : *flat)
                if (overlap(bounds, e.bounds)) out.push_back(e.id);
        } else if (const auto* grid = std::get_if<Grid>(&storage_)) {
            grid->query(bounds, out);
        } else {
            std::get<Tree>(storage_).query(bounds, out);
        }
    }

    void queryPoint(const Point& point, std::vector<Id>& out) const {
        query({point, point}, out);
    }

    void queryBatch(std::span<const Bounds> queries,
                    std::vector<std::size_t>& offsets,
                    std::vector<Id>& ids) const {
        offsets.clear();
        ids.clear();
        offsets.push_back(0);
        std::vector<Id> scratch;
        for (const auto& b : queries) {
            query(b, scratch);
            ids.insert(ids.end(), scratch.begin(), scratch.end());
            offsets.push_back(ids.size());
        }
    }

    std::size_t size() const noexcept { return size_; }
    Backend backend() const noexcept { return backend_; }
};

template<class Id = uint64_t> using AdaptiveSpatial2D = AdaptiveSpatial<2, Id>;
template<class Id = uint64_t> using AdaptiveSpatial3D = AdaptiveSpatial<3, Id>;

} // namespace aiverse::lib::algorithms
