// Immutable render-only adapter for Nemi WorldScene's authored terrain
// height tiles. All input/output positions are signed world centimetres.
// Interpolation follows readChunkCollision()'s (a,c,b), (a,d,c) diagonal.
// Does not modify collision physics, navmesh, ECS or game state.
// In Fledge: engine/fledge/authored_ground.fdg, engine/world/fledge/Ground.cpp.
#pragma once

#include "engine/mechanics/world/WorldAssets.h"
#include "engine/world/TerraWeave.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct AuthoredHeightTileCm {
    uint32_t resolution = 0;
    std::vector<int32_t> heightsCm; // x + z*resolution; copied from WorldScene terrain
};

class AuthoredWorldHeightSnapshot {
public:
    explicit AuthoredWorldHeightSnapshot(int32_t worldCellSizeMetres)
        : cellSizeCm_(int64_t(worldCellSizeMetres) * 100) {
        if (worldCellSizeMetres < 1 || worldCellSizeMetres > 4096)
            throw std::invalid_argument("TerraWeave authored tile cell size");
    }

    void setTile(world::Cell key, AuthoredHeightTileCm tile) {
        if (tile.resolution < 2 || tile.resolution > 129 ||
            tile.heightsCm.size() !=
                size_t(tile.resolution) * size_t(tile.resolution))
            throw std::invalid_argument("TerraWeave authored tile resolution");
        tiles_[key] = std::move(tile);
    }

    size_t tileCount() const { return tiles_.size(); }
    // Triangle interpolation is convex; include all vertex extrema and
    // leave interpolation rounding slack to the consuming bounds planner.
    std::optional<std::pair<int32_t,int32_t>> heightExtremaCm()const{
        if(tiles_.empty())return {};
        int32_t lo=std::numeric_limits<int32_t>::max(),hi=std::numeric_limits<int32_t>::min();
        for(const auto& [key,tile]:tiles_){
            (void)key;
            for(const auto h:tile.heightsCm){lo=std::min(lo,h);hi=std::max(hi,h);}
        }
        return std::pair<int32_t,int32_t>{lo,hi};
    }

    // True ONLY if every WorldScene terrain tile touched by the half-open
    // rectangle is resident and owns rendered ground geometry. A coarse
    // Horizon quad may be omitted only when near geometry fully covers it.
    // Rectangular coverage avoids a circular near-hole that can expose sky
    // when authored terrain tiles have not been streamed yet.
    bool coversRect(int64_t x0,int64_t z0,int64_t x1,int64_t z1)const;

    // Collect clipped, nonoverlapping rectangles of resident authored
    // ground within a half-open world rectangle. Ownership is exact on X/Z,
    // unlike coversRect(), which only answers whether ALL tiles are loaded.
    // False means there were too many pieces; the caller must fall back to
    // the conservative full-quad ownership path instead of an unbounded mesh.
    bool coveredRectsIn(RectCm area,std::vector<RectCm>& out,
                        size_t maxRects=1024)const;

    // Fractional world-centimetre Q16 sample at the exact near/far clipped
    // vertex, using the SAME authored two-triangle diagonal as sample().
    // The old integer API stays unchanged for gameplay/render callers.
    // Weights are normalized to Q16 before multiplying 32-bit heights,
    // keeping all interpolation arithmetic safely inside signed int64.
    std::optional<int32_t> sampleQ16(int64_t xQ16cm,int64_t zQ16cm)const;

    // Stage 22: a bounded neighbor-aware Q16 normal probe. Unlike the
    // tile-local Horizon stencil, this can span a resident tile boundary,
    // but only if both sides agree on the boundary height. Discontinuous
    // authored cliffs deliberately return nullopt rather than smoothing
    // unrelated surfaces. The result is a signed slope in permille, matching
    // HorizonBake::NearSeamSample's convention (-dY/dX, -dY/dZ).
    std::optional<std::pair<int32_t,int32_t>> continuousSlopeQ16(
            int64_t xQ16cm,int64_t zQ16cm,
            int64_t radiusCm=200,int32_t toleranceCm=1)const;

    // A null result means that no loaded WorldScene heightfield covers this
    // point. Caller may fall back to deterministic procedural height.
    // The same two triangles as the terrain collider are interpolated in
    // integer centimetres; no bilinear rounding across a diagonal.
    std::optional<int32_t> sample(int64_t xCm,int64_t zCm)const;

private:
    std::optional<int32_t> at(int64_t x,int64_t z,int64_t unit)const;
    int64_t cellSizeCm_ = 0;
    std::map<world::Cell, AuthoredHeightTileCm> tiles_;
};

} // namespace nemi::terraweave
