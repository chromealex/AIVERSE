// Planet terrain (docs/planets.md §2/§4): reads the settings of a preset, engine/fledge/planet_land.fdg makes the ground of the six
// cube-sphere faces (noise on the surface direction, craters, sea level, flattened bases, latitude biomes and ice caps), and the result is
// written to the map. Integer / fixed only.
#include "GenFledge.h"

namespace nemi::gen {

namespace {
constexpr int32_t Q(int num, int den) { return int32_t(int64_t(num) * kOne / den); }
}

::PlanetRelief reliefOf(const Ctx& c) {
    return {.scale = c.pq("scale", Q(24, 1)), .noise = int32_t(c.seed), .octaves = std::clamp(c.pint("octaves", 5), 1, 8),
            .gain = std::clamp(c.pq("roughness", Q(1, 2)), Q(1, 10), Q(9, 10)), .ridged = std::clamp(c.pq("ridged", Q(3, 10)), 0, kOne),
            .warp = std::clamp(c.pq("warp", Q(1, 2)), 0, 4 * kOne), .relief = std::clamp(c.pq("relief", Q(8, 1)), Q(1, 2), Q(60, 1)) >> 4,
            .craters = std::clamp(c.pint("craters", 0), 0, 64), .water = std::clamp(c.pq("water", Q(3, 10)), 0, Q(95, 100)),
            .weave = c.pstr("heights", "terraweave") != "fbm"};
}

::PlanetAir airOf(const Ctx& c) {
    return {.noise = int32_t(c.seed), .peaks = c.pq("peaks", Q(97, 100)), .ice = std::clamp(c.pq("ice", Q(1, 10)), 0, kOne),
            .barren = c.preset == "moon" || c.pbool("barren", false), .smooth = c.model == game::TerrainModel::Heightfield,
            .weave = c.pstr("heights", "terraweave") != "fbm"};
}

void planetWrite(Ctx& c, const PlanetGround& pg, Json& body) {
    const int N = pg.N;
    static const char* pref[BCount][3] = {{"lakebed", "earth", "sand"}, {"sand", "path", "earth"}, {"grass", "earth", "snow"}, {"forest", "grass", "earth"},
                                          {"sand", "desert", "path"}, {"dirt", "earth", "path"}, {"rock", "stone", "earth"}, {"snow", "ice", "rock"}, {"mud", "earth", "dirt"}};
    Json faces = Json::array(), matFaces = Json::array();
    for (int face = 0; face < 6; ++face) {
        Json rows = Json::array(), mrows = Json::array();
        for (int y = 0; y < N; ++y) {
            std::string r(size_t(N), '.'), m(size_t(N), '.');
            for (int x = 0; x < N; ++x) {
                const int id = (face * N + y) * N + x;
                r[size_t(x)] = pg.cell[size_t(id)];
                for (const char* idp : pref[pg.biome[size_t(id)]]) {
                    auto it = std::find(c.layerIds.begin(), c.layerIds.end(), idp);
                    if (it != c.layerIds.end() && it - c.layerIds.begin() < 4) { m[size_t(x)] = char('0' + (it - c.layerIds.begin())); break; }
                }
            }
            rows.push(Json::string(r)); mrows.push(Json::string(m));
        }
        Json fj = Json::object();
        fj.set("rows", rows);
        faces.push(fj);
        matFaces.push(mrows);
    }
    Json corners = Json::array();
    for (int32_t v : pg.hc) corners.push(Json::number(int64_t(std::clamp<int32_t>(v / (kHU / 16), -32000, 32000))));
    Json terrain = Json::object();
    terrain.set("faces", faces);
    terrain.set("corners", corners);
    if (!c.layerIds.empty()) terrain.set("material", matFaces);
    // visual detail hints (docs/terrain.md "Detail surface"; used when the game's terrain.style is "smooth"):
    // small craters on moons / barren bodies, calmer fine relief on ocean worlds
    Json look = Json::object();
    if (c.preset == "moon" || c.pbool("barren", false)) { look.set("craters", Json::number(0.7, 2)); look.set("roughness", Json::number(0.08, 2)); }
    else if (c.preset == "ocean") look.set("roughness", Json::number(0.04, 2));
    if (look.size() > 0) terrain.set("detailLook", look);
    body.set("terrain", terrain);
    body.set("seaLevel", Json::number(int64_t(0)));
}

// Terrain only (a body with "generate" inside a hand-made world): start sites are reported, nothing is placed.
bool generatePlanet(Ctx& c, Json& body, std::string* err) {
    const std::string shape = c.pstr("shape", "planet");
    if (shape != "planet") { if (err) *err = "body '" + body.getStr("id") + "' generate: preset '" + c.preset + "' is for flat maps (use rocky, ocean or moon)"; return false; }
    const int N = int(body.getInt("faceSize", c.pint("faceSize", 32)));
    if (N < 4 || N > 512) { if (err) *err = "body '" + body.getStr("id") + "': faceSize must be 4..512"; return false; }
    const fledge::detail::ThreadMemory memory;
    PlanetGround pg(N);
    const auto made = fledge::detail::pick<Real>(nemi_fdg_planet_make, nemi_fdg_planet_make_float)(reliefOf(c), airOf(c), N, c.np,
        c.pint("baseRadius", std::max(3, N / 8)), listOf(pg.hc), listOf(pg.cell), listOf(pg.biome));
    if (made.len < 1) { if (err) *err = "body '" + body.getStr("id") + "': the planet could not be made"; return false; }
    planetWrite(c, pg, body);
    Json g = Json::object();
    g.set("preset", Json::string(c.preset));
    g.set("faceSize", Json::number(int64_t(N)));
    Json st = Json::array();
    for (int64_t k = 0; k + 1 < made.len; ++k) {
        const int id = int(made.ptr[k]);
        const struct { int face, x, y; } sc{id / (N * N), id % N, id / N % N};
        Json a = Json::object();
        a.set("body", Json::string(body.getStr("id")));
        a.set("face", Json::number(int64_t(sc.face)));
        a.set("x", Json::numberText(fmtQ16((int64_t(sc.x) << 16) + 32768)));
        a.set("y", Json::numberText(fmtQ16((int64_t(sc.y) << 16) + 32768)));
        st.push(a);
    }
    g.set("starts", st);
    if (made.ptr[made.len - 1] >= 0) g.set("minStartArc", Json::numberText(fmtQ16(made.ptr[made.len - 1])));
    body.set("generated", g);
    body.erase("generate");
    return true;
}

} // namespace nemi::gen
