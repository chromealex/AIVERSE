// The look of roads and their bridges, rain on them, their height under a wheel: engine/fledge/road_stuff.fdg and road_rain.fdg.
#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#include "engine/render/Math3D.h"

namespace nemi::render { struct SpriteVertex; }

namespace nemi::fledge {

struct RoadStuff {
    float color[4], roughness, metallic, light[3], lightStrength;
    bool tinted, seeThrough, shadow;
};
std::string roadStuffName(int mat);
RoadStuff roadStuff(int mat); // `mat` is a RoadView::Mat

inline constexpr int kRoadBridgeParts = 7; // materials that a bridge of a road is built of
std::string roadBridgePartName(int part);
RoadStuff roadBridgePart(int part);
int roadBridgeStuff(std::string_view part); // the RoadView::Mat that it is drawn with

struct RoadBridgeSize { float length, width, height, water, open; }; // metres; `open` from 0 to 1
RoadBridgeSize roadBridgeSize(const RoadBridgeSize& wanted);         // what the generator can build

struct RoadPuddleSpot {
    render::float3 c;         // centre on the road surface (world units)
    render::float2 dir{1, 0}; // long axis (unit, xz)
    float len = 1, width = 1; // full size (world units)
    float from = 0;           // puddles level it starts to show at
    bool dirt = false;        // on a dirt / gravel road (muddy water)
};
int roadRainStep(float level);
void wetRoads(int step, std::vector<render::SpriteVertex>& film);
float roadPuddleGrown(float from, float level);
std::vector<render::SpriteVertex> roadPuddles(std::span<const RoadPuddleSpot> spots, int step);

// The heights of roads in tiles of 64 x 64 samples, added in the order of RoadParts::heights.
struct RoadGround {
    std::vector<int64_t> tiles;
    std::vector<int16_t> steps;
    bool empty() const { return tiles.empty(); }
    void add(int x, int z, std::span<const int16_t> heights);
    float at(float x, float z, float ground) const;
};

} // namespace nemi::fledge
