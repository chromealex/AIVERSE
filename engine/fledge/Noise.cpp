#include "Noise.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {

void put(int64_t* to, const NoiseFractalOptions& o) {
    to[0] = o.octaves;
    to[1] = o.lacunarity;
    to[2] = o.gainQ16;
    to[3] = int64_t(o.basis);
    to[4] = int64_t(o.mode);
}

} // namespace

std::vector<NoiseResult> noise(const NoiseRequest& request, std::span<const std::array<int64_t, 3>> points) {
    std::vector<NoiseResult> out(points.size());
    if (points.empty() || points.size() > kMost / 5 || (request.dimensions != 2 && request.dimensions != 3)) return out;
    std::array<int64_t, 15> options{int64_t(request.kind), request.period[0], request.period[1], request.period[2], request.warp.strengthQ16};
    put(&options[5], request.kind == NoiseKind::DomainWarp ? request.warp.carrier : request.fractal);
    put(&options[10], request.warp.displacement);
    const ThreadMemory memory;
    const auto words = nemi_fdg_noise(items(points), request.seed, request.dimensions == 2, items(std::span(options)));
    for (size_t i = 0; i < out.size(); ++i) {
        const int64_t* w = words.ptr + i * 5;
        if (w[0]) out[i] = {true, w[1], {w[2], w[3], w[4]}};
    }
    return out;
}

std::optional<int32_t> valueNoise(std::array<int64_t, 3> at, uint64_t seed) {
    const int64_t value = nemi_fdg_value_noise(at[0], at[1], at[2], seed);
    if (value < -kNoiseOne) return {};
    return int32_t(value);
}

} // namespace nemi::fledge
