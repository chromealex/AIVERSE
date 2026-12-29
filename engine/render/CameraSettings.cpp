// The settings of cameras from JSON: calls engine/fledge/camera_blocks.fdg for CameraBehavior.h, CameraShoulder.h and engine/data/CameraPresets.h.
#include "engine/render/CameraShoulder.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::render {
using namespace fledge::detail;
namespace {

static_assert(offsetof(CameraOverhead, designAspect) == offsetof(OverheadLook, aspect) && offsetof(CameraOverhead, rotate) == offsetof(OverheadLook, turns));
static_assert(offsetof(CameraChaseSettings, zFar) == offsetof(ChaseSettings, far_end) && offsetof(CameraLookSettings, invertY) == offsetof(EyeSettings, upside_down));

struct Block {
    JsonRows rows;
    explicit Block(const Json& j) { rows.add(j); }
    auto texts() const { return items(std::span(reinterpret_cast<const uint8_t*>(rows.texts.data()), rows.texts.size())); }
    auto spots() const { return items(std::span(reinterpret_cast<const TextSpot*>(rows.rows.data()), rows.rows.size())); }
};

} // namespace

std::string cameraPresetsText() { return text(nemi_fdg_camera_framings()); }

std::string cameraPresetBody(const std::string& name) { return text(nemi_fdg_camera_framing_kind(given(name))); }

CameraOverhead overheadCameraFrom(const Json& manifest) {
    const Block block(manifest["camera"]);
    const ThreadMemory memory;
    OverheadLook look{};
    if (pick<Real>(nemi_fdg_camera_read_overhead, nemi_fdg_camera_read_overhead_float)(block.texts(), block.spots(), &look)) throw JsonError(nemi_fdg_error());
    return std::bit_cast<CameraOverhead>(look);
}

void readCameraFollow(const Json& json, CameraFollowSettings& cam) {
    const Block block(json);
    const ThreadMemory memory;
    cam = std::bit_cast<CameraFollowSettings>(nemi_fdg_camera_read_follow(block.texts(), block.spots(), std::bit_cast<FollowSettings>(cam)));
}

CameraChaseSettings cameraChaseFrom(const Json& json) {
    const Block block(json);
    const ThreadMemory memory;
    return std::bit_cast<CameraChaseSettings>(nemi_fdg_camera_read_chase(block.texts(), block.spots()));
}

CameraLookSettings cameraLookFrom(const Json& json) {
    const Block block(json);
    const ThreadMemory memory;
    return std::bit_cast<CameraLookSettings>(nemi_fdg_camera_read_eyes(block.texts(), block.spots()));
}

CameraShoulder CameraShoulder::from(const Json& json) {
    const Block block(json);
    const ThreadMemory memory;
    CameraShoulder out;
    const ShoulderSettings s = nemi_fdg_camera_read_shoulder(block.texts(), block.spots(), std::bit_cast<::BoomProfile>(out.profile));
    out.profile = std::bit_cast<lib::gameplay::camera::BoomProfile>(s.profile);
    out.enabled = s.on;
    out.left = s.left;
    return out;
}

} // namespace nemi::render
