// Bounded single-scattering reference for analytic volumes. No scene-light authority.
#pragma once
#include "engine/render/Math3D.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace aiverse::spectra::functional {
struct Lighting {
    render::float3 ambient{}, pointPosition{}, pointColor{};
    float pointIntensity=0, pointRadius=1, albedo=.65f, anisotropy=0;
    uint32_t shadowSteps=0; // 0 disables self-shadowing
    bool valid()const{
        const auto range=[](float v,float lo,float hi){return std::isfinite(v)&&v>=lo&&v<=hi;};
        const auto rgb=[&](render::float3 v){return range(v.x,0,64)&&range(v.y,0,64)&&range(v.z,0,64);};
        return rgb(ambient)&&rgb(pointColor)&&range(pointPosition.x,-1e7f,1e7f)&&
            range(pointPosition.y,-1e7f,1e7f)&&range(pointPosition.z,-1e7f,1e7f)&&
            range(pointIntensity,0,100)&&range(pointRadius,.01f,1000)&&range(albedo,0,1)&&
            range(anisotropy,-.8f,.8f)&&shadowSteps<=16;
    }
};
// eyeRay points from camera towards the medium. Phase is normalized relative
// to isotropic scattering (4*pi folded into artistic light intensity).
template<class Density>
inline render::float3 scatteringSource(const Lighting& l,render::float3 p,
    render::float3 eyeRay,float sigma,float extinction,Density density){
    if(sigma<=0||l.albedo<=0)return {};
    auto irradiance=l.ambient;
    const auto delta=l.pointPosition-p;
    const float distance=render::length(delta);
    if(l.pointIntensity>0&&distance<l.pointRadius){
        const auto dir=distance>1e-6f?delta*(1.f/distance):render::float3{0,1,0};
        const float u=distance/l.pointRadius,falloff=(1-u*u)*(1-u*u)/(1+8*u*u);
        float tau=0;
        if(l.shadowSteps>0&&distance>1e-6f){
            const float ds=distance/float(l.shadowSteps);
            for(uint32_t i=0;i<l.shadowSteps&&tau<16;++i)
                tau+=std::max(0.f,density(p+dir*((float(i)+.5f)*ds)))*extinction*ds;
        }
        const float g=l.anisotropy,mu=std::clamp(render::dot(dir,eyeRay),-1.f,1.f);
        const float k=1+g*g-2*g*mu;
        const float phase=(1-g*g)/(k*std::sqrt(k));
        irradiance+=l.pointColor*(l.pointIntensity*falloff*std::exp(-tau)*phase);
    }
    return irradiance*(sigma*l.albedo);
}
} // namespace aiverse::spectra::functional
