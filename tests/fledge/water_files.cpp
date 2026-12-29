// Documents of water, waterfalls and mouths of rivers (engine/fledge/water_files.fdg behind engine/world/Nereid*Manifest.h). The digests are
// those of the C++ before. Prints times with an argument.
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/world/NereidCascadeManifest.h"
#include "engine/world/NereidConfluenceManifest.h"
#include "engine/world/NereidWaterManifest.h"
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>

using namespace nemi;
using namespace nemi::world;
namespace {
int failed = 0;
struct Digest {
    uint64_t h = 1469598103934665603ull;
    void bytes(const void* p, size_t n) { h = fnv1a64(static_cast<const uint8_t*>(p), n, h); }
    template <class T> void one(const T& v) {
        if constexpr (std::is_same_v<T, Real>) one(v.toDouble());
        else if constexpr (std::is_same_v<T, Vec2>) add(v.x, v.y);
        else if constexpr (std::is_same_v<T, Vec3>) add(v.x, v.y, v.z);
        else bytes(&v, sizeof v);
    }
    template <class... T> void add(const T&... v) { (one(v), ...); }
    void text(const std::string& s) { bytes(s.data(), s.size()), one(char(1)); }
};
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s %016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected %016llx\n", what, (unsigned long long)wanted), ++failed;
}

const char* const kWorld = R"({"nereidWater":{"maxUploadsPerFrame":3,"asyncPrepare":true,"maxStagingBytes":2048000,"maxEstimatedUploadBytes":70000,
"visibilityRange":900.5,"surfaces":[
{"id":1,"kind":"river","shape":"river","surfaceY":2.5,"bottomY":-1.25,"flow":[0.5,0,1.5],"points":[[0,0,2.5],[10.5,3,3],[20,-4.75,2]],
"currentField":{"enabled":true,"bankFade":0.3,"nodes":[[1,0.25,0.1],[1.5,-0.2,0],[0.7,0,0.3]]},"vortices":[[3,1,2,0.8,-0.1],[12,2,1.5,-2,0]],
"grade":{"origin":[1,2],"slopeDegrees":4.5,"downhillHeadingDegrees":70,"responseSeconds":3.5,"maxSpeed":6},"lod":"near","uvScale":0.1},
{"id":2,"kind":"lake","shape":"polygon","surfaceY":2,"bottomY":-3,"points":[[-30,-30],[30,-30],[35,30],[-30,28.5]],"priority":4,
"autoLod":true,"mediumDistance":60,"farDistance":200,"lodHysteresis":8,"foamWidth":1.5,"rippleTileGrid":4,"maxVertices":9000,
"style":{"deepColor":[0.1,0.2,0.3],"foamColor":[0.9,0.8,1],"opacity":0.6,"specular":0.9,"foamStrength":0.4,"refractionStrength":0.2,"absorption":0.5,
"shoreFoamDepth":2,"depthTint":0.3,"underwaterDistortion":0.2,"underwaterScattering":0.4,"turbidity":0.1,"siltColor":[0.4,0.3,0.2],"rapidFoamStrength":0.5,
"rapidFlowThreshold":2.5,"rapidNoiseScale":1.5,"rapidFoamColor":[1,1,0.9],"rapidDetail":"high"}},
{"id":3,"kind":"pool","shape":"disc","radius":7.5,"surfaceY":1,"bottomY":0,"center":[4,1,-6],"enabled":false,"vortices":[]},
{"id":4,"kind":"puddle","shape":"box","halfExtents":[50,40.25],"surfaceY":0.2,"bottomY":0.1,"grade2":1},
{"id":5,"kind":"ocean","shape":"infinite","surfaceY":0,"bottomY":-90,"oceanPatchRadius":800,"oceanLod":"rings","oceanInnerCell":2,"oceanInnerCells":24,
"waves":{"mode":"spectral","wind":11,"direction":-45,"swell":0.5,"clarity":0.7,"gravity":3.7,"seed":77}},
{"kind":"lake","halfExtents":[1,1],"surfaceY":1,"bottomY":0,"waves":{"mode":"sines"}}]},
"entities":[{"pos":[3.25,-4.1],"components":{"Transform":{"y":1.7},"NereidWater":{"id":9,"kind":"river","shape":"river","surfaceY":0.3,"bottomY":-0.6,
"points":[[0,0,1],[5,5,1.3]],"grade":{"risePerMetre":[0.01,-0.02],"automaticCurrent":false},"vortices":[[1,1,1,1,1]]}}}],
"nereidCascades":{"maxUploadsPerFrame":4,"sources":[{"id":1,"inletWaterId":2,"outletWaterId":3,"joinLength":3,"joinWidthBlend":0.5,"requireFootprint":false,
"flowContinuity":{"enabled":true,"radius":6,"blend":0.5,"speedLimit":20},"foam":0.7,"speed":8,"widthAxis":[0.6,0.8],
"points":[[0,10,0,2],[1,9.5,0,2.5],[2,1,0,3]],"stepsPerSegment":6,"maxVertices":4000,"uvScale":0.4,"style":{"deepColor":[0.2,0.3,0.4],"turbidity":0.3,
"siltColor":[0.1,0.1,0.1],"foamColor":[1,1,1],"opacity":0.5,"specular":0.99,"foamStrength":1,"refractionStrength":0}},
{"points":[[0,5,0,1],[0,0,3,1]]}]},
"nereidConfluences":{"sources":[{"id":1,"inletWaterIds":[1,5],"outletWaterId":2,"mouth":[5,1,1.5],"radius":9,"blend":0.6,"speedLimit":12},
{"id":2,"enabled":false,"inletWaterIds":[1,2,4],"outletWaterId":5,"mouth":[6,1,1.5]}]}})";

void water(Digest& d, const NereidSceneSurface& s) {
    const auto& b = s.body;
    d.add(s.id, b.kind, b.footprint, b.center, b.surfaceY, b.bottomY, b.halfExtents, b.radius, b.flow, b.priority, b.enabled, s.useGeometry, s.useCurrentField,
          s.useVortices, s.geometry.kind, s.geometry.points.size(), s.currentField.nodes.size(), s.vortices.vortices.size());
    for (const auto& p : s.geometry.points) d.add(p.x, p.z, p.halfWidth);
    d.add(s.currentField.bankFade, s.currentField.enabled);
    for (const auto& p : s.currentField.nodes) d.add(p.downstream, p.lateral, p.shear);
    for (const auto& p : s.vortices.vortices) d.add(p.center, p.radius, p.circulation, p.radial);
    const auto& m = s.mesh;
    d.add(m.useGrade, m.grade.origin, m.grade.risePerMetre, m.grade.responseSeconds, m.grade.maxSpeed, m.grade.automaticCurrent, m.lod, m.oceanPatchRadius,
          m.oceanRings, m.oceanInnerCell, m.oceanInnerCells, m.uvScale, m.foamWidth, m.rippleTileGrid, m.maxVertices);
    d.add(s.autoLod, s.mediumDistance, s.farDistance, s.lodHysteresis);
    const auto& w = s.waves;
    d.add(w.enabled, w.wind, w.direction, w.swell, w.clarity, w.gravity, w.seed);
}
void look(Digest& d, const lib::nereid::WaterSurfaceStyle& s) {
    d.add(s.deepR, s.deepG, s.deepB, s.foamR, s.foamG, s.foamB, s.opacity, s.specular, s.foamStrength, s.refractionStrength, s.absorption, s.shoreFoamDepth, s.depthTint,
          s.underwaterDistortion, s.underwaterScattering, s.turbidity, s.siltR, s.siltG, s.siltB, s.rapidFoamStrength, s.rapidFlowThreshold, s.rapidNoiseScale,
          s.rapidFoamR, s.rapidFoamG, s.rapidFoamB, s.rapidDetail);
}

// Gives how many of the three parts were good.
int read(Digest& d, const Json& world, bool messages) {
    int good = 0;
    const auto refused = [&](const JsonError& e) { d.text(messages ? e.what() : "refused"); };
    NereidManifest waters;
    try {
        waters = parseNereidWaterManifest(world);
        d.add(waters.maxUploadsPerFrame, waters.maxEstimatedUploadBytes, waters.visibilityRange, waters.asyncPrepare, waters.maxStagingBytes, waters.surfaces.size());
        for (const auto& s : waters.surfaces) water(d, s), look(d, s.style);
        ++good;
    } catch (const JsonError& e) { refused(e); }
    try {
        const auto falls = parseNereidCascadeManifest(world);
        d.add(falls.maxUploadsPerFrame, falls.sources.size());
        for (const auto& s : falls.sources) {
            d.add(s.id, s.inletWaterId, s.outletWaterId, s.joinLength, s.joinWidthBlend, s.requireFootprint, s.useFlowPolicy, s.flowPolicy.radius, s.flowPolicy.blend,
                  s.flowPolicy.speedLimit, s.flowPolicy.enabled, s.cascade.enabled, s.cascade.foam, s.cascade.speed, s.cascade.widthAxis, s.cascade.points.size());
            for (const auto& p : s.cascade.points) d.add(p.position, p.halfWidth);
            d.add(s.options.stepsPerSegment, s.options.maxVertices, s.options.uvScale);
            look(d, s.style);
        }
        ++good;
    } catch (const JsonError& e) { refused(e); }
    try {
        const auto mouths = parseNereidConfluenceManifest(world, waters.surfaces);
        for (const auto& s : mouths.sources) {
            d.add(s.id, s.outletWaterId, s.junction.inletCount, s.junction.mouth, s.junction.radius, s.junction.blend, s.junction.speedLimit, s.junction.enabled);
            for (const auto id : s.inletWaterIds) d.add(id);
        }
        ++good;
    } catch (const JsonError& e) { refused(e); }
    return good;
}

// One word or number of the document is another one.
std::string changed(Random& r, const std::string& from) {
    static const char* const numbers[] = {"0", "1", "2", "-1", "3", "0.5", "-0.001", "41", "350.25", "99999999999", "1e3", "null", "\"a\"", "[]", "{}", "true", "100000", "0.00001"};
    static const char* const words[] = {"river", "polygon", "box", "disc", "infinite", "lake", "near", "far", "rings", "sines", "spectral", "low", "enabled", "id", "points",
                                        "grade", "waves", "center", "radius", "blend", "flow", "style", "opacity", "speed", "kind", "shape", "sources", "nodes", "mouth"};
    std::vector<size_t> starts, names;
    for (size_t i = 1; i < from.size(); ++i) {
        if ((std::isdigit(uint8_t(from[i])) || from[i] == '-') && (from[i - 1] == ':' || from[i - 1] == ',' || from[i - 1] == '[')) starts.push_back(i);
        if (from[i - 1] == '"' && std::isalpha(uint8_t(from[i]))) names.push_back(i);
    }
    const bool number = r.below(3) != 0;
    const auto& places = number ? starts : names;
    const size_t at = places[r.below(uint32_t(places.size()))];
    const size_t end = number ? from.find_first_of(",]}", at) : from.find('"', at);
    std::string out = from;
    out.replace(at, end - at, number ? numbers[r.below(std::size(numbers))] : words[r.below(std::size(words))]);
    return out;
}
} // namespace

int main(int count, char**) {
    const bool fixed = Real::fromRatio(1, 3).toDouble() * 65536 == 21845;
    Digest whole, broken;
    const std::string text = kWorld;
    const Json world = Json::parse(text);
    if (read(whole, world, true) != 3) std::printf("FAILED: the document is good\n"), ++failed;
    same("a good document", whole.h, fixed ? 0x3223c18ece528640 : 0xe40834f37aef71ae);
    Random r(3);
    int good = 0;
    for (int i = 0; i < 3000; ++i) good += read(broken, Json::parse(changed(r, text)), true);
    std::printf("%d of 9000 parts are good\n", good);
    same("documents with a change", broken.h, fixed ? 0x5a38df9033b5bf56 : 0x343fc11087c67056);
    if (count > 1) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < 2000; ++i) read(whole, world, true);
        std::printf("a document %.4f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count() / 2000);
    }
    return failed != 0;
}
