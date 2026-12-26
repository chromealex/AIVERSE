// GPU twin of the moving slopes of GroundField (world.ground_slide): Vulkan, GLES 3.1 and Metal from one body, integers only, the same bits
// as groundSlide(). Presses stay on the CPU: a handful of small patches a tick, each needs the ground the one before left.
//
//   GpuGround gpu; gpu.initialize(device);
//   gpu.encode(device, {height, top, next}, field, moves);   // `moves` moves; the result is in `height` when moves is even, else in `next`
//
// Buffers: one int per cell.
#pragma once
#include "SoftGround.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <string>

namespace aiverse::ground {

struct alignas(16) GpuGroundParams { std::array<int32_t, 4> size{}, limit{}; };       // size, first thread; straight, corner

namespace gpu_ground_detail {
inline constexpr char kParams[] = "ivec4 size; ivec4 limit;";
inline constexpr char kSlide[] = R"S(
    int c=int(i)+p.size.z,w=p.size.x,d=p.size.y;
    if(c>=w*d)return;
    int x=c%w,z=c/w,own=height[c],sum=0;
    for(int k=0;k<9;++k){
        int dx=k%3-1,dz=k/3-1;
        if(dx==0&&dz==0)continue;
        bool side=dx==0||dz==0;
        int up=height[clamp(x+dx,0,w-1)+w*clamp(z+dz,0,d-1)]-own,limit=side?p.limit.x:p.limit.y,s=side?3:4;
        sum+=(max(up-limit,0)>>s)-(max(-up-limit,0)>>s);
    }
    next[c]=own+sum;
    top[c]=max(top[c]+min(sum,0),own+sum);
)S";
inline std::string slide(bool metal) { return spatial::gpuKernelSource(metal, {{"int", "height"}, {"int", "top", false}, {"int", "next", false}}, kParams, "", kSlide); }
} // namespace gpu_ground_detail

class GpuGround {
public:
    struct Buffers { gfx::BufferHandle height, top, next; };
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {{gpu_ground_detail::slide(true), gpu_ground_detail::slide(false), 3}}, "Soft ground"); }
    // False: nothing was changed, use the CPU.
    bool encode(gfx::Device& d, const Buffers& b, const GroundField& f, int moves = 1) {
        using spatial::gpu_query_detail::bufferFits;
        const size_t n = f.cells();
        if (moves < 1 || !set_.ready(d) || !d.frameSerial() || !spatial::gpuBuffersDistinct({b.height, b.top, b.next}) || !bufferFits(d, b.height, n * 4) || !bufferFits(d, b.top, n * 4) || !bufferFits(d, b.next, n * 4)) return false;
        GpuGroundParams p;
        p.limit = {f.straightLimit(), f.cornerLimit(), 0, 0};
        for (int move = 0; move < moves; ++move) for (size_t first = 0; first < n; first += spatial::kMaxGpuQueryEntries) {
            p.size = {f.config().size[0], f.config().size[1], int32_t(first), 0};
            const auto threads = uint32_t(std::min<size_t>(spatial::kMaxGpuQueryEntries, n - first));
            if (!set_.encode(d, 0, {move & 1 ? b.next : b.height, b.top, move & 1 ? b.height : b.next}, &p, sizeof p, threads)) return false;
        }
        return true;
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }

private:
    spatial::GpuKernelSet set_;
};

} // namespace aiverse::ground
