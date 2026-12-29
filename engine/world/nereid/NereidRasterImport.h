// Nemi NEREID: generic, opt-in import of legacy water-cell rasters.
// Conversion is an editor/load-time operation, NEVER a simulation-tick system.
// Its input is a row-major binary raster, independent of games and renderer.
#pragma once
#include "NereidWater.h"
#include "engine/world/fledge/WaterSheet.h"
#include <algorithm>
#include <cstring>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace nemi::lib::nereid {

struct WaterRasterImportConfig {
    Real cellMeters=4_fx;
    Real surfaceY=1_fx;
    Real bottomY=-5_fx;
    WaterKind kind=WaterKind::Lake; // raw baked cells do not retain sea/river identity
    int32_t priority=0;
    size_t maxRectangles=262144;
};
struct WaterRasterRectangle {
    int x0=0,z0=0,x1=0,z1=0; // half-open grid-cell coordinates
};

// Exact set cover of wet cells by disjoint, axis-aligned rectangles. Each row
// is run-length compressed; identical X intervals on consecutive rows merge.
// Row-major order (engine/fledge/water_cells.fdg).
inline std::vector<WaterRasterRectangle> rectangleWaterCells(
        const std::vector<uint8_t>& cells,int width,int height,
        size_t maxRectangles=262144) {
    if(width<=0 || height<=0 ||
       uint64_t(width)*uint64_t(height)!=uint64_t(cells.size()) ||
       uint64_t(cells.size())>4194304u || maxRectangles==0)
        throw std::invalid_argument("NEREID raster dimensions or limits invalid");
    const auto boxes=fledge::waterBoxes(cells,width,height,int32_t(std::min(maxRectangles,cells.size()+1)));
    if(boxes.size()==1)throw std::length_error("NEREID raster exceeds maxRectangles");
    std::vector<WaterRasterRectangle> rectangles(boxes.size()/4);
    if(!boxes.empty())std::memcpy(static_cast<void*>(rectangles.data()),boxes.data(),boxes.size()*sizeof(int32_t));
    return rectangles;
}

inline std::vector<WaterBodyComponent> waterBodiesFromRaster(
        const std::vector<uint8_t>& cells,int width,int height,
        const WaterRasterImportConfig& cfg={}) {
    if(cfg.cellMeters<=Real{} || cfg.surfaceY<=cfg.bottomY)
        throw std::invalid_argument("NEREID raster requires positive cellMeters and depth");
    const auto rectangles=rectangleWaterCells(cells,width,height,cfg.maxRectangles);
    std::vector<WaterBodyComponent> bodies;
    bodies.reserve(rectangles.size());
    for(const auto& r:rectangles) {
        WaterBodyComponent b;
        b.kind=cfg.kind;
        b.footprint=WaterFootprint::Box;
        b.priority=cfg.priority;
        b.surfaceY=cfg.surfaceY;
        b.bottomY=cfg.bottomY;
        // Half-open grid cells become touching metre-space AABBs. The cell
        // centres are strictly inside their boxes; edges intentionally touch.
        const Real midX=Real::fromRatio(int64_t(r.x0)+r.x1,2);
        const Real midZ=Real::fromRatio(int64_t(r.z0)+r.z1,2);
        const Real halfX=Real::fromRatio(int64_t(r.x1)-r.x0,2);
        const Real halfZ=Real::fromRatio(int64_t(r.z1)-r.z0,2);
        b.center={midX*cfg.cellMeters,Real{},midZ*cfg.cellMeters};
        b.halfExtents={halfX*cfg.cellMeters,halfZ*cfg.cellMeters};
        bodies.push_back(b);
    }
    return bodies;
}

} // namespace nemi::lib::nereid
