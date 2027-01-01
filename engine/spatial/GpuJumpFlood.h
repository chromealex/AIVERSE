#pragma once
#include "GpuQuery.h"
#include "JumpFlood.h"

namespace nemi::spatial {

// GPU Jump Flooding (SPATIUM stage 44): the passes of jumpFloodReference on
// Metal/Vulkan/GLES 3.1 compute, ping-ponging two id buffers.
//   clear (ids = none) -> seed (one thread per seed, atomicMin of its id in
//   its cell) -> one step pass per jumpFloodSteps(...) -> distance pass.
// Integer distances and the total (dist2, id) order make the GPU ids and
// dist2 bit-identical to jumpFloodReference on every backend.
struct GpuJumpFloodBuffers {
    gfx::BufferHandle seeds;      // GpuJumpFloodSeed per seed
    gfx::BufferHandle idsA,idsB;  // uint per cell (ping-pong)
    gfx::BufferHandle dist2;      // uint per cell
};

class GpuJumpFlood {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    bool initialize(gfx::Device& d);
    // Encodes clear, seed, every step and the distance pass (no completion).
    // `ids` receives idsA or idsB, whichever holds the final nearest-seed ids;
    // b.dist2 holds the squared distances. seedCount >= 1.
    bool run(gfx::Device& d,const GpuJumpFloodBuffers& b,const JumpFloodGrid& g,uint32_t seedCount,
             JumpFloodVariant variant,gfx::BufferHandle& ids);
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
