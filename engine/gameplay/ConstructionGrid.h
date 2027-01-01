#pragma once
#include "engine/gameplay/Diagnostics.h"
#include <cstdint>
#include <span>
#include <optional>

namespace nemi::lib::gameplay {
struct Cell { std::int64_t x=0,z=0; };
struct Placement { std::int64_t x=0,z=0,width=1,height=1,rotation=0,owner=0,maxSlope=0; bool requireTerritory=false; };
struct CellInfo { bool passable=true; std::int64_t owner=0,slope=0,blocker=0; };
// Coordinates are integral world units. A grid cell owns [min, min + cellSize).
struct ConstructionGrid { std::int64_t cellSize=1; };
// The rules are in engine/fledge/place_grid.fdg.
std::optional<std::int64_t> gridCell(std::int64_t world, ConstructionGrid grid);
std::optional<Cell> gridCell(std::int64_t worldX, std::int64_t worldZ, ConstructionGrid grid);
std::optional<std::int64_t> gridWorldMin(std::int64_t cell, ConstructionGrid grid);
std::optional<Placement> gridPlacement(std::int64_t worldX, std::int64_t worldZ, ConstructionGrid grid, Placement footprint);
namespace detail {
// `look` is asked for one cell after the other and writes what is there into `seen`.
Decision checkPlacement(const Placement& p, void (*look)(void*, std::int64_t, std::int64_t), void* with, std::span<std::int64_t, 4> seen);
}
template<class Inspect>
Decision checkPlacement(const Placement& p,Inspect inspect) {
    struct Asked { Inspect& inspect; std::int64_t seen[4]; } asked{inspect,{}};
    return detail::checkPlacement(p,[](void* with,std::int64_t x,std::int64_t z){
        auto& a=*static_cast<Asked*>(with);
        const CellInfo c=a.inspect(Cell{x,z});
        a.seen[0]=c.passable;a.seen[1]=c.owner;a.seen[2]=c.slope;a.seen[3]=c.blocker;
    },&asked,asked.seen);
}
}
