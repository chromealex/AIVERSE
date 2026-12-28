#pragma once
// The small map of a planet or a star system, 192 x 192 pixels of RGBA (red in the low byte). For apps/client/MinimapPlanet.cpp.
// Written in Fledge (planet_map.fdg).
#include "engine/spatial/FloatVector.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

inline constexpr int kPlanetMapSide = 192;
inline constexpr int kPlanetMapPixels = kPlanetMapSide * kPlanetMapSide;

struct PlanetMapBody {
    enum Look : int32_t { Star, Moon, Air, Rock };
    render::float3 center;
    float radius, orbit;
    int32_t parent, look, surface;   // parent: -1 without one; surface: 1 when the camera can go there
};

// The globe as the camera sees it: `d` from the centre to the middle of the picture, `f` up on the screen.
struct MapGlobe {
    render::float3 d, f;
};

struct MapDot {
    render::float3 at;               // from the centre of the body
    float radius;                    // pixels
    int32_t color;
};

struct MapCellAt {
    int32_t (*ask)(void* context, float x, float y, float z);
    void* context;
};

// The system from above, with a ring around the body `focus`. Without bodies the picture is empty space.
void systemMap(std::span<uint32_t> pixels, std::span<const PlanetMapBody> bodies, int focus);
// The body with a ground nearest to a place of the picture (0 to 1 each way), -1 without one.
int systemMapAt(std::span<const PlanetMapBody> bodies, float u, float v);

// Colours of the cells of a body. `sea` is below -1e8 without one.
std::vector<uint32_t> mapGround(std::span<const float> heights, std::span<const uint8_t> flags, float low, float high, float sea, bool moon);
// The cell under each pixel (-1: space) and its light. Both have kPlanetMapPixels.
void mapGlobe(std::span<int32_t> cells, std::span<float> shades, const MapGlobe& globe, render::float3 sun, MapCellAt cellAt);
// `seen`: how well each cell is seen, 0 to 255; empty without fog. `frame`: half the side of the frame of the view in pixels.
void planetMap(std::span<uint32_t> pixels, std::span<const uint32_t> colors, std::span<const int32_t> cells, std::span<const float> shades,
               std::span<const uint8_t> seen, const MapGlobe& globe, std::span<const MapDot> dots, float frame);
// The way from the centre of the body to a place of the picture. False: beside the globe.
bool planetMapAt(const MapGlobe& globe, float u, float v, render::float3& way);

} // namespace nemi::fledge
