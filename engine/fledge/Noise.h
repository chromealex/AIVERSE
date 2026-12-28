#pragma once
// Noise in the plane and in space from whole numbers: package noise of Fledge. Positions, values and slopes are Q16:
// kNoiseOne is one cell of the lattice. The same input gives the same bits on every machine.
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {

inline constexpr int64_t kNoiseOne = 65536;

enum class NoiseKind : uint32_t { Value, Gradient, Simplex, SimplexSkew, Fractal, DomainWarp, Cellular, Curl, Vector };
enum class NoiseBasis { Value, Gradient, Simplex };
enum class NoiseFractalMode { FBm, Turbulence, Ridged, Billow };

struct NoiseFractalOptions {
    unsigned octaves = 4;    // 1 to 16
    unsigned lacunarity = 2; // 1 to 8
    int32_t gainQ16 = 32768; // 0 to one
    NoiseBasis basis = NoiseBasis::Gradient;
    NoiseFractalMode mode = NoiseFractalMode::FBm;
};

struct NoiseWarpOptions {
    NoiseFractalOptions carrier{};
    NoiseFractalOptions displacement{};
    int32_t strengthQ16 = 32768; // at most eight cells, either way
};

struct NoiseRequest {
    NoiseKind kind = NoiseKind::Fractal;
    uint32_t dimensions = 2; // 2 or 3
    uint64_t seed = 0;
    std::array<int32_t, 3> period{}; // cells after which each axis repeats, 0 for never
    NoiseFractalOptions fractal{};   // Fractal, Curl, Vector
    NoiseWarpOptions warp{};         // DomainWarp
};

// value: of the noise; Cellular: the squared distance to the nearest point; Curl and Vector: 0.
// v: the slope along each axis; Cellular: v[0] is the squared distance to the second point; Curl and Vector: the result.
struct NoiseResult {
    bool ok = false; // false if the position or the options are outside of the limits; then the rest is 0
    int64_t value = 0;
    std::array<int64_t, 3> v{};
    bool operator==(const NoiseResult&) const = default;
};

// In the plane the third number of a point does not count.
std::vector<NoiseResult> noise(const NoiseRequest& request, std::span<const std::array<int64_t, 3>> points);

// Value noise in space at one position, from -kNoiseOne to kNoiseOne.
std::optional<int32_t> valueNoise(std::array<int64_t, 3> at, uint64_t seed);

} // namespace nemi::fledge
