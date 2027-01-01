// What a network of roads is drawn from (engine/fledge/road_model.fdg through engine/roads/RoadModel.h). The recorded numbers are
// those of the C++ that the Fledge code took the place of. They are floats, so they are compared with a tolerance.
#include "engine/roads/RoadModel.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>
using namespace nemi;
using namespace nemi::roads;

struct Case {
    const char* name;
    bool hills;
    const char* network;
    double recorded[8];
};

static const Case kCases[] = {
    {"crossing with signals, a bay and an entrance", false, R"({"nodes": [{"id": 1, "x": 0, "z": 0}, {"id": 2, "x": 30, "z": 2},
        {"id": 3, "x": 58, "z": 0}, {"id": 4, "x": 28, "z": -28}, {"id": 5, "x": 33, "z": 30}], "edges": [
        {"id": 1, "a": 1, "b": 2, "type": "avenue_4", "bays": [{"at": 0.5, "side": 1, "length": 18, "shelter": true}]},
        {"id": 2, "a": 2, "b": 3, "type": "avenue_4"}, {"id": 3, "a": 4, "b": 2, "type": "street_2",
        "driveways": [{"at": 0.4, "side": -1, "width": 4, "depth": 3}]}, {"id": 4, "a": 2, "b": 5, "type": "street_2"}]})",
        {15502, 650.663, 20475.28, 373.259, 14300, 1012, 88, 30886.3}},
    {"a bend and a road that wears out, on hills", true, R"({"nodes": [{"id": 1, "x": -20, "z": 0}, {"id": 2, "x": 5, "z": 3},
        {"id": 3, "x": 20, "z": 25}, {"id": 4, "x": 40, "z": 30}], "edges": [{"id": 1, "a": 1, "b": 2, "type": "rural_2"},
        {"id": 2, "a": 2, "b": 3, "type": "rural_2"}, {"id": 3, "a": 3, "b": 4, "type": "dirt_road"}]})",
        {528, 117.540, 5632.28, 12.395, 5760, 668, 38, 8251.6}},
    {"a bridge from the generator, a plain one and a tunnel", false, R"({"nodes": [{"id": 1, "x": 0, "z": 0, "y": 9},
        {"id": 2, "x": 18, "z": 6, "y": 9}, {"id": 3, "x": 40, "z": 6, "y": 0}, {"id": 4, "x": 70, "z": 6, "y": -8}], "edges": [
        {"id": 1, "a": 1, "b": 2, "type": "rural_bridge", "c1": [6, 0, 9], "c2": [12, 6, 9],
        "bridge": {"scheme": "cable-stayed", "material": "steel", "spans": 3, "waterLevel": 2.5}},
        {"id": 2, "a": 2, "b": 3, "type": "rural_2"}, {"id": 3, "a": 3, "b": 4, "type": "rural_2"}]})",
        {7008, 581.740, 14988.36, 517.399, 2996, 668, 0, 14159.6}},
};

static float hills(float x, float z) { return std::sin(x * 0.3f) * 0.2f + std::cos(z * 0.21f) * 0.3f; }

// How much there is of each thing, and where it is.
static void measure(const fledge::RoadParts& parts, double (&out)[8]) {
    double area = 0, place = 0, stone = 0;
    size_t triangles = 0;
    for (const auto& piece : parts.pieces)
        for (size_t k = 0; k + 24 <= piece.corners.size(); k += 24) {
            const float *a = &piece.corners[k], *b = a + 8, *c = a + 16;
            const double u[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, v[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
            const double x = u[1] * v[2] - u[2] * v[1], y = u[2] * v[0] - u[0] * v[2], z = u[0] * v[1] - u[1] * v[0];
            const double size = std::sqrt(x * x + y * y + z * z) / 2;
            area += size;
            place += size * (a[0] + 2 * a[1] + 3 * a[2] + a[4]);
            if (piece.material < fledge::kRoadPainted) stone += size;
            ++triangles;
        }
    double height = 0;
    for (const auto& tile : parts.heights)
        for (const int16_t h : tile.steps) height += h == INT16_MIN ? 0 : 1 + h / 2048.0;
    const double all[8] = {double(triangles), area, place, stone, double(parts.marks.colors.size() + parts.verges.colors.size()),
                           double(parts.film.colors.size()), double(parts.puddles.size() / 9), height};
    std::copy(std::begin(all), std::end(all), out);
}

int main() {
    const std::vector<RoadTypeDef> types = loadRoadTypes(Json());
    int failed = 0;
    for (const Case& c : kCases) {
        const RoadNetwork net = parseRoadNetwork(Json::parse(c.network), types);
        RoadModelOptions options;
        if (c.hills) options.heightAt = hills;
        options.group = 1;
        double got[8];
        measure(buildRoadModel(net, types, options).parts, got);
        for (int i = 0; i < 8; ++i) {
            const double off = std::fabs(got[i] - c.recorded[i]);
            if (off <= 2e-3 * std::fabs(c.recorded[i])) continue;
            std::printf("%s: number %d is %g, recorded %g\n", c.name, i, got[i], c.recorded[i]);
            ++failed;
        }
    }
    // An error of the caller's function comes back to the caller.
    const RoadNetwork net = parseRoadNetwork(Json::parse(kCases[1].network), types);
    try {
        buildRoadModel(net, types, {.heightAt = [](float, float) -> float { throw std::runtime_error("no ground"); }});
        std::puts("the error of the ground is lost");
        ++failed;
    } catch (const std::runtime_error& e) {
        if (std::string(e.what()) != "no ground") ++failed;
    }
    std::printf("road_model: %s\n", failed ? "FAIL" : "PASS");
    return failed ? 1 : 0;
}
