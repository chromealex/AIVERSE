#pragma once
// Recorded replays of effects (apps/editor/core/SpectraGraphOps.cpp): the files that their graph needs and new names for files that
// moved. The code is Fledge (replays.fdg). Paths start with "content/". What is not clear throws std::runtime_error.
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

enum class ReplayText : int32_t { Json, Gltf, Obj, Mtl };
// The files that the file `owner` with this text names, sorted and at most 64: every text of a document that starts with "content/",
// the buffers and pictures of glTF, the materials of OBJ, the pictures of MTL.
std::vector<std::string> replayFiles(ReplayText kind, std::string_view owner, std::string_view text);
// The JSON document, on one line, with other texts in place of those that are keys of `names`.
std::string replayWithNames(std::string_view document, const std::map<std::string, std::string>& names);

inline constexpr uint64_t kReplayMixStart = 14695981039346656037ull;
// FNV-1a over more bytes. It shows changes and is no protection.
uint64_t replayMixed(uint64_t before, std::string_view bytes);

// How much text follows the first 20 bytes of a GLB file of `size` bytes when `room` bytes may still be read.
size_t replayGlbText(std::span<const uint8_t, 20> head, uint64_t size, uint64_t room);
void checkReplayPath(std::string_view path);
bool isReplayGuid(std::string_view guid);

} // namespace nemi::fledge
