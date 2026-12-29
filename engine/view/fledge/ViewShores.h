#pragma once
// The banks of a map's water, the cells under it, and the shores along them as triangles (docs/water.md). Written in Fledge: view_shores.fdg,
// view_shore_mesh.fdg. Used by engine/view/game/GameWater.cpp and GameShoreView.cpp.
#include "engine/render/Model.h"
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// A place on a bank: the way to the land, metres from the start; `open`: water on the land side too (a mouth), no shore.
struct BankPoint {
    float x = 0, z = 0, nx = 0, nz = 0, s = 0;
    bool open = false;
};
enum class BankKind : uint8_t { Embankment, Cliff, Beach, Natural };
enum class BankSea : uint8_t { No, South, North, East, West }; // the edge of the map that the water of a sea reaches
struct BankMap {
    int w = 0, h = 0;
    float cell = 4; // metres
};

struct BankMade {
    std::vector<BankPoint> points;
    bool first = false, last = false; // it ends at the edge of the map
};
// `points`: x, z and how wide in metres. The left and the right bank, or the one of a sea; nothing if the water is too short.
std::vector<BankMade> waterBanks(std::span<const render::float3> points, BankSea sea, const BankMap& map);
void waterCellsUnder(std::span<const render::float3> points, BankSea sea, const BankMap& map, std::span<uint8_t> wet);
void openBanks(std::span<BankPoint> points, std::span<const uint8_t> wet, int w, int h);

// Metres and degrees; the surfaces are numbers of materials.
struct BankLook {
    float wallHigh = 0, parapetHigh = 0, posts = 1, promenade = 0, stairs = 0;
    float highMin = 0, highMax = 0, slopeMin = 0, slopeMax = 0, top = 0;
    float wideMin = 0, wideMax = 0;
    int32_t parapet = 0; // 0 none, 1 railing, 2 stone
    int32_t wall = 0, paving = 0, rock = 0, grass = 0, sand = 0;
    int32_t thingsFrom = 0, things = 0;
    BankKind kind = BankKind::Embankment;
    bool rubble = false, foam = false, surf = false;
};
float bankCliff(const BankLook& look, int body, int side, float s, float from, float to, bool fallsFirst, bool fallsLast);
float bankBeach(const BankLook& look, int body, int side, float s);
float bankFootprint(const BankLook& look, float cell);
void cellsUnderCliff(std::span<const BankPoint> points, const BankLook& look, int body, int side, float from, float to, const BankMap& map, std::span<uint8_t> out);

struct BankSpan {
    float from = 0, to = 0;
    int32_t kind = 0; // number of the shore type
};
struct BankAuto {
    bool river = false, sea = false; // neither: a strait
    bool first = false, last = false;
    int body = 0, side = 1;
    int embankment = -1, cliff = -1, beach = -1, natural = -1; // the usual type of each kind, -1: there is none
};
// The shores of a bank where nobody has drawn one.
std::vector<BankSpan> autoShores(std::span<const BankPoint> points, const std::function<bool(int, int)>& built, const BankMap& map, const BankAuto& how,
                                 std::span<const BankSpan> drawn);

int shoreMaterial(std::string_view surface);
std::vector<uint8_t> shoreTile(int material, int size); // RGBA; empty for a material that has a colour only

struct BankRow { int32_t first = 0, count = 0, segments = 0, segmentCount = 0, body = 0, side = 1; float length = 0; };
struct BankSegment { float from = 0, to = 0; int32_t kind = -1, side = 1; };
struct BankThing { float spacing = 20, phase = 0, offset = -1, scale = 1; bool model = false; };
struct BankShores {
    std::vector<BankPoint> points;
    std::vector<BankRow> banks;
    std::vector<BankSegment> segments;
    std::vector<BankLook> looks;
    std::vector<BankThing> things;
    std::vector<std::string> shapes; // of the things
    const std::function<float(float, float)>* ground = nullptr;
    float metre = 0.25f, water = 0;
};
// Triangles of one material. The corners count from its first vertex.
struct BankPart {
    int32_t piece = 0, material = 0, vertices = 0, corners = 0;
    render::float3 low, high;
};
// The parts of a piece of the map, one after another.
struct BankPiece {
    bool foam = false; // that of the whole map
    std::vector<render::ModelVertex> vertices;
    std::vector<uint32_t> corners;
    std::vector<BankPart> parts;
};
struct BankPlace { int thing = 0; render::mat4 at; }; // where a model stands
struct BankMesh {
    std::vector<BankPiece> pieces;
    std::vector<BankPlace> models;
};
BankMesh shoreMesh(const BankShores& shores);

} // namespace nemi::fledge
