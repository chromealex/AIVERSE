#pragma once
// A tile of ground with a finer grid than its neighbours, without gaps between them. In Fledge: engine/fledge/snow_grid.fdg, SnowGround.cpp.
// Flat ground allows 8 times finer tiles; a single cell of a planet may ask for up to 128.
#include <cstdint>
#include <vector>

namespace nemi::terraweave {
// Sides with a neighbour that is as fine.
constexpr uint8_t snowEdgeWest=1,snowEdgeEast=2,snowEdgeSouth=4,snowEdgeNorth=8;
constexpr uint8_t snowAllEdges=15;
// `base` and `fine` are vertices along a side. 0 if there is no such tile.
uint32_t snowNestedTriangleCountLimited(uint32_t base,uint32_t fine,uint8_t edges,uint32_t maxRatio)noexcept;
inline uint32_t snowNestedTriangleCount(uint32_t base,uint32_t fine,uint8_t edges)noexcept{
    return snowNestedTriangleCountLimited(base,fine,edges,8);
}
inline bool validSnowNestedGridLimited(uint32_t base,uint32_t fine,uint8_t edges,uint32_t maxRatio)noexcept{
    return snowNestedTriangleCountLimited(base,fine,edges,maxRatio)!=0;
}
inline bool validSnowNestedGrid(uint32_t base,uint32_t fine,uint8_t edges)noexcept{
    return validSnowNestedGridLimited(base,fine,edges,8);
}
struct SnowGridTriangle {uint32_t a=0,b=0,c=0;};
// Row by row, +Y winding, outward on spatial::CubeSphere. Empty if there is no such tile.
std::vector<SnowGridTriangle> snowNestedTriangles(uint32_t base,uint32_t fine,uint8_t edges,uint32_t maxRatio=8);
template<class Visitor>
inline bool visitSnowNestedTrianglesLimited(uint32_t base,uint32_t fine,uint8_t edges,uint32_t maxRatio,Visitor&& visit){
    const auto all=snowNestedTriangles(base,fine,edges,maxRatio);
    for(const auto& t:all)visit(t);
    return !all.empty();
}
template<class Visitor>
inline bool visitSnowNestedTriangles(uint32_t base,uint32_t fine,uint8_t edges,Visitor&& visit){
    return visitSnowNestedTrianglesLimited(base,fine,edges,8,visit);
}
} // namespace nemi::terraweave
