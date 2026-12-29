#pragma once
// Marks on the ground of a map or a planet as the view shows them: the land of an owner, rock that can be dug, roads, concrete, paths between buildings, and
// what a player has seen of it. Written in Fledge: view_marks.fdg, view_orb_marks.fdg, view_ways.fdg. Used by engine/view/game/Game*GroundFx.cpp.
#include "ViewPlanet.h"

namespace nemi::fledge {

struct MarkVertex { render::float3 pos, nrm; uint32_t rgba; };
// Stays until this thread asks for the next one.
struct MarkMesh {
    std::span<const MarkVertex> points;
    std::span<const uint32_t> corners;
};

// The height of the ground at a place of a map.
struct MarkGround {
    float (*height)(void* of, float x, float z) = nullptr;
    void* of = nullptr;
};
struct MarkMap {
    int w = 0, h = 0;
    MarkGround ground;
};

struct MarkLandLook {
    float fill = 0, border = 0, room = 0, lift = 0; // how strong, how wide in cells, how strong, how high
    bool fine = true;
};
enum class MarkRock : int32_t { Plain, Veins, Gems };
struct MarkRockLook { render::float3 rock, vein; MarkRock style = MarkRock::Plain; };
struct MarkWayLook {
    render::float3 colour, edge;
    float wide = 0, strong = 0;
    bool fine = true;
};

using MarkColours = std::array<render::float3, 256>; // of the owners from 0 on
constexpr int kMarkPiece = 32;                       // cells on each side of a piece

// Everything is made for the cells of `area`.
struct MarkLand { MarkMesh fill, border; };
// `floors`: colours of the kinds of rooms, below 0 for the usual one.
MarkLand marksLand(const MarkMap& map, std::span<const uint8_t> owners, std::span<const uint8_t> rock, std::span<const int16_t> rooms, const MarkLandLook& look,
                   const MarkColours& colours, std::span<const render::float3> floors, ViewArea area);
// With a round outline. For each owner how much of each cell is theirs, 0 to 1.
struct MarkShare {
    render::float3 colour;
    std::span<const float> cells;
};
MarkLand marksRoundLand(const MarkMap& map, std::span<const MarkShare> owners, const MarkLandLook& look, ViewArea area);
struct MarkRocks { MarkMesh rock, veins, gems; };
// `rock`: 0 or the number of a kind from 1 on; `walls`: who has made the walls of a cell stronger.
MarkRocks marksRock(const MarkMap& map, std::span<const MarkRockLook> kinds, std::span<const uint8_t> rock, std::span<const uint8_t> walls, const MarkColours& colours,
                    float high, bool fine, ViewArea area);
MarkMesh marksWanted(const MarkMap& map, std::span<const uint8_t> rock, std::span<const uint8_t> marks, render::float3 colour, float high, ViewArea area);
// How far the marked cells are dug, four points for each quad and no corners. `seen` is the rock that the player knows, `now` what is there; `sight` may be empty.
MarkMesh marksProgress(const MarkMap& map, std::span<const int32_t> cells, std::span<const uint8_t> seen, std::span<const uint8_t> now, std::span<const uint8_t> sight,
                       std::span<const Real> left, std::span<const Real> hard, render::float3 colour, float high);
MarkMesh marksRoads(const MarkMap& map, std::span<const uint8_t> roads, const MarkWayLook& look, ViewArea area);
MarkMesh marksConcrete(const MarkMap& map, std::span<const uint8_t> slabs, const MarkWayLook& look, ViewArea area);

// What of a piece has to be made again.
enum MarkAgain : uint8_t { kMarkLand = 1, kMarkRock = 2, kMarkWanted = 4, kMarkRoads = 8, kMarkSlabs = 16, kMarkAll = 31 };

// The cells of a map; those that it does not have are empty.
struct MarkCells {
    std::span<const uint8_t> flags, owners, rock, marks, slabs, walls;
    std::span<const int16_t> rooms;
};
// What the player has seen of them, all as large as the map.
struct MarkSeen {
    std::span<uint8_t> owners, rock, marks, roads, slabs, walls;
    std::span<int16_t> rooms;
};
// Rock and roads are known from the start.
struct MarkStart { bool roads = false; int highest = 0; };
MarkStart marksLearn(std::span<const uint8_t> flags, std::span<const uint8_t> rock, std::span<const int8_t> level, const MarkSeen& seen);
// Takes what the player sees now and tells in `again`, a byte for each piece, what has changed. Gives the cells that they have marked; `marked` has a bit
// for each player.
std::vector<int32_t> marksScan(int w, int h, const MarkCells& now, std::span<const uint8_t> sight, const MarkSeen& seen, uint8_t player, bool land, bool slabs,
                               std::span<uint8_t> again);
std::array<uint8_t, 256> marksOwners(std::span<const uint8_t> owners);
// The land of an owner grows or shrinks towards what has been seen, by at most `step`.
void marksChange(int w, int h, std::span<const uint8_t> owners, std::span<const uint8_t> rock, int owner, std::span<float> share, float step, bool first,
                 std::span<uint8_t> again);
// The pieces in the picture of a camera; the ground lies between `low` and `high`.
std::vector<int32_t> marksInView(int w, int h, std::span<const float, 16> camera, float low, float high);
// A grey picture that goes on at its edges: stones, or soil.
std::vector<uint32_t> marksGrain(int side, bool stones);

// The same on a planet: `orb` needs its heights only.
struct MarkFace {
    OrbGround orb;
    int face = 0, first = 0, row = 0; // the number of its first cell on the map, and how many the map has in a row
    std::span<const int32_t> beside; // eight for each cell of the map, first east, west, south and north
};
MarkLand marksLand(const MarkFace& face, std::span<const uint8_t> owners, std::span<const uint8_t> rock, const MarkLandLook& look, const MarkColours& colours, ViewArea area);
MarkRocks marksRock(const MarkFace& face, std::span<const MarkRockLook> kinds, std::span<const uint8_t> rock, float high, bool fine, ViewArea area);
// `done`: 0 to 16.
MarkMesh marksWanted(const MarkFace& face, std::span<const uint8_t> rock, std::span<const uint8_t> marks, std::span<const uint8_t> done, render::float3 colour, float high,
                     ViewArea area);
MarkMesh marksRoads(const MarkFace& face, std::span<const uint8_t> roads, const MarkWayLook& look, ViewArea area);
// For each row of a map: the number of the first piece of its body (-1: it has no ground), the cells in a row of a face, the face, the row in it.
struct MarkRow { int32_t first = -1, cells = 0, face = 0, y = 0; };
struct MarkDigging {
    std::span<uint8_t> done;
    std::span<const Real> left, hard;
};
// Tells whether rock in sight has changed.
bool marksScan(int row, std::span<const MarkRow> rows, std::span<const int32_t> beside, const MarkCells& now, std::span<const uint8_t> sight, const MarkSeen& seen,
               const MarkDigging& digging, uint8_t player, bool land, bool rocks, std::span<uint8_t> again);

struct MarkPath { int64_t from = 0, to = 0; int32_t first = 0, count = 0, offset = 0; };
struct MarkBlock { int64_t who = 0; render::float3 at; float reach = 0; }; // a building that no other path may go through
struct MarkPathLook {
    render::float3 colour, edge;
    float strong = 0, wide = 0, usual = 0, shift = 0; // `wide` 0: `usual`; the middle of all paths is `shift` beside the one with offset 0
    bool sides = false, all = false; // also the paths beside; also those that are not between neighbours
};
// Paths between buildings, and the roads that a map has, two `ends` for each.
struct MarkPaths {
    std::span<const MarkPath> rows;
    std::span<const render::float3> places;
    std::span<const MarkBlock> blocks;
    std::span<const render::float3> ends;
};
MarkMesh marksPaths(const MarkGround& ground, float lift, const MarkPaths& paths, const MarkPathLook& look);
MarkMesh marksPaths(const OrbGround& orb, float lift, const MarkPaths& paths, const MarkPathLook& look);

} // namespace nemi::fledge
