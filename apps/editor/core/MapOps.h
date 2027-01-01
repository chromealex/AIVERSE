// The open map for the operations in apps/editor/fledge/map_ops.fdg and object_ops.fdg.
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "map..." of those operations; nothing for other questions.
std::optional<Json> mapAnswer(Workspace& ws, const std::string& what, const Json& with);
Json mapNeed(const Workspace& ws, const std::string& name); // what an operation needs as "map.NAME"; a block of the map for other names
void changeThings(MapDoc& map, const Json& things);         // without a step to undo
void changeMapPart(MapDoc& map, const std::string& name, const Json& value); // the same; null takes a block away
}
