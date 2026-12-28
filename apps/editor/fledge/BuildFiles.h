#pragma once
// The files of a game in a build: what packaging.files of game.json orders for each, pictures whose frames are counted in pixels, and
// names of licenses. Written in Fledge (build_files.fdg).
//   "packaging": {"files": [{"match": "sprites/big_*.png", "maxSize": 1024}, {"match": "music/*", "level": 0},
//                           {"match": "dev/*", "exclude": true},
//                           {"match": "content/*_color.png", "compress": "astc6x6", "colorSpace": "srgb", "mipmaps": true,
//                            "alpha": true, "normalMap": false}],
//                 "targets": {"android": {"files": [{"match": "textures/*.png", "scale": 0.5}]}}}
// Rules of the target come first; the first rule that fits a file and says something decides that.
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct FileOrder {
    double scale = 0; // 0: as it is
    int32_t excluded = 0;
    int32_t level = -1; // of zstd; 0: stored, -1: that of the pack
    int32_t resize = 0, most = 0; // pixels of the longest side; 0: any
    int32_t block = 0; // of ASTC, 4 or 6; 0: stays as it is
    int32_t srgb = 0, mipmaps = 0, alpha = 0;
    int32_t fixed = 0; // another size or format was asked, but its frames are counted in pixels
};
// One for each path, or none at all if the game has no rules. `fixed`: pictures that keep their size. A rule that makes no sense
// throws std::runtime_error.
std::vector<FileOrder> fileOrders(const std::string& game, const std::string& target, const std::vector<std::string>& paths,
                                  const std::vector<std::string>& fixed);
struct PictureSize {
    int32_t w = 0, h = 0;
};
PictureSize orderedSize(int w, int h, const FileOrder& order);

enum class Names : int32_t { TilesetOfMap, AtlasOfTileset, SheetsOfRules };
// Files that a document names; JSON that cannot be read names none.
std::vector<std::string> namedFiles(std::string_view document, Names what);
// Pictures of the @spritesheet blocks in a style at `path`: their coordinates are pixels.
std::vector<std::string> spriteSheetImages(const std::string& css, const std::string& path);

bool isNotice(std::string_view name); // LICENSE, NOTICE.txt, OFL-1.1.md

} // namespace nemi::fledge
