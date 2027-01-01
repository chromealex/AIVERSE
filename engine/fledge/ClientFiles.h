// Files of the game client in Fledge: matches (match_file.fdg) and recorded ways of the camera (pulse_route.fdg).
#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge::files {

enum class MatchFault : int32_t { None, Unknown, Old, Broken };
struct MatchPlaces { // of the parts in the bytes of the file
    uint64_t seed = 0, content = 0;
    int32_t map = 0, mapSize = 0, setup = 0, setupSize = 0, body = 0, bodySize = 0, players = 0;
    MatchFault fault = MatchFault::Unknown;
};
struct PlayerPlace {
    int32_t player = 0, at = 0, size = 0;
};

bool isMatchName(std::string_view name);
// 0: none of ours, 1: a match (or a record of one), 2: a bare record.
int matchKind(std::string_view stem, std::string_view ending, bool record);
// All that stands before the record or the match, which has `body` bytes.
std::vector<uint8_t> matchHead(std::string_view map, std::string_view setup, uint64_t seed, uint64_t content, bool record, size_t body);
MatchPlaces matchPlaces(std::span<const uint8_t> file, bool record, std::array<PlayerPlace, 255>& players);

inline constexpr size_t kRouteMost = 1801;
struct Route { // the points of a way, all behind each other
    std::string region;
    std::vector<uint64_t> frames;
    std::vector<std::array<float, 13>> views;  // target 3, distance, pitch, yaw, fov, near, far, half height, aspect, shift 2
    std::vector<std::array<int32_t, 3>> sizes; // width, height, 1 if it is flat
};
// Without points if anything in the file is wrong.
Route readRoute(std::string_view file);

} // namespace nemi::fledge::files
