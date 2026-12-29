// Calls of planet_file.fdg: the planets of a map as its file describes them.
#include "engine/view/game/GamePlanet.h"
#include "DocumentRows.h"

#include <array>

namespace nemi::game {
using namespace fledge::detail;

namespace {
render::float3 color(const ::Rgb& c) { return {c.r, c.g, c.b}; }

// What the letters of a map mean, see cellFlagsFromChar.
const std::array<int16_t, 256>& cellKinds() {
    static const std::array<int16_t, 256> all = [] {
        std::array<int16_t, 256> to{};
        for (size_t i = 0; i < to.size(); ++i) to[i] = cellFlagsFromChar(char(i));
        return to;
    }();
    return all;
}

Items bytesOf(const auto& list) { return items(std::span(reinterpret_cast<const uint8_t*>(list.data()), list.size() * sizeof(*list.data()))); }

PlanetBody bodyOf(const ::PlanetRow& r) {
    PlanetBody b;
    b.kind = PlanetBody::Kind(r.kind);
    b.faceSize = r.size;
    b.parent = r.parent;
    b.radius = r.radius; b.seaLevel = r.sea; b.orbitAltitude = r.shell;
    b.orbitRadius = r.orbit; b.period = r.period; b.phase = r.phase;
    b.pos = color(r.place);
    b.color = color(r.colour);
    b.atmosphere = r.air != 0;
    b.atmoColor = color(r.air_colour);
    b.atmoHeight = r.air_height;
    b.floraDensity = r.plants; b.floraScale = r.plant_size;
    b.style = r.style; b.detailScale = r.detail; b.roughness = r.roughness; b.craters = r.craters; b.detailK = r.own_detail;
    return b;
}
} // namespace

PlanetWorld loadPlanetWorld(const Json& map, std::vector<std::string>* warnings) {
    PlanetWorld w;
    const Json& world = map["world"];
    if (!world.isObject() || !world["bodies"].isArray()) return w;
    w.forestManifest = world["terraweaveForest"];
    const DocumentRows doc(world);
    std::vector<std::string> ids, said;
    const ThreadMemory memory;
    int32_t start = 0;
    fl_arr_PlanetRow rows{};
    orThrow(nemi_fdg_planet_bodies(doc.texts(), doc.spots(), {&start, 1}, textsInto(ids), textsInto(said), &rows));
    w.start = start;
    for (int64_t i = 0; i < rows.len; ++i) {
        const ::PlanetRow& r = rows.ptr[i];
        PlanetBody& b = w.bodies.emplace_back(bodyOf(r));
        b.id = std::move(ids[size_t(i)]);
        if (!b.surface()) continue;
        const size_t n = size_t(b.faceSize);
        b.corners.assign(6 * (n + 1) * (n + 1), 0);
        b.flags.assign(6 * n * n, kCellGround);
        bool done = false;
        orThrow(nemi_fdg_planet_file_ground(doc.texts(), doc.spots(), r.ground, r.size, items(std::span(cellKinds())), items(std::span(b.corners)), items(std::span(b.flags)), &done));
        if (r.heights < 0) continue;
        const JsonRows::Spot& at = doc.rows.rows[size_t(r.heights)];
        b.detail.resize(size_t(at.to - at.from) / 2);
        nemi_fdg_planet_heights(bytesOf(std::string_view(doc.rows.texts.data() + at.from, size_t(at.to - at.from))), bytesOf(b.detail));
    }
    if (warnings) warnings->insert(warnings->end(), said.begin(), said.end());
    return w;
}

bool decodePlanetDetail(const std::string& bytes, int N, int k, std::vector<int16_t>& out, std::string* err) {
    const ThreadMemory memory;
    const fl_str fault = nemi_fdg_planet_detail_fault(int64_t(bytes.size()), N, k);
    out.clear();
    if (fault.len) {
        if (err) *err = text(fault);
        return false;
    }
    out.resize(bytes.size() / 2);
    nemi_fdg_planet_heights(bytesOf(bytes), bytesOf(out));
    return true;
}

std::string encodePlanetDetail(const std::vector<int16_t>& v) {
    std::string out(v.size() * 2, '\0');
    const SmallMemory memory;
    nemi_fdg_planet_heights(bytesOf(v), bytesOf(out));
    return out;
}

} // namespace nemi::game
