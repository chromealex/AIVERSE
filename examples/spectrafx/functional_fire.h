#pragma once
#include "engine/fx/SpectraFunctionalVolume.h"

// An authored functional effect, not a new special-purpose fire renderer.
namespace aiverse::spectra::functional::examples {
inline Definition fire(){
    Definition d;
    // Independent compact roots with asynchronous envelopes. No common luminous slab.
    constexpr float3 roots[]={{-.20f,.105f,-.08f},{.16f,.14f,.10f},{.01f,.095f,-.18f},{.02f,.16f,.17f}};
    for(uint32_t i=0;i<4;++i){
        Part core;core.center=roots[i];core.radius={.12f+.015f*float(i%2),.075f+.018f*float(i),.105f};
        core.duration=.83f+.21f*float(i);core.period=core.duration;core.start=.04f*float(i);
        core.strength={.23f,1,.23f,.27f};core.size={.82f,1,.82f,.42f};
        core.density=.19f;core.temperature=8;core.thermalKelvin=1830;core.thermalGain=1.6f;
        core.reactionContrast=.45f;core.noise=.8f;core.warp=.64f;core.seed=17+i*23;core.edgePower=1.1f;
        d.parts[d.count++]=core;
    }
    for(uint32_t i=0;i<12;++i){
        Part tongue;
        const float angle=float(i)*2.39996323f;
        const auto root=roots[i%4];
        const float height=.20f+.055f*float((i*3)%7)+.035f*float(i/4);
        const float spread=.035f+.018f*float(i%3);
        tongue.center={root.x+spread*std::cos(angle),root.y+height*.92f,root.z+spread*std::sin(angle)};
        const float width=.095f+.032f*float((i+2)%4);
        tongue.radius={width,height,width};
        tongue.shape=PartShape::Sheet;
        tongue.sheet={std::remainder(angle,6.28318530718f),.15f+.025f*float(i%3),.52f+.07f*float(i%3),1.f,4.f+.35f*float(i%4)};
        tongue.sheet.twist=(i%2?1.f:-1.f)*(.75f+.36f*float(i%4));
        tongue.warp=.60f+.12f*float(i%3);
        tongue.taper=.65f+.055f*float(i%4);tongue.edgePower=.85f;
        tongue.cooling=.50f+.06f*float(i%3);
        tongue.start=float(i)*.041f;tongue.duration=.68f+float(i%5)*.11f;
        tongue.period=tongue.duration;
        tongue.strength={.15f,1,.15f,.23f+.07f*float(i%3)};
        tongue.size={.86f,1.04f,.86f,.47f};
        tongue.temperature=8;tongue.density=.18f;tongue.thermalKelvin=2160+100.f*float(i%3);
        tongue.thermalGain=32+7.f*float(i%3);tongue.reactionContrast=.48f;
        tongue.noise=.85f;tongue.frequency=3.5f;tongue.seed=43+i*37;
        tongue.minDetail=i>=9?1:0;
        d.parts[d.count++]=tongue;
    }
    for(uint32_t i=0;i<12;++i){
        Part smoke;
        const auto root=roots[i%4];
        const float angle=float(i)*2.39996323f;
        smoke.center={root.x*.65f,.43f+.08f*float(i%3),root.z*.65f};
        smoke.radius={.22f+.025f*float(i%3),.46f,.22f+.025f*float(i%3)};
        smoke.drift={.13f+.07f*std::cos(angle),.57f+.06f*float(i%3),.09f*std::sin(angle)};
        smoke.acceleration={.035f*std::sin(angle),-.04f,.035f*std::cos(angle)};
        smoke.start=.12f+float(i)*.17f;smoke.duration=2.8f+.15f*float(i%3);smoke.period=smoke.duration;
        smoke.strength={0,.75f,0,.32f};smoke.size={.48f,1.3f,2.1f,.55f};
        smoke.density=1.05f;smoke.temperature=.6f;smoke.noise=.9f;smoke.warp=.98f;
        smoke.seed=213+i*13;smoke.edgePower=.85f;smoke.minDetail=i>=7?1:0;
        d.parts[d.count++]=smoke;
    }
    Mask ground;ground.shape=MaskShape::Box;ground.center={0,4,0};
    ground.radius={8,4,8};ground.feather=.005f;
    d.masks[d.maskCount++]=ground;d.globalMaskBits=1;
    return d;
}
} // namespace aiverse::spectra::functional::examples
