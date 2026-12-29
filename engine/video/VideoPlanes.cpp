// Planes of system buffers as frames (engine/fledge/video_planes.fdg).
// GPU-TWIN: exempt — plane copies between system buffers and frames (I/O), as VideoCodecPlatform.h.
#include "VideoPlanes.h"

namespace nemi::video {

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
