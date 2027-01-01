// The reader of the settings of the mechanics (gameplay_settings.fdg, gameplay_spec.fdg), for engine/gameplay/Configuration.h.
#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {
// `row` gets every setting in the order of the table; the answer is what is wrong with the document.
std::vector<std::string> readGameplaySettings(const std::string& json, std::span<std::int64_t> row);
}
