// The host side of the operations of water (apps/editor/fledge/water_ops.fdg, docs/water.md): the "waterNetwork" of the map. Every change of
// it goes into the cells ('~' under the water, '#' under cliffs, and into the layer of tiles if "tiles" names letters for them), and the
// shores that make themselves are made again.
#pragma once
#include "Workspace.h"
#include "engine/view/game/GameWater.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "water..." of those operations; nothing for other questions.
std::optional<Json> waterAnswer(Workspace& ws, const std::string& what, const Json& with);
}
