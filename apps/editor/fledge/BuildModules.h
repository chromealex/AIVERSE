#pragma once
// Which optional parts of the engine tools/nemibuild puts into a game: what its data needs, what packaging.engineModules of game.json
// asks for, and the options of CMake. Written in Fledge (build_modules.fdg). A set of parts has a bit for each.
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

inline constexpr int32_t kUserScripts = 512, kActorSystems = 2048, kVoxelSystems = 4096;
inline constexpr int32_t kUnknownModules = 0xdfe0; // needed as far as nothing else is proven

// JSON texts, comments may be there. A text that cannot be read needs kUnknownModules.
int32_t modulesOfRules(std::string_view rules);
int32_t modulesOfMap(std::string_view map);
bool namesFx(std::string_view document); // it has an "fx" that is not empty

enum class ModuleList : int32_t { All, Given, Automatic };
// A list that makes no sense throws std::runtime_error.
ModuleList modulesAsked(const std::string& game, const std::string& target);

struct ShownModules { // by the files of the game; 1 or 0
    int32_t parts = 0;
    int32_t fx = 0, fbx = 0, legacy = 0, obj = 0, blp = 0;
    int32_t fxFiles = 0; // the folder fx has something that the engine loads
};
struct ModuleOptions {
    std::string flags;
    std::vector<std::string> notes; // for the log
};
// std::runtime_error: the list leaves out what the game uses.
ModuleOptions moduleOptions(const std::string& game, const std::string& target, const ShownModules& shown);
ModuleOptions sceneModuleOptions(); // of a client without rules

} // namespace nemi::fledge
