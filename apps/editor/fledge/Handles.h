#pragma once
// The handles that move, turn and scale the selected object of the Scene view, the axes in its corner and the ways of its camera.
// Everything in pixels of the picture. Written in Fledge (handles.fdg).
#include "engine/render/Math3D.h"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

enum class HandleTool : int32_t { View, Move, Rotate, Scale };

// What the handles need of a camera and of the size of its picture.
struct HandleEye {
    render::float3 at, ahead;
    float w, h, half, slope;
    int32_t flat;
};
struct HandleView {
    std::array<float, 32> m;
    HandleEye eye;
    HandleView(const render::Camera& camera, float w, float h);
};

struct HandleSet {
    render::float3 pivot, axes[3];
    HandleTool tool;
    int32_t upright; // turns around the second axis only
};

// Axes 0..2: one axis; 3: all of them; 4..6: the two others.
struct HandleDrag {
    render::float3 pivot{}, dir{}, axes[3]{}, planeNormal{}, startHit{}, startVec{};
    render::float3 moveOffset{};
    float startT = 0, startX = 0, lengthPx = 1, worldLength = 1, lastAngle = 0, accumulated = 0, screenX = 0, screenY = 0;
    float value = 0; // metres, degrees or a factor
    int32_t axis = -1; // -1: no drag
    HandleTool tool = HandleTool::Move;
    int32_t facing = 0, snapping = 0;
};
struct HandleSteps {
    float move, turn, scale;
    int32_t on;
};
struct FlatTriangle {
    float ax, ay, bx, by, cx, cy;
    uint32_t color;
};

int handleHit(const HandleView& view, const HandleSet& handles, float x, float y); // the axis or -1
HandleDrag handleDragBegin(const HandleView& view, const HandleSet& handles, float x, float y);
// `pivots` of other objects that a move can jump to.
HandleDrag handleDragged(const HandleView& view, const HandleDrag& drag, float x, float y, const HandleSteps& steps,
                         std::span<const render::float3> pivots);
render::mat4 handlePreview(const HandleDrag& drag); // comes before the matrix of the object
std::vector<FlatTriangle> handleDrawing(const HandleView& view, const HandleSet& handles, const HandleDrag& drag, float turnStep);

// A place of a planet that pulls: a ring for how far, and a cross to move it or, with `sizes`, to change the radius.
struct Pull {
    render::float3 at;
    float radius;
};
struct PullDrag {
    Pull from, now;
    render::float3 normal, start;
    int32_t number = -1; // of the place, -1: no drag
    int32_t sizes = 0, good = 0;
};
PullDrag pullDragBegin(const HandleView& view, std::span<const Pull> places, bool sizes, float x, float y);
PullDrag pullDragged(const HandleView& view, const PullDrag& drag, float x, float y, bool snap);
std::vector<FlatTriangle> pullDrawing(const HandleView& view, std::span<const Pull> places, bool sizes, int hot); // hot: -1 or the dragged one

int cornerAxesHit(float w, float h, float yaw, float pitch, float x, float y); // plus and minus of each axis, 6: the middle, -1: none
std::vector<FlatTriangle> cornerAxesDrawing(float w, float h, float yaw, float pitch, bool flat);

// A camera around a target.
struct OrbitView {
    render::float3 target;
    float distance, yaw, pitch;
};
OrbitView orbited(const OrbitView& view, float dx, float dy);
OrbitView looked(const OrbitView& view, render::float3 eye, float dx, float dy); // the eye stays
OrbitView zoomed(const OrbitView& view, float wheel, float least, float most, bool pushes); // pushes: the target goes on at the least
OrbitView panned(const OrbitView& view, float dx, float dy);
OrbitView walked(const OrbitView& view, float right, float up, float ahead);
OrbitView nearestTurn(const OrbitView& from, const OrbitView& to); // `to` with the yaw that the shortest turn reaches
inline constexpr float kGlideSeconds = 0.24f;
OrbitView glided(const OrbitView& from, const OrbitView& to, float seconds);

// Where somebody else looks in a shared session.
struct PeerLine {
    render::float3 from, to;
    int32_t faint;
};
std::vector<PeerLine> peerLines(render::float3 eye, render::float3 target);
// Is a box outside of the picture? `clip`: projection * view; `margin`: how much more than the picture counts as seen.
float snapStep(float was, float asked, float least, float most); // a wrong one changes nothing
bool boxBeside(const render::mat4& clip, render::float3 center, render::float3 half, float margin, float distance);

} // namespace nemi::fledge
