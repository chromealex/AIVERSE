#pragma once
// MIMIC (video mocap) — image side of top-down pose estimation: the person crop, the model input tensor and the
// decoding of the model output back to image pixels. Model independent (no neural runtime here); the network itself
// runs in SYNAPSE (NeuralPoseEstimator.h).
//
//   cropToTensor   crop box (display pixels, any rotation of the stored picture) → NCHW float tensor, bilinear,
//                  pixels outside the picture are 0 before normalisation, (v - mean) / std per channel, RGB or BGR.
//   decodeHeatmaps (K, H, W) heatmaps → argmax per keypoint (first maximum), quarter-pixel step toward the larger
//                  neighbour (HRNet / ViTPose convention), score = peak value.
//   decodeSimcc    (K, Wx) + (K, Hy) 1D classifications (RTMPose / RTMW) → argmax / split ratio, score = the
//                  smaller of the two peaks.
//   boxFromKeypoints  next frame's crop from this frame's confident keypoints (tracking without a detector).
// Coordinates: display pixels, rows top-down (as estimators report them); toCaptureFrame flips Y for image tracks.
// Pixel centres are at integer coordinates; tensor pixel u has its centre at display x = cx - w / 2 + (u + 0.5) * w / W.
//
// GPU twins: GpuPoseImage.h (crop, both decoders; tolerance / exact argmax).
#include "engine/animation/capture/CaptureSkeleton.h"
#include <algorithm>
#include <array>
#include "engine/animation/fledge/Capture.h"
#include "engine/fledge/InPlace.h"
#include <cstdint>
#include <vector>

namespace nemi::animation::capture {

// One picture as the decoder delivers it: RGBA8 words (R in the low byte), rows top-down, plus the display rotation
// (clockwise degrees: 0, 90, 180, 270) that turns the stored picture upright.
struct ImageView {
    const uint32_t* rgba = nullptr;
    int width = 0, height = 0;   // stored size
    int rotation = 0;
    int64_t ptsUs = 0;
    int displayWidth() const { return rotation == 90 || rotation == 270 ? height : width; }
    int displayHeight() const { return rotation == 90 || rotation == 270 ? width : height; }
};

struct CropBox {
    float cx = 0, cy = 0, w = 0, h = 0;   // display pixels
    bool valid() const { return w > 0 && h > 0; }
};

struct TensorSpec {
    int width = 192, height = 256;                        // model input (W, H)
    std::array<float, 3> mean{123.675f, 116.28f, 103.53f}; // ImageNet in 0..255 (mmpose / RTMPose)
    std::array<float, 3> stdev{58.395f, 57.12f, 57.375f};
    bool bgr = false;                                      // channel 0 = blue
};

// Grows the box to the tensor aspect (W / H) and scales it by `padding` (mmpose top-down: 1.25).
inline CropBox fitAspect(CropBox b, float aspect, float padding = 1.f) {
    fledge::captureFit(fledge::inPlace<float, 4>(b), aspect, padding);
    return b;
}
inline CropBox fullFrameBox(const ImageView& img, const TensorSpec& t) {
    const CropBox b{0.5f * float(img.displayWidth()) - 0.5f, 0.5f * float(img.displayHeight()) - 0.5f, float(img.displayWidth()),
                    float(img.displayHeight())};
    return fitAspect(b, float(t.width) / float(t.height), 1.f);
}

// Bounding box of the keypoints with confidence >= minConfidence, fitted and padded; invalid with fewer than minPoints.
inline CropBox boxFromKeypoints(const std::vector<float3>& points, const std::vector<float>& confidence, float minConfidence,
                                int minPoints, const TensorSpec& t, float padding = 1.25f) {
    CropBox b;
    fledge::captureAround({points.empty() ? nullptr : &points[0].x, points.size() * 3}, confidence, minConfidence, minPoints, float(t.width) / float(t.height), padding,
                          fledge::inPlace<float, 4>(b));
    return b;
}

inline fledge::CapturePicture pictureOf(const ImageView& img) {
    return {{img.rgba, size_t(std::max(img.width, 0)) * size_t(std::max(img.height, 0))}, img.width, img.height, img.rotation};
}

// Bilinear sample of channel c (0 = R) at display coordinates; outside the picture = 0.
inline float sampleDisplay(const ImageView& img, float xd, float yd, int c) { return fledge::captureColour(pictureOf(img), xd, yd, c); }

// Tensor pixel (u, v) → display pixel.
inline float tensorToDisplayX(const CropBox& b, const TensorSpec& t, float u) { return b.cx - 0.5f * b.w + (u + 0.5f) * b.w / float(t.width); }
inline float tensorToDisplayY(const CropBox& b, const TensorSpec& t, float v) { return b.cy - 0.5f * b.h + (v + 0.5f) * b.h / float(t.height); }

// NCHW tensor (3 x H x W floats) of the crop.
inline void cropToTensor(const ImageView& img, const CropBox& box, const TensorSpec& t, float* out) {
    fledge::captureCrop(pictureOf(img), std::span<const float, 4>(&box.cx, 4), t.width, t.height, t.mean, t.stdev, t.bgr, {out, size_t(t.width) * size_t(t.height) * 3});
}

struct DecodedKeypoint { float u = 0, v = 0, score = 0; };   // tensor pixels

inline std::vector<DecodedKeypoint> decodeHeatmaps(const float* hm, int K, int H, int W, const TensorSpec& t) {
    std::vector<DecodedKeypoint> out(size_t(std::max(K, 0)));
    fledge::captureMaps({hm, out.size() * size_t(W) * size_t(H)}, int(out.size()), H, W, t.width, t.height, {reinterpret_cast<float*>(out.data()), out.size() * 3});
    return out;
}

inline std::vector<DecodedKeypoint> decodeSimcc(const float* sx, const float* sy, int K, int Wx, int Hy, float ratio) {
    std::vector<DecodedKeypoint> out(size_t(std::max(K, 0)));
    fledge::captureLines({sx, out.size() * size_t(Wx)}, {sy, out.size() * size_t(Hy)}, int(out.size()), Wx, Hy, ratio, {reinterpret_cast<float*>(out.data()), out.size() * 3});
    return out;
}

} // namespace nemi::animation::capture
