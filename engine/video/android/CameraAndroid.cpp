// REEL CameraCapture backend for Android (CameraCapture.h): NDK Camera2 with an AImageReader in YUV_420_888, in Fledge
// (engine/system/fledge/camera_ndk.fdg). Here are the functions that Android calls on its threads, and the frames: every image is copied as NV12,
// whatever layout the maker delivers. The CAMERA permission must be granted first (engine/platform/CameraPermission.h; manifest entry from
// game.json "camera"); otherwise opening fails.
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.camera_capture (CameraCapture.h).
#include "../CameraCapture.h"
#include "../VideoCodecPlatform.h"
#include "engine/system/fledge/Glue.h"

namespace nemi::video {
namespace {
using namespace native;

using Modes = std::vector<CameraMode>;
fl_fn_int_int_int__void into(Modes& modes) {
    return {[](void* to, int32_t w, int32_t h, int32_t fps) { static_cast<Modes*>(to)->push_back({w, h, fps, "nv12"}); }, &modes};
}

// Camera2 YUV_420_888 is JFIF (full-range BT.601) on most devices.
VideoFrame frame(const uint8_t* y, const uint8_t* u, const uint8_t* v, int sy, int su, int sv, int step, int w, int h, int64_t us) {
    const YuvColorSpace cs{YuvMatrix::Bt601, YuvRange::Full};
    if (step == 1) return i420Frame(w, h, cs, y, size_t(sy), u, size_t(su), v, size_t(sv), us);
    if (step == 2 && su == sv && (v == u + 1 || u == v + 1)) return nv12Frame(w, h, cs, y, size_t(sy), std::min(u, v), size_t(su), us, v < u);
    VideoFrame f = nv12Room(w, h, cs, us);
    const int ch = chromaHeight(h);
    nemi_fdg_video_rows(planeView(y, size_t(sy), h), sy, w, h, planeView(f.yuv.y), f.yuv.strideY);
    nemi_fdg_video_stepped(planeView(u, size_t(su), ch), su, planeView(v, size_t(sv), ch), sv, step, chromaWidth(w), ch, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

class AndroidCamera final : public CameraStream {
public:
    ~AndroidCamera() override {
        const Memory memory;
        nemi_system_fdg_camera2_stop(row());
    }

    bool open(const std::string& id, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
        struct Wish {
            const CameraConfig& cfg;
            Modes modes;
            static int32_t choose(void* self, int32_t what) {   // 0 width, 1 height
                const Wish& w = *static_cast<const Wish*>(self);
                const CameraMode* m = chooseCameraMode(w.modes, w.cfg.width, w.cfg.height, w.cfg.fps);
                return !m ? 0 : what ? m->height : m->width;
            }
        } wish{cfg, {}};
        sink_ = &sink;
        fps_ = cfg.fps;
        const Memory memory;
        const std::string why = text(nemi_system_fdg_camera2_start(row(), given(id), cfg.fps, into(wish.modes), {Wish::choose, &wish}, pictures_, device_, session_));
        if (error && !why.empty()) *error = why;
        return why.empty();
    }

    std::string_view backend() const override { return "camera2"; }
    int width() const override { return int(row_[8]); }
    int height() const override { return int(row_[9]); }
    int fps() const override { return fps_; }

private:
    static AndroidCamera& of(void* self) { return *static_cast<AndroidCamera*>(self); }
    static void onDisconnected(void* self, void*) { of(self).sink_->fail("camera disconnected"); }
    static void onError(void* self, void*, int err) { of(self).sink_->fail("camera error " + std::to_string(err)); }
    static void onSession(void*, void*) {}
    static void onImage(void* self, void* reader) {
        const Memory memory;
        nemi_system_fdg_camera2_picture(reader, {[](void* to, void* y, void* u, void* v, int32_t sy, int32_t su, int32_t sv, int32_t step, int32_t w,
                                                    int32_t h, int64_t us) {
            of(to).sink_->push(frame(static_cast<uint8_t*>(y), static_cast<uint8_t*>(u), static_cast<uint8_t*>(v), sy, su, sv, step, w, h, us));
        }, self});
    }
    fl_arr_long row() { return {row_, 10}; }

    int64_t row_[10] = {};   // camera_ndk.fdg
    CameraFrameSink* sink_ = nullptr;
    int fps_ = 0;
    // AImageReader_ImageListener, ACameraDevice_StateCallbacks and ACameraCaptureSession_stateCallbacks with room for what newer Androids add
    void* pictures_[2] = {this, reinterpret_cast<void*>(&onImage)};
    void* device_[8] = {this, reinterpret_cast<void*>(&onDisconnected), reinterpret_cast<void*>(&onError)};
    void* session_[8] = {this, reinterpret_cast<void*>(&onSession), reinterpret_cast<void*>(&onSession), reinterpret_cast<void*>(&onSession)};
};

} // namespace

std::vector<CameraDevice> androidCameraList() {
    std::vector<CameraDevice> out;
    const Memory memory;
    nemi_system_fdg_camera2_list({[](void* to, fl_str id, int32_t side) {
        static constexpr CameraFacing kSides[] = {CameraFacing::Front, CameraFacing::Back, CameraFacing::External, CameraFacing::Unknown};
        CameraDevice d;
        d.id = "camera2:" + text(id);
        d.facing = kSides[side];
        d.name = std::string(cameraFacingName(d.facing)) + " camera " + text(id);
        static_cast<std::vector<CameraDevice>*>(to)->push_back(std::move(d));
    }, &out}, {[](void* to, int32_t w, int32_t h, int32_t fps) {
        static_cast<std::vector<CameraDevice>*>(to)->back().modes.push_back({w, h, fps, "nv12"});
    }, &out});
    return out;
}

std::unique_ptr<CameraStream> androidCameraOpen(std::string_view localId, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
    std::string id(localId);
    if (id.empty()) {
        const auto list = androidCameraList();
        if (list.empty()) { if (error) *error = "no camera"; return nullptr; }
        id = list.front().id.substr(8);   // after "camera2:"
    }
    auto cam = std::make_unique<AndroidCamera>();
    if (!cam->open(id, cfg, sink, error)) return nullptr;
    return cam;
}

} // namespace nemi::video
