// Gas in a box on the GPU (engine/fledge/gas_gpu.fdg), for the thread that draws. The device lives longer than the grid. Nothing falls back to
// the processor, and no normal frame reads anything back.
#pragma once
#include "SpectraVolumeAsset.h"
#include "engine/gfx/Gfx.h"
#include <array>
#include <memory>
#include <string>

namespace nemi::spectra::volume {
struct GpuCell {render::float4 velocity{},fields{};}; // density, temperature, fuel, reserved
static_assert(sizeof(GpuCell)==32);
struct GpuVolumeView {
    gfx::Device* device=nullptr;
    gfx::BufferHandle cells{},solid{};
    float3 origin{};
    float cellSize=0;
    uint32_t dimension=0;
    uint64_t tick=0;
    bool valid()const{return device&&cells.valid()&&solid.valid()&&dimension>=kMinDimension;}
};
struct GpuVolumeStats {
    uint64_t ticks=0,dispatches=0,rejectedTicks=0;
    size_t allocatedBytes=0,maskUploadBytes=0;
};
size_t gpuVolumeBytes(uint32_t dimension); // 0 for a box that is too small or too large
bool supportsGpuVolume(const gfx::Device& device);

class GpuGasGrid final {
public:
    GpuGasGrid()=default;
    GpuGasGrid(const GpuGasGrid&)=delete;
    GpuGasGrid& operator=(const GpuGasGrid&)=delete;
    ~GpuGasGrid(){shutdown();}
    // What was there stays if this fails.
    bool init(gfx::Device& device,const Config& config,const fx::StaticSdfVolume& obstacle={},std::shared_ptr<gfx::GpuAllocationBudget> budget={});
    bool initAsset(gfx::Device& device,const Asset& asset,const fx::SdfResourceReader& reader={},std::shared_ptr<gfx::GpuAllocationBudget> budget={});
    void shutdown();
    bool ready()const{return s_.device!=nullptr;}
    bool published()const;
    const Config& config()const{return s_.config;}
    GpuVolumeStats stats()const;
    const std::string& error()const{return error_;}
    bool setSources(const std::vector<Source>& sources);
    // Moves the box with its walls, its sources and a waiting impulse.
    bool translate(float3 delta);
    bool translateQueuedImpulse(float3 delta);
    bool setWind(float3 v);
    bool setGravity(float3 v);
    // One impulse waits for the next tick that is accepted.
    bool impulsePending()const{return s_.impulse;}
    bool queueImpulse(const Source& source,float seconds=1.f);
    bool clear();
    bool step();
    // For the particles of an effect: their 64-byte states give smoke, heat and fuel. If a pass is rejected the gas stays as it is.
    bool depositParticles(gfx::Device& owner,gfx::BufferHandle states,uint32_t slots,float3 rates,float seconds);
    // Until the next step, init or shutdown, and in the frame that uses it.
    GpuVolumeView view();
    // For tests, between frames.
    bool snapshot(std::vector<GpuCell>& output);
private:
    // Rows of gas_gpu.fdg.
    struct State {
        gfx::Device* device=nullptr;
        std::shared_ptr<gfx::GpuAllocationBudget> budget;
        std::array<uint32_t,10> parts{};
        std::array<int64_t,7> now{};
        Config config{};
        std::vector<uint32_t> walls;
        std::vector<Source> sources;
        Source once{};
        float seconds=0;
        bool impulse=false;
        size_t bytes=0;
    };
    void drop(State& s);
    bool fail(const char* why){error_=why;return false;}
    bool canEncode()const;
    bool pass(bool empty);
    State s_;
    std::string error_;
};
}
