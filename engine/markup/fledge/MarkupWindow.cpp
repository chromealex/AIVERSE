// The C++ side of engine/markup/MarkupWindow.h. The code is in engine/fledge/markup_paint.fdg, markup_window.fdg and markup_guide.fdg.
#include "engine/fledge/Call.h"
#include "engine/markup/MarkupWindow.h"

namespace nemi::markup {
using namespace nemi::fledge::detail;

namespace {
std::vector<PaintPiece> pieces(const fl_arr_PaintPiece& list) {
    std::vector<PaintPiece> out;
    out.reserve(size_t(list.len));
    for(int64_t i = 0; i < list.len; ++i) {
        const auto& p = list.ptr[i];
        out.push_back({p.what, p.colour, {p.ax, p.ay}, {p.bx, p.by}, {p.cx, p.cy}, {p.dx, p.dy}, p.wide, p.soft, p.sides});
    }
    return out;
}
std::array<double, 4> numbers(const ViewRect& r) { return {r.x, r.y, r.width, r.height}; }
} // namespace

std::vector<PaintPiece> paintMark(const Stroke& s, const ViewRect& on, float letter, int number) {
    static_assert(sizeof(Point) == 2 * sizeof(float));
    const ThreadMemory memory;
    return pieces(nemi_fdg_mark_paint(int(s.tool), items(std::span(s.points.empty() ? nullptr : &s.points[0].x, s.points.size() * 2)), float(on.x), float(on.y),
                                      float(on.width), float(on.height), letter, number));
}

std::vector<PaintPiece> paintOpener(const ViewRect& on) {
    const ThreadMemory memory;
    return pieces(nemi_fdg_mark_paint_opener(float(on.x), float(on.y), float(on.width), float(on.height)));
}

std::vector<PaintPiece> paintIcon(Icon icon, bool on, bool under, Point lo, Point hi, float side) {
    const ThreadMemory memory;
    return pieces(nemi_fdg_mark_paint_icon(int(icon), on, under, lo.x, lo.y, hi.x, hi.y, side));
}

std::vector<PaintPiece> paintFold(Point at, float size, bool open, uint32_t colour) {
    const ThreadMemory memory;
    return pieces(nemi_fdg_mark_paint_fold(at.x, at.y, size, open, colour));
}

ViewRect nearShown(const NearView& v, const ViewRect& fit) noexcept {
    const auto f = numbers(fit);
    std::array<double, 4> out{};
    const SmallMemory memory;
    nemi_fdg_mark_shown(items(std::span(v)), items(std::span(f)), items(std::span(out)));
    return {out[0], out[1], out[2], out[3]};
}

void nearer(NearView& v, const ViewRect& fit, float times, double x, double y) noexcept {
    const auto f = numbers(fit);
    const SmallMemory memory;
    nemi_fdg_mark_nearer(items(std::span(v)), items(std::span(f)), times, x, y);
}

void pullView(NearView& v, const ViewRect& fit, double dx, double dy) noexcept {
    const auto f = numbers(fit);
    const SmallMemory memory;
    nemi_fdg_mark_pull(items(std::span(v)), items(std::span(f)), dx, dy);
}

WindowLayout windowLayout(const WindowRoom& r) {
    MarkupRoom room{};
    room.wide = r.wide;
    room.high = r.high;
    room.left = r.left;
    room.top = r.top;
    room.right = r.right;
    room.bottom = r.bottom;
    room.keys = r.keys;
    room.letter = r.letter;
    room.line = r.line;
    room.gap_x = r.gapX;
    room.gap_y = r.gapY;
    room.picture_x = r.pictureX;
    room.picture_y = r.pictureY;
    room.touch = r.touch;
    const auto l = nemi_fdg_mark_layout(room);
    WindowLayout out{};
    out.portrait = l.portrait;
    out.narrow = l.narrow;
    out.rail = l.rail;
    out.compact = l.compact;
    out.gap = l.gap;
    out.over = l.over;
    out.side = l.side;
    out.bar = l.bar;
    out.composer = l.composer;
    out.notes = l.notes;
    out.fitX = l.fit_x;
    out.fitY = l.fit_y;
    out.fitWide = l.fit_wide;
    out.fitHigh = l.fit_high;
    out.composerEnd = l.composer_end;
    out.toolsEnd = l.tools_end;
    out.composerWide = l.composer_wide;
    out.button = l.button;
    out.panelTop = l.panel_top;
    out.panelWide = l.panel_wide;
    out.panelHigh = l.panel_high;
    return out;
}

ViewRect openerPlace(float wide, float high, float top, float right, float bottom) noexcept {
    std::array<double, 4> out{};
    const SmallMemory memory;
    nemi_fdg_mark_opener(wide, high, top, right, bottom, items(std::span(out)));
    return {out[0], out[1], out[2], out[3]};
}

std::vector<std::pair<std::string, bool>> evidenceLines(const std::array<Known, 7>& known) {
    std::array<int32_t, 7> n{};
    for(size_t i = 0; i < n.size(); ++i) n[i] = int32_t(known[i]);
    std::vector<std::pair<std::string, bool>> out;
    const ThreadMemory memory;
    const auto lines = nemi_fdg_mark_evidence(items(std::span(n)));
    for(const auto& s : texts(lines)) out.emplace_back(s.substr(1), s[0] == '+');
    return out;
}

std::vector<std::string> bridgeEditLines(const std::string& state) {
    const ThreadMemory memory;
    return texts(nemi_fdg_mark_bridge_edit(given(state)));
}

std::string guideToLooks() {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_guide(false));
}
std::string guideToThings() {
    const ThreadMemory memory;
    return text(nemi_fdg_mark_guide(true));
}

} // namespace nemi::markup
