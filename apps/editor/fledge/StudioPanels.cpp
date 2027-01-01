#include "StudioPanels.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<std::string> studioPanelOps(std::string_view panel) {
    const EditorMemory memory;
    return texts(nemi_editor_fdg_panel_ops(given(panel)));
}

bool studioPanelMayRun(std::string_view op) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_panel_op_allowed(given(op));
}

bool studioPanelOnlyReads(std::string_view op) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_panel_op_reads(given(op));
}

bool studioRequestChanges(std::string_view method) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_request_changes(given(method));
}

int studioPreviewKey(std::string_view code) {
    const BriefEditorMemory memory;
    return int(nemi_editor_fdg_preview_key(given(code)));
}

std::string studioOpLabel(std::string_view op) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_panel_op_label(given(op)));
}

std::vector<std::string> quotedFiles(std::string_view text) {
    const EditorMemory memory;
    return texts(nemi_editor_fdg_quoted_files(given(text)));
}

} // namespace nemi::fledge
