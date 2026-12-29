// CameraApple.mm of before, message by message
#include "engine/video/CameraCapture.h"
#include "engine/video/VideoCodecPlatform.h"
#include <cstring>
struct T { int64_t v; int32_t s; uint32_t f; int64_t e; };
typedef void* id;
extern "C" { id objc_msgSend(id, const char*, ...); id objc_getClass(const char*); const char* sel_registerName(const char*); void* objc_autoreleasePoolPush(); void objc_autoreleasePoolPop(void*);
id objc_allocateClassPair(id, const char*, size_t); void objc_registerClassPair(id); bool class_addMethod(id, const char*, void*, const char*); id class_createInstance(id, size_t); void* object_getIndexedIvars(id); id dispatch_queue_create(const char*, void*); void dispatch_release(id);
int64_t CMVideoFormatDescriptionGetDimensions(id); id CMSampleBufferGetImageBuffer(id); T CMSampleBufferGetPresentationTimeStamp(id); int CVPixelBufferLockBaseAddress(id, uint64_t); int CVPixelBufferUnlockBaseAddress(id, uint64_t); uint32_t CVPixelBufferGetPixelFormatType(id); size_t CVPixelBufferGetWidth(id); size_t CVPixelBufferGetHeight(id); void* CVPixelBufferGetBaseAddressOfPlane(id, size_t); size_t CVPixelBufferGetBytesPerRowOfPlane(id, size_t); id CFStringCreateWithBytes(void*, const char*, long, uint32_t, unsigned char);
extern id AVCaptureDeviceTypeBuiltInWideAngleCamera, AVCaptureDeviceTypeExternal, AVCaptureDeviceTypeContinuityCamera, AVMediaTypeVideo, kCVPixelBufferPixelFormatTypeKey; }
namespace nemi::video { namespace {
template <class R = id, class... A> R m(id o, const char* n, A... a) { return reinterpret_cast<R (*)(id, const char*, A...)>(reinterpret_cast<void*>(&objc_msgSend))(o, sel_registerName(n), a...); }
template <class F> void each(id list, F f) { const long n = m<long>(list, "count"); for (long i = 0; i < n; ++i) f(m(list, "objectAtIndex:", i)); }
struct Pool { void* p = objc_autoreleasePoolPush(); ~Pool() { objc_autoreleasePoolPop(p); } };
struct Dim { int width, height; };
Dim dims(id f) { const int64_t d = CMVideoFormatDescriptionGetDimensions(m(f, "formatDescription")); return {int(d), int(d >> 32)}; }
id videoDevices() {
    id types = m(objc_getClass("NSMutableArray"), "array");
    m(types, "addObject:", AVCaptureDeviceTypeBuiltInWideAngleCamera); m(types, "addObject:", AVCaptureDeviceTypeExternal); m(types, "addObject:", AVCaptureDeviceTypeContinuityCamera);
    return m(m(objc_getClass("AVCaptureDeviceDiscoverySession"), "discoverySessionWithDeviceTypes:mediaType:position:", types, AVMediaTypeVideo, 0L), "devices");
}
std::vector<CameraMode> modesOf(id d) {
    std::vector<CameraMode> modes;
    each(m(d, "formats"), [&](id f) {
        const Dim dim = dims(f); int fps = 0;
        each(m(f, "videoSupportedFrameRateRanges"), [&](id r) { fps = std::max(fps, int(m<double>(r, "maxFrameRate") + 0.5)); });
        bool dup = false;
        for (auto& x : modes) if (x.width == dim.width && x.height == dim.height) { x.fps = std::max(x.fps, fps); dup = true; }
        if (!dup) modes.push_back({dim.width, dim.height, fps, "nv12"});
    });
    return modes;
}
id g_kind; void picture(id self, const char*, id, id buffer, id) {
    auto* sink = *static_cast<CameraFrameSink**>(object_getIndexedIvars(self));
    id pb = CMSampleBufferGetImageBuffer(buffer);
    if (!sink || !pb) return;
    if (CVPixelBufferLockBaseAddress(pb, 1) != 0) return;
    const uint32_t fmt = CVPixelBufferGetPixelFormatType(pb);
    const int w = int(CVPixelBufferGetWidth(pb)), h = int(CVPixelBufferGetHeight(pb));
    const auto* y = static_cast<const uint8_t*>(CVPixelBufferGetBaseAddressOfPlane(pb, 0)); const auto* uv = static_cast<const uint8_t*>(CVPixelBufferGetBaseAddressOfPlane(pb, 1));
    if (y && uv && (fmt == '420v' || fmt == '420f')) {
        YuvColorSpace cs; cs.matrix = h > 576 ? YuvMatrix::Bt709 : YuvMatrix::Bt601; cs.range = fmt == '420f' ? YuvRange::Full : YuvRange::Limited;
        const T t = CMSampleBufferGetPresentationTimeStamp(buffer);
        const __int128 n = __int128(t.v) * 1000000; const int64_t us = t.f & 1 ? int64_t((n >= 0 ? n + t.s / 2 : n - t.s / 2) / t.s) : 0;
        sink->push(nv12Frame(w, h, cs, y, CVPixelBufferGetBytesPerRowOfPlane(pb, 0), uv, CVPixelBufferGetBytesPerRowOfPlane(pb, 1), us));
    }
    CVPixelBufferUnlockBaseAddress(pb, 1);
}
class AppleCamera final : public CameraStream { public:
    ~AppleCamera() override { Pool p; if (s) m(s, "stopRunning"); if (v) *static_cast<void**>(object_getIndexedIvars(v)) = nullptr; if (s) m(s, "release"); if (v) m(v, "release"); if (q) dispatch_release(q); }
    bool open(id device, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
        auto fail = [&](const char* why) { if (error) *error = why; return false; };
        id err = nullptr;
        if (m<long>(objc_getClass("AVCaptureDevice"), "authorizationStatusForMediaType:", AVMediaTypeVideo) != 3) return fail("camera permission not granted (engine/platform/CameraPermission.h)");
        id input = m(objc_getClass("AVCaptureDeviceInput"), "deviceInputWithDevice:error:", device, &err);
        if (!input) return fail("cannot open the camera device");
        id best = nullptr; int64_t bestScore = 0;
        each(m(device, "formats"), [&](id f) {
            const Dim dim = dims(f); double maxFps = 0;
            each(m(f, "videoSupportedFrameRateRanges"), [&](id r) { maxFps = std::max(maxFps, m<double>(r, "maxFrameRate")); });
            int64_t score = int64_t(std::abs(dim.width - cfg.width) + std::abs(dim.height - cfg.height)) * 1000;
            if (cfg.fps > 0 && maxFps + 0.5 < cfg.fps) score += int64_t((cfg.fps - maxFps) * 400);
            if (!best || score < bestScore) { best = f; bestScore = score; }
        });
        s = m(m(objc_getClass("AVCaptureSession"), "alloc"), "init");
        m(s, "beginConfiguration");
        if (!m<bool>(s, "canAddInput:", input)) { m(s, "commitConfiguration"); return fail("camera input refused by the session"); }
        m(s, "addInput:", input);
        if (best && m<bool>(device, "lockForConfiguration:", &err)) {
            m(device, "setActiveFormat:", best);
            if (cfg.fps > 0) { bool done = false; each(m(best, "videoSupportedFrameRateRanges"), [&](id r) {
                if (!done && cfg.fps >= m<double>(r, "minFrameRate") - 0.01 && cfg.fps <= m<double>(r, "maxFrameRate") + 0.01) {
                    m(device, "setActiveVideoMinFrameDuration:", T{1, cfg.fps, 1, 0}); m(device, "setActiveVideoMaxFrameDuration:", T{1, cfg.fps, 1, 0}); f = cfg.fps; done = true; } }); }
            m(device, "unlockForConfiguration");
        }
        id output = m(m(objc_getClass("AVCaptureVideoDataOutput"), "alloc"), "init");
        m(output, "setAlwaysDiscardsLateVideoFrames:", 1L);
        m(output, "setVideoSettings:", m(objc_getClass("NSDictionary"), "dictionaryWithObject:forKey:", m(objc_getClass("NSNumber"), "numberWithUnsignedInt:", 0x34323076L), kCVPixelBufferPixelFormatTypeKey));
        if (!g_kind) { g_kind = objc_allocateClassPair(objc_getClass("NSObject"), "x", 0); class_addMethod(g_kind, "captureOutput:didOutputSampleBuffer:fromConnection:", reinterpret_cast<void*>(&picture), "v@:@^{opaqueCMSampleBuffer=}@"); objc_registerClassPair(g_kind); }
        v = class_createInstance(g_kind, 8); *static_cast<void**>(object_getIndexedIvars(v)) = &sink;
        q = dispatch_queue_create("aiverse.reel.camera", nullptr);
        m(output, "setSampleBufferDelegate:queue:", v, q);
        if (!m<bool>(s, "canAddOutput:", output)) { m(output, "release"); m(s, "commitConfiguration"); return fail("camera output refused by the session"); }
        m(s, "addOutput:", output); m(output, "release"); m(s, "commitConfiguration");
        const Dim dim = dims(m(device, "activeFormat")); w = dim.width; h = dim.height;
        m(s, "startRunning"); return true;
    }
    std::string_view backend() const override { return "avfoundation"; } int width() const override { return w; } int height() const override { return h; } int fps() const override { return f; }
    id s = nullptr, v = nullptr, q = nullptr; int w = 0, h = 0, f = 0; };
}
std::vector<CameraDevice> appleCameraList() {
    std::vector<CameraDevice> out; Pool p; id devices = videoDevices();
    for (int pass = 0; pass < 2; ++pass) each(devices, [&](id d) {
        const long at = m<long>(d, "position"); if ((pass == 0) != (at == 2)) return;
        CameraDevice c; c.id = std::string("avfoundation:") + m<const char*>(m(d, "uniqueID"), "UTF8String"); c.name = m<const char*>(m(d, "localizedName"), "UTF8String");
        c.facing = at == 2 ? CameraFacing::Front : at == 1 ? CameraFacing::Back : CameraFacing::External; c.modes = modesOf(d); out.push_back(std::move(c)); });
    return out;
}
std::unique_ptr<CameraStream> appleCameraOpen(std::string_view localId, const CameraConfig& cfg, CameraFrameSink& sink, std::string* error) {
    Pool p; std::string kept(localId);
    if (kept.empty()) { const auto list = appleCameraList(); if (!list.empty()) kept = list.front().id.substr(13); }
    id device = nullptr;
    if (!kept.empty()) { id n = CFStringCreateWithBytes(nullptr, kept.data(), long(kept.size()), 0x08000100, 0); device = m(objc_getClass("AVCaptureDevice"), "deviceWithUniqueID:", n); m(n, "release"); }
    if (!device) { if (error) *error = "camera not found"; return nullptr; }
    auto cam = std::make_unique<AppleCamera>(); if (!cam->open(device, cfg, sink, error)) return nullptr; return cam;
}
}
