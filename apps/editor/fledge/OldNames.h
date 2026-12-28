#pragma once
// Old names in the files of a project. Only the names change, never what is around them. Written in Fledge (old_names.fdg).
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// Places in JSON with comments; npos: none. `at` of the value of a direct member, and what is behind an object or a text.
size_t jsonNext(std::string_view json, size_t at); // the next place that is not a space or a comment
size_t jsonTextEnd(std::string_view json, size_t at);
size_t jsonMember(std::string_view json, std::string_view name);
size_t jsonObjectEnd(std::string_view json, size_t at);

// Each changes the text and says how many names it changed.
int renameJsonKey(std::string& json, std::string_view from, std::string_view to); // a direct member; throws for two of them
int renameWord(std::string& text, std::string_view from, std::string_view to);
int renameEngineInCode(std::string& text);
// Targets that CMake commands link: from[i] becomes to[i]. One count for each name.
std::vector<int> renameTargets(std::string& cmake, std::span<const std::string_view> from, std::span<const std::string_view> to);

bool definesLuaFunction(std::string_view lua, std::string_view name);

} // namespace nemi::fledge
