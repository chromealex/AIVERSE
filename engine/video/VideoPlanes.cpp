// Planes of system buffers as frames (engine/fledge/video_planes.fdg).
// GPU-TWIN: exempt — plane copies between system buffers and frames (I/O), as VideoCodecPlatform.h.
#include "VideoCodecPlatform.h"
#include "engine/fledge/Call.h"

namespace nemi::video {

namespace {
// An empty NV12 frame, and views of planes for engine/fledge/video_planes.fdg.
VideoFrame nv12Room(int w, int h, YuvColorSpace cs, int64_t ptsUs) {
    VideoFrame f;
    f.width = w; f.height = h; f.ptsUs = ptsUs;
    f.layout = PixelLayout::Nv12;
    f.yuv = YuvImage::allocate(w, h, YuvLayout::Nv12, cs);
    return f;
}
fl_arr_u8 planeView(const uint8_t* p, size_t stride, int rows) { return {const_cast<uint8_t*>(p), int64_t(stride) * rows}; }
fl_arr_u8 planeView(std::vector<uint8_t>& p) { return {p.data(), int64_t(p.size())}; }
} // namespace

VideoFrame nv12Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride,
                            const uint8_t* uvPlane, size_t uvStride, int64_t ptsUs, bool swapUv) {
    VideoFrame f = nv12Room(w, h, cs, ptsUs);
    const int cw = chromaWidth(w), ch = chromaHeight(h);
    nemi_fdg_video_rows(planeView(yPlane, yStride, h), int64_t(yStride), w, h, planeView(f.yuv.y), f.yuv.strideY);
    if (swapUv) nemi_fdg_video_swapped(planeView(uvPlane, uvStride, ch), int64_t(uvStride), cw, ch, planeView(f.yuv.u), f.yuv.strideC);
    else nemi_fdg_video_rows(planeView(uvPlane, uvStride, ch), int64_t(uvStride), 2 * cw, ch, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

VideoFrame p010Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride,
                            const uint8_t* uvPlane, size_t uvStride, int64_t ptsUs) {
    VideoFrame f = nv12Room(w, h, cs, ptsUs);
    const int ch = chromaHeight(h);
    nemi_fdg_video_halved(planeView(yPlane, yStride, h), int64_t(yStride), w, h, planeView(f.yuv.y), f.yuv.strideY);
    nemi_fdg_video_halved(planeView(uvPlane, uvStride, ch), int64_t(uvStride), 2 * chromaWidth(w), ch, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

VideoFrame i420Frame(int w, int h, YuvColorSpace cs, const uint8_t* yPlane, size_t yStride, const uint8_t* uPlane,
                            size_t uStride, const uint8_t* vPlane, size_t vStride, int64_t ptsUs) {
    VideoFrame f = nv12Room(w, h, cs, ptsUs);
    const int ch = chromaHeight(h);
    nemi_fdg_video_rows(planeView(yPlane, yStride, h), int64_t(yStride), w, h, planeView(f.yuv.y), f.yuv.strideY);
    nemi_fdg_video_paired(planeView(uPlane, uStride, ch), int64_t(uStride), planeView(vPlane, vStride, ch), int64_t(vStride),
                          chromaWidth(w), ch, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

VideoFrame yuyvFrame(int w, int h, YuvColorSpace cs, const uint8_t* data, size_t stride, int64_t ptsUs) {
    VideoFrame f = nv12Room(w, h, cs, ptsUs);
    nemi_fdg_video_webcam(planeView(data, stride, h), int64_t(stride), w, h, planeView(f.yuv.y), f.yuv.strideY, planeView(f.yuv.u), f.yuv.strideC);
    return f;
}

} // namespace nemi::video
