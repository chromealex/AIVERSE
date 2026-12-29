#pragma once
// Names and versions in what people and plugins write. The code is Fledge (names.fdg).
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

enum class NameKind : int32_t {
    Plugin,    // 2 to 63 small letters, digits and "-"
    Window,    // of a plugin: up to 32 small letters, digits, "-" and "_"
    Operation, // of a plugin: up to 64 small letters, digits and "_"
    Page,      // the .html file of a window, without a folder
    Screen     // of a game's UI: up to 48 letters, digits, "-" and "_"
};
bool isName(NameKind kind, std::string_view name);

// Is the version ("1.5.3") in the range ">=1.5.3", ">=1.0.0 <2.0.0", "1.5.3" (this one or newer) or "" (any)? What is no version
// throws std::runtime_error.
bool versionFits(std::string_view version, std::string_view range);
std::string pluginTitle(std::string_view id); // "hospital-sdk" gives "Hospital SDK"

// The one of `names` that was probably meant by a key with one wrong letter, or two in a long key; empty without one.
std::string meantName(const std::vector<std::string>& names, std::string_view key);
// The places of those of `words`, each only once in the list, that the text does not have as whole words.
std::vector<int32_t> missingWords(std::string_view text, const std::vector<std::string>& words);

std::string materialFileName(std::string_view material); // "content/materials/<name>.material.json"

} // namespace nemi::fledge
