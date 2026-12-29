#pragma once
// Pages and outlines of texture atlases, for tools/atlas. Written in Fledge (packages atlas and geometry). Throws
// std::runtime_error when an item does not fit.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi { struct JsonRows; }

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

// "atlas" of game.json for one profile, see AtlasConfig of tools/atlas. Throws std::runtime_error when something is wrong with it.
struct AtlasNumbers {
    int32_t mostPage, padding, extrude, mostTexture, mipLevels;
    int32_t enabled, pow2, trim, png; // 1 or 0
};
AtlasNumbers atlasNumbers(const JsonRows& atlas, std::string_view profile);

// How each picture is drawn into an atlas; `group` "": not at all. Pictures with the same key share pages.
struct AtlasProps {
    std::string group, kind, solidKey, clearKey;
    int32_t noAtlas, repeat, rotate, mips, trim, splitAlpha, mesh, tight, frames; // 1 or 0
    int32_t padding, extrude, corners;                                            // -1: of the profile
};
// `rules`: a list of the "groups" and "files" of the game. `grids`: 1 for sheets of frames that the game cuts up by itself.
std::vector<AtlasProps> atlasProps(const JsonRows& rules, std::span<const std::string> paths, std::span<const uint8_t> grids, bool trim);

// Every "sheet": "<path>" of a document with the size of its frames; 0, 0: the whole picture is one.
struct AtlasSheet {
    std::string path;
    int32_t wide, tall;
};
std::vector<AtlasSheet> atlasSheets(const JsonRows& document);
std::vector<AtlasSheet> atlasSheets(std::string_view text); // nothing when it is no JSON

// The part of an RGBA picture that can be seen.
struct AtlasSeen {
    int32_t x, y, w, h, solid;
};
AtlasSeen atlasSeen(std::span<const uint8_t> rgba, int w, int h, bool trim);

// Draws a picture to a page, turned clockwise when asked: with its border `more` pixels outwards, or only a shape, see atlasShape.
void atlasDraw(std::span<uint8_t> page, int wide, std::span<const uint8_t> rgba, int w, int h, const AtlasPlace& place, int more);
void atlasDraw(std::span<uint8_t> page, int wide, std::span<const uint8_t> rgba, int w, int h, const AtlasPlace& place, std::span<const int32_t> shape);

std::string atlasPageName(std::string_view group);

} // namespace nemi::fledge
