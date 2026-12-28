// SHATTER D5: runtime Voronoi split of a chunk (engine/fledge/splinters.fdg), CPU reference of the GPU twin in
// engine/destruction/GpuDestructionSplit.h.
//
// When a chunk without authored children breaks, SHATTER can split it into Voronoi cells around sites derived from the
// break event key (no RNG state, same pieces on every machine). The chunk box is sampled on a G x G x G grid (G 2..32);
// each sample takes the nearest site (lowest index on ties). Per cell: sample count (volume share), the sample-index
// bounding box (the piece box), whether it touches the bottom face, and the number of sample faces it shares with every
// other cell (bond contact area). Pure 32-bit integer arithmetic, so the GPU result is bit-identical to this reference
// in both numeric modes (catalog check BitExact).
//
// Units. Grid space: G * 32 units per axis; sample (i, j, k) sits at 32 * i + 16. Sites are in grid units
// (0 .. G * 32 - 1). Distances are anisotropic: per axis delta * weight / 16 with weight = 256 * extent / max extent
// (1..256), so |term| <= 2^14 and the squared sum stays below 2^30.
// The exact polyhedral cell surfaces (interior faces, caps, UV) are presentation, built in D6 from the same sites.
#pragma once
#include "engine/fledge/Rubble.h"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::destruction {

inline constexpr std::uint32_t kMinSplitGrid = 2, kMaxSplitGrid = 32;
inline constexpr std::uint32_t kMinSplitSites = 2, kMaxSplitSites = 32;
inline constexpr std::uint32_t kSplitCellWords = 8;  // count, lo i/j/k, hi i/j/k, bottom

struct SplitInput {
    std::uint32_t grid = 8;
    std::array<std::int32_t, 3> weight{256, 256, 256};
    std::vector<std::array<std::int32_t, 4>> sites;  // x, y, z in grid units, w = 0
};
struct SplitResult {
    std::vector<std::uint32_t> labels;    // grid^3, x fastest
    std::vector<std::uint32_t> cells;     // kSplitCellWords per site; lo = 0xffffffff when the cell is empty
    std::vector<std::uint32_t> contacts;  // sites^2; [a * S + b] for a < b: shared sample faces
};

static_assert(sizeof(std::array<std::int32_t, 4>) == 16);
inline std::span<const std::int32_t> splitSiteNumbers(const SplitInput& in) {
    return {reinterpret_cast<const std::int32_t*>(in.sites.data()), in.sites.size() * 4};
}
inline bool validSplitInput(const SplitInput& in) {
    return in.grid <= kMaxSplitGrid && in.sites.size() <= kMaxSplitSites &&
           fledge::soundSplit(static_cast<std::int32_t>(in.grid), in.weight, splitSiteNumbers(in));
}
// Inputs validated by validSplitInput.
inline SplitResult splitReference(const SplitInput& in) {
    SplitResult r;
    const std::size_t g = in.grid, sites = in.sites.size();
    r.labels.resize(g * g * g);
    r.cells.resize(sites * kSplitCellWords);
    r.contacts.resize(sites * sites);
    fledge::splitChunk(static_cast<std::int32_t>(in.grid), in.weight, splitSiteNumbers(in), r.labels, r.cells, r.contacts);
    return r;
}

// Sites from an event key: SplitMix64 per site, uniform in grid space. Optional focus (grid units) pulls the first
// half of the sites into a ball of `focusRadius` grid units around it (denser cracks near the hit).
inline std::vector<std::array<std::int32_t, 4>> splitSites(std::uint64_t key, std::uint32_t grid, std::uint32_t count,
                                                           const std::array<std::int32_t, 3>* focus = nullptr,
                                                           std::int32_t focusRadius = 0) {
    const auto numbers = fledge::chunkSites(key, static_cast<std::int32_t>(grid), static_cast<std::int32_t>(count),
                                            focus ? std::span<const std::int32_t>(*focus) : std::span<const std::int32_t>(), focusRadius);
    std::vector<std::array<std::int32_t, 4>> sites(numbers.size() / 4);
    for (std::size_t i = 0; i < numbers.size(); ++i) sites[i / 4][i % 4] = numbers[i];
    return sites;
}

}  // namespace nemi::destruction
