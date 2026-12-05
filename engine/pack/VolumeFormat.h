#pragma once
#include "Volume.h"
#include <bit>
#include <stdexcept>

namespace aiverse::volume::detail {
inline constexpr auto manifest="volume/index.bin";
inline void index(Archive& archive,Layout& layout) {
    uint32_t magic=0x314c4f56, version=1, edge=blockEdge;
    auto& s=layout.size;
    auto& p=layout.axes;
    auto scale=std::bit_cast<uint64_t>(layout.scale), offset=std::bit_cast<uint64_t>(layout.offset);
    archive(magic,version,edge,s.x,s.y,s.z,layout.channels,layout.frames,layout.scalar,
            p.origin,p.x,p.y,p.z,scale,offset);
    if (!archive.ok() || magic!=0x314c4f56 || version!=1 || edge!=blockEdge || archive.remaining())
        throw std::runtime_error("Invalid volume index or version");
    layout.scale=std::bit_cast<double>(scale);
    layout.offset=std::bit_cast<double>(offset);
    layout.validate();
}
inline size_t position(Size s,uint32_t x,uint32_t y,uint32_t z) {
    if (x>=s.x || y>=s.y || z>=s.z) throw std::out_of_range("Voxel outside volume");
    return (size_t(z)*s.y+y)*s.x+x;
}
} // namespace aiverse::volume::detail
