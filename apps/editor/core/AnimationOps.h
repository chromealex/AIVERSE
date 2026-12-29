#pragma once
#include "Workspace.h"
#include "engine/render/Model.h"

namespace nemi::editor {

std::unique_ptr<render::Model> loadAnimationModel(const Workspace& ws, const std::string& path);
// What the operations of apps/editor/fledge/animation_ops.fdg ask of models and of the animation of the engine.
std::optional<Json> animationAnswer(Workspace& ws, const std::string& what, const Json& with);

} // namespace nemi::editor
