// Operations of the editor that are written in Fledge (ops.fdg): what they are, and the step that one of them wants. The editor makes
// the step, see apps/editor/core/FledgeOps.h.
#pragma once
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct EditorOp {
    std::string name, about, schema;
    std::string needs; // of the open project, see Op in ops.fdg
};
std::vector<EditorOp> editorOps(std::string_view group);

// JSON texts and the text of the file that the operation needs; throws std::runtime_error with what the operation says against its parameters.
std::string editorOpStep(std::string_view group, std::string_view name, std::string_view params, std::string_view around, std::string_view file);

} // namespace nemi::fledge
