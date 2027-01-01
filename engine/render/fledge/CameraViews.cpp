// Calls engine/fledge/camera_order.fdg and camera_views.fdg for the headers engine/render/Camera*.h that draw into textures.
#include "engine/render/CameraCaptureGraph.h"
#include "engine/render/CameraCompositor.h"
#include "engine/render/CameraFrameRecorder.h"
#include "engine/render/CameraHdrResolve.h"
#include "engine/render/CameraRenderScheduler.h"
#include "engine/render/CameraShoulder.h"
#include "engine/render/CameraTemporalPolicy.h"
#include "engine/render/CameraXrViews.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::render {
using namespace fledge::detail;
namespace {

static_assert(offsetof(CameraWishRow, reads) == offsetof(CameraWish, reads) && offsetof(CameraWishRow, layered) == offsetof(CameraWish, layered));
static_assert(offsetof(CameraClockRow, seconds) == offsetof(CameraClock, seconds) && offsetof(CameraClockRow, asked) == offsetof(CameraClock, asked));

constexpr int kNoKey = -2;

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
vec4 flat(quat q) { return {q.x, q.y, q.z, q.w}; }
float3 value(vec3 v) { return {v.x, v.y, v.z}; }
quat turn(vec4 v) { return {v.x, v.y, v.z, v.w}; }
::mat4 flat(const render::mat4& m) { return std::bit_cast<::mat4>(m); }

template <class T, class S> auto rows(const std::vector<S>& list) { return items(std::span(reinterpret_cast<const T*>(list.data()), list.size())); }

// How many are drawn, which, and three numbers for each issue: camera, reason and which key.
template <class Issue> void split(const std::vector<int32_t>& row, std::vector<int32_t>& order, Issue&& issue) {
    const size_t count = size_t(row[0]) + 1;
    order.assign(row.begin() + 1, row.begin() + ptrdiff_t(count));
    for (size_t i = count; i < row.size(); i += 3) issue(row[i], row[i + 1], row[i + 2]);
}

void see(Camera& to, const Camera& from, const RigPose& pose) {
    to = from;
    to.setPose(value(pose.place), turn(pose.turn));
    to.jitter = {};
}

ShotSign sign(const CameraTemporalSignature& s) {
    const Camera& c = s.camera;
    ShotSign out{};
    out.target = s.target;
    out.turn = flat(c.rotation);
    out.eye = flat(c.eye());
    out.to = flat(c.target);
    out.fov = c.fovY;
    out.half_height = c.orthoHalfHeight();
    out.width = s.width;
    out.height = s.height;
    out.hdr = s.hdr;
    out.posed = c.usePose;
    out.flat = c.ortho;
    out.good = s.valid;
    return out;
}

} // namespace

// The cameras of a world

CameraWishRow cameraWish(Entity entity, const CameraOutputComponent& output) {
    CameraWishRow row;
    row.entity = entity.packed();
    row.target = output.targetAssetKey;
    row.width = output.width;
    row.height = output.height;
    row.kind = output.kind;
    row.hdr = output.hdr;
    row.depth = output.depth;
    return row;
}

CameraPlanRows cameraPlan(const std::vector<CameraWishRow>& cameras, const std::vector<uint64_t>& reads, const std::vector<CameraClockRow>& clocks,
                          uint64_t frameIndex, double seconds) {
    const ThreadMemory memory;
    CameraPlanRows out;
    split(copiedAs<int32_t>(nemi_fdg_camera_plan(rows<CameraWish>(cameras), items(std::span(reads)), rows<CameraClock>(clocks), frameIndex, seconds)), out.jobs,
          [&](int32_t camera, int32_t reason, int32_t key) {
              out.issues.push_back({camera, CameraPlanIssue(reason), key <= kNoKey ? 0 : key < 0 ? cameras[size_t(camera)].target : reads[size_t(camera) * 8 + size_t(key)]});
          });
    return out;
}

CameraClockRow& CameraRenderScheduler::clock(Entity entity) {
    const int at = nemi_fdg_camera_clock(rows<CameraClock>(clocks_), entity.packed());
    return at < 0 ? clocks_.emplace_back(std::bit_cast<CameraClockRow>(nemi_fdg_camera_clock_fresh(entity.packed()))) : clocks_[size_t(at)];
}

void CameraRenderScheduler::acknowledge(Entity entity, const CameraOutputComponent& output, uint64_t frameIndex, double seconds, bool succeeded) {
    if (!succeeded || !entity.valid()) return;
    clock(entity) = std::bit_cast<CameraClockRow>(nemi_fdg_camera_clock_drawn(std::bit_cast<CameraWish>(cameraWish(entity, output)), frameIndex, seconds));
}

// Pictures inside pictures

CameraCaptureGraphPlan makeCameraCaptureGraphPlan(const std::vector<CameraCaptureNode>& input, unsigned maxDepth) {
    std::vector<PictureWish> wishes;
    std::vector<uint64_t> reads;
    for (const auto& n : input) {
        wishes.push_back({n.capture.targetAssetKey, n.capture.width, n.capture.height, n.recursionDepth, n.sampleCount});
        reads.insert(reads.end(), n.samples.begin(), n.samples.end());
    }
    const ThreadMemory memory;
    CameraCaptureGraphPlan plan;
    std::vector<int32_t> order;
    split(copiedAs<int32_t>(nemi_fdg_camera_pictures(items(std::span(wishes)), items(std::span(reads)), int(std::min(maxDepth, 255u)))), order,
          [&](int32_t picture, int32_t reason, int32_t key) {
              plan.diagnostics.push_back({key <= kNoKey ? 0 : input[size_t(picture)].capture.targetAssetKey, CameraCaptureIssue(reason)});
          });
    for (const int32_t i : order) plan.ordered.push_back(input[size_t(i)].capture);
    return plan;
}

// Views for textures

std::array<CameraCaptureView, 6> makeCubemapCameraViews(const Camera& source, const std::array<uint64_t, 6>& targetKeys, int faceSize, bool hdr, float shadowRadius) {
    std::array<CameraCaptureView, 6> result{};
    const vec4 pose = flat(cameraPoseRotation(source));
    const float3 eye = source.eye(), reach{shadowRadius, shadowRadius, shadowRadius};
    for (size_t i = 0; i < result.size(); ++i) {
        Camera face = source;
        face.setPose(eye, turn(nemi_fdg_camera_cube_side(pose, int(i))));
        face.fovY = 3.14159265358979323846f * .5f;
        face.ortho = false;
        face.designAspect = 1.f;
        face.lensShift = face.jitter = {};
        result[i] = {face, targetKeys[i], faceSize, faceSize, hdr};
        if (!(shadowRadius > 0.f) || !std::isfinite(shadowRadius)) continue;
        result[i].shadowBounds = true;
        result[i].shadowMin = eye - reach;
        result[i].shadowMax = eye + reach;
    }
    return result;
}

std::array<CameraCaptureView, 2> makeStereoCameraViews(const Camera& source, float ipd, float convergence, const std::array<uint64_t, 2>& targetKeys, int width, int height) {
    std::array<CameraCaptureView, 2> result{};
    const quat rotation = cameraPoseRotation(source);
    for (size_t i = 0; i < 2; ++i) {
        const EyeView view = nemi_fdg_camera_eye(flat(rotation), flat(source.eye()), ipd, convergence, i == 1);
        Camera eye = source;
        eye.setPose(value(view.place), rotation);
        eye.ortho = false;
        eye.lensShift = {view.shift, 0};
        eye.jitter = {};
        result[i] = {eye, targetKeys[i], width, height, false};
    }
    return result;
}

quat cameraOrientationFromBasis(float3 forward, float3 up) { return turn(nemi_fdg_camera_facing(flat(forward), flat(up))); }

Camera makePortalCamera(const Camera& source, const render::mat4& entrance, const render::mat4& exit) {
    Camera result;
    see(result, source, nemi_fdg_camera_portal(flat(cameraPoseRotation(source)), flat(source.eye()), flat(entrance), flat(exit)));
    return result;
}

Camera makeMirrorCamera(const Camera& source, float3 normal, float offset) {
    Camera result;
    see(result, source, nemi_fdg_camera_mirror(flat(cameraPoseRotation(source)), flat(source.eye()), flat(normal), offset));
    return result;
}

bool makeXrCameraViews(const CameraXrFrame& frame, const Camera& cameraTemplate, std::array<CameraCaptureView, 2>& output) {
    if (!std::isfinite(frame.predictedDisplayTime) || !(cameraTemplate.zNear > 0.f) || !(cameraTemplate.zFar > cameraTemplate.zNear)) return false;
    if (frame.eyes[0].targetAssetKey == frame.eyes[1].targetAssetKey) return false;
    std::array<CameraCaptureView, 2> result{};
    for (size_t i = 0; i < 2; ++i) {
        const CameraXrEye& eye = frame.eyes[i];
        if (eye.width <= 0 || eye.height <= 0 || eye.targetAssetKey == 0) return false;
        const float fov = nemi_fdg_camera_head_eye({flat(eye.orientation), flat(eye.position), eye.leftTan, eye.rightTan, eye.downTan, eye.upTan});
        if (fov < 0) return false;
        Camera camera = cameraTemplate;
        camera.setPose(eye.position, eye.orientation);
        camera.ortho = camera.obliqueClip = false;
        camera.fovY = fov;
        camera.lensShift = camera.jitter = {};
        camera.setFrustumTangents(eye.leftTan, eye.rightTan, eye.downTan, eye.upTan);
        result[i] = {camera, eye.targetAssetKey, eye.width, eye.height, eye.hdr};
    }
    output = result;
    return true;
}

// The screen, histories and files

gfx::Rect cameraScreenPart(float x, float y, float width, float height, int w, int h) {
    const ivec4 r = nemi_fdg_camera_screen_part(x, y, width, height, w, h);
    return {r.x, r.y, r.z, r.w};
}

void cameraSortLayers(std::vector<CameraCompositeLayer>& layers) {
    std::vector<int32_t> orders;
    std::vector<uint64_t> ids;
    for (const auto& l : layers) orders.push_back(l.order), ids.push_back(l.id);
    const ThreadMemory memory;
    std::vector<CameraCompositeLayer> sorted;
    for (const int32_t i : copiedAs<int32_t>(nemi_fdg_camera_layers(items(std::span(orders)), items(std::span(ids))))) sorted.push_back(layers[size_t(i)]);
    layers = std::move(sorted);
}

bool invalidateCameraHistory(const CameraTemporalSignature& previous, const CameraTemporalSignature& current) {
    return nemi_fdg_camera_starts_over(sign(previous), sign(current));
}

float cameraHdrToSrgb(float linear, float exposureEV) { return nemi_fdg_camera_shown(linear, exposureEV); }

bool cameraRecordsNext(double last, double now, double perSecond) { return nemi_fdg_camera_next_picture(last, now, perSecond); }

// Over the shoulder

lib::gameplay::camera::BoomInput CameraShoulder::lookInput(float3 target, float yaw, float pitch, float dt) const {
    return std::bit_cast<lib::gameplay::camera::BoomInput>(nemi_fdg_camera_over_shoulder(std::bit_cast<::BoomState>(state), flat(target), yaw, pitch, dt));
}

void CameraShoulder::show(const lib::gameplay::camera::BoomPose& pose, Camera& out) const {
    const ShoulderView view = nemi_fdg_camera_shoulder_view(std::bit_cast<::BoomState>(state), {pose.eye.x, pose.eye.y, pose.eye.z}, pose.fov);
    out.usePose = false;
    out.distance = 1;
    out.target = value(view.to);
    out.yaw = view.yaw;
    out.pitch = view.pitch;
    out.fovY = view.fov;
}

} // namespace nemi::render
