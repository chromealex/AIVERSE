#include "engine/markup/MarkupSession.h"
#include <cstdlib>
#include <limits>
#include <iostream>

using namespace aiverse::markup;
static void check(bool result) {
    if (!result) { std::cerr << "MARKUP invariant failed\n"; std::abort(); }
}
int main() {
    const FrameKey a{1, 42, 1920, 1080}, b{2, 42, 1920, 1080};
    const auto p = imagePoint({100, 50, 800, 450}, 500, 275);
    check(p && *p == Point{.5f, .5f});
    check(!imagePoint({100, 50, 800, 450}, 99, 275));
    check(!imagePoint({0, 0, 0, 450}, 0, 0));
    const float nan = std::numeric_limits<float>::quiet_NaN();
    check(!validPoint({nan, .5f}));

    Session s;
    check(!s.beginFrame({}));
    check(s.beginFrame(a));
    check(!s.beginStroke(b, Tool::Pen, {0, 0}));
    check(!s.beginStroke(a, static_cast<Tool>(255), {0, 0}));
    check(!s.beginStroke(a, Tool::Pen, {nan, 0}));
    check(s.beginStroke(a, Tool::Ellipse, {.2f, .2f}));
    check(s.appendPoint(a, {.3f, .3f}));
    check(s.appendPoint(a, {.8f, .7f}));
    check(!s.snapshot(a));
    check(s.finishStroke(a));
    check(s.strokes().size() == 1 && s.strokes()[0].points.size() == 2);
    const auto box = bounds(s.strokes()[0]);
    check(box && box->right == .8f && box->bottom == .7f);
    check(s.setComment(a, "  "));
    check(!s.snapshot(a));
    check(s.setComment(a, "Fix shoreline"));
    check(!s.setComment(a, std::string(Session::MaxCommentBytes + 1, 'x')));
    auto packet = s.snapshot(a);
    check(packet && packet->comment == "Fix shoreline");
    check(s.beginFrame(a) && s.strokes().size() == 1);
    check(s.undo(a) && !s.snapshot(a));
    check(packet->strokes.size() == 1);
    check(s.beginStroke(a, Tool::Pen, {0, 0}));
    check(!s.finishStroke(a));
    check(s.beginStroke(a, Tool::Arrow, {0, 0}));
    check(s.cancelStroke(a));
    check(s.beginStroke(a, Tool::Pen, {0, 0}));
    for (std::size_t i = 1; i < Session::MaxPoints; ++i)
        check(s.appendPoint(a, {float(i) / float(Session::MaxPoints), .5f}));
    check(!s.appendPoint(a, {1, 1}));
    check(s.finishStroke(a));
    for (std::size_t i = 1; i < Session::MaxStrokes; ++i) {
        check(s.beginStroke(a, Tool::Rectangle, {0, 0}));
        check(s.appendPoint(a, {1, 1}));
        check(s.finishStroke(a));
    }
    check(!s.beginStroke(a, Tool::Pen, {0, 0}));
    check(s.beginFrame(b));
    check(s.strokes().empty() && s.comment().empty() && !s.matches(a));
    check(!s.snapshot(a));
    s.invalidate();
    check(!s.matches(b));
    std::cout << "MARKUP session checks passed\n";
}
