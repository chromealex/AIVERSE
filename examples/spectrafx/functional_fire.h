#pragma once
#include "engine/fx/SpectraFunctionalVolume.h"

// An authored functional effect, not a new special-purpose fire renderer.
namespace aiverse::spectra::functional::examples {
inline Definition fire(){
    Definition d;
    Part core;
    core.center={0,.18f,0};core.radius={.37f,.38f,.34f};
    core.duration=2;core.period=2;core.strength={.75f,1,.75f,.45f};
    core.density=.45f;core.temperature=8;core.emission={10,4,.65f};
    core.noise=.4f;core.seed=17;
    d.parts[d.count++]=core;
    for(uint32_t i=0;i<8;++i){
        Part tongue;
        const float angle=float(i)*2.39996323f;
        tongue.center={.19f*std::cos(angle),.2f,.19f*std::sin(angle)};
        tongue.radius={.19f,.43f,.16f};
        tongue.drift={.11f*std::cos(angle),.94f,.11f*std::sin(angle)};
        tongue.acceleration={-.09f*std::sin(angle),-.18f,.09f*std::cos(angle)};
        tongue.start=float(i)*.13f;tongue.duration=1.1f+float(i%3)*.17f;
        tongue.period=tongue.duration+.12f;
        tongue.strength={0,1,0,.24f};tongue.size={.55f,1,.38f,.4f};
        tongue.temperature=5;tongue.density=.24f;tongue.emission={7,1.8f,.14f};
        tongue.noise=.65f;tongue.frequency=3.5f;tongue.seed=43+i*37;
        tongue.minDetail=i>=6?1:0;
        d.parts[d.count++]=tongue;
    }
    for(uint32_t i=0;i<6;++i){
        Part smoke;
        smoke.center={0,.45f,0};smoke.radius={.36f,.5f,.36f};
        smoke.drift={.19f,.75f,.06f*float(int(i%3)-1)};
        smoke.start=.35f+float(i)*.42f;smoke.duration=3;smoke.period=3;
        smoke.strength={0,.65f,0,.3f};smoke.size={.55f,1.1f,2.4f,.55f};
        smoke.density=.75f;smoke.temperature=.6f;smoke.noise=.9f;
        smoke.seed=213+i*13;smoke.minDetail=i>=4?1:0;
        d.parts[d.count++]=smoke;
    }
    return d;
}
} // namespace aiverse::spectra::functional::examples
