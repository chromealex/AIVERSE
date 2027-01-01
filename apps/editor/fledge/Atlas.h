#pragma once
// Pages and outlines of texture atlases, for tools/atlas. Written in Fledge (packages atlas and geometry). Throws
// std::runtime_error when an item does not fit.
#include <cstdint>
#include <functional>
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

// Draws the atlases of a game out of its pictures (apps/editor/fledge/atlas_build.fdg). `rules` as for atlasProps.
struct AtlasSource {
    std::string path;
    bool sheet;         // the game cuts it up into frames of this size, see AtlasSheet
    int32_t wide, tall;
};
struct AtlasPixels {
    int w = 0, h = 0;   // 0: it cannot be read
    const uint8_t* rgba = nullptr;
};
struct AtlasLimits {
    bool trim;
    int mostTexture, mipLevels;
};
struct AtlasDrawing {
    struct LeftOut { std::string path, reason; int fits; }; // `fits`: the size at which it would go in, or -1
    struct Group { std::string name; int textures, unique, pages; uint64_t used, area; };
    struct Page { std::string group, file; bool alpha, mips; };
    struct Texture { std::string path; int page, x, y, w, h, left, top, sourceW, sourceH; bool turned; std::vector<float> mesh; };
    struct Sheet { std::string path; int across, down, w, h; };
    int candidates = 0, copies = 0;
    int64_t gpuBefore = 0;
    std::vector<std::string> warnings;
    std::vector<LeftOut> leftOut;
    std::vector<Group> groups;
    std::vector<Page> pages;
    std::vector<Texture> textures;
    std::vector<Sheet> sheets;
    std::vector<int> used; // of the sources: those that the pages have now
};
// `sources` in the order of their paths. `read`: one of them, which stays until the next call; `page`: room for the pixels of the next page.
AtlasDrawing drawAtlases(const JsonRows& rules, std::span<const AtlasSource> sources, const AtlasSettings& settings, const AtlasLimits& limits,
                         const std::function<AtlasPixels(size_t)>& read, const std::function<uint8_t*(int, int)>& page);

} // namespace nemi::fledge
