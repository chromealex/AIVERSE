// How a solid object vibrates: natural frequencies and mode shapes of a shape, found by a small finite-element analysis.
//
// The result is dimensionless (longest extent 1, density 1, Young's modulus 1), so one analysis serves every size and
// every material with the same proportions: f = omega / (2 pi) * sqrt(E / rho) / extent. Boxes get a grid that fits them
// (thin plates and bars bend correctly thanks to incompatible modes in the elements); spheres, capsules, cylinders and
// meshes are filled with cells. Mode shapes tell how strongly a contact at a point excites each mode: a bar struck in a
// node of a mode does not sound that mode.
//
// GPU-TWIN: exempt — one analysis per distinct shape at load time (milliseconds), a sparse direct solve that is sequential
// along the band; the result is cached.
#pragma once
#include "engine/core/simd/Simd.h"
#include <array>
#include <cstdint>
#include <memory>
#include <vector>

namespace aiverse {
class Json;
}

namespace aiverse::audio::contact {

using Vec = std::array<float, 3>;

struct Shape {
    enum class Kind : uint8_t { Box, Sphere, Capsule, Cylinder, Mesh } kind = Kind::Box;
    Vec size{1, 1, 1};               // box: extents, metres
    float radius = 0.5f;             // sphere, capsule, cylinder (axis along y)
    float height = 1;                // capsule: between the cap centres; cylinder: full height
    float wall = 0;                  // metres; > 0: a hollow object (barrel, bottle, box) with walls that thick
    std::vector<Vec> vertices;       // mesh, local space, closed surface
    std::vector<uint32_t> indices;

    Vec extents() const;
    Vec centre() const;              // of the bounding box; not zero only for meshes
    float volume() const;            // of the material (walls only when hollow)
    float area() const;              // outer surface
};

inline constexpr int kModes = 32;    // at most, sorted by frequency

struct ModalModel {
    int modes = 0;
    std::array<float, kModes> omega{};       // dimensionless
    std::array<float, kModes> radiate{};     // rms surface motion along the normal, mass-normalised
    std::array<int, 3> cells{};              // the grid
    Vec cell{};                              // cell extents in units of the longest extent
    std::vector<int32_t> node;               // grid corner -> node, -1: empty
    std::vector<float> phi;                  // [mode][node][3], mass-normalised

    // Motion of mode `k` along `direction` at `p` (units of the longest extent, from the centre of the box around it).
    float at(int k, Vec p, Vec direction) const;
};

// Deterministic. Throws std::runtime_error for an empty or unusable shape.
std::shared_ptr<const ModalModel> analyse(const Shape& shape, float poisson);

// The two loops where the analysis spends its time: sum of a[i] b[i], and y += w x. Every backend gives the same bits.
double dot(const double* a, const double* b, int n, simd::SimdBackend backend = simd::SimdBackend::Auto);
void add(double* y, double w, const double* x, int n, simd::SimdBackend backend = simd::SimdBackend::Auto);

} // namespace aiverse::audio::contact
