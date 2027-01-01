// REEL video color conversion, the CPU reference (docs/video.md). The code is Fledge: engine/fledge/video_colour.fdg.
//
// YUV (BT.601 / BT.709, limited or full range, NV12 or I420) to RGBA8, and RGBA8 to NV12 for encoders, and the
// 2x2 box halving of RGBA8 pictures that clip recording uses to fit large frames (video.rgba_halve).
// Integer arithmetic only (coefficients in 1/16384 units, round half up, clamp), so the GPU twin in
// GpuVideoColor.h produces the same bits; it is listed as BitExact in engine/compute/ComputeTwinCatalog.h.
//
// Plane layout (shared with the twin): rows top-down; the Y plane stride and the chroma stride are given in
// bytes and are multiples of 4 for GPU buffers (yuvStride()). Chroma is sampled at 2x2 (4:2:0). Pixels past the
// right/bottom image edge (row padding, odd sizes) repeat the last column/row.
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::video {

enum class YuvMatrix : uint8_t { Bt601, Bt709 };
enum class YuvRange : uint8_t { Limited, Full };
enum class YuvLayout : uint8_t { Nv12, I420 };

struct YuvColorSpace {
    YuvMatrix matrix = YuvMatrix::Bt709;
    YuvRange range = YuvRange::Limited;
    friend bool operator==(const YuvColorSpace&, const YuvColorSpace&) = default;
};

// Integer coefficients in 1/16384 units; the GPU twin receives exactly these numbers as uniforms.
struct YuvToRgbCoefficients {
    int32_t yOffset, yScale;       // Y' = (Y - yOffset) * yScale
    int32_t rv, gu, gv, bu;        // R += rv*V', G -= gu*U' + gv*V', B += bu*U' (U', V' centred on 128)
};
struct RgbToYuvCoefficients {
    int32_t yr, yg, yb, yOffset;   // Y = (yr*R + yg*G + yb*B) / 16384 + yOffset
    int32_t ur, ug, ub;            // U = (ur*R + ug*G + ub*B) / 16384 + 128
    int32_t vr, vg, vb;            // V = (vr*R + vg*G + vb*B) / 16384 + 128
};

YuvToRgbCoefficients yuvToRgbCoefficients(YuvColorSpace cs);
RgbToYuvCoefficients rgbToYuvCoefficients(YuvColorSpace cs);

// Byte stride rounded up to a multiple of 4 (one GPU word holds four samples).
constexpr int yuvStride(int bytesPerRow) { return (bytesPerRow + 3) & ~3; }
constexpr int chromaWidth(int width) { return (width + 1) / 2; }
constexpr int chromaHeight(int height) { return (height + 1) / 2; }

// A 4:2:0 image in CPU memory. Nv12: plane 1 holds interleaved U,V (stride >= 2*chromaWidth), plane 2 unused.
// I420: plane 1 = U, plane 2 = V (stride >= chromaWidth).
struct YuvImage {
    int width = 0, height = 0;
    YuvLayout layout = YuvLayout::Nv12;
    YuvColorSpace colorSpace{};
    int strideY = 0, strideC = 0;
    std::vector<uint8_t> y, u, v;   // Nv12 uses y and u (UV interleaved)

    bool valid() const {
        if (width <= 0 || height <= 0 || strideY < width) return false;
        const int cw = chromaWidth(width), ch = chromaHeight(height);
        if (y.size() < size_t(strideY) * size_t(height)) return false;
        if (layout == YuvLayout::Nv12) return strideC >= 2 * cw && u.size() >= size_t(strideC) * size_t(ch);
        return strideC >= cw && u.size() >= size_t(strideC) * size_t(ch) && v.size() >= size_t(strideC) * size_t(ch);
    }
    static YuvImage allocate(int w, int h, YuvLayout layout, YuvColorSpace cs) {
        YuvImage img;
        img.width = w; img.height = h; img.layout = layout; img.colorSpace = cs;
        img.strideY = yuvStride(w);
        img.strideC = yuvStride(layout == YuvLayout::Nv12 ? 2 * chromaWidth(w) : chromaWidth(w));
        img.y.assign(size_t(img.strideY) * size_t(h), 0);
        img.u.assign(size_t(img.strideC) * size_t(chromaHeight(h)), 128);
        if (layout == YuvLayout::I420) img.v.assign(img.u.size(), 128);
        return img;
    }
};

// One pixel; rounding: (sum + 8192) >> 14 (arithmetic shift, identical in GLSL/MSL).
uint32_t yuvToRgbaPixel(int32_t y, int32_t u, int32_t v, const YuvToRgbCoefficients& k);

// YUV 4:2:0 -> tightly packed RGBA8 (little-endian R,G,B,A bytes), nearest chroma sample.
bool yuvToRgba(const YuvImage& img, std::span<uint32_t> rgba);

// RGBA8 -> NV12. Every byte of both planes is written, including row padding (edge repeat), so CPU and GPU
// outputs compare byte for byte. Chroma: sum of the 2x2 block in 1/16384 units, then (sum + 2*16384) >> 16.
bool rgbaToNv12(std::span<const uint32_t> rgba, int w, int h, YuvImage& out);

// RGBA8 -> half size (2x2 box, per channel (a+b+c+d+2)>>2, alpha included). The output is ceil(w/2) x ceil(h/2);
// past the right/bottom edge the last column/row repeats (odd sizes). Integer only: the twin in GpuVideoColor.h
// matches bit for bit (video.rgba_halve).
uint32_t halvePixel(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
bool rgbaHalve(std::span<const uint32_t> rgba, int w, int h, std::vector<uint32_t>& out);

// Another size, each pixel from the nearest one (a window that changed its size while it is recorded).
void rgbaNearest(std::span<const uint32_t> rgba, int w, int h, std::span<uint32_t> out, int outW, int outH);

} // namespace nemi::video
