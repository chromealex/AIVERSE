// Particle effect operations of the editor core (MCP agents, shared with Studio): fx_list, fx_get, fx_set, fx_delete, fx_templates,
// fx_import_unity, fx_bind. They are in apps/editor/fledge/fx_ops.fdg; FxOps.cpp is their host. Effects are fx/<name>.json of a game
// (format: engine/fx/FxEffect.h), event bindings fx/fx.json (engine/fx/GameFx.h). Every write is loaded with the engine's own loader first
// and noted as Change::Fx, so the editor reloads its effects. fx_preview is served by the linked HTML5 Studio (StudioHost.cpp).
#pragma once
#include <optional>
#include <string>
#include "Workspace.h"

namespace nemi::editor {

void registerFxOps(Workspace& ws);

// The answer to what an operation of fx_ops.fdg asks; nothing for other questions.
std::optional<Json> fxAnswer(const Workspace& ws, const std::string& what, const Json& with);

// The same for fx_library_ops.fdg (SpectraFileOps.cpp).
std::optional<Json> fxFileAnswer(const Workspace& ws, const std::string& what, const Json& with);

bool validFxName(const std::string& n);   // a-z, 0-9, _ (1..48)

} // namespace nemi::editor
