#pragma once
// Pictures of the elements that help a player: triangles and lines of the world, pieces of the screen, a plan for the editor, and what is so about a
// cell of the map. Written in Fledge: overlay_draw.fdg. Used by engine/view/game/GameOverlays*.cpp.
#include "engine/nav/MapGrid.h"
#include "engine/view/game/GameOverlayData.h"

#include <functional>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct OverlayStop { float from; render::float4 colour; };

// The definitions of a game, each kind of row in one piece of memory.
struct OverlayRows {
    std::vector<game::OverlayRow> rows;
    std::vector<game::OvStyleRow> styles;
    std::vector<game::OvEventRow> events;
    std::vector<OverlayStop> stops;
    std::vector<int32_t> stopsFrom; // for each definition, and one number more
    std::vector<float> uv;          // four for each definition: where its image is in the texture

    void set(const std::vector<game::OverlayDef>& defs);
};

// One element of a picture (`ShapeMark` of overlay_draw.fdg).
struct OverlayMark {
    render::float3 pos;
    float toX = 0, toZ = 0;
    float area[4] = {0, 0, 0, 0};
    float radius = 0; // of its unit, without what the style adds
    float alpha = 1, age = 0;
    float screenX = 0, screenY = 0;
    float share = 0;  // how full a bar is
    float textW = 0, textH = 0;
    int32_t item = 0; // its definition
    int32_t kin = 0, owner = 0;
    int32_t ok = true, popup = false, typed = false, structure = false;
    int32_t footW = 0, footH = 0; // cells, 0: no building
    int32_t from = 0, count = 0;  // its part of the way
    int32_t reaches = false;      // there is a place where its line ends
};

struct OverlayFrame {
    render::float3 right, up; // of the camera
    float time = 0;
    int32_t few = false;      // a weak GPU: half the corners of a ring
    int32_t cells = 0;        // the most of them for an element that is not built in
    int32_t plan = false;     // for the editor: lines stay lines
};

// What a game says about places for buildings.
struct OverlayPlace {
    float reach = 0, size = 0; // around own buildings (0: everywhere), of the building that waits for a place
    int32_t needs = 0;         // it stands on: 0 anything, 1 rock, 2 creep
    int32_t ownGround = false;
    int32_t player = 0;
};
struct OverlayCells {
    const game::MapGrid* map = nullptr;
    OverlayPlace place;
    std::span<const uint8_t> seen;         // empty: all of it
    std::span<const render::float3> bases; // x, z and how far they reach
    std::span<const uint8_t> kin;          // of each owner
};
struct OverlayGround {
    float (*height)(void* of, float x, float z) = nullptr; // null: there is none
    void* of = nullptr;
};

// Three are a triangle, or a line if `u` of the last one is below 0. A mark of the minimap and an icon of a plan are one: x, size, z.
struct OverlayCorner { render::float3 pos; float u, v; uint32_t rgba; };

struct OverlayPiece {
    enum Kind : int32_t { Rect, Frame, Disc, Circle, Letters, Picture };
    float x0, y0, x1, y1, round, thick;
    uint32_t colour;
    Kind kind;
    int32_t sides, mark;
};

// `take` gets the corners of the marks in turn, some at a time: of which mark, and the corners.
void overlayWorld(const OverlayRows&, const OverlayFrame&, const OverlayCells&, std::span<const OverlayMark>, std::span<const render::float3> ways, OverlayGround,
                  const std::function<void(size_t mark, std::span<const OverlayCorner>)>& take);
bool overlayCell(const OverlayCells&, game::OvPred, int x, int y);
// The same for the marks of the screen, in the order of drawing.
void overlayScreen(const OverlayRows&, float time, std::span<const OverlayMark>, const std::function<void(std::span<const OverlayPiece>)>& take);
// The marks of the screen as a JSON list for the editor.
Json overlayPlan(const OverlayRows&, float time, std::span<const OverlayMark>, const std::vector<std::string>& texts, const std::vector<std::string>& images);

} // namespace nemi::fledge
