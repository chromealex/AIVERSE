#pragma once
// Icons and launch screens of a build (brand_files.fdg), for tests: nemibuild calls it from platforms.fdg.
#include <functional>
#include <string>
#include <vector>

namespace nemi::fledge {

struct BrandedGame {
    std::string project, json, name, program, id, orientation; // `json`: the text of game.json
    // Reads and writes pictures, also from several threads at once, see brand_files.fdg: branding::pictureAnswer.
    std::function<std::string(const std::string& what, const std::string& a, const std::string& b)> ask;
};
struct BrandFiles {
    std::string what; // for the log
    std::vector<std::string> files, warnings;
};
// `platform`: ios, macos, android, windows, web or linux; brand_files.fdg says what `dir` is for each.
BrandFiles brandFiles(const BrandedGame& game, const std::string& platform, const std::string& dir);

} // namespace nemi::fledge
