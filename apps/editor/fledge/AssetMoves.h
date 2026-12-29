#pragma once
// Moves of files in Studio that can be taken back, and settings of imported files. Written in Fledge (asset_moves.fdg,
// asset_settings.fdg). Paths go from the folder of the project. What starts with "check" throws std::runtime_error.
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi {
struct JsonRows;
}

namespace nemi::fledge {

void checkFileName(std::string_view name);                   // may a file or folder of a game get it?
void checkContentPath(std::string_view path, bool settings); // within "content/"; `settings`: a file ".meta"
void checkMove(std::string_view from, std::string_view to, bool trash); // `trash`: one end is there, the other in "content/"

struct AssetMove {
    std::string from, to, digest{};
    bool directory = false;
    // A file that leaves a folder of the chain, or comes to it: the folder with its digests before and after.
    std::string parent{}, before{}, after{};
};
// Pairs of moves: an old file to the trash and the new one to its place.
void checkReplacements(std::span<const AssetMove> moves);
// Where a file is after moves within "content/" (their paths go from there) that all happen at once.
std::string movedFile(std::string_view path, std::span<const AssetMove> moves);
// Where files are after moves one after another.
std::vector<std::string> followedFiles(std::span<const std::string> paths, std::span<const AssetMove> moves);

bool pathsNested(std::span<const std::string> paths); // is one within another?
bool pathsCross(std::span<const std::string> a, std::span<const std::string> b); // one of `a` and one of `b`: the same, or one in the other

// The states of the paths of a chain, in the order of the paths: before the first move and after each.
struct MoveTimeline {
    std::vector<std::string> paths, states; // a state: empty for nothing there, "f" (file) or "d" (folder) and the digest
    std::vector<int32_t> rows;              // for each time the state of every path
    size_t times() const { return paths.empty() ? 1 : rows.size() / paths.size(); }
    const std::string& at(size_t time, size_t path) const { return states[size_t(rows[time * paths.size() + path])]; }
};
MoveTimeline moveTimeline(std::span<const AssetMove> moves);

std::string importKind(std::string_view path); // "texture", "model", "audio" or "data"
std::string importSettings(std::string_view kind); // the usual ones, as JSON
void checkImportSetting(std::string_view kind, std::string_view key, const JsonRows& value);
bool isEditorSidecar(std::string_view name); // a file of the editor next to the assets (asset_records.fdg)

} // namespace nemi::fledge
