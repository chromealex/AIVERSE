// REEL CameraCapture backend for macOS and iOS (CameraCapture.h): AVFoundation with pictures in NV12 ('420v' / '420f') on a queue of its own, in
// Fledge (engine/system/fledge/camera_apple.fdg). Here are the function that gets the pictures and their copies. Ask for permission first
// (engine/platform/CameraPermission.h); without it opening fails with "camera permission not granted".
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.camera_capture (CameraCapture.h).
#include "../CameraCapture.h"
#include "../VideoCodecPlatform.h"
#include "engine/system/fledge/Glue.h"

#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

namespace nemi::video {
namespace {
using namespace native;

#if defined(TARGET_OS_OSX) && !TARGET_OS_OSX
constexpr bool kDesktop = false;
#else
constexpr bool kDesktop = true;
#endif

class AppleCamera final : public CameraStream {
public:
    ~AppleCamera() override {
        const Memory memory;
        nemi_system_fdg_apple_camera_stop(row());
    }

    bool open(const std::string& id, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
        sink_ = &sink;
        const Memory memory;
        const std::string why = text(nemi_system_fdg_apple_camera_start(row(), kDesktop, given(id), cfg.width, cfg.height, cfg.fps, viewer_));
        if (error && !why.empty()) *error = why;
        return why.empty();
    }

    std::string_view backend() const override { return "avfoundation"; }
    int width() const override { return int(row_[3]); }
    int height() const override { return int(row_[4]); }
    int fps() const override { return int(row_[5]); }

private:
    static void onPicture(void* self, void* sample) {   // on the queue
        auto& camera = *static_cast<AppleCamera*>(self);
        const Memory memory;
        nemi_system_fdg_apple_camera_picture(camera.row(), sample, {[](void* sink, void* y, void* uv, int32_t line, int32_t below, int32_t w, int32_t h, int32_t full, int64_t us) {
            YuvColorSpace cs;
            cs.matrix = h > 576 ? YuvMatrix::Bt709 : YuvMatrix::Bt601;
            cs.range = full ? YuvRange::Full : YuvRange::Limited;
            static_cast<CameraFrameSink*>(sink)->push(nv12Frame(w, h, cs, static_cast<const uint8_t*>(y), size_t(line), static_cast<const uint8_t*>(uv), size_t(below), us));
        }, camera.sink_});
    }
    fl_arr_long row() { return {row_, 15}; }

    int64_t row_[15] = {};   // camera_apple.fdg
    CameraFrameSink* sink_ = nullptr;
    void* viewer_[2] = {reinterpret_cast<void*>(&onPicture), this};
};

} // namespace

std::vector<CameraDevice> appleCameraList() {
    std::vector<CameraDevice> out;
    const Memory memory;
    nemi_system_fdg_apple_cameras(kDesktop, {[](void* to, fl_str id, fl_str name, int32_t side) {
        static constexpr CameraFacing kSides[] = {CameraFacing::Front, CameraFacing::Back, CameraFacing::External};
        CameraDevice d;
        d.id = "avfoundation:" + text(id);
        d.name = text(name);
        d.facing = kSides[side];
        static_cast<std::vector<CameraDevice>*>(to)->push_back(std::move(d));
    }, &out}, {[](void* to, int32_t w, int32_t h, int32_t fps) {
        static_cast<std::vector<CameraDevice>*>(to)->back().modes.push_back({w, h, fps, "nv12"});
    }, &out});
    return out;
}

std::unique_ptr<CameraStream> appleCameraOpen(std::string_view localId, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
    auto cam = std::make_unique<AppleCamera>();
    if (!cam->open(std::string(localId), cfg, sink, error)) return nullptr;
    return cam;
}

} // namespace nemi::video
