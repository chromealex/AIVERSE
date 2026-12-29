// Keys of the texts in the data of a game. All of them are collected by string_table.sources (engine/fledge/string_table.fdg).
#pragma once
#include <string>

namespace nemi::game {

std::string mapStem(const std::string& mapFile); // "maps/a.b.json" is "a.b"

// Command cards and target prompts share a key, independent of ability and type IDs.
inline std::string scriptCommandLabelKey(const std::string& id) { return "scriptCommand." + id; }

} // namespace nemi::game
