#include "PreviewView.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

PreviewAct previewPress(const PreviewHand& before, const PreviewPress& press) {
    const BriefEditorMemory memory;
    return std::bit_cast<PreviewAct>(nemi_editor_fdg_preview_press(value(before), value(press)));
}

PreviewView previewMoved(const PreviewView& view, const PreviewWay& way) {
    const BriefEditorMemory memory;
    return std::bit_cast<PreviewView>(nemi_editor_fdg_preview_go(value(view), value(way)));
}
} // namespace nemi::fledge
