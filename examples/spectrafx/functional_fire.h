#pragma once
#include "engine/fx/SpectraFunctionalVolume.h"

// An authored functional effect, not a new special-purpose fire renderer.
namespace aiverse::spectra::functional::examples {
inline Definition fire(){
    Definition d;
    // Persistent root, connected to the rising sheets.
    Part core;
    core.center={0,.12f,0};core.radius={.34f,.19f,.32f};
    core.duration=2;core.period=2;core.strength={.75f,1,.75f,.45f};
    core.density=.32f;core.temperature=8;core.thermalKelvin=2050;core.thermalGain=.9f;core.reactionContrast=.3f;
    core.noise=.5f;core.seed=17;core.edgePower=1;
    d.parts[d.count++]=core;
    for(uint32_t i=0;i<9;++i){
        Part tongue;
        const float angle=float(i)*2.39996323f;
        const float height=.38f+.105f*float(i%5);
        const float spread=.10f+.04f*float(i%3);
        tongue.center={spread*std::cos(angle),height,spread*std::sin(angle)};
        tongue.radius={.22f+.035f*float(i%3),height,.22f+.035f*float(i%3)};
        tongue.shape=PartShape::Sheet;
        tongue.sheet={std::remainder(angle,6.28318530718f),.18f,.58f,1.f,3.8f+.17f*float(i%3)};
        tongue.taper=.83f;tongue.edgePower=.8f;
        tongue.cooling=.49f;
        tongue.start=float(i)*.055f;tongue.duration=.75f+float(i%4)*.13f;
        tongue.period=tongue.duration;
        tongue.strength={.2f,1,.2f,.25f};tongue.size={.75f,1.1f,.75f,.45f};
        tongue.temperature=8;tongue.density=.12f;tongue.thermalKelvin=2350;
        tongue.thermalGain=42;tongue.reactionContrast=.46f;tongue.noise=.85f;tongue.frequency=3.5f;tongue.seed=43+i*37;
        tongue.minDetail=i>=6?1:0;
        d.parts[d.count++]=tongue;
    }
    for(uint32_t i=0;i<6;++i){
        Part smoke;
        smoke.center={0,.65f,0};smoke.radius={.26f,.4f,.26f};
        smoke.drift={.13f,.64f,.06f*float(int(i%3)-1)};
        smoke.start=.35f+float(i)*.42f;smoke.duration=3;smoke.period=3;
        smoke.strength={0,.65f,0,.3f};smoke.size={.55f,1.1f,2.4f,.55f};
        smoke.density=1.1f;smoke.temperature=.6f;smoke.noise=.9f;smoke.warp=.92f;
        smoke.seed=213+i*13;smoke.minDetail=i>=4?1:0;
        d.parts[d.count++]=smoke;
    }
    // Ground mask: clip any moving volume below the emitter.
    Mask ground;ground.shape=MaskShape::Box;ground.center={0,4,0};
    ground.radius={8,4,8};ground.feather=.01f;
    d.masks[d.maskCount++]=ground;d.globalMaskBits=1;
    return d;
}
} // namespace aiverse::spectra::functional::examples
