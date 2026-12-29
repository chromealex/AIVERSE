// Shared state of one generator run (MapGen.cpp, GenTerrain.cpp, GenContent.cpp). Internal.
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "GenField.h"
#include "GenNoise.h"
#include "MapGen.h"
#include <algorithm>
#include <array>
#include "engine/nav/MapGrid.h"

namespace nemi::gen {

enum Biome : uint8_t { BOcean, BCoast, BGrass, BForest, BDesert, BSteppe, BRock, BSnow, BSwamp, BCount };
const char* biomeName(int b);

struct P2 { int64_t x = 0, y = 0; };     // Q16 cell units

struct Ctx {
    const game::Rules& R;
    const Json& rulesJson;
    Json P;                               // merged params
    std::string preset;
    uint32_t seed = 1;
    uint64_t seed64 = 1;
    int w = 64, h = 64, np = 2;
    Sym sym;
    game::TerrainModel model = game::TerrainModel::Levels;
    std::string shape;                    // terrain shape of the preset
    Grid hg;                              // corner heights, kHU per world unit
    int32_t sea = 0;
    std::vector<char> cell;               // map rows characters
    std::vector<int8_t> lvl;
    std::vector<uint8_t> biome;
    std::vector<P2> starts;               // per player (Q16 cell units, base centre)
    Json entities = Json::array(), fields = Json::array(), roads = Json::array();
    std::vector<std::string> warnings;
    Json info = Json::object();
    Json tmpl = Json::object();                       // template map: player 1's kit, neutral object counts
    Json regions;                                     // generated regions block (Null: none)
    std::vector<std::pair<std::string, int>> ids;   // entity ids (roads)
    char digPlain = 0, digGold = 0, digGem = 0;      // diggable characters from the rules (caves)
    std::vector<int32_t> corridors;                   // cells kept free of objects (connectivity)
    std::string connect = "ground";                   // ground | shallows | none (naval / air only)
    std::vector<std::array<int, 4>> blockRects;       // placed structure footprints (x0, y0, w, h)
    std::vector<std::string> layerIds;                // visual terrain layer ids (material mapping)
    int levels = 1;                                   // cliff levels above the lowest (levels model)
    int32_t levelStep = kHU;
    int baseRadius = 7;
    bool rockBases = false;                           // rules have structures that need rock (Dune)

    Ctx(const game::Rules& r, const Json& rj) : R(r), rulesJson(rj) {}
    int ci(int x, int y) const { return y * w + x; }
    bool inside(int x, int y) const { return x >= 0 && y >= 0 && x < w && y < h; }
    int32_t pq(const char* k, int32_t def) const { const Json& v = P[k]; return v.isNumber() ? int32_t(q16(v.fx())) : def; }
    int pint(const char* k, int def) const { const Json& v = P[k]; return v.isNumber() ? int(v.integer(def)) : def; }
    bool pbool(const char* k, bool def) const { return P[k].type() == Json::Type::Bool ? P[k].boolean(def) : def; }
    std::string pstr(const char* k, const std::string& def) const { return P[k].isString() ? P[k].str() : def; }
    uint32_t sub(uint32_t salt) const { return hash32(seed ^ hash32(salt)); }
    void warn(const std::string& s) { warnings.push_back(s); }
};

// GenTerrain.cpp
void makeMap(Ctx& c);
void ensureConnectivity(Ctx& c);
void buildGrid(const Ctx& c, game::MapGrid& g);   // with the objects of blockRects
std::vector<int16_t> cornersOut(const Ctx& c);
Json materialRows(const Ctx& c);          // terrainMaterial rows (Null when no layer matches)
Json heightsOut(const Ctx& c);            // levels model: fine visual heights per cell (Null when flat)

// GenPlanet.cpp: the ground of one cube-sphere body
struct PlanetGround {
    int N = 0;                            // cells of a face side
    std::vector<int32_t> hc;              // 6 * (N+1)^2 corners, kHU relative to the sea level
    std::vector<uint8_t> cell, biome;     // per cell id (engine/spatial/CubeSphere.h): row character
    PlanetGround() = default;
    explicit PlanetGround(int n) : N(n), hc(size_t(6 * (n + 1) * (n + 1))), cell(size_t(6 * n * n)), biome(size_t(6 * n * n)) {}
};
void planetWrite(Ctx& c, const PlanetGround& pg, Json& body);
bool generatePlanet(Ctx& c, Json& body, std::string* err);
// GenWorld.cpp: a whole planet map (players, objects, fairness) for planet presets used as the map's "generate"
bool generateWorld(Ctx& c, const GenRequest& req, Json& map, std::string* err);
bool generateCity(Ctx& c, const GenRequest& req, Json& map, std::string* err);   // GenCity.cpp: preset shape "city"

// GenContent.cpp
enum class Kind : uint8_t { Mine, Tree, Spot, Spawner, Creep, Wanderer, NeutralStruct, Other };
Kind classify(const Ctx& c, int ti);      // what a game type is to the generator (mine, tree, spot, creep, ...)
void placeContent(Ctx& c);
void validateFairness(Ctx& c);
void genRegions(Ctx& c);                  // Voronoi regions (when the template map has regions)
std::string fmtQ16(int64_t raw);          // exact decimal text of a Q16 value (multiples of 1/16 stay short)

} // namespace nemi::gen
