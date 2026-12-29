// Operations of the editor that are written in Fledge (ops.fdg): what they are, and the step that one of them wants. The editor makes
// the step, see apps/editor/core/FledgeOps.h.
#pragma once
#include "engine/data/Json.h"
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct EditorOp {
    std::string name, about, schema;
    std::string needs; // of the open project, see Op in ops.fdg
};
std::vector<EditorOp> editorOps(std::string_view group);

// `around` is what the operation needs of the project, `file` the text of its file. Groups that are a part of a C++ class need neither.
// Throws std::runtime_error with what the operation says against its parameters.
Json editorStep(std::string_view group, std::string_view name, const Json& params, const Json& around = Json::object(), std::string_view file = {});

// A step of building_requests.fdg. By itself, for programs that make buildings and have no editor.
Json buildingStep(std::string_view name, const Json& params);
Json roomsStep(std::string_view name, const Json& params); // building_rooms.fdg

} // namespace nemi::fledge
