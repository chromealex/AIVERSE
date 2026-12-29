#pragma once
// The mesh of a planet in the editor. Written in Fledge (globe_mesh.fdg). Directions have three numbers for each corner.
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::render {
class MeshBuilder;
}

namespace nemi::fledge {

// Heights of the corners of `cells` by `cells` squares on each face, `scale` for each cell of the map; one step is `unit` metres.
struct GlobeHeights {
    int cells, scale;
    std::span<const int16_t> heights;
    float unit;
};
float globeHeight(const GlobeHeights& ground, int face, float a, float b); // a, b in cells of the map

struct GlobeLook {
    int side; // squares along a side of a face
    float radius;
    std::span<const float> ways;       // of the corners of all squares, face by face
    std::span<const uint32_t> colours; // of all squares
    bool bent;                         // light also shows the slope of a square
};
struct GlobeMade {
    float extent;                // the farthest corner
    std::vector<uint8_t> turned; // 1: the corners of the square go the other way round
};
// Nothing if the ground of the planet reaches its middle.
std::optional<GlobeMade> addGlobe(render::MeshBuilder& to, const GlobeHeights& ground, const GlobeLook& look);

// The planet of a running game: `side` by `side` corners on each face, one for each `step`-th cell and the last.
struct LiveGlobe {
    int cells, step, side;
    float radius;
    std::vector<int16_t> heights{}; // in 1/16 metre
    std::vector<float> ways{};
    std::vector<int32_t> patches{}; // face, x and y of each square that has all its corners
    std::vector<int16_t> fine{};   // these, row by row, one square after the other
    std::vector<float> fineWays{};
    std::span<const char> cellLetters;
    int only = -1; // this face alone, below 0: all
};
bool addLiveGlobe(render::MeshBuilder& to, const LiveGlobe& globe);

} // namespace nemi::fledge
