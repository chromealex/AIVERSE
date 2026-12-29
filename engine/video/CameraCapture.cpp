// REEL CameraCapture core (CameraCapture.h): frame slot, backend registry, mode choice, the file backend and the
// Motion-JPEG Huffman fix-up shared by webcam backends. The rules are Fledge (engine/fledge/video_play.fdg).
#include "CameraCapture.h"
#include "VideoFrameReader.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <chrono>

namespace nemi::video {
using namespace fledge::detail;

#if defined(__APPLE__) && defined(NEMI_VIDEO_APPLE)
std::vector<CameraDevice> appleCameraList();
std::unique_ptr<CameraStream> appleCameraOpen(std::string_view, const CameraConfig&, CameraFrameSink&, std::string*);
#endif
#if defined(__ANDROID__) && defined(NEMI_VIDEO_ANDROID)
std::vector<CameraDevice> androidCameraList();
std::unique_ptr<CameraStream> androidCameraOpen(std::string_view, const CameraConfig&, CameraFrameSink&, std::string*);
#endif
#if defined(NEMI_CAMERA_V4L2)
std::vector<CameraDevice> v4l2CameraList();
std::unique_ptr<CameraStream> v4l2CameraOpen(std::string_view, const CameraConfig&, CameraFrameSink&, std::string*);
#endif
#if defined(__EMSCRIPTEN__)
std::vector<CameraDevice> webCameraList();
std::unique_ptr<CameraStream> webCameraOpen(std::string_view, const CameraConfig&, CameraFrameSink&, std::string*);
#endif

const char* cameraFacingName(CameraFacing f) {
    switch (f) {
    case CameraFacing::Front: return "front";
    case CameraFacing::Back: return "back";
    case CameraFacing::External: return "external";
    case CameraFacing::Unknown: break;
    }
    return "unknown";
}

// ---- frame slot

void CameraFrameSink::push(VideoFrame&& f) {
    std::lock_guard lock(m_);
    frame_ = std::move(f);
    ++seq_;
}
void CameraFrameSink::fail(std::string why) {
    std::lock_guard lock(m_);
    error_ = std::move(why);
}
bool CameraFrameSink::take(VideoFrame& out, uint64_t after, uint64_t& seq) {
    std::lock_guard lock(m_);
    if (seq_ <= after) return false;
    out = std::move(frame_);
    frame_ = {};
    seq = seq_;
    return true;
}
uint64_t CameraFrameSink::count() const {
    std::lock_guard lock(m_);
    return seq_;
}
std::string CameraFrameSink::error() const {
    std::lock_guard lock(m_);
    return error_;
}

// ---- file backend: a clip played in real time (wall clock), looping

namespace {

class FileCamera final : public CameraStream {
public:
    bool open(std::string_view path, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
        path_ = std::string(path);
        loop_ = cfg.loop;
        sink_ = &sink;
        if (!reader_.open(path_, error)) return false;
        w_ = reader_.width();
        h_ = reader_.height();
        const Track* t = reader_.videoTrack();
        if (t && t->samples.size() > 1 && reader_.durationUs() > 0)
            fps_ = int((int64_t(t->samples.size()) * 1000000 + reader_.durationUs() / 2) / reader_.durationUs());
        start_ = std::chrono::steady_clock::now();
        return true;
    }
    std::string_view backend() const override { return "file"; }
    int width() const override { return w_; }
    int height() const override { return h_; }
    int fps() const override { return fps_; }

    void poll() override {
        const int64_t now = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start_).count();
        // Decode up to the clock; only the newest picture is handed over.
        bool got = false;
        for (int guard = 0; guard < 240; ++guard) {
            if (!have_) {
                if (!reader_.next(next_, false)) {
                    if (reader_.waiting()) break;   // asynchronous decoder: the picture comes on a later poll
                    if (!reader_.error().empty()) { sink_->fail(reader_.error()); break; }
                    if (!loop_ || reader_.durationUs() <= 0 || !reader_.seek(0)) break;   // end: hand over the last one
                    base_ += reader_.durationUs();
                    continue;
                }
                have_ = true;
            }
            if (base_ + next_.ptsUs > now) break;
            pending_ = std::move(next_);
            pending_.ptsUs += base_;
            have_ = false;
            got = true;
        }
        if (got) sink_->push(std::move(pending_));
    }

private:
    std::string path_;
    bool loop_ = true;
    CameraFrameSink* sink_ = nullptr;
    VideoFrameReader reader_;
    VideoFrame next_, pending_;
    bool have_ = false;
    int64_t base_ = 0;
    int w_ = 0, h_ = 0, fps_ = 0;
    std::chrono::steady_clock::time_point start_;
};

std::vector<CameraDevice> fileCameraList() { return {}; }
std::unique_ptr<CameraStream> fileCameraOpen(std::string_view path, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
    if (path.empty()) { if (error) *error = "file camera needs a path: file:<video>"; return nullptr; }
    auto cam = std::make_unique<FileCamera>();
    if (!cam->open(path, cfg, sink, error)) return nullptr;
    return cam;
}

constexpr CameraBackend kCameraBackends[] = {
#if defined(__APPLE__) && defined(NEMI_VIDEO_APPLE)
    {"avfoundation", &appleCameraList, &appleCameraOpen},
#endif
#if defined(__ANDROID__) && defined(NEMI_VIDEO_ANDROID)
    {"camera2", &androidCameraList, &androidCameraOpen},
#endif
#if defined(NEMI_CAMERA_V4L2)
    {"v4l2", &v4l2CameraList, &v4l2CameraOpen},
#endif
#if defined(__EMSCRIPTEN__)
    {"web", &webCameraList, &webCameraOpen},
#endif
    {"file", &fileCameraList, &fileCameraOpen},
};

} // namespace

std::span<const CameraBackend> cameraBackends() { return kCameraBackends; }

std::vector<CameraDevice> listCameras() {
    std::vector<CameraDevice> all;
    for (const auto& b : cameraBackends()) {
        auto list = b.list();
        all.insert(all.end(), std::make_move_iterator(list.begin()), std::make_move_iterator(list.end()));
    }
    return all;
}

const CameraMode* chooseCameraMode(std::span<const CameraMode> modes, int width, int height, int fps,
                                   std::span<const std::string_view> formatPreference) {
    std::vector<CameraWay> ways;
    ways.reserve(modes.size());
    for (const auto& m : modes) {
        size_t rank = formatPreference.size();
        for (size_t i = 0; i < formatPreference.size(); ++i) if (formatPreference[i] == m.format) rank = i;
        ways.push_back({m.width, m.height, m.fps, int32_t(rank)});
    }
    const int32_t best = nemi_fdg_camera_way(items(std::span(ways)), width, height, fps);
    return best < 0 ? nullptr : &modes[size_t(best)];
}

std::vector<uint8_t> mjpegWithHuffmanTables(std::span<const uint8_t> jpeg) {
    const ThreadMemory memory;
    auto out = copiedAs<uint8_t>(nemi_fdg_camera_jpeg(items(jpeg)));
    if (out.empty()) out.assign(jpeg.begin(), jpeg.end());   // it has its own tables, or is no picture
    return out;
}

// ---- CameraCapture

CameraCapture::CameraCapture() : sink_(std::make_unique<CameraFrameSink>()) {}
CameraCapture::~CameraCapture() { close(); }

bool CameraCapture::open(const CameraConfig& cfg, std::string* error) {
    close();
    sink_ = std::make_unique<CameraFrameSink>();
    seen_ = 0;
    std::string err;
    auto tryBackend = [&](const CameraBackend& b, std::string_view localId) {
        stream_ = b.open(localId, cfg, *sink_, &err);
        if (stream_) device_ = std::string(b.name) + ":" + std::string(localId);
        return stream_ != nullptr;
    };
    if (!cfg.device.empty()) {
        const size_t colon = cfg.device.find(':');
        const std::string_view name = std::string_view(cfg.device).substr(0, colon);
        const std::string_view local = colon == std::string::npos ? std::string_view{} : std::string_view(cfg.device).substr(colon + 1);
        for (const auto& b : cameraBackends())
            if (b.name == name) { if (tryBackend(b, local)) return true; break; }
        if (err.empty()) err = "no camera backend '" + std::string(name) + "' in this build";
    } else {
        for (const auto& b : cameraBackends()) {
            if (b.name == "file") continue;
            const auto devices = b.list();
            // Browsers list devices only after an asynchronous answer: the web backend opens its default camera.
            if (devices.empty() && b.name != "web") continue;
            const std::string id = devices.empty() ? std::string{} : devices.front().id;
            const size_t colon = id.find(':');
            if (tryBackend(b, colon == std::string::npos ? std::string_view{} : std::string_view(id).substr(colon + 1))) return true;
        }
        if (err.empty()) err = "no camera found";
    }
    if (error) *error = err;
    return false;
}

void CameraCapture::close() {
    stream_.reset();   // backends stop their threads / sessions before the sink goes
    device_.clear();
}

bool CameraCapture::latest(VideoFrame& out) {
    if (!stream_) return false;
    stream_->poll();
    uint64_t seq = 0;
    if (!sink_->take(out, seen_, seq)) return false;
    seen_ = seq;
    return true;
}

uint64_t CameraCapture::framesDelivered() const { return sink_ ? sink_->count() : 0; }
std::string CameraCapture::error() const { return sink_ ? sink_->error() : std::string{}; }

} // namespace nemi::video
