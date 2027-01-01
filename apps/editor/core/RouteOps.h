// Authored routes and the multiscreen block in the editor (docs/game-format.md § Routes): the map's "routes" and
// "screen" live in MapDoc `extra`. MCP ops route_list, route_set, route_delete, route_generate, screen_set; the
// Scene view draws the route lines (routePreviewLines) with the exact geometry the simulation walks.
#pragma once
#include <array>
#include <optional>
#include <vector>
#include "Workspace.h"

namespace nemi::editor {

// The answer to a question "route..." of the operations in apps/editor/fledge/route_ops.fdg; nothing for other questions.
std::optional<Json> routeAnswer(const Workspace& ws, const std::string& what, const Json& with);
Json mapEntities(const Workspace& ws); // for those operations: id, x, z and whether it is a garrison

struct RoutePreviewLine { int route = 0, line = 0; std::vector<std::array<float, 2>> pts; };
// Lines of every valid route of the open map (routes with bad data are skipped).
std::vector<RoutePreviewLine> routePreviewLines(const game::Rules& rules, const MapDoc& doc);

} // namespace nemi::editor
