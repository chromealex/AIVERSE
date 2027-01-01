// Modeling library: GPU twins of the model-from-a-picture kernels (ImageMatch.h), one body each for Vulkan / GLES 3.1 /
// Metal.
//  - raster (catalog modeling.view_raster, Tolerance): one thread per pixel loops over the screen triangles with the
//    same bounds test, edge functions and depth rule as rasterizeView (nearest z, ties keep the lower index). Edge
//    functions may round differently under fused multiply-add, so pixels exactly on a shared edge can pick the
//    neighbouring triangle: check <= 0.5% differing triangle ids (all on coverage edges) and depth error <= 1e-5.
//  - classify + compare (catalog modeling.silhouette_match, BitExact): integer colour distance per picture pixel, then
//    per model pixel the class (both / model only / picture only) with atomic class counts and per-row / per-column
//    extents. Results equal classifySilhouettePixel / compareMasks bit for bit.
// Fixture: tests/render/compute_gpu_modeling_image_fixture.h.
#pragma once
#include "ImageMatch.h"
#include "engine/compute/shaders/generated/picture_match.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <vector>

namespace nemi::modeling {

struct alignas(16) GpuImageMatchParams {
    std::array<uint32_t, 4> info{};    // raster: width, height, triangles; classify: count, alpha mode, background, threshold^2;
                                       // compare: width, height, picture width, 0
    std::array<uint32_t, 4> extra{};   // classify: alpha threshold
};

// Buffer layouts: triangles as 4 vec4 each (ScreenTriangle); depth (float bits, +inf = empty) and ids (0xffffffff =
// empty) one uint per pixel; RGBA8 packed one uint per picture pixel; masks one uint per pixel; rows / cols 4 uint each,
// initialised to {0xffffffff, 0, 0xffffffff, 0}; counts 4 uint initialised to 0.
inline std::vector<std::array<float, 4>> gpuImagePackTriangles(const std::vector<ScreenTriangle>& t) {
    std::vector<std::array<float, 4>> out(t.size() * 4);
    for (size_t i = 0; i < t.size(); ++i)
        for (size_t k = 0; k < 4; ++k) out[i * 4 + k] = t[i][k];
    return out;
}
inline std::vector<uint32_t> gpuImageExtentsInit(size_t lines) {
    std::vector<uint32_t> out(lines * 4, 0);
    for (size_t i = 0; i < lines; ++i) out[i * 4] = out[i * 4 + 2] = 0xffffffffu;
    return out;
}

class GpuImageMatch {
    spatial::GpuKernelSet set_;
    enum K { Raster, Classify, Compare };
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 8); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::picture_match::draw(), compute::picture_match::mask(), compute::picture_match::compare()}, "GPU modeling image match");
    }
    bool raster(gfx::Device& d, gfx::BufferHandle tris, gfx::BufferHandle depth, gfx::BufferHandle ids, uint32_t triangles, uint32_t width,
                uint32_t height) {
        const uint64_t pixels = uint64_t(width) * height;
        if (!set_.ready(d) || !d.frameSerial() || !triangles || !pixels || pixels > spatial::kMaxGpuQueryEntries ||
            !spatial::gpuBuffersDistinct({tris, depth, ids}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, tris, size_t(triangles) * 64) || !bufferFits(d, depth, size_t(pixels) * 4) || !bufferFits(d, ids, size_t(pixels) * 4))
            return false;
        GpuImageMatchParams p;
        p.info = {width, height, triangles, 0};
        return set_.encode(d, Raster, {tris, depth, ids}, &p, sizeof p, uint32_t(pixels));
    }
    bool classify(gfx::Device& d, gfx::BufferHandle rgba, gfx::BufferHandle mask, uint32_t count, const ClassifyParams& c) {
        if (!set_.ready(d) || !d.frameSerial() || !count || count > spatial::kMaxGpuQueryEntries || !spatial::gpuBuffersDistinct({rgba, mask}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, rgba, size_t(count) * 4) || !bufferFits(d, mask, size_t(count) * 4)) return false;
        GpuImageMatchParams p;
        p.info = {count, c.alphaMode, c.background, c.threshold2};
        p.extra = {c.alphaThreshold, 0, 0, 0};
        return set_.encode(d, Classify, {rgba, mask}, &p, sizeof p, count);
    }
    bool compare(gfx::Device& d, gfx::BufferHandle modelMask, gfx::BufferHandle pictureMask, gfx::BufferHandle mapX, gfx::BufferHandle mapY,
                 gfx::BufferHandle classes, gfx::BufferHandle counts, gfx::BufferHandle rows, gfx::BufferHandle cols, uint32_t width,
                 uint32_t height, uint32_t pictureWidth, uint32_t pictureHeight) {
        const uint64_t pixels = uint64_t(width) * height;
        if (!set_.ready(d) || !d.frameSerial() || !pixels || pixels > spatial::kMaxGpuQueryEntries || !pictureWidth || !pictureHeight ||
            !spatial::gpuBuffersDistinct({modelMask, pictureMask, mapX, mapY, classes, counts, rows, cols}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, modelMask, size_t(pixels) * 4) || !bufferFits(d, pictureMask, size_t(pictureWidth) * pictureHeight * 4) ||
            !bufferFits(d, mapX, size_t(width) * 4) || !bufferFits(d, mapY, size_t(height) * 4) || !bufferFits(d, classes, size_t(pixels) * 4) ||
            !bufferFits(d, counts, 16) || !bufferFits(d, rows, size_t(height) * 16) || !bufferFits(d, cols, size_t(width) * 16))
            return false;
        GpuImageMatchParams p;
        p.info = {width, height, pictureWidth, 0};
        return set_.encode(d, Compare, {modelMask, pictureMask, mapX, mapY, classes, counts, rows, cols}, &p, sizeof p, uint32_t(pixels));
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::modeling
