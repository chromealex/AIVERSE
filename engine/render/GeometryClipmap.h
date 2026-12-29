// Camera-centred heightfield presentation topology, independent of world authority.
// The reusable integer X/Z lattice and five index variants are suitable for
// immutable GPU buffers. No heights, collision, ECS state or RHI ownership here.
// Made by engine/fledge/ground_rings.fdg.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::render {

inline constexpr uint32_t kGeometryClipmapMaxLevels = 16;
inline constexpr int64_t kGeometryClipmapLimitCm = 1000000000;

struct GeometryClipmapSettings {
    uint32_t quarterCells = 16; // outer square is 4 * quarterCells cells wide
    uint32_t levels = 8;
    uint32_t baseSpacingCm = 100;
    bool operator==(const GeometryClipmapSettings&) const = default;
};

void validateGeometryClipmapQuarter(uint32_t quarterCells);
void validateGeometryClipmapSettings(const GeometryClipmapSettings& settings);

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
    explicit GeometryClipmapTemplates(uint32_t quarterCells);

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

// Floor also on the negative side of the world origin.
int64_t geometryClipmapFloorSnap(int64_t cm, int64_t step);

// One plan per observer; the templates are shared by all cameras/worlds
// using the same quarterCells.
GeometryClipmapPlan planGeometryClipmap(const GeometryClipmapSettings& s, int64_t cameraXcm, int64_t cameraZcm);

} // namespace nemi::render
