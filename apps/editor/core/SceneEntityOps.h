#pragma once
#include "Workspace.h"
#include "apps/editor/DocumentEntityIdentity.h"
#include "apps/editor/EditorSceneNodes.h"

namespace nemi::editor {

// The object of the open map with this identity; throws for another one.
DocumentEntityRef resolveSceneEntity(const Workspace& ws, const Json& params);
// What the operations of apps/editor/fledge/scene_ops.fdg ask of the open map and the renderer.
std::optional<Json> sceneAnswer(const Workspace& ws, const std::string& what, const Json& with);

} // namespace nemi::editor
