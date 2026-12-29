// Overlays (rules.json / game.json "overlays", see engine/view/game/GameOverlayData.h) for agents and Studio. The operations are in
// apps/editor/fledge/overlay_ops.fdg; overlay_placement_preview reads the cells of the open map here, overlay_preview needs a live
// editor: HTML Studio registers its panel handler in StudioOverlayPlan.h.
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
void registerOverlayOps(Workspace& ws);
// "overlay.templates"; with [rules list, game list] "overlay.known" and "overlay.check", which throws at the first mistake; "overlay.join"
// with [list, more].
std::optional<Json> overlayAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
