// Camera-centred heightfield presentation topology, independent of world authority.
// The reusable integer X/Z lattice and five index variants are suitable for
// immutable GPU buffers. No heights, collision, ECS state or RHI ownership here.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace aiverse::render {

inline constexpr uint32_t kGeometryClipmapMaxLevels = 16;
inline constexpr int64_t kGeometryClipmapLimitCm = 1000000000;

struct GeometryClipmapSettings {
    uint32_t quarterCells = 16; // outer square is 4 * quarterCells cells wide
    uint32_t levels = 8;
    uint32_t baseSpacingCm = 100;
    bool operator==(const GeometryClipmapSettings&) const = default;
};

inline void validateGeometryClipmapQuarter(uint32_t q) {
    if (q < 4 || q > 64 || (q & (q - 1)) != 0)
        throw std::invalid_argument("GeometryClipmap quarterCells must be power of two in 4..64");
}

inline void validateGeometryClipmapSettings(const GeometryClipmapSettings& s) {
    validateGeometryClipmapQuarter(s.quarterCells);
    if (!s.levels || s.levels > kGeometryClipmapMaxLevels || !s.baseSpacingCm ||
        s.baseSpacingCm > 1000000)
        throw std::invalid_argument("GeometryClipmap invalid levels or spacing");
    // All intermediate arithmetic fits int64 for the validated inputs.
    const int64_t outerSpacing = int64_t(s.baseSpacingCm) << (s.levels - 1);
    if (int64_t(2) * s.quarterCells * outerSpacing > kGeometryClipmapLimitCm)
        throw std::invalid_argument("GeometryClipmap coverage exceeds world limit");
}

struct GeometryClipmapVertex {
    uint16_t x = 0, z = 0; // units of this level's sample spacing, not metres
    bool operator==(const GeometryClipmapVertex&) const = default;
};

enum class GeometryClipmapTopology : uint8_t {
    Centre = 0, Ring00 = 1, Ring10 = 2, Ring01 = 3, Ring11 = 4
};

// One vertex lattice, five index variants. Each outer border omits its odd
// samples: the adjacent 2x-coarser ring uses the identical world-space edges.
// The hole of each ring is offset by zero or one sample on each axis.
class GeometryClipmapTemplates {
public:
    explicit GeometryClipmapTemplates(uint32_t quarterCells) : q_(quarterCells) {
        validateGeometryClipmapQuarter(q_);
        const uint32_t m = 4 * q_, n = m + 1;
        vertices_.reserve(size_t(n) * n);
        for (uint32_t z = 0; z < n; ++z)
            for (uint32_t x = 0; x < n; ++x)
                vertices_.push_back({uint16_t(x), uint16_t(z)});
        for (size_t variant = 0; variant < indices_.size(); ++variant) {
            auto& out = indices_[variant];
            out.reserve(size_t(m) * m * 6);
            const uint32_t dx = variant ? uint32_t((variant - 1) & 1) : 0;
            const uint32_t dz = variant ? uint32_t((variant - 1) >> 1) : 0;
            const auto index = [m, n](uint32_t x, uint32_t z) {
                if (z == 0 || z == m) x -= x & 1u;
                if (x == 0 || x == m) z -= z & 1u;
                return z * n + x;
            };
            const auto emit = [&](uint32_t a, uint32_t b, uint32_t c) {
                const auto va = vertices_[a], vb = vertices_[b], vc = vertices_[c];
                const int32_t area = (int32_t(vb.x) - va.x) * (int32_t(vc.z) - va.z)
                                   - (int32_t(vb.z) - va.z) * (int32_t(vc.x) - va.x);
                if (!area) return; // collapsed border triangle
                if (area > 0) throw std::logic_error("GeometryClipmap inverted triangle");
                out.push_back(a); out.push_back(b); out.push_back(c);
            };
            for (uint32_t z = 0; z < m; ++z) {
                for (uint32_t x = 0; x < m; ++x) {
                    if (variant && x >= q_ + dx && x < 3 * q_ + dx &&
                                   z >= q_ + dz && z < 3 * q_ + dz)
                        continue;
                    const auto a = index(x, z), b = index(x + 1, z);
                    const auto c = index(x + 1, z + 1), d = index(x, z + 1);
                    emit(a, c, b); emit(a, d, c); // Y-up winding
                }
            }
        }
    }

    uint32_t quarterCells() const noexcept { return q_; }
    std::span<const GeometryClipmapVertex> vertices() const noexcept { return vertices_; }
    std::span<const uint32_t> indices(GeometryClipmapTopology t) const {
        return indices_.at(static_cast<size_t>(t));
    }

private:
    uint32_t q_;
    std::vector<GeometryClipmapVertex> vertices_;
    std::array<std::vector<uint32_t>, 5> indices_;
};

struct GeometryClipmapLevel {
    int64_t originXcm = 0, originZcm = 0; // lower X/Z corner, absolute world cm
    int64_t spacingCm = 0;
    int64_t extentCm = 0;
    GeometryClipmapTopology topology = GeometryClipmapTopology::Centre;
    bool operator==(const GeometryClipmapLevel&) const = default;
};

struct GeometryClipmapPlan {
    uint32_t count = 0;
    uint32_t quarterCells = 0;
    std::array<GeometryClipmapLevel, kGeometryClipmapMaxLevels> levels{};
    std::span<const GeometryClipmapLevel> active() const noexcept {
        return {levels.data(), count};
    }
    bool operator==(const GeometryClipmapPlan&) const = default;
};

// C++ division truncates toward zero; the clipmap lattice uses mathematical
// floor, including on the negative side of the world origin.
inline int64_t geometryClipmapFloorSnap(int64_t cm, int64_t step) {
    if (step <= 0 || step > kGeometryClipmapLimitCm ||
        cm < -kGeometryClipmapLimitCm || cm > kGeometryClipmapLimitCm)
        throw std::out_of_range("GeometryClipmap snap range");
    const int64_t q = cm / step - (cm % step < 0 ? 1 : 0);
    return q * step;
}

// No allocation, no mutable global state. Build one plan per observer; the
// templates are shared by all cameras/worlds using the same quarterCells.
inline GeometryClipmapPlan planGeometryClipmap(const GeometryClipmapSettings& s,
                                               int64_t cameraXcm, int64_t cameraZcm) {
    validateGeometryClipmapSettings(s);
    GeometryClipmapPlan out;
    out.count = s.levels;
    out.quarterCells = s.quarterCells;
    int64_t prevX = 0, prevZ = 0;
    for (uint32_t l = 0; l < s.levels; ++l) {
        const int64_t step = int64_t(s.baseSpacingCm) << l;
        const int64_t cx = geometryClipmapFloorSnap(cameraXcm, 2 * step);
        const int64_t cz = geometryClipmapFloorSnap(cameraZcm, 2 * step);
        const int64_t half = int64_t(2) * s.quarterCells * step;
        if (cx - half < -kGeometryClipmapLimitCm || cx + half > kGeometryClipmapLimitCm ||
            cz - half < -kGeometryClipmapLimitCm || cz + half > kGeometryClipmapLimitCm)
            throw std::out_of_range("GeometryClipmap plan outside world extent");
        auto topology = GeometryClipmapTopology::Centre;
        if (l) {
            // Previous level snaps to this level's step. Coarser centre is
            // either identical or one sample below the previous centre.
            const auto dx = (prevX - cx) / step, dz = (prevZ - cz) / step;
            if (dx < 0 || dx > 1 || dz < 0 || dz > 1)
                throw std::logic_error("GeometryClipmap ring alignment");
            topology = static_cast<GeometryClipmapTopology>(1 + dx + 2 * dz);
        }
        out.levels[l] = {cx - half, cz - half, step, 2 * half, topology};
        prevX = cx;
        prevZ = cz;
    }
    return out;
}

} // namespace aiverse::render
