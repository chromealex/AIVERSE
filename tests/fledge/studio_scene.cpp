// The Scene view of Studio: what the pointer meets (Picking.h), the handles of the selected object and the camera (Handles.h).
#include "apps/editor/fledge/FlatMarks.h"
#include "apps/editor/fledge/Handles.h"
#include "apps/editor/fledge/Picking.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <limits>

using namespace nemi;
using render::float2;
using render::float3;

namespace {
bool near(float a, float b, float by = 1e-3f) { return std::abs(a - b) <= by; }

constexpr float W = 1200, H = 800;

float2 spot(const render::Camera& camera, float3 at) {
    float2 out;
    NEMI_TEST_CHECK(camera.worldToScreen(at, W, H, out));
    return out;
}

void picking() {
    const float triangles[] = {-1, 0, -1, 1, 0, -1, 0, 0, 1, -1, 2, -1, 1, 2, -1, 0, 2, 1};
    const fledge::Ray down{0, 5, 0, 0, -1, 0};
    NEMI_TEST_CHECK(fledge::rayTriangles(down, triangles, 3, {}, 0, 1e-8f) == 3);
    const uint32_t lower[] = {0, 1, 2};
    NEMI_TEST_CHECK(fledge::rayTriangles(down, triangles, 3, lower, 0, 1e-8f) == 5);
    NEMI_TEST_CHECK(std::isinf(fledge::rayTriangles({9, 5, 0, 0, -1, 0}, triangles, 3, {}, 0, 1e-8f)));
    const fledge::PickBox boxes[] = {{0, 0, 0, 1, 1, 1, .7853982f}, {0, -4, 0, 9, 1, 9, 0}};
    NEMI_TEST_CHECK(fledge::rayBoxes(down, boxes).number == 0);
    const auto beside = fledge::rayBoxes({.9f, 5, .9f, 0, -1, 0}, boxes); // past the turned corner
    NEMI_TEST_CHECK(beside.number == 1 && beside.distance == 8);
    NEMI_TEST_CHECK(fledge::rayBoxes({std::numeric_limits<float>::quiet_NaN(), 0, 0, 0, 1, 0}, boxes).number == -1);
}

void dragging(bool flat) {
    render::Camera camera;
    camera.distance = 12;
    camera.yaw = .5f;
    camera.pitch = .6f;
    camera.ortho = flat;
    const fledge::HandleView view(camera, W, H);
    fledge::HandleSet handles{{}, {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, fledge::HandleTool::Move, 0};
    const fledge::HandleSteps free{1, 15, .1f, 0}, stepped{1, 15, .1f, 1};
    NEMI_TEST_CHECK(fledge::handleHit(view, handles, 5, 5) == -1);
    NEMI_TEST_CHECK(fledge::handleDragBegin(view, handles, 5, 5).axis == -1);

    const auto from = spot(camera, {1, 0, 0}), to = spot(camera, {2.4f, 0, 0});
    const auto start = fledge::handleDragBegin(view, handles, from.x, from.y);
    NEMI_TEST_CHECK(start.axis == 0);
    auto drag = fledge::handleDragged(view, start, to.x, to.y, free, {});
    NEMI_TEST_CHECK(near(drag.moveOffset.x, 1.4f) && drag.moveOffset.y == 0 && drag.moveOffset.z == 0);
    NEMI_TEST_CHECK(near(fledge::handlePreview(drag).transformPoint({1, 2, 3}).x, 2.4f));
    NEMI_TEST_CHECK(fledge::handleDragged(view, start, to.x, to.y, stepped, {}).value == 1);
    const float3 other[] = {{3, 1, 2}};
    const auto there = spot(camera, other[0]);
    NEMI_TEST_CHECK(fledge::handleDragged(view, start, there.x + 5, there.y, free, other).moveOffset.y == 1);
    // more to draw with the reading
    const auto idle = fledge::handleDrawing(view, handles, fledge::HandleDrag(), 15);
    NEMI_TEST_CHECK(fledge::handleDrawing(view, handles, drag, 15).size() > idle.size());

    handles.tool = fledge::HandleTool::Rotate;
    const auto ring = [&](float angle) {
        const float r = start.worldLength;
        return spot(camera, {r * std::cos(angle), 0, -r * std::sin(angle)});
    };
    const auto press = ring(-1.2f), release = ring(-.7f);
    drag = fledge::handleDragBegin(view, handles, press.x, press.y);
    NEMI_TEST_CHECK(drag.axis == 1);
    drag = fledge::handleDragged(view, drag, release.x, release.y, stepped, {});
    NEMI_TEST_CHECK(drag.value > 0 && near(std::remainder(drag.value, 15.f), 0));
    NEMI_TEST_CHECK(!fledge::handleDrawing(view, handles, drag, 15).empty());

    handles.tool = fledge::HandleTool::Scale;
    const auto middle = spot(camera, {});
    drag = fledge::handleDragBegin(view, handles, middle.x, middle.y);
    NEMI_TEST_CHECK(drag.axis == 3);
    drag = fledge::handleDragged(view, drag, middle.x + drag.lengthPx, middle.y, free, {});
    NEMI_TEST_CHECK(near(drag.value, 2) && near(fledge::handlePreview(drag).transformPoint({1, 2, 3}).y, 4));
}

void corner() {
    // looks along -z: the arm of x points to the right
    const float r = std::min(W, H) * .065f, x = W - r * 1.75f, y = r * 1.75f;
    NEMI_TEST_CHECK(fledge::cornerAxesHit(W, H, 0, 0, x, y) == 6);
    NEMI_TEST_CHECK(fledge::cornerAxesHit(W, H, 0, 0, x + r, y) == 0);
    NEMI_TEST_CHECK(fledge::cornerAxesHit(W, H, 0, 0, x, y - r) == 2);
    NEMI_TEST_CHECK(fledge::cornerAxesHit(W, H, 0, 0, 10, 10) == -1);
    NEMI_TEST_CHECK(!fledge::cornerAxesDrawing(W, H, .3f, .4f, true).empty());
}

void camera() {
    render::Camera at;
    const auto put = [&](const fledge::OrbitView& v) {
        at.target = v.target;
        at.distance = v.distance;
        at.yaw = v.yaw;
        at.pitch = v.pitch;
    };
    const fledge::OrbitView view{{1, 2, 3}, 10, .4f, .5f};
    put(view);
    const auto eye = at.eye();
    put(fledge::looked(view, eye, 30, -20));
    NEMI_TEST_CHECK(near(at.eye().x, eye.x) && near(at.eye().y, eye.y) && near(at.eye().z, eye.z) && at.yaw != view.yaw);
    NEMI_TEST_CHECK(fledge::orbited(view, 0, 1e6f).pitch == 1.52f);
    NEMI_TEST_CHECK(fledge::zoomed(view, 3, 2, 100, true).distance < 10 && fledge::zoomed(view, 1000, 2, 100, false).distance == 2);
    NEMI_TEST_CHECK(fledge::zoomed(view, 1000, 2, 100, true).target.y < 2); // goes on ahead, down
    const auto there = fledge::nearestTurn(view, {{3, 2, 3}, 20, .4f + 6.2831855f * 3 - .1f, 0});
    NEMI_TEST_CHECK(near(there.yaw, .3f));
    const auto half = fledge::glided(view, there, fledge::kGlideSeconds / 2), end = fledge::glided(view, there, 9);
    NEMI_TEST_CHECK(near(half.target.x, 2) && near(half.distance, 15) && end.target.x == 3 && end.distance == 20);
    NEMI_TEST_CHECK(fledge::panned(view, 0, 5).target.y > 2 && near(fledge::walked(view, 0, 1, 0).target.y, 2.45f));
}
void pulls() {
    render::Camera camera;
    camera.distance = 50;
    const fledge::HandleView view{camera, W, H};
    const fledge::Pull places[] = {{{0, 0, 0}, 5}, {{10, 0, 0}, 3}};
    const auto middle = spot(camera, places[1].at);
    auto drag = fledge::pullDragBegin(view, places, false, middle.x + 3, middle.y);
    NEMI_TEST_CHECK(drag.number == 1);
    drag = fledge::pullDragged(view, drag, middle.x + 60, middle.y, true);
    NEMI_TEST_CHECK(drag.good && drag.now.radius == 3 && drag.now.at.x == std::round(drag.now.at.x) && drag.now.at.x != 10);
    NEMI_TEST_CHECK(fledge::pullDragBegin(view, places, true, middle.x, middle.y).number == -1); // the size is at the ring
    NEMI_TEST_CHECK(fledge::pullDrawing(view, places, false, 1).size() == 2 * (32 + 2) * 2);
}

void others() {
    const auto lines = fledge::peerLines({0, 0, 10}, {0, 0, 0});
    NEMI_TEST_CHECK(lines.size() == 11 && lines[0].from.z == 10 && near(lines[0].to.x, .6f) && near(lines[0].to.z, 9.04f));
    NEMI_TEST_CHECK(lines[8].faint && lines[8].to.z == 0 && fledge::peerLines({1, 1, 1}, {1, 1, 1}).empty());
    render::Camera camera;
    camera.distance = 10;
    camera.yaw = camera.pitch = 0;
    const auto clip = camera.proj(1, false) * camera.view();
    NEMI_TEST_CHECK(!fledge::boxBeside(clip, {0, 0, 0}, {1, 1, 1}, .04f, 10));
    NEMI_TEST_CHECK(fledge::boxBeside(clip, {60, 0, 0}, {1, 1, 1}, .04f, 10) && !fledge::boxBeside(clip, {60, 0, 0}, {60, 1, 1}, .04f, 10));
}

void behindPlanet() {
    // an octahedron: its faces are 1/sqrt(3) from the middle
    const float at[] = {1, 0, 0, -1, 0, 0, 0, 1, 0, 0, -1, 0, 0, 0, 1, 0, 0, -1};
    const uint32_t order[] = {0, 2, 4, 2, 1, 4, 1, 3, 4, 3, 0, 4, 2, 0, 5, 1, 2, 5, 3, 1, 5, 0, 3, 5};
    const float inner = fledge::shellInside(at, 3, order);
    NEMI_TEST_CHECK(near(inner, .57735f * .995f - .01f));
    const uint32_t broken[] = {0, 2, 6};
    NEMI_TEST_CHECK(fledge::shellInside(at, 3, broken) == 0 && fledge::shellInside(at, 3, {}) == 0);
    for (const bool flat : {false, true}) {
        NEMI_TEST_CHECK(fledge::shellHides({0, 0, 5}, {0, 0, -1}, flat, {0, 0, -3}, .1f, inner));
        NEMI_TEST_CHECK(!fledge::shellHides({0, 0, 5}, {0, 0, -1}, flat, {0, 0, 3}, .1f, inner));
        NEMI_TEST_CHECK(!fledge::shellHides({0, 0, 5}, {0, 0, -1}, flat, {2, 0, -3}, .1f, inner));
    }
}

void marks() {
    render::Camera camera;
    camera.target = {};
    camera.distance = 20;
    const fledge::HandleView view(camera, 800, 600);
    using enum fledge::MarkKind;
    const fledge::FlatMark all[] = {{{0, 0, 0}, {2, 0, 0}, 2, 0, 1, Line}, {{0, 0, 0}, {}, 2, 7, 2, Ring}, {{0, 0, 0}, {2, 0, 0}, 2, 0, 3, Arrow},
                                    {{0, 0, 0}, {}, 2, 4, 4, Cross}, {{5, 5, 0}, {50, 5, 0}, 4, 0, 5, Stroke}};
    const auto drawn = fledge::markDrawing(view, all);
    NEMI_TEST_CHECK(drawn.size() == 2 + 32 + 3 + 4 + 2);
    NEMI_TEST_CHECK(drawn.back().color == 5 && near(drawn.back().ax, 5) && near(drawn.back().ay, 7));
    const auto ground = fledge::brushDrawing(view, {{0, 0, 0}, 3, 0, 0}), ball = fledge::brushDrawing(view, {{0, 0, 0}, 3, 1, 1});
    NEMI_TEST_CHECK(!ground.empty() && ball.size() > 2 * ground.size());
    float3 corners[8];
    for (int i = 0; i < 8; ++i) corners[i] = {float(i & 1), float(i >> 1 & 1), float(i >> 2)};
    NEMI_TEST_CHECK(fledge::boxDrawing(view, corners).size() == 24);
    NEMI_TEST_CHECK(fledge::marqueeDrawing(800, 600, .5f, .5f, .1f, .2f).size() == 10);
    const float lamp[] = {1, 2, 3, 50};
    const auto lines = fledge::lightLines(lamp);
    NEMI_TEST_CHECK(lines.size() == 3 && lines[0].a.x == -1 && lines[0].b.x == 3);
    const fledge::NatureArrow still[] = {{{0, 0, 0}, 0, 0, .5f, 1}};
    NEMI_TEST_CHECK(fledge::natureLines(still).size() == 8);
    NEMI_TEST_CHECK(fledge::borderColor('a', true) == 0xffffd77d && near(fledge::flashAt(1).lift, .35f));
}
} // namespace

int main() {
    marks();
    pulls();
    behindPlanet();
    others();
    picking();
    dragging(false);
    dragging(true);
    corner();
    camera();
    std::puts("studio scene: passed");
}
