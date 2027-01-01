// REEL CameraCapture backend for Linux desktops (CameraCapture.h): Video4Linux2 in Fledge (engine/system/fledge/camera_v4l2.fdg). Here are the
// thread that keeps only the newest frame, and the frames themselves: NV12, YUYV, or Motion-JPEG through the built-in decoder.
//
// No GPU twin: device / system codec I/O and plane copies, under the exemption video.camera_capture (CameraCapture.h).
#include "../CameraCapture.h"
#include "../VideoCodecPlatform.h"
#include "engine/system/fledge/Glue.h"

#include <array>
#include <atomic>
#include <thread>

namespace nemi::video {
namespace {
using namespace native;

using Modes = std::vector<CameraMode>;
fl_fn_int_int_int_str__void into(Modes& modes) {
    return {[](void* to, int32_t w, int32_t h, int32_t fps, fl_str format) { static_cast<Modes*>(to)->push_back({w, h, fps, text(format)}); }, &modes};
}

class V4l2Camera final : public CameraStream {
public:
    ~V4l2Camera() override {
        stop_ = true;
        if (thread_.joinable()) thread_.join();
        const Memory memory;
        nemi_system_fdg_v4l2_stop(row());
    }

    bool open(const std::string& path, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
        struct Wish {
            const CameraConfig& cfg;
            Modes modes;
            static int32_t choose(void* self, int32_t what) {   // 0 width, 1 height, 2 the place of the format in kPreference
                static constexpr std::string_view kPreference[] = {"nv12", "yuyv", "mjpeg"};
                const Wish& w = *static_cast<const Wish*>(self);
                const CameraMode* m = chooseCameraMode(w.modes, w.cfg.width, w.cfg.height, w.cfg.fps, kPreference);
                if (!m) return 0;
                return what == 0 ? m->width : what == 1 ? m->height : m->format == "nv12" ? 0 : m->format == "yuyv" ? 1 : 2;
            }
        } wish{cfg, {}};
        const Memory memory;
        std::string why;
        const bool ok = nemi_system_fdg_v4l2_start(row(), given(path), cfg.fps, into(wish.modes), {Wish::choose, &wish}, native::into(why));
        if (!ok) {
            if (error) *error = why;
            return false;
        }
        cs_.matrix = height() > 576 ? YuvMatrix::Bt709 : YuvMatrix::Bt601;
        cs_.range = row_[6] ? YuvRange::Full : YuvRange::Limited;
        if (uint32_t(row_[1]) == kMjpeg) {
            Track t;
            t.kind = TrackKind::Video;
            t.codec = Codec::Mjpeg;
            t.width = uint16_t(width());
            t.height = uint16_t(height());
            jpeg_ = createVideoDecoder(t, error);
            if (!jpeg_) return false;
        }
        sink_ = &sink;
        thread_ = std::thread([this] { run(); });
        return true;
    }

    std::string_view backend() const override { return "v4l2"; }
    int width() const override { return int(row_[3]); }
    int height() const override { return int(row_[4]); }
    int fps() const override { return int(row_[5]); }

private:
    static constexpr uint32_t kNv12 = 0x3231564e, kYuyv = 0x56595559, kMjpeg = 0x47504a4d;

    void run() {
        const Memory memory;
        std::string why;
        while (!stop_ && nemi_system_fdg_v4l2_next(row(), {[](void* self, void* data, int32_t size, int64_t us) {
            static_cast<V4l2Camera*>(self)->deliver(static_cast<const uint8_t*>(data), size_t(size), us);
        }, this}, native::into(why))) {}
        if (!why.empty()) sink_->fail(why);
    }

    void deliver(const uint8_t* data, size_t size, int64_t us) {
        const int w = width(), h = height();
        const auto stride = uint32_t(row_[2]);
        const size_t plane = size_t(stride) * size_t(h);
        if (row_[1] == kYuyv) {
            if (size >= plane) sink_->push(yuyvFrame(w, h, cs_, data, stride, us));
        } else if (row_[1] == kNv12) {
            if (size >= plane + size_t(stride) * size_t((h + 1) / 2)) sink_->push(nv12Frame(w, h, cs_, data, stride, data + plane, stride, us));
        } else {
            const auto jpeg = mjpegWithHuffmanTables({data, size});
            frames_.clear();
            jpeg_->reset();
            if (jpeg_->decode(jpeg, us, 0, frames_) && !frames_.empty()) sink_->push(std::move(frames_.back()));
        }
    }
    fl_arr_long row() { return {row_.data(), int64_t(row_.size())}; }

    std::array<int64_t, 72> row_{};   // camera_v4l2.fdg
    CameraFrameSink* sink_ = nullptr;
    YuvColorSpace cs_{};
    std::unique_ptr<VideoDecoder> jpeg_;
    std::vector<VideoFrame> frames_;
    std::atomic<bool> stop_{false};
    std::thread thread_;
};

} // namespace

std::vector<CameraDevice> v4l2CameraList() {
    std::vector<CameraDevice> out;
    const Memory memory;
    nemi_system_fdg_v4l2_list({[](void* to, fl_str path, fl_str name) {
        CameraDevice d;
        d.id = "v4l2:" + text(path);
        d.name = text(name);
        d.facing = CameraFacing::External;
        static_cast<std::vector<CameraDevice>*>(to)->push_back(std::move(d));
    }, &out}, {[](void* to, int32_t w, int32_t h, int32_t fps, fl_str format) {
        static_cast<std::vector<CameraDevice>*>(to)->back().modes.push_back({w, h, fps, text(format)});
    }, &out});
    std::erase_if(out, [](const CameraDevice& d) { return d.modes.empty(); });
    return out;
}

std::unique_ptr<CameraStream> v4l2CameraOpen(std::string_view localId, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
    std::string path(localId);
    if (path.empty()) {
        const auto list = v4l2CameraList();
        if (list.empty()) { if (error) *error = "no V4L2 camera"; return nullptr; }
        path = list.front().id.substr(5);
    }
    auto cam = std::make_unique<V4l2Camera>();
    if (!cam->open(path, cfg, sink, error)) return nullptr;
    return cam;
}

} // namespace nemi::video
