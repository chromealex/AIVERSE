#pragma once
// What a map says about World Processes: components of an object with their fields, bounds, usual values and links to other objects.
// The code is Fledge (engine/fledge/process_forms.fdg).
#include "engine/data/Json.h"
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace nemi::fledge {

enum class ProcessGroup : int32_t { None, Alone, Linked, Extended, ExtendedLinks };

ProcessGroup processGroup(std::string_view component);
Json processDefaults(std::string_view component); // null for an unknown one
std::string processTarget(std::string_view component, std::string_view field); // the component that a link wants, "Entity" for any, "" for no link
std::optional<std::pair<int64_t, int64_t>> processBounds(std::string_view component, std::string_view field); // of a whole number
bool processValue(std::string_view component, std::string_view field, const Json& value);
std::string processWrong(std::string_view component, const Json& document); // "" if nothing is
// Changes one field; `document` stays as it was when that is wrong. Gives what is wrong.
std::string processEdit(std::string_view component, std::string_view field, const Json& value, Json& document);

} // namespace nemi::fledge
