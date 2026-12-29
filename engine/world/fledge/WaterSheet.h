#pragma once
// The drawn surface of waters and waterfalls, written in Fledge: water_sheet.fdg says what the numbers are, and water_cells.fdg makes boxes
// of the wet cells of old maps. engine/world/nereid is what other code uses.
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::lib::nereid {
struct WaterSurfaceMesh;
struct WaterCascadeMesh;
}

namespace nemi::fledge {

enum class SheetKind : int32_t { Lake, River, Box, Disc, Sea, Rings };
struct SheetLookNumbers {
    double x, z; // origin
    float y, uv, foam;
    int32_t detail, parts, morph, most;
};
// `slope` is empty or has x and z of its start and what it rises for a metre of x and z. Without triangles if the water has no form.
void waterSheet(SheetKind kind, std::span<const double> nodes, const SheetLookNumbers& look, std::span<const double> slope, lib::nereid::WaterSurfaceMesh& out);
int32_t seaRingLevels(double cell, int32_t half, double radius);
double seaRingMiddle(double camera, double step);

struct SheetPlaceXZ {
    float x, z;
};
SheetPlaceXZ discMorph(float x, float z, float share);
float discMorphShare(int32_t step);
int32_t nextDiscMorph(int32_t detail, int32_t step, int32_t wanted); // detail+4*step
void waterOptics(std::span<float> style);

struct FallNumbers {
    double axisX, axisZ, foam;
    double x, y, z; // origin
    int32_t steps;
    float uv;
};
void waterFall(std::span<const double> points, const FallNumbers& numbers, lib::nereid::WaterCascadeMesh& out);

// Four numbers for each box; one number alone if there are more than `most`.
std::vector<int32_t> waterBoxes(std::span<const uint8_t> cells, int32_t width, int32_t height, int32_t most);

} // namespace nemi::fledge
