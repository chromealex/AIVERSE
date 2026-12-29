// REEL CameraCapture backend for browsers (CameraCapture.h), over engine/platform/web/fledge/web/camera.fdg. Opening is asynchronous: open() starts the request (the browser shows its
// permission prompt; best called from a user gesture) and frames appear once the stream plays; a refusal shows
// up as error(). Secure contexts only (https or localhost). The device list fills after the first
// enumerateDevices answer (labels only after permission).
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.camera_capture (CameraCapture.h).
#include "../CameraCapture.h"

#include "engine/platform/web/fledge/Web.h"
#include "engine/platform/web/fledge/generated/nemi_web_fdg.h"

#include <emscripten/emscripten.h>

#include <utility>

namespace nemi::video {
namespace {

void* ears() {
    static void* const all = [] {
        nemi::web::hearErrors();
        void* made = nemi_web_fdg_camera_ears();
        nemi_web_fdg_keep();
        return made;
    }();
    return all;
}

class WebCamera final : public CameraStream {
public:
    WebCamera(std::string_view device, const CameraConfig& cfg, CameraFrameSink& sink)
        : sink_(sink), camera_(nemi_web_fdg_camera_open(ears(), cfg.width, cfg.height, cfg.fps, {device.data(), int64_t(device.size())})), fps_(cfg.fps) {}
    ~WebCamera() override { nemi_web_fdg_camera_close(camera_); }
    std::string_view backend() const override { return "web"; }
    int width() const override { return w_; }
    int height() const override { return h_; }
    int fps() const override { return fps_; }

    void poll() override {
        nemi::web::breathe();
        const CameraState now = nemi_web_fdg_camera_state(camera_);
        if (now.trouble != CameraTrouble_NONE) {
            if (!std::exchange(failed_, true))
                sink_.fail(now.trouble == CameraTrouble_REFUSED ? "camera permission not granted"
                           : now.trouble == CameraTrouble_NO_CAMERA ? "no camera matches" : "camera unavailable");
            return;
        }
        if (now.width == 0) return;
        w_ = now.width;
        h_ = now.height;
        VideoFrame f;
        f.width = w_; f.height = h_;
        f.layout = PixelLayout::Rgba8;
        f.rgba.resize(size_t(w_) * size_t(h_));
        if (!nemi_web_fdg_camera_take(camera_, f.rgba.data(), w_, h_)) return;
        f.ptsUs = int64_t(emscripten_get_now() * 1000.0);
        sink_.push(std::move(f));
    }

private:
    CameraFrameSink& sink_;
    void* camera_;
    int w_ = 0, h_ = 0, fps_ = 0;
    bool failed_ = false;
};

} // namespace

std::vector<CameraDevice> webCameraList() {
    std::vector<CameraDevice> out;
    nemi_web_fdg_camera_list(ears(), {[](void* to, fl_str id, fl_str name, int32_t facing) {
        CameraDevice d;
        d.id = "web:" + std::string(id.ptr, size_t(id.len));
        d.name.assign(name.ptr, size_t(name.len));
        d.facing = facing == 1 ? CameraFacing::Front : facing == 2 ? CameraFacing::Back : CameraFacing::Unknown;
        d.modes.push_back({1280, 720, 30, "rgba"});   // browsers negotiate the size on open
        static_cast<std::vector<CameraDevice>*>(to)->push_back(std::move(d));
    }, &out});
    return out;
}

std::unique_ptr<CameraStream> webCameraOpen(std::string_view localId, const CameraConfig& cfg, CameraFrameSink& sink, std::string*) {
    return std::make_unique<WebCamera>(localId, cfg, sink);
}

} // namespace nemi::video
