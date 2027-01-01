#pragma once
// The picture of a flat map, over minimap.fdg. A pixel is RGBA with red in its lowest byte.
#include <array>
#include <cstdint>
#include <span>

namespace nemi::fledge {
struct MapPart {
    std::array<float, 4> at;     // left, top, right, bottom in cells
    std::array<int32_t, 4> size; // width and height of the picture, columns and rows of the map
};
struct MapDisc {
    float x, z, radius;
};

// `painted` is a picture of the whole map (RGBA) or empty.
void mapGround(const MapPart& part, std::span<const uint8_t> cells, std::span<const uint8_t> painted, int width, int height, std::span<uint32_t> out);
void mapFog(const MapPart& part, std::span<const uint8_t> seen, std::span<uint32_t> pixels); // 0 never seen, 1 seen before
void mapDots(const MapPart& part, std::span<const MapDisc> squares, std::span<const uint32_t> colours, std::span<uint32_t> pixels);
void mapMarks(const MapPart& part, std::span<const MapDisc> discs, std::span<const uint32_t> colours, std::span<const uint8_t> rings, std::span<uint32_t> pixels);
// What the camera sees: x and z of four places.
void mapFrame(const MapPart& part, const std::array<float, 8>& places, bool rectangle, std::span<uint32_t> pixels);
} // namespace nemi::fledge
