// Checked Vulkan status mirror in the existing four-buffer PBR ABI.
// One physical node follows the logical BVH. Only its uint meta.x is read.
#pragma once
#include <cstddef>
#include <limits>

namespace aiverse::render {
struct GiGpuCasterStatusTail {
    size_t physicalNodes=0,statusOffset=0;
};
constexpr bool giGpuCasterStatusTail(size_t nodes,size_t stride,size_t metaOffset,
                                    GiGpuCasterStatusTail& out)noexcept{
    if(!nodes||stride<4||stride%4||metaOffset%4||metaOffset>stride-4||
       nodes>=std::numeric_limits<size_t>::max()/stride)return false;
    out={nodes+1,nodes*stride+metaOffset};return true;
}
} // namespace aiverse::render
