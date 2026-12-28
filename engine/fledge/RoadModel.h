// What a network of roads is drawn from: road_model.fdg. engine/roads/RoadModel.h is what other code uses.
#pragma once
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <utility>
#include <vector>
#include "engine/core/Fixed.h"

namespace nemi::fledge {

// Materials from this number on are carriageways with their lines: items of RoadParts::paints.
inline constexpr int kRoadPainted = 100;

// One material in one part of the map. Three corners are a triangle.
struct RoadPiece {
    int part = 0, material = 0;
    std::vector<float> corners;   // the place, the normal, u, v
    std::vector<uint32_t> colors; // empty: white
};

// Rectangles on the ground: x, y, z, u, v and a colour for each of four corners.
struct RoadPaper {
    std::vector<float> corners;
    std::vector<uint32_t> colors;
};

// The heights of the surface over 8 x 8 cells, 64 x 64 in steps of 1/2048, INT16_MIN where there is none.
struct RoadHeights {
    int x = 0, z = 0;
    std::vector<int16_t> steps;
};

// A model of the game beside a road: the axes, scaled, and the place.
struct RoadThing {
    std::string model;
    float axes[9] = {}, at[3] = {};
};

struct RoadParts {
    int parts = 0, group = 1; // how many parts of the map there were, how many of them became one along each side
    std::vector<std::pair<int, int>> paints; // the kind and the variant; kind -2 is an entrance and the variant its width
    std::vector<RoadPiece> pieces;
    RoadPaper marks, verges, film;
    std::vector<float> puddles; // nine numbers each: the place, the direction, long, wide, the level, dirt
    std::vector<RoadHeights> heights;
    std::vector<RoadThing> things;
};

struct RoadLooks {
    std::vector<float> numbers; // as road_model.fdg reads them
    std::vector<std::string> names;
    float cell = 4; // metres
    std::function<float(float, float)> ground; // the height at a place of the map, or empty
    // A bridge for a road: its index, length, width and height in metres. The numbers are those that road_strips.fdg reads.
    std::function<std::vector<float>(int, float, float, float)> bridge;
    bool signals = true, single = false;
    int group = 0; // 0: by size
};

// `shape` gets the row that roadShapeRow gives. An exception of `ground` or `bridge` goes on to the caller.
template <class S>
RoadParts roadParts(std::span<const S> net, std::span<const std::string> kinds, const RoadLooks& looks, std::vector<S>& shape,
                    std::vector<std::string>& issues);

} // namespace nemi::fledge
