// Slots of SpectraFxGpuEvolution that come and go (engine/fledge/particle_pool.fdg). A handle has a generation, so an old one never means the
// particle that has its slot now.
#pragma once
#include "SpectraFxGpuEvolution.h"

namespace nemi::fx {
struct SpectraFxGpuParticleHandle {
    uint32_t index=0, generation=0;
    bool valid() const { return generation!=0; }
};

class SpectraFxGpuParticleSlots {
public:
    struct Stats {
        uint64_t emitted=0,killed=0,expired=0,refused=0;
    };
    bool init(gfx::Device& device,uint32_t capacity,bool enableImpactEvents=false,gfx::ComputeHandle sharedCompute={},
              bool cpuTwin=false,bool crystalIdentity=false);
    void shutdown() {evolution_.shutdown();}
    SpectraFxGpuParticleHandle emit(const SpectraFxGpuSeed& seed);
    bool kill(SpectraFxGpuParticleHandle handle);
    // In a frame, outside of its passes. The slots grow older only if the device took the step.
    bool step(float dt,const SpectraFxGpuEnvironment& env={});
    bool alive(SpectraFxGpuParticleHandle handle) const {return handle.valid()&&handle.index<capacity()&&marks()[handle.index]==handle.generation;}
    SpectraFxGpuParticleHandle handleAt(uint32_t index) const {
        return index<capacity()&&marks()[index]?SpectraFxGpuParticleHandle{index,marks()[index]}:SpectraFxGpuParticleHandle{};
    }
    uint32_t activeCount() const {return uint32_t(evolution_.now_[20]);}
    uint32_t capacity() const {return evolution_.count();}
    Stats stats() const {
        const int64_t* now=evolution_.now_;
        return {uint64_t(now[23]),uint64_t(now[24]),uint64_t(now[25]),uint64_t(now[26])};
    }
    SpectraFxGpuEvolution& evolution() {return evolution_;}
    const SpectraFxGpuEvolution& evolution() const {return evolution_;}

private:
    const uint32_t* marks() const {return reinterpret_cast<const uint32_t*>(evolution_.now_[27]);}
    SpectraFxGpuEvolution evolution_;
};
} // namespace nemi::fx
