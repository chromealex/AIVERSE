#pragma once
// The window of MARKUP over a stopped game, without the library that draws it: what is drawn, where things are, what is said. In Fledge:
// markup_paint.fdg, markup_window.fdg, markup_guide.fdg.
#include "MarkupSession.h"
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::markup {

// One piece of a drawing. `a`..`d` are points of the screen, `colour` has red in its lowest byte.
struct PaintPiece {
    enum What : int32_t { Line, Box, Four, Three, Round, Arc, Number };
    int32_t what;
    uint32_t colour;
    Point a, b, c, d;
    float wide;     // of the line, 0: filled
    float soft;     // radius of the corners
    int32_t sides;  // of a round piece; for Number the number itself
};
// A mark over the picture at `on`; `letter` is the size of a letter, `number` 0 for none.
std::vector<PaintPiece> paintMark(const Stroke& s, const ViewRect& on, float letter, int number);
std::vector<PaintPiece> paintOpener(const ViewRect& on);
enum class Icon { Pen, Box, Oval, Arrow, Redact, Undo, Clip, Refresh, Camera };
std::vector<PaintPiece> paintIcon(Icon icon, bool on, bool under, Point lo, Point hi, float side);
std::vector<PaintPiece> paintFold(Point at, float size, bool open, uint32_t colour);

// How near the stopped picture is drawn: how near, and its point in the middle of the frame.
using NearView = std::array<float, 3>;
ViewRect nearShown(const NearView& v, const ViewRect& fit) noexcept;
void nearer(NearView& v, const ViewRect& fit, float times, double x, double y) noexcept;
void pullView(NearView& v, const ViewRect& fit, double dx, double dy) noexcept;

// What the window has: the screen, the edges a phone keeps for itself, the keyboard on it, a letter and the lines and gaps made of it.
struct WindowRoom {
    float wide, high, left, top, right, bottom, keys, letter, line, gapX, gapY;
    int32_t pictureX, pictureY;
    bool touch;
};
struct WindowLayout {
    bool portrait, narrow, rail, compact;  // rail: a phone on its side has its tools at the right edge
    float gap, over, side, bar, composer, notes;
    float fitX, fitY, fitWide, fitHigh;
    float composerEnd, toolsEnd, composerWide, button;
    float panelTop, panelWide, panelHigh;
};
WindowLayout windowLayout(const WindowRoom& room);
ViewRect openerPlace(float wide, float high, float top, float right, float bottom) noexcept;

// What is known of a frame: a line and whether there is something. `known`: scene, owners of pixels, reactive mask, effects, boxes of the interface
// (Waits: the whole frame), its mask, times.
enum class Known : int32_t { No, Waits, Yes };
std::vector<std::pair<std::string, bool>> evidenceLines(const std::array<Known, 7>& known);

// Lines about what the bridge knows of an edit, from its JSON.
std::vector<std::string> bridgeEditLines(const std::string& state);

// The changes a running game takes, told to an agent below a marked frame: of looks, and of single things.
std::string guideToLooks();
std::string guideToThings();

} // namespace nemi::markup
