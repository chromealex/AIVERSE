// The particles of an emitter: engine/fledge/particle_pool.fdg, here for C++. They live in storage buffers and are moved by the kernels of
// engine/compute/shaders/particles.fdg on Metal, Vulkan and OpenGL ES 3.1, or, as the "twin", by the same module on the processor: that is what
// SpectraFxHybridEmitter takes where there is no computing or where an asset asks for "cpu". Either way a picture of RGBA32F has place and life for
// the one that draws; no normal frame reads anything back. The twin copies only the living ones, the farthest first if there is a view, so it
// needs neither SpectraFxGpuCompaction nor SpectraFxGpuAlphaSort. An emitter is never moved by both in one frame.
#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>
#include "../gfx/Gfx.h"
#include "../render/Math3D.h"
#include "SpectraFxEvolutionKernel.h"
#include "SpectraFxCrystalIdentity.h"

namespace nemi::fx {

struct SpectraFxGpuSeed {
    render::float3 position{};
    render::float3 velocity{};
    float age = 0;
    float lifetime = 1;
};
struct SpectraFxGpuEnvironment {
    render::float3 acceleration{0,-9.81f,0};
    float damping = 1;
    bool collideGround = false; // a flat ground in the world; nothing else is run into
    bool reportImpacts = false; // read back later from Metal for up to 4096 slots; the twin knows them at once
    float groundHeight = 0;
    float restitution = 0.35f; // of the way up, 0 to 1
    float tangentRetention = 0.8f; // of the way along, 0 to 1
};

class SpectraFxGpuEvolution {
public:
    static constexpr uint32_t kMaxParticles = 65536;
    static constexpr uint32_t kTextureWidth = 256;
    static constexpr size_t kTwinRing = 3;
    struct TwinImpact { uint32_t slot; render::float3 position; };

    SpectraFxGpuEvolution();
    ~SpectraFxGpuEvolution(); // shutdown() goes before the end of the device
    SpectraFxGpuEvolution(const SpectraFxGpuEvolution&) = delete;
    SpectraFxGpuEvolution& operator=(const SpectraFxGpuEvolution&) = delete;

    // `sharedCompute` stays with its owner, who outlives this.
    bool initCapacity(gfx::Device& device,uint32_t capacity,bool enableImpactEvents=false,gfx::ComputeHandle sharedCompute={},
                      bool cpuTwin=false,bool crystalIdentity=false);
    bool init(gfx::Device& device,const std::vector<SpectraFxGpuSeed>& seeds,bool enableImpactEvents=false,
              gfx::ComputeHandle sharedCompute={},bool cpuTwin=false,bool crystalIdentity=false);
    void shutdown();

    // A slot is written with the next step, a run of neighbours at once, and never one that nobody wrote. Lifetime 0 frees it.
    bool writeSlot(uint32_t slot,const SpectraFxGpuSeed& seed);
    bool flushWrites(); // false while the device cannot take them; they wait on
    uint32_t pendingWrites() const {return uint32_t(now_[15]);}
    uint64_t uploadRanges() const {return uint64_t(now_[16]);}

    // In a frame, outside of its passes; dt up to 0.1.
    bool step(float dt,const SpectraFxGpuEnvironment& env={});
    // The order of the twin's next pictures: without a direction that of the slots.
    void setTwinSortView(render::float3 eye,render::float3 forward);
    bool repackTwin(); // for another camera, no time goes by

    gfx::TextureHandle positionTexture() const {return {uint32_t(now_[2])};}
    bool crystalIdentityAllocated() const {return now_[11]!=0;}
    bool crystalIdentityReady() const {return now_[11]&&now_[12];}
    gfx::TextureHandle crystalIdentityTexture() const {return {uint32_t(crystalIdentityReady()?now_[11]:0)};}
    gfx::BufferHandle positionBuffer() const {return {uint32_t(now_[3])};}
    gfx::BufferHandle velocityBuffer() const {return {uint32_t(now_[4])};}
    gfx::BufferHandle impactBuffer() const {return {uint32_t(now_[5])};} // 16 bytes each: place, 1 if it hit the ground
    gfx::BufferHandle renderBuffer() const {return {uint32_t(now_[6])};} // OpenGL ES: before the copy into positionTexture()
    bool impactReadbackEligible() const {return ready()&&!cpuTwin()&&now_[10]&&count()<=4096;}
    bool impactFeedbackAllocated() const {return now_[10]!=0;}
    std::span<const TwinImpact> twinImpacts() const {return {reinterpret_cast<const TwinImpact*>(now_[30]),size_t(now_[17])};}
    uint64_t nominalGpuBytes() const; // without what the driver adds
    uint32_t count() const {return uint32_t(now_[0]);}
    uint32_t drawCount() const {return uint32_t(now_[1]);} // all slots on the GPU, the living ones of the twin
    bool cpuTwin() const {return now_[9]!=0;}
    std::span<const render::float4> twinPositionAge() const {return twin(28);}
    std::span<const render::float4> twinVelocityLife() const {return twin(29);}
    bool ready() const {return now_[31]!=0;}
    const int64_t* numbers() const {return now_;} // for particle_draw.fdg
    const std::string& lastError() const {return error_;}

private:
    friend class SpectraFxGpuParticleSlots;
    struct State;
    static const int64_t kNothing[32];
    std::span<const render::float4> twin(int row) const {return {reinterpret_cast<const render::float4*>(now_[row]),cpuTwin()?count():0u};}
    bool make(gfx::Device& device,uint32_t count,const SpectraFxGpuSeed* seeds,bool feedback,gfx::ComputeHandle shared,bool twin,bool names,bool slots);
    int64_t call(int what,int64_t slot=0,int64_t number=0,const float* numbers=nullptr);
    std::unique_ptr<State> state_;
    const int64_t* now_ = kNothing; // the numbers of particle_pool.fdg
    int64_t generation_ = 0; // of the last slot, also after shutdown
    std::string error_;
};
} // namespace nemi::fx
