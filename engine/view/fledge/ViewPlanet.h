#pragma once
// The ground of a planet as the view shows it (docs/planets.md): heights on a sphere of six faces, the triangles of its pieces and the picture of its
// relief. Written in Fledge: view_planet.fdg. Used by engine/view/game/GamePlanet*.cpp.
#include "ViewGround.h"

namespace nemi::fledge {

// `cells` on each side of a face, `k` squares for a cell. The memory is that of the caller, 6 * (cells * k + 1)^2 of each.
struct OrbGround {
    int cells = 0, k = 1;
    float radius = 1;
    std::span<render::float3> ways;
    std::span<float> heights;
    std::span<render::float3> normals;
    std::span<int32_t> same; // the first number of a point that several faces have
};

using OrbAreas = std::array<ViewArea, 6>; // for each face the first and the last column and row; none: x1 < x0

struct OrbRelief { float rough = 0, craters = 0; uint32_t seed = 1; };

// Heights that someone made, `k` for a cell; else what stands on the cells and `relief` tell them.
struct OrbSource {
    int k = 0;
    std::span<const int16_t> heights;
    std::span<const uint8_t> flags;
    OrbRelief relief;
};

// `edges` are those of spatial::CubeSphere. Heights of corners are in 1/16, those that someone made in 1/256.
void orbCorners(const OrbGround& g, std::span<const Real> edges, std::span<const int16_t> corners);
void orbRenewCorners(const OrbGround& g, std::span<const int16_t> corners, const OrbAreas& changed);
void orbFine(const OrbGround& fine, const OrbGround& corners, const OrbSource& from, const OrbAreas* changed = nullptr);
bool orbTaken(const OrbGround& fine, std::span<const int16_t> heights, OrbAreas& changed);
ViewSpan orbSpan(std::span<const float> heights, ViewSpan from);

struct OrbSpot { int32_t face = 0; float a = 0, b = 0; };
render::float3 orbWay(int cells, int face, float a, float b);
OrbSpot orbSpot(int cells, render::float3 way);
float orbHeight(int cells, int k, std::span<const float> heights, render::float3 way);
render::float3 orbNormal(int cells, int k, float radius, std::span<const float> heights, render::float3 way);
// How far a ray goes until the ground or the sea; below 0 if it meets neither.
float orbHit(int cells, int k, float radius, std::span<const float> heights, render::float3 from, render::float3 way, float highest, float sea);

// Normals and how hollow the ground is, RGBA, 3 x 2 faces beside each other.
void orbPicture(const OrbGround& g, std::span<uint8_t> pixels, int face, ViewArea points);

struct OrbPiece {
    render::float3 center, dir;
    float size = 0, turn = 1, low = 0, high = 0; // radius, cosine of the angle to its farthest point, distances from the middle of the body
};
OrbPiece orbPiece(const OrbGround& g, int face, int x0, int y0, int wide);

struct OrbLook {
    std::span<const uint8_t> flags;
    GroundKinds kinds{};
    std::array<int32_t, 8> materials{};
    bool moon = false;
};
struct OrbColours { float r = 0, g = 0, b = 0; uint32_t mix = 0; };
OrbColours orbColours(const OrbLook& look, int cells, int k, int face, int i, int j);

struct OrbVertex { render::float3 pos, nrm; uint32_t rgba; render::float3 morph; float uv[2]; uint32_t splat; float duv[2]; };
// Stays until this thread asks for the next one.
struct OrbMesh {
    std::span<const OrbVertex> points;
    std::span<const uint32_t> corners;
    bool sea = false;
};
OrbMesh orbMesh(const OrbGround& g, const OrbLook& look, int face, int x0, int y0, int wide, int step, const OrbPiece& middle, float sea);

// Smooths a field of the cells of a map, for the six faces of a body that lie below each other from the row `base` on.
std::vector<int32_t> orbAround(int w, int base, int cells, int r);
void orbBlur(std::span<const uint8_t> was, std::span<uint8_t> field, std::span<const int32_t> around, int w, int base, int cells, int r);

} // namespace nemi::fledge
