#include "Handles.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

HandleView::HandleView(const render::Camera& camera, float w, float h) {
    const auto view = camera.proj(w / h, false) * camera.view();
    const auto back = view.inverse();
    std::copy(view.m, view.m + 16, m.begin());
    std::copy(back.m, back.m + 16, m.begin() + 16);
    const auto at = camera.eye();
    eye = {at, render::normalize(camera.target - at), w, h, camera.ortho ? camera.orthoHalfHeight() : 0.0f,
           std::tan(camera.fovY * 0.5f), camera.ortho};
}

int handleHit(const HandleView& view, const HandleSet& handles, float x, float y) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_handles_hit(items(std::span(view.m)), value(view.eye), value(handles), x, y);
}

HandleDrag handleDragBegin(const HandleView& view, const HandleSet& handles, float x, float y) {
    const BriefEditorMemory memory;
    return std::bit_cast<HandleDrag>(nemi_editor_fdg_handles_begin(items(std::span(view.m)), value(view.eye), value(handles), x, y));
}

HandleDrag handleDragged(const HandleView& view, const HandleDrag& drag, float x, float y, const HandleSteps& steps,
                         std::span<const render::float3> pivots) {
    const BriefEditorMemory memory;
    const std::span<const float> places(reinterpret_cast<const float*>(pivots.data()), 3 * pivots.size());
    return std::bit_cast<HandleDrag>(nemi_editor_fdg_handles_drag(items(std::span(view.m)), value(view.eye), value(drag), x, y,
                                                                  value(steps), items(places)));
}

render::mat4 handlePreview(const HandleDrag& drag) {
    const BriefEditorMemory memory;
    const auto made = nemi_editor_fdg_handles_preview(value(drag));
    render::mat4 out;
    std::copy(made.ptr, made.ptr + 16, out.m);
    return out;
}

std::vector<FlatTriangle> handleDrawing(const HandleView& view, const HandleSet& handles, const HandleDrag& drag, float turnStep) {
    const EditorMemory memory;
    return copiedAs<FlatTriangle>(nemi_editor_fdg_handles_draw(items(std::span(view.m)), value(view.eye), value(handles), value(drag),
                                                               turnStep));
}

PullDrag pullDragBegin(const HandleView& view, std::span<const Pull> places, bool sizes, float x, float y) {
    const BriefEditorMemory memory;
    return std::bit_cast<PullDrag>(nemi_editor_fdg_pull_begin(items(std::span(view.m)), value(view.eye), items(places), sizes, x, y));
}

PullDrag pullDragged(const HandleView& view, const PullDrag& drag, float x, float y, bool snap) {
    const BriefEditorMemory memory;
    return std::bit_cast<PullDrag>(nemi_editor_fdg_pull_drag(items(std::span(view.m)), value(view.eye), value(drag), x, y, snap));
}

std::vector<FlatTriangle> pullDrawing(const HandleView& view, std::span<const Pull> places, bool sizes, int hot) {
    const EditorMemory memory;
    return copiedAs<FlatTriangle>(nemi_editor_fdg_pull_draw(items(std::span(view.m)), value(view.eye), items(places), sizes, hot));
}

int cornerAxesHit(float w, float h, float yaw, float pitch, float x, float y) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_corner_hit(w, h, yaw, pitch, x, y);
}

std::vector<FlatTriangle> cornerAxesDrawing(float w, float h, float yaw, float pitch, bool flat) {
    const EditorMemory memory;
    return copiedAs<FlatTriangle>(nemi_editor_fdg_corner_draw(w, h, yaw, pitch, flat));
}

OrbitView orbited(const OrbitView& view, float dx, float dy) {
    const BriefEditorMemory memory;
    return std::bit_cast<OrbitView>(nemi_editor_fdg_view_orbit(value(view), dx, dy));
}

OrbitView looked(const OrbitView& view, render::float3 eye, float dx, float dy) {
    const BriefEditorMemory memory;
    return std::bit_cast<OrbitView>(nemi_editor_fdg_view_look(value(view), eye.x, eye.y, eye.z, dx, dy));
}

OrbitView zoomed(const OrbitView& view, float wheel, float least, float most, bool pushes) {
    const BriefEditorMemory memory;
    return std::bit_cast<OrbitView>(nemi_editor_fdg_view_zoom(value(view), wheel, least, most, pushes));
}

OrbitView panned(const OrbitView& view, float dx, float dy) {
    const BriefEditorMemory memory;
    return std::bit_cast<OrbitView>(nemi_editor_fdg_view_pan(value(view), dx, dy));
}

OrbitView walked(const OrbitView& view, float right, float up, float ahead) {
    const BriefEditorMemory memory;
    return std::bit_cast<OrbitView>(nemi_editor_fdg_view_walk(value(view), right, up, ahead));
}

OrbitView nearestTurn(const OrbitView& from, const OrbitView& to) {
    const BriefEditorMemory memory;
    return std::bit_cast<OrbitView>(nemi_editor_fdg_view_nearest(value(from), value(to)));
}

OrbitView glided(const OrbitView& from, const OrbitView& to, float seconds) {
    const BriefEditorMemory memory;
    return std::bit_cast<OrbitView>(nemi_editor_fdg_view_glide(value(from), value(to), seconds));
}

std::vector<PeerLine> peerLines(render::float3 eye, render::float3 target) {
    const EditorMemory memory;
    return copiedAs<PeerLine>(nemi_editor_fdg_peer_lines(value(eye), value(target)));
}

float snapStep(float was, float asked, float least, float most) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_snap_step(was, asked, least, most);
}

bool boxBeside(const render::mat4& clip, render::float3 center, render::float3 half, float margin, float distance) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_box_beside(items(std::span(clip.m)), value(center), value(half), margin, distance);
}
} // namespace nemi::fledge
