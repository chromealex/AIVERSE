// MIMIC (video mocap) — GPU twins of the pose-estimation image side (PoseImage.h), Vulkan / GLES 3.1 / Metal from one
// body each: the crop → NCHW tensor (bilinear, display rotation, mean / std, RGB / BGR; thread per tensor pixel) and
// the heatmap / SimCC decoders (thread per keypoint). The tensor can stay on the GPU for SYNAPSE's GPU backend.
//
// Check: Tolerance (presentation: estimator input / output, float). The argmax runs on the same floats and picks the
// same first maximum; the tensor differs only by contraction in the bilinear blend. Stated bounds (fixture
// tests/render/video_mocap_gpu_fixture.h): tensor <= 1e-4 (normalised units), keypoints <= 1e-4 tensor px, scores equal.
// Large tensors are dispatched in chunks of kMaxGpuQueryEntries threads.
#pragma once
#include "PoseImage.h"
#include "engine/compute/shaders/generated/pose_image.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>

namespace nemi::animation::capture {

struct alignas(16) GpuPoseImageParams {
    std::array<uint32_t, 4> info{};    // crop: tensor W, H, picture width, height; decode: K, H or Wx, W or Hy
    std::array<uint32_t, 4> info2{};   // crop: rotation, bgr, first thread, thread count; decode: -, -, first, count
    std::array<float, 4> box{};        // crop box (cx, cy, w, h); decode: tensor W, H, SimCC ratio
    std::array<float, 4> mean{};
    std::array<float, 4> stdev{};
};
static_assert(sizeof(GpuPoseImageParams) == 80);

class GpuPoseImage {
    spatial::GpuKernelSet set_;
    bool run(gfx::Device& d, size_t k, std::initializer_list<gfx::BufferHandle> b, uint32_t threads, GpuPoseImageParams p) {
        if (!set_.ready(d) || !d.frameSerial() || !threads || !spatial::gpuBuffersDistinct(b)) return false;
        for (uint32_t first = 0; first < threads; first += spatial::kMaxGpuQueryEntries) {
            const uint32_t count = std::min(spatial::kMaxGpuQueryEntries, threads - first);
            p.info2[2] = first; p.info2[3] = count;
            if (!set_.encode(d, k, b, &p, sizeof(p), count)) return false;
        }
        return true;
    }

public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::pose_image::crop(), compute::pose_image::peaks(), compute::pose_image::lines()}, "MIMIC pose image twins");
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }

    // rgba: one uint per stored pixel; out: 3 * W * H floats (NCHW).
    bool cropToTensor(gfx::Device& d, gfx::BufferHandle rgba, gfx::BufferHandle out, int width, int height, int rotation,
                      const CropBox& box, const TensorSpec& t) {
        if (width <= 0 || height <= 0 || t.width <= 0 || t.height <= 0 || !box.valid()) return false;
        GpuPoseImageParams p;
        p.info = {uint32_t(t.width), uint32_t(t.height), uint32_t(width), uint32_t(height)};
        p.info2[0] = uint32_t(rotation); p.info2[1] = t.bgr ? 1u : 0u;
        p.box = {box.cx, box.cy, box.w, box.h};
        p.mean = {t.mean[0], t.mean[1], t.mean[2], 0};
        p.stdev = {t.stdev[0], t.stdev[1], t.stdev[2], 1};
        return run(d, 0, {rgba, out}, uint32_t(t.width * t.height), p);
    }
    // out: K vec4 (u, v, score, 0) in tensor pixels.
    bool decodeHeatmaps(gfx::Device& d, gfx::BufferHandle heatmaps, gfx::BufferHandle out, int K, int H, int W, const TensorSpec& t) {
        if (K <= 0 || H <= 0 || W <= 0) return false;
        GpuPoseImageParams p;
        p.info = {uint32_t(K), uint32_t(H), uint32_t(W), 0};
        p.box = {float(t.width), float(t.height), 0, 0};
        return run(d, 1, {heatmaps, out}, uint32_t(K), p);
    }
    bool decodeSimcc(gfx::Device& d, gfx::BufferHandle sx, gfx::BufferHandle sy, gfx::BufferHandle out, int K, int Wx, int Hy, float ratio) {
        if (K <= 0 || Wx <= 0 || Hy <= 0 || ratio <= 0) return false;
        GpuPoseImageParams p;
        p.info = {uint32_t(K), uint32_t(Wx), uint32_t(Hy), 0};
        p.box = {0, 0, ratio, 0};
        return run(d, 2, {sx, sy, out}, uint32_t(K), p);
    }
};

} // namespace nemi::animation::capture
