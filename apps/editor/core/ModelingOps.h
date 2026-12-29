#pragma once
#include "Workspace.h"
#include <optional>
namespace nemi::editor {
void registerPhotoFoliageOps(Workspace& ws);
void registerModelingOps(Workspace &ws);
// What apps/editor/fledge/modeling_ops.fdg asks for: "model.state" with a name gives the file, "model.make" a changed document, "model.look"
// what is seen in one, and so on.
std::optional<Json> modelAnswer(const Workspace &ws, const std::string &what, const Json &with);
void registerModelingGeneratorOps(Workspace &ws);   // ModelingGeneratorOps.cpp (generators, seeded variants)
}
