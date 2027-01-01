// Modeling library: sculpt brushes on model documents (docs/modeling.md, "Sculpting").
// The brush math is Sculpt.h (CPU reference) with its GPU twin GpuSculpt.h (catalog modeling.sculpt, Tolerance), the "sculpt"
// modifier is in engine/fledge/mesh_change.fdg. Strokes that are drawn on
// the preview are in Viewport.cpp.
#include "FledgeMesh.h"
#include <nemilib/modeling/SculptDocument.h>

namespace nemi::modeling {
SculptStroke sculptStroke(const Json &j) {
    const Asked asked(j);
    const fledge::detail::ThreadMemory memory;
    fledge::BrushStroke s{};
    fl_arr_BrushPoint points{};
    need(nemi_fdg_brush_asked(asked.texts(), asked.rows(), one(s), &points));
    return {SculptBrush(s.brush), s.sign, s.radius, s.strength, s.spacing, s.symmetry, fledge::detail::copiedAs<SculptPoint>(points)};
}

Json sculptStrokeJson(const SculptStroke &s) {
    const fledge::detail::ThreadMemory memory;
    static_assert(sizeof(SculptPoint) == sizeof(BrushPoint));
    const fl_str out = nemi_fdg_modeling_stroke({.brush = int32_t(s.brush), .way = s.sign, .radius = s.radius, .strength = s.strength, .spacing = s.spacing, .mirrors = int32_t(s.symmetry)}, all(s.points));
    return Json::parse(fledge::detail::text(out));
}

Json sculptDocument(const Json &document, const std::string &node, const Json &stroke) { return done("sculpt", {document, word(node), stroke}); }

} // namespace nemi::modeling
