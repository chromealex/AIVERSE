#pragma once
#include "engine/fx/FxEffect.h"

namespace nemi::vivid {
// A small translucent body with a specular core. SpectraFX owns all
// motion after release. Scene units are metres and gravity is unscaled.
inline fx::EffectDef fallingDrop(){
    fx::EffectDef effect;
    for(bool glint:{false,true}){
        auto& e=effect.emitters.emplace_back();
        e.burst=1;
        e.spread=0;
        e.speed={.035f,.035f};
        e.gravity={0,-9.81f,0};
        e.life={.18f,.18f};
        const float size=glint?.0017f:.0033f;
        e.size={size,size};
        e.blend=glint?fx::FxBlend::Additive:fx::FxBlend::Alpha;
        const render::float4 tint=glint?render::float4{.88f,.94f,1,.85f}:render::float4{.09f,.14f,.22f,.65f};
        e.color={{0,tint},{.72f,tint},{1,{tint.x,tint.y,tint.z,0}}};
        if(glint)e.offset={-.00035f,.00038f,.0004f};
    }
    return effect;
}
}
