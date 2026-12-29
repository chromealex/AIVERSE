#include "FlatMarks.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

std::vector<FlatTriangle> markDrawing(const HandleView& view, std::span<const FlatMark> marks) {
    if (marks.empty()) return {};
    const EditorMemory memory;
    return copiedAs<FlatTriangle>(nemi_editor_fdg_marks_draw(items(std::span(view.m)), value(view.eye), items(marks)));
}

std::vector<FlatTriangle> boxDrawing(const HandleView& view, std::span<const render::float3, 8> corners) {
    const EditorMemory memory;
    const std::span<const float> places(reinterpret_cast<const float*>(corners.data()), 24);
    return copiedAs<FlatTriangle>(nemi_editor_fdg_box_draw(items(std::span(view.m)), value(view.eye), items(places)));
}

std::vector<FlatTriangle> brushDrawing(const HandleView& view, const BrushRing& brush) {
    const EditorMemory memory;
    return copiedAs<FlatTriangle>(nemi_editor_fdg_brush_draw(items(std::span(view.m)), value(view.eye), value(brush)));
}

std::vector<FlatTriangle> marqueeDrawing(float w, float h, float ax, float ay, float bx, float by) {
    const EditorMemory memory;
    return copiedAs<FlatTriangle>(nemi_editor_fdg_marquee_draw(w, h, ax, ay, bx, by));
}

std::vector<SceneLine> lightLines(std::span<const float> lights) {
    const EditorMemory memory;
    return copiedAs<SceneLine>(nemi_editor_fdg_light_lines(items(lights)));
}

std::vector<SceneLine> natureLines(std::span<const NatureArrow> arrows) {
    const EditorMemory memory;
    return copiedAs<SceneLine>(nemi_editor_fdg_nature_lines(items(arrows)));
}

MapFlash flashAt(float left) {
    const BriefEditorMemory memory;
    return std::bit_cast<MapFlash>(nemi_editor_fdg_flash(left));
}

uint32_t fieldColor(int kind, int amount) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_field_color(kind, amount);
}

uint32_t borderColor(unsigned char letter, bool picked) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_border_color(letter, picked);
}
} // namespace nemi::fledge
