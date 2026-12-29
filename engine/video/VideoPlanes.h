// What the parts that fill frames with engine/fledge/video_planes.fdg share. Only for .cpp files, and not for those of Apple (VideoCodecPlatform.h).
#pragma once
#include "VideoCodecPlatform.h"
#include "engine/fledge/Call.h"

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

} // namespace nemi::video
