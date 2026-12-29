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
// The headers of the backends are not the place for Call.h: names of the Fledge library, such as Size and Style, are also names of Apple.
#pragma once
#include "VideoCodec.h"
#include <algorithm>
#include <cstring>

namespace nemi::video {

// Copies an 8-bit NV12 (or NV21 with `swapUv`) picture with arbitrary source strides into an NV12 frame.
VideoFrame nv12Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride, const uint8_t* uvPlane, size_t uvStride,
                     int64_t ptsUs, bool swapUv = false);
// 16-bit little-endian semi-planar (P010 / P016: the sample in the high bits) -> 8-bit NV12 (rounded).
VideoFrame p010Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride, const uint8_t* uvPlane, size_t uvStride, int64_t ptsUs);
// Planar I420 with arbitrary strides -> NV12 frame.
VideoFrame i420Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride, const uint8_t* uPlane, size_t uStride,
                     const uint8_t* vPlane, size_t vStride, int64_t ptsUs);
// Packed YUYV 4:2:2 (webcams) -> NV12 frame (chroma of each row pair averaged).
VideoFrame yuyvFrame(int w, int h, YuvColorSpace cs, const uint8_t* data, size_t stride, int64_t ptsUs);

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
