// The code of VideoColor.h is Fledge (engine/fledge/video_colour.fdg).
#include "VideoColor.h"

#include "engine/fledge/Call.h"

namespace nemi::video {
using namespace fledge::detail;

namespace {
bool fits(int w, int h, size_t have) { return w > 0 && h > 0 && have >= size_t(w) * size_t(h) && size_t(w) * size_t(h) <= kMost; }
Items all(const std::vector<uint8_t>& bytes) { return items(std::span(bytes)); }
fl_arr_int pixels(std::span<const uint32_t> rgba, int w, int h) { return view(rgba.first(size_t(w) * size_t(h))); }
FromYuv rule(const YuvToRgbCoefficients& k) { return value(k); }
static_assert(sizeof(FromYuv) == sizeof(YuvToRgbCoefficients) && offsetof(FromYuv, bu) == offsetof(YuvToRgbCoefficients, bu));
static_assert(sizeof(ToYuv) == sizeof(RgbToYuvCoefficients) && offsetof(ToYuv, vb) == offsetof(RgbToYuvCoefficients, vb));
}

YuvToRgbCoefficients yuvToRgbCoefficients(YuvColorSpace cs) {
    return value(nemi_fdg_video_from_yuv(cs.matrix == YuvMatrix::Bt601, cs.range == YuvRange::Limited));
}
RgbToYuvCoefficients rgbToYuvCoefficients(YuvColorSpace cs) {
    return value(nemi_fdg_video_to_yuv(cs.matrix == YuvMatrix::Bt601, cs.range == YuvRange::Limited));
}
uint32_t yuvToRgbaPixel(int32_t y, int32_t u, int32_t v, const YuvToRgbCoefficients& k) {
    return uint32_t(nemi_fdg_video_pixel(y, u, v, rule(k)));
}

bool yuvToRgba(const YuvImage& img, std::span<uint32_t> rgba) {
    if (!img.valid() || !fits(img.width, img.height, rgba.size())) return false;
    nemi_fdg_video_rgba(all(img.y), all(img.u), all(img.v), img.width, img.height, img.strideY, img.strideC,
                        img.layout == YuvLayout::I420, rule(yuvToRgbCoefficients(img.colorSpace)), pixels(rgba, img.width, img.height));
    return true;
}

bool rgbaToNv12(std::span<const uint32_t> rgba, int w, int h, YuvImage& out) {
    if (!fits(w, h, rgba.size())) return false;
    out = YuvImage::allocate(w, h, YuvLayout::Nv12, out.colorSpace);
    nemi_fdg_video_nv12(pixels(rgba, w, h), w, h, value(rgbToYuvCoefficients(out.colorSpace)), all(out.y), all(out.u), out.strideY, out.strideC);
    return true;
}

uint32_t halvePixel(uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    return uint32_t(nemi_fdg_video_middle(int32_t(a), int32_t(b), int32_t(c), int32_t(d)));
}

bool rgbaHalve(std::span<const uint32_t> rgba, int w, int h, std::vector<uint32_t>& out) {
    if (!fits(w, h, rgba.size())) return false;
    out.resize(size_t((w + 1) / 2) * size_t((h + 1) / 2));
    nemi_fdg_video_halve(pixels(rgba, w, h), w, h, view(out));
    return true;
}

void rgbaNearest(std::span<const uint32_t> rgba, int w, int h, std::span<uint32_t> out, int outW, int outH) {
    if (fits(w, h, rgba.size()) && fits(outW, outH, out.size())) nemi_fdg_video_nearest(pixels(rgba, w, h), w, h, view(out), outW, outH);
}

} // namespace nemi::video
