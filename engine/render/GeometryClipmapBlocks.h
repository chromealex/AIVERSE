// Immutable block ranges of the EXISTING five clipmap index variants.
// The original triangles are reordered, never retessellated. A two-cell block
// contains the full collapsed outer edge pair and never splits a triangle.
// Made by engine/fledge/ground_rings.fdg.
#pragma once
#include "engine/render/GeometryClipmapDrawData.h"
#include <utility>

namespace nemi::render {
struct GeometryClipmapBlock {
    uint32_t firstIndex=0,indexCount=0;
    uint32_t area2=0; // twice the X/Z area in local sample cells
    uint16_t minX=0,minZ=0,maxX=0,maxZ=0;
};

class GeometryClipmapBlockTemplates {
public:
    static constexpr uint32_t blockCells=2;
    explicit GeometryClipmapBlockTemplates(uint32_t quarterCells);
    uint32_t quarterCells()const noexcept{return q_;}
    std::span<const uint32_t> indices(GeometryClipmapTopology t)const {
        const size_t i=2*size_t(t);
        return std::span(indices_).subspan(starts_.at(i),starts_.at(i+2)-starts_[i]);
    }
    std::span<const GeometryClipmapBlock> blocks(GeometryClipmapTopology t)const {
        const size_t i=2*size_t(t)+1;
        return std::span(blocks_).subspan(starts_.at(i),starts_.at(i+2)-starts_[i]);
    }
    GeometryClipmapVertex vertex(uint32_t index)const;
    // Of all variants one after another. For each its first index and its first block, then the ends.
    std::span<const uint32_t> indices()const noexcept{return indices_;}
    std::span<const GeometryClipmapBlock> blocks()const noexcept{return blocks_;}
    std::span<const uint32_t> starts()const noexcept{return starts_;}
private:
    uint32_t q_;
    std::vector<uint32_t> indices_;
    std::vector<GeometryClipmapBlock> blocks_;
    std::array<uint32_t,12> starts_{};
};

struct GeometryClipmapBlockDraw {
    uint32_t level=0,block=0;
    int32_t minHeightCm=0,maxHeightCm=0;
    auto operator<=>(const GeometryClipmapBlockDraw&)const=default;
};

// Conservative homogeneous-frustum AABB test. No perspective division.
// Near plane follows the current RHI depth convention. The relative
// tolerance accounts for float transform/height rounding; invalid or
// numerically ambiguous transforms keep the block instead of culling it.
// Caller must supply bounds enclosing the exact shader geometry; the
// masked draw path uses unmorphed source heights at all referenced vertices.
bool geometryClipmapBlockVisible(const GeometryClipmapLevel& level,
        const GeometryClipmapBlock& block,const GeometryClipmapBlockDraw& draw,
        const std::array<float,16>& vp,GeometryClipmapRenderOriginCm origin,
        bool zeroToOne);
// The first and the last of the blocks begin to end that can be seen, or end for both. Heights
// are taken expandCm further, and at least from minHeightCm to maxHeightCm.
std::pair<size_t,size_t> geometryClipmapVisibleBlocks(const GeometryClipmapLevel& level,
        std::span<const GeometryClipmapBlock> blocks,std::span<const GeometryClipmapBlockDraw> draws,
        size_t begin,size_t end,int32_t expandCm,int32_t minHeightCm,int32_t maxHeightCm,
        const std::array<float,16>& vp,GeometryClipmapRenderOriginCm origin,bool zeroToOne);
} // namespace nemi::render
