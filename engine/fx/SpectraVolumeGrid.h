// Gas of an effect: its settings, and the gas itself on the processor. Nothing of the game depends on it.
#pragma once
#include "SpectraStaticSdfVolume.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

namespace nemi::spectra::volume {
using render::float3;
inline constexpr uint32_t kMaxDimension=96,kMinDimension=8,kMaxSources=16,kMaxPressureIterations=24;
inline constexpr float kTick=1.f/60.f,kMaxScalar=16.f;
inline bool finite(float3 v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);}
inline bool bounded(float3 v,float limit){
    return finite(v)&&std::abs(v.x)<=limit&&std::abs(v.y)<=limit&&std::abs(v.z)<=limit;
}
inline bool between(float v,float lo,float hi){return std::isfinite(v)&&v>=lo&&v<=hi;}
struct Config {
    uint32_t dimension=32,pressureIterations=12;
    float3 origin{-2,-2,-2};
    float cellSize=.125f;
    float3 gravity{0,-9.81f,0},wind{}; // wind acceleration, world units/s^2
    float buoyancy=1,smokeWeight=.1f,velocityDecay=.15f;
    float smokeDecay=.25f,temperatureDecay=.6f,fuelDecay=.05f;
    float ignition=.5f,burnRate=3,heatYield=2,smokeYield=.5f,maxVelocity=20;
    bool valid()const;
};
struct Source {
    float3 position{};
    float radius=.5f,smoke=1,temperature=1,fuel=0;
    float radialAcceleration=0;
    float3 acceleration{0,2,0}; // weighted rate; impulse uses explicit duration
    float flickerHz=0;
    Source atTick(uint64_t tick)const; // as it flickers
    bool valid()const;
};
struct Cell {float3 velocity{};float density=0,temperature=0,fuel=0;};
struct Stats {uint64_t ticks=0;size_t cells=0,solidCells=0;double density=0,temperature=0,fuel=0;float peakSpeed=0;};
struct Material {
    float3 smokeColor{.45f,.48f,.52f},fireColor{4.f,1.2f,.2f};
    float extinction=2,emission=1,emissionThreshold=.5f;
    float smokeDetail=0,emberIntensity=0;
    float3 smokeDetailVelocity{}; // world units per simulation second
    bool valid()const;
};
inline float volumeHash(float3 p){
    const float v=std::sin(p.x*12.9898f+p.y*78.233f+p.z*37.719f)*43758.5453f;
    return v-std::floor(v);
}
inline float volumeNoise(float3 p){
    const float3 base{std::floor(p.x),std::floor(p.y),std::floor(p.z)};
    float3 f{p.x-base.x,p.y-base.y,p.z-base.z};
    f={f.x*f.x*(3.f-2.f*f.x),f.y*f.y*(3.f-2.f*f.y),f.z*f.z*(3.f-2.f*f.z)};
    const auto mix=[](float a,float b,float t){return a+(b-a)*t;};
    const auto plane=[&](float z){
        return mix(mix(volumeHash(base+float3{0,0,z}),volumeHash(base+float3{1,0,z}),f.x),
                   mix(volumeHash(base+float3{0,1,z}),volumeHash(base+float3{1,1,z}),f.x),f.y);
    };
    return mix(plane(0),plane(1),f.z);
}
struct RayResult {float3 radiance{};float alpha=0;uint32_t steps=0;};

// Gas on the processor over engine/fledge/gas_box.fdg, the same steps as GpuGasGrid takes on the GPU.
class GasGrid final {
public:
    bool init(const Config& config);
    bool ready()const{return !cells_.empty();}
    const Config& config()const{return cfg_;}
    const std::vector<Cell>& cells()const{return cells_;}
    const std::vector<uint8_t>& solidMask()const{return solid_;}
    uint64_t tick()const{return tick_;}
    size_t memoryBytes()const{return (cells_.capacity()+scratch_.capacity())*sizeof(Cell)+solid_.capacity()+room_.capacity()*sizeof(float);}
    bool setSources(const std::vector<Source>& sources);
    bool setWind(float3 acceleration);
    bool setGravity(float3 gravity);
    // Cells whose center is in the solid part become walls. What is outside of the field is free.
    bool setObstacle(const fx::StaticSdfVolume& sdf);
    void clear(); // walls and sources stay
    bool inject(const Source& source,float seconds=1.f);
    bool step(); // a fixed tick
    bool sample(float3 p,Cell& out)const; // false outside of the box
    Stats stats()const;
    // Light (premultiplied, linear) and how much is hidden along a ray that ends at `opaqueDistance`; without light from elsewhere.
    bool march(float3 eye,float3 direction,float opaqueDistance,const Material& material,RayResult& out,uint32_t maxSteps=128)const;
private:
    Config cfg_{};
    std::vector<Cell> cells_,scratch_;
    std::vector<uint8_t> solid_;
    std::vector<float> room_;
    std::vector<Source> sources_;
    uint64_t tick_=0;
};
}
