// GPU twin of REEL color conversion (VideoColor.h): Vulkan, GLES 3.1 and Metal from one shader body.
// Integer arithmetic identical to the CPU reference, so the result is bit-identical (BitExact in
// engine/compute/ComputeTwinCatalog.h): video.yuv_to_rgb, video.rgb_to_nv12 and video.rgba_halve.
//
// Buffers (uint words, four samples per word, byte 0 in the low bits):
//   yuvToRgba: Y plane, chroma (NV12: interleaved UV; I420: U plane followed by V plane at vOffset bytes), RGBA out.
//   rgbaToNv12: RGBA in, Y plane out (strideY*height bytes), UV out (strideC*chromaHeight bytes).
//   rgbaHalve: RGBA in (width x height), RGBA out (ceil(width/2) x ceil(height/2)), 2x2 box.
// Large images are dispatched in slices of at most spatial::kMaxGpuQueryEntries threads (4K frames included).
#pragma once
#include "VideoColor.h"
#include "engine/compute/shaders/generated/video_colors.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>

namespace nemi::video {

struct alignas(16) GpuVideoColorParams {
    std::array<int32_t, 4> dims{};   // width, height, strideY, strideC (bytes)
    std::array<int32_t, 4> a{};      // to RGB: layout (0 NV12, 1 I420), vOffset, yOffset, yScale | to YUV: yr, yg, yb, yOffset
    std::array<int32_t, 4> b{};      // to RGB: rv, gu, gv, bu | to YUV: ur, ug, ub, 0
    std::array<int32_t, 4> c{};      // to RGB: first thread, 0.. | to YUV: vr, vg, vb, first thread
};

class GpuVideoColor {
    spatial::GpuKernelSet set_;
    template<class Slice> static bool sliced(uint32_t total, Slice&& slice) {
        for (uint32_t first = 0; first < total; first += spatial::kMaxGpuQueryEntries)
            if (!slice(first, std::min<uint32_t>(spatial::kMaxGpuQueryEntries, total - first))) return false;
        return true;
    }
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::video_colors::toRgba(), compute::video_colors::toBrightness(), compute::video_colors::toColours(),
             compute::video_colors::halve()}, "REEL video color");
    }
    bool ready(const gfx::Device& d) const { return set_.ready(d); }

    // Y/chroma planes as produced by YuvImage (strides multiples of 4) -> one RGBA8 word per pixel.
    bool yuvToRgba(gfx::Device& d, gfx::BufferHandle y, gfx::BufferHandle chroma, gfx::BufferHandle rgba, int width,
                   int height, int strideY, int strideC, YuvLayout layout, YuvColorSpace cs) {
        if (!set_.ready(d) || !d.frameSerial() || width <= 0 || height <= 0 || strideY < width || (strideY & 3) ||
            (strideC & 3) || !spatial::gpuBuffersDistinct({y, chroma, rgba})) return false;
        const int ch = chromaHeight(height);
        const size_t cBytes = size_t(strideC) * size_t(ch) * (layout == YuvLayout::I420 ? 2 : 1);
        using spatial::gpu_query_detail::bufferFits;
        const uint64_t pixels = uint64_t(width) * uint64_t(height);
        if (pixels > 0x7fffffffu || !bufferFits(d, y, size_t(strideY) * size_t(height)) || !bufferFits(d, chroma, cBytes) ||
            !bufferFits(d, rgba, size_t(pixels) * 4)) return false;
        const auto k = yuvToRgbCoefficients(cs);
        GpuVideoColorParams p;
        p.dims = {width, height, strideY, strideC};
        p.a = {layout == YuvLayout::I420 ? 1 : 0, strideC * ch, k.yOffset, k.yScale};
        p.b = {k.rv, k.gu, k.gv, k.bu};
        return sliced(uint32_t(pixels), [&](uint32_t first, uint32_t n) {
            p.c = {int32_t(first), 0, 0, 0};
            return set_.encode(d, 0, {y, chroma, rgba}, &p, sizeof p, n);
        });
    }

    // RGBA8 words -> NV12 planes with strides yuvStride(width) and yuvStride(2*chromaWidth(width)).
    bool rgbaToNv12(gfx::Device& d, gfx::BufferHandle rgba, gfx::BufferHandle y, gfx::BufferHandle uv, int width,
                    int height, YuvColorSpace cs) {
        if (!set_.ready(d) || !d.frameSerial() || width <= 0 || height <= 0 || !spatial::gpuBuffersDistinct({rgba, y, uv}))
            return false;
        const int strideY = yuvStride(width), strideC = yuvStride(2 * chromaWidth(width)), ch = chromaHeight(height);
        using spatial::gpu_query_detail::bufferFits;
        const uint64_t pixels = uint64_t(width) * uint64_t(height);
        if (pixels > 0x7fffffffu || !bufferFits(d, rgba, size_t(pixels) * 4) || !bufferFits(d, y, size_t(strideY) * size_t(height)) ||
            !bufferFits(d, uv, size_t(strideC) * size_t(ch))) return false;
        const auto k = rgbToYuvCoefficients(cs);
        GpuVideoColorParams p;
        p.dims = {width, height, strideY, strideC};
        p.a = {k.yr, k.yg, k.yb, k.yOffset};
        p.b = {k.ur, k.ug, k.ub, 0};
        const bool lum = sliced(uint32_t(strideY / 4) * uint32_t(height), [&](uint32_t first, uint32_t n) {
            p.c = {k.vr, k.vg, k.vb, int32_t(first)};
            return set_.encode(d, 1, {rgba, y}, &p, sizeof p, n);
        });
        return lum && sliced(uint32_t(strideC / 4) * uint32_t(ch), [&](uint32_t first, uint32_t n) {
            p.c = {k.vr, k.vg, k.vb, int32_t(first)};
            return set_.encode(d, 2, {rgba, uv}, &p, sizeof p, n);
        });
    }

    // RGBA8 words (width x height) -> ceil(width/2) x ceil(height/2) words, 2x2 box (rgbaHalve in VideoColor.h).
    bool rgbaHalve(gfx::Device& d, gfx::BufferHandle src, gfx::BufferHandle dst, int width, int height) {
        if (!set_.ready(d) || !d.frameSerial() || width <= 0 || height <= 0 || !spatial::gpuBuffersDistinct({src, dst}))
            return false;
        const uint64_t pixels = uint64_t(width) * uint64_t(height), out = uint64_t((width + 1) / 2) * uint64_t((height + 1) / 2);
        using spatial::gpu_query_detail::bufferFits;
        if (pixels > 0x7fffffffu || !bufferFits(d, src, size_t(pixels) * 4) || !bufferFits(d, dst, size_t(out) * 4)) return false;
        GpuVideoColorParams p;
        p.dims = {width, height, 0, 0};
        return sliced(uint32_t(out), [&](uint32_t first, uint32_t n) {
            p.c = {int32_t(first), 0, 0, 0};
            return set_.encode(d, 3, {src, dst}, &p, sizeof p, n);
        });
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::video
