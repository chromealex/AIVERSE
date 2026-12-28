#pragma once
// Pages and outlines of texture atlases, for tools/atlas. Written in Fledge (atlas_pack.fdg, atlas_mesh.fdg). Throws
// std::runtime_error when an item does not fit.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct AtlasSettings {
    int32_t mostPage, padding, extrude, align, leastPage;
    int32_t pow2, tight; // 1 or 0
};

struct AtlasItem {
    int32_t w, h;
    int32_t rotate;      // 1: may be turned
    int32_t first, last; // of its rows; the same: a rectangle
};

struct AtlasPlace {
    int32_t page, x, y, turned;
};

struct AtlasPages {
    std::vector<int32_t> sizes; // width and height of each
    std::vector<AtlasPlace> places;
};

// `rows`: the first and the last column of each row of the items that are shapes. `clusters` and `keys`: one for each item.
AtlasPages packAtlas(std::span<const AtlasItem> items, std::span<const int32_t> rows, std::span<const std::string> clusters,
                     std::span<const std::string> keys, const AtlasSettings& settings);

// What an item writes to its page: the first row, then the columns of each.
std::vector<int32_t> atlasShape(int w, int h, std::span<const int32_t> rows, int extrude, bool turned);

// A convex polygon around the pixels that can be seen, on a grid of `units` steps in a pixel; empty if it does not save the part
// `saving` of the rectangle. `alpha`: of every pixel.
std::vector<float> atlasOutline(std::span<const uint8_t> alpha, int w, int h, int corners, double saving, int units);
double polygonArea(std::span<const float> polygon);

} // namespace nemi::fledge
