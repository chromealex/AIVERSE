#pragma once
#include "engine/fx/SpectraFunctionalVolume.h"

// An authored functional effect, not a new special-purpose fire renderer.
namespace aiverse::spectra::functional::examples {
inline Definition fire(){
    Definition d;
    d.transport={.19f,3.8f,2.4f,.78f,.66f,.49f,.65f,.72f};
    // Independent compact roots with asynchronous envelopes. No common luminous slab.
    constexpr float3 roots[]={{-.20f,.105f,-.08f},{.16f,.14f,.10f},{.01f,.095f,-.18f},{.02f,.16f,.17f}};
    for(uint32_t i=0;i<4;++i){
        Part core;core.center=roots[i];core.radius={.12f+.015f*float(i%2),.075f+.018f*float(i),.105f};
        core.duration=.83f+.21f*float(i);core.period=core.duration;core.start=.04f*float(i);
        core.strength={.23f,1,.23f,.27f};core.size={.82f,1,.82f,.42f};
        core.density=.19f;core.temperature=8;core.thermalKelvin=1830;core.thermalGain=.85f;core.rootFade=.75f;
        core.reactionContrast=.45f;core.noise=.8f;core.warp=.64f;core.seed=17+i*23;core.edgePower=1.1f;
        d.parts[d.count++]=core;
    }
    for(uint32_t i=0;i<12;++i){
        Part tongue;
        const float angle=float(i)*2.39996323f;
        const auto root=roots[i%4];
        const float height=.25f+.065f*float((i*3)%7)+.045f*float(i/4);
        const float spread=.035f+.018f*float(i%3);
        tongue.center={root.x+spread*std::cos(angle),root.y+height*.92f,root.z+spread*std::sin(angle)};
        const float width=.095f+.032f*float((i+2)%4);
        tongue.radius={width,height,width};
        tongue.shape=i%3==0?PartShape::Sheet:PartShape::BranchSheet;
        tongue.sheet={std::remainder(angle,6.28318530718f),.21f+.035f*float(i%3),.46f+.06f*float(i%3),1.f,4.f+.35f*float(i%4)};
        tongue.sheet.twist=(i%2?1.f:-1.f)*(.75f+.36f*float(i%4));
        tongue.warp=.28f+.10f*float(i%3);tongue.rootFade=.80f;
        tongue.taper=.65f+.055f*float(i%4);tongue.edgePower=.85f;
        tongue.cooling=.50f+.06f*float(i%3);
        tongue.start=float(i)*.041f;tongue.duration=.68f+float(i%5)*.11f;
        tongue.period=tongue.duration;
        tongue.strength={.15f,1,.15f,.23f+.07f*float(i%3)};
        tongue.size={.86f,1.04f,.86f,.47f};
        tongue.temperature=8;tongue.density=.18f;tongue.thermalKelvin=2160+100.f*float(i%3);
        tongue.thermalGain=35+6.f*float(i%3);tongue.reactionContrast=.48f;
        tongue.noise=.85f;tongue.frequency=3.5f;tongue.seed=43+i*37;
        tongue.minDetail=i>=9?1:0;
        d.parts[d.count++]=tongue;
    }
    // Broad intermittent luminous gas connects thin reaction fronts.
    for(uint32_t i=0;i<2;++i){
        Part flame;flame.shape=PartShape::Plume;
        flame.center={i? .11f:-.13f,.39f,i? .06f:-.05f};
        flame.radius={.20f,.38f,.19f};
        flame.duration=.91f+.19f*float(i);flame.period=flame.duration;
        flame.start=.07f*float(i);flame.strength={.15f,1,.15f,.34f};
        flame.taper=.20f;flame.bend=.72f;flame.warp=1;flame.sheet.rise=2.4f;
        flame.density=.19f;flame.temperature=7;flame.thermalKelvin=1930;
        flame.thermalGain=8.5f;flame.cooling=.68f;flame.rootFade=.90f;
        flame.reactionContrast=.62f;flame.edgePower=1.5f;flame.seed=89+i*51;
        d.parts[d.count++]=flame;
    }
    // Continuous overlapping smoke columns replace the discrete repeating puffs.
    for(uint32_t i=0;i<2;++i){
        Part smoke;smoke.shape=PartShape::Plume;
        smoke.center={i?.10f:.04f,1.30f,i?.13f:-.12f};
        smoke.radius={.46f,1.12f,.40f};
        smoke.start=.12f*float(i);smoke.duration=4.2f+.47f*float(i);smoke.period=smoke.duration;
        smoke.strength={.8f,1,.8f,.42f};
        smoke.taper=.78f;smoke.bend=1.15f;smoke.warp=1;smoke.sheet.rise=1.1f+.24f*float(i);smoke.sheet.twist=i? -1.7f:2.1f;
        smoke.plumeEdge=.95f;smoke.density=1.8f;smoke.temperature=.4f;smoke.edgePower=.85f;
        smoke.seed=213+i*107;smoke.minDetail=i?1:0;
        d.parts[d.count++]=smoke;
    }
    Mask ground;ground.shape=MaskShape::Box;ground.center={0,4,0};
    ground.radius={8,4,8};ground.feather=.005f;
    d.masks[d.maskCount++]=ground;d.globalMaskBits=1;
    return d;
}
// Alternative 3D reaction front preset. Keep fire() as a regression reference.
inline Definition fireIso(){
    const auto legacy=fire();
    Definition d=legacy;d.count=0;
    for(size_t i=0;i<legacy.count;++i){
        const auto& p=legacy.parts[i];
        if(p.shape!=PartShape::Sheet&&p.shape!=PartShape::BranchSheet)d.parts[d.count++]=p;
    }
    for(uint32_t i=0;i<5;++i){
        Part front;front.shape=PartShape::IsoFront;
        const float angle=float(i)*2.39996323f;
        const float height=.30f+.115f*float(i%3);
        const float offset=i==0?0.f:.23f;
        front.center={offset*std::cos(angle),height+.06f,offset*std::sin(angle)};
        front.radius={.18f+.055f*float(i%2),height,.16f+.045f*float(i%2)};
        front.duration=.86f+.12f*float(i);front.period=front.duration;
        front.start=.063f*float(i);front.strength={.22f,1,.22f,.33f};
        front.size={.88f,1.08f,.88f,.40f};
        front.taper=.59f+.07f*float(i%3);front.bend=.55f+.13f*float(i%3);
        front.warp=.92f;front.sheet.thickness=.16f+.02f*float(i%3);
        front.sheet.folds=.68f;front.sheet.breakup=.78f;front.sheet.rise=3.5f+.31f*float(i);
        front.density=.17f;front.temperature=8;front.thermalKelvin=2250+70.f*float(i%3);
        front.thermalGain=19+5.f*float(i%3);front.reactionContrast=.44f;
        front.rootFade=.74f;front.cooling=.46f;front.edgePower=.85f;front.seed=113+i*59;
        d.parts[d.count++]=front;
    }
    return d;
}
inline Definition fireNetwork(){
    auto d=fireIso();
    for(size_t i=0;i<d.count;++i){
        auto& p=d.parts[i];
        if(p.shape==PartShape::IsoFront)p.isoNetwork=.65f;
    }
    return d;
}
} // namespace aiverse::spectra::functional::examples
