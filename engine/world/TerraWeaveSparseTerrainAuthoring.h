// TerraWeave sparse terrain authoring and camera-adaptive visual geometry.
// Gameplay owns ONE EarthworksLayer; the editor supplies authored occupancy.
// All world coordinates are signed centimetres and no game-module map dimensions
// are consulted. Collision remains at a stable separate resolution.
// In Fledge: engine/fledge/sparse_ground.fdg, engine/world/fledge/Ground.cpp.
#pragma once
#include "engine/world/TerraWeaveTerrainPatch.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct SparseTerrainLod {
    // Nested intervals: 32,16,8,4 segments, plus a SINGLE flat quad.
    std::array<uint32_t,4> resolutions{33,17,9,5};
    std::array<int64_t,3> distancesCm{32000,96000,256000};
    uint32_t flatProbeResolution=33; // camera-independent flatness probe
};
void validateSparseTerrainLod(SparseTerrainLod s);

struct SparseTerrainView {
    world::Cell cell{};
    uint32_t resolution=33;
    uint8_t tier=0; // 0..3; flat tiles use resolution=2 at EVERY distance
    bool flat=false;
    // West, east, north (-Z), south (+Z). Zero = no neighbor.
    std::array<uint32_t,4> neighborResolution{};
};

class SparseTerrainAuthoring {
public:
    static constexpr size_t kMaxChunks=65536;
    explicit SparseTerrainAuthoring(EarthworksLayer& ground,
                                    int32_t chunkMetres=256)
        : ground_(ground),chunkMetres_(chunkMetres) {
        if(chunkMetres_<16 || chunkMetres_>4096)
            throw std::invalid_argument("TerraWeave chunk size 16..4096m");
    }
    int32_t chunkSizeMetres() const{return chunkMetres_;}
    const EarthworksLayer& heightSource()const noexcept{return ground_;}
    size_t chunkCount() const{return chunks_.size();}
    bool contains(world::Cell cell) const{return std::binary_search(chunks_.begin(),chunks_.end(),cell);}
    std::vector<world::Cell> chunks() const{return chunks_;}
    void invalidateFlatness()const{flatCache_.clear();}
    world::Cell cellAt(int64_t xCm,int64_t zCm)const;
    bool ensure(int64_t xCm,int64_t zCm);
    // Atomic creation of ALL tiles touched by the stroke, including across
    // negative world coordinates and four corners. A failed Earthworks
    // validation/sculpt MUST leave occupancy and soil intact.
    EarthworkChange paint(EarthworkBrush brush);
    // Store only canonical occupancy. Existing Earthworks snapshot contains
    // authoritative heights and revision; this type never duplicates them.
    void restore(std::span<const world::Cell> cells);
    // Explicit sparse overrides between the probe samples are significant
    // even when the coarse sample grid misses them.
    bool flat(world::Cell cell,uint32_t probeResolution=33)const;
    // Deterministic camera-dependent LOD for occupied tiles. Flatness is
    // independent of the camera: a truly flat tile is ALWAYS resolution 2.
    // Adjacent tiers are <=1 apart.
    std::vector<SparseTerrainView> view(int64_t camXcm,int64_t camZcm,
                                       SparseTerrainLod s={},
                                       int64_t maxDistanceCm=0)const;
private:
    EarthworksLayer& ground_;
    int32_t chunkMetres_=256;
    std::vector<world::Cell> chunks_; // in order
    mutable std::map<std::pair<world::Cell,uint32_t>,
                     std::pair<uint64_t,bool>> flatCache_;
};

// Presentation-only visual tessellation. Fine edges use coarse neighbor
// endpoints and interpolate onto the coarse surface. The source of heights
// is shared across all chunks; there are no duplicate authored borders.
// NEVER pass the returned patch to TerrainCollisionPublisher.
TerrainPatch bakeSparseTerrainVisual(const EarthworksLayer& ground,SparseTerrainView view,
                                     int32_t chunkMetres); // TerrainPatch.cpp
} // namespace nemi::terraweave
