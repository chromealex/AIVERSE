// REEL platform codec backends (docs/video.md, stage V3): factory declarations and the shared plane copy every
// backend uses to turn a system decoder's output buffer into a VideoFrame (engine/fledge/video_planes.fdg).
//
// One file per platform, compiled only there (CMake): engine/video/apple/VideoCodecApple.cpp (VideoToolbox +
// AudioToolbox), engine/video/android/VideoCodecAndroid.cpp (NDK AMediaCodec), engine/video/windows/
// VideoCodecWindows.cpp (Media Foundation), engine/video/web/VideoCodecWeb.cpp (WebCodecs); the encoders (stage V4)
// next to them in VideoEncoder<Platform>.cpp. VideoCodec.cpp lists the backends of the build in priority order.
//
// GPU-TWIN: exempt — plane copies between system buffers and frames (I/O); the per-pixel colour conversion that
// follows runs in VideoColor.h / GpuVideoColor.h.
#pragma once
#include "VideoCodec.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstring>

namespace nemi::video {

// An empty NV12 frame, and views of planes for engine/fledge/video_planes.fdg.
inline VideoFrame nv12Room(int w, int h, YuvColorSpace cs, int64_t ptsUs) {
    VideoFrame f;
    f.width = w; f.height = h; f.ptsUs = ptsUs;
    f.layout = PixelLayout::Nv12;
    f.yuv = YuvImage::allocate(w, h, YuvLayout::Nv12, cs);
    return f;
}
inline fl_arr_u8 planeView(const uint8_t* p, size_t stride, int rows) { return {const_cast<uint8_t*>(p), int64_t(stride) * rows}; }
inline fl_arr_u8 planeView(std::vector<uint8_t>& p) { return {p.data(), int64_t(p.size())}; }

// Copies an 8-bit NV12 (or NV21 with `swapUv`) picture with arbitrary source strides into an NV12 frame.
inline VideoFrame nv12Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride,
                            const uint8_t* uvPlane, size_t uvStride, int64_t ptsUs, bool swapUv = false) {
    VideoFrame f = nv12Room(w, h, cs, ptsUs);
    const int cw = chromaWidth(w), ch = chromaHeight(h);
    nemi_fdg_video_rows(planeView(yPlane, yStride, h), int64_t(yStride), w, h, planeView(f.yuv.y), f.yuv.strideY);
    if (swapUv) nemi_fdg_video_swapped(planeView(uvPlane, uvStride, ch), int64_t(uvStride), cw, ch, planeView(f.yuv.u), f.yuv.strideC);
    else nemi_fdg_video_rows(planeView(uvPlane, uvStride, ch), int64_t(uvStride), 2 * cw, ch, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

// 16-bit little-endian semi-planar (P010 / P016: the sample in the high bits) -> 8-bit NV12 (rounded).
inline VideoFrame p010Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride,
                            const uint8_t* uvPlane, size_t uvStride, int64_t ptsUs) {
    VideoFrame f = nv12Room(w, h, cs, ptsUs);
    const int ch = chromaHeight(h);
    nemi_fdg_video_halved(planeView(yPlane, yStride, h), int64_t(yStride), w, h, planeView(f.yuv.y), f.yuv.strideY);
    nemi_fdg_video_halved(planeView(uvPlane, uvStride, ch), int64_t(uvStride), 2 * chromaWidth(w), ch, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

// Planar I420 with arbitrary strides -> NV12 frame.
inline VideoFrame i420Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride, const uint8_t* uPlane,
                            size_t uStride, const uint8_t* vPlane, size_t vStride, int64_t ptsUs) {
    VideoFrame f = nv12Room(w, h, cs, ptsUs);
    const int ch = chromaHeight(h);
    nemi_fdg_video_rows(planeView(yPlane, yStride, h), int64_t(yStride), w, h, planeView(f.yuv.y), f.yuv.strideY);
    nemi_fdg_video_paired(planeView(uPlane, uStride, ch), int64_t(uStride), planeView(vPlane, vStride, ch), int64_t(vStride),
                          chromaWidth(w), ch, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

// Packed YUYV 4:2:2 (webcams) -> NV12 frame (chroma of each row pair averaged).
inline VideoFrame yuyvFrame(int w, int h, YuvColorSpace cs, const uint8_t* data, size_t stride, int64_t ptsUs) {
    VideoFrame f = nv12Room(w, h, cs, ptsUs);
    nemi_fdg_video_webcam(planeView(data, stride, h), int64_t(stride), w, h, planeView(f.yuv.y), f.yuv.strideY, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

#if defined(__APPLE__) && defined(NEMI_VIDEO_APPLE)
std::unique_ptr<VideoDecoder> appleVideoDecoder(const Track& track);
std::unique_ptr<AudioDecoder> appleAudioDecoder(const Track& track);
std::unique_ptr<VideoEncoder> appleVideoEncoder(Codec codec);           // asynchronous (VideoEncoder::collect)
std::unique_ptr<AudioEncoder> appleAudioEncoder(Codec codec);
#endif
#if defined(__ANDROID__) && defined(NEMI_VIDEO_ANDROID)
std::unique_ptr<VideoDecoder> androidVideoDecoder(const Track& track);
std::unique_ptr<AudioDecoder> androidAudioDecoder(const Track& track);
std::unique_ptr<VideoEncoder> androidVideoEncoder(Codec codec);
std::unique_ptr<AudioEncoder> androidAudioEncoder(Codec codec);
#endif
#if defined(__EMSCRIPTEN__) && defined(NEMI_VIDEO_WEB)
std::unique_ptr<VideoDecoder> webVideoDecoder(const Track& track);   // asynchronous (VideoDecoder::collect)
std::unique_ptr<VideoEncoder> webVideoEncoder(Codec codec);           // asynchronous (VideoEncoder::collect)
std::unique_ptr<AudioEncoder> webAudioEncoder(Codec codec);
#endif
#if defined(_WIN32) && defined(NEMI_VIDEO_WINDOWS)
std::unique_ptr<VideoDecoder> windowsVideoDecoder(const Track& track);
std::unique_ptr<AudioDecoder> windowsAudioDecoder(const Track& track);
std::unique_ptr<VideoEncoder> windowsVideoEncoder(Codec codec);
std::unique_ptr<AudioEncoder> windowsAudioEncoder(Codec codec);
#endif

} // namespace nemi::video
