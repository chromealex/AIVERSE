#include "FaceWeather.h"
#include "engine/physis/PhysisEnvironment.h"
#include "engine/fluid/LiquaMesh.h"
#include "vivid_face.h"
namespace nemi::vivid {
namespace {
void validateRunoff(const FaceRunoff& state,float film,float frost){
    if(!(film>=0 && film<=1 && frost>=0 && frost<=1 &&
         state.remainder>=0 && state.remainder<1))
        throw std::invalid_argument("Invalid face runoff state");
    for(size_t i=0;i<state.progress.size();++i)
        if(!(state.progress[i]>=-.29f && state.progress[i]<=1 && std::abs(state.drift[i])<=1 &&
             state.speed[i]>=0 && state.speed[i]<=.5f))
            throw std::invalid_argument("Invalid surface bead");
}
}
void advanceFaceRunoff(FaceRunoff& state,float film,float frost,float crosswind,double seconds,float age,
                       std::vector<FaceDeparture>* releases){
    validateRunoff(state,film,frost);
    if(!(seconds>=0 && seconds<=1 && std::isfinite(crosswind) && age>=8 && age<=90))
        throw std::invalid_argument("Invalid runoff sample");
    const double load=film*(1.0-frost);
    if(load<=.06){state={};return;}
    const double frames=state.remainder+seconds*120;
    const int ticks=int(frames);
    state.remainder=frames-ticks;
    for(int tick=0;tick<ticks;++tick)for(int i=0;i<3;++i){
        const double speed=state.progress[i]<0 ? 0 :
            vivid_cap_speed(i,state.speed[i],load,age,crosswind);
        state.progress[i]=float(vivid_bead_step(i,state.progress[i],speed,crosswind,load,age));
        if(releases && speed>0 && state.progress[i]<0)
            releases->push_back({i,state.drift[i],float(vivid_cap_radius(i,load,age)),float(speed)});
        state.speed[i]=state.progress[i]<0 ? 0.f : float(speed);
        state.drift[i]=float(vivid_bead_drift(state.drift[i],state.progress[i],crosswind,
                                              speed,vivid_cap_radius(i,load,age)));
    }
}
render::float3 faceContactRow(render::float3 authored,render::float2 blanch,float film){
    for(float side:{blanch.x,blanch.y})
        if(!(side==-1 || (side>=0 && side<=1)))throw std::invalid_argument("Invalid cheek blanch");
    if(!(film>=0 && film<=1 && std::isfinite(authored.x) && std::isfinite(authored.y) &&
         std::isfinite(authored.z)))throw std::invalid_argument("Invalid contact surface");
    if(film<=.06f)return {blanch.x<0?authored.x:blanch.x,blanch.y<0?authored.y:blanch.y,0};
    auto lane=[&](int i,float base){return float(vivid_wet_contact(i,blanch.x,blanch.y,base));};
    return {lane(0,authored.x),lane(1,authored.y),lane(2,authored.z)};
}
float jawTrackU(bool catalog){ return float(vivid_jaw_u(catalog)); }
float jawTrackV(const FaceDeparture& drop){
    // Use the last representable position so wind and UV quantization match.
    const auto code=int(vivid_bead_uv(drop.lane,0,.99999999,drop.drift,1,0));
    return .44f+float(code%1024)/7500.f;
}
render::float3 faceBeadCoordinates(const FaceRunoff& state,float film,float frost,bool catalog){
    validateRunoff(state,film,frost);
    auto packed=[&](int i){return float(vivid_bead_uv(i,catalog,state.progress[i],state.drift[i],film,frost));};
    return {packed(0),packed(1),packed(2)};
}
FaceWeather stepFaceWeather(const FaceWeather& previous,const physis::EnvironmentalResponse& air,
                            const fluid::LiquaMeshSample& water,float iso,float age,
                            std::vector<FaceDeparture>* releases){
    if(!(previous.film>=0 && previous.film<=1 && previous.frost>=0 && previous.frost<=1 &&
         previous.film+previous.frost<=1.000001f && iso>0 && std::isfinite(iso) &&
         water.density>=0 && std::isfinite(water.density)))
        throw std::invalid_argument("Invalid film or liquid sample");
    FaceWeather next;
    next.wind={float(air.wind.x.toDouble()),0,float(air.wind.y.toDouble())};
    next.celsius=float(air.temperature.toDouble());
    const auto speed=length(next.wind);
    if(!std::isfinite(speed) || !std::isfinite(next.celsius) ||
       !std::isfinite(air.humidity.toDouble()) || !std::isfinite(air.rain.toDouble()) || !std::isfinite(air.snow.toDouble()))
        throw std::invalid_argument("Invalid face weather");
    const double liquid=std::min(1.0-previous.frost,vivid_film_step(previous.film,next.celsius,speed,
        air.humidity.toDouble(),air.rain.toDouble(),double(water.density)/iso));
    const double ice=previous.frost+vivid_snow_deposit(liquid,previous.frost,air.snow.toDouble(),next.celsius);
    const double transfer=vivid_phase_transfer(liquid,ice,next.celsius);
    next.film=float(liquid-transfer);
    next.frost=float(ice+transfer);
    next.runoff=previous.runoff;
    advanceFaceRunoff(next.runoff,next.film,next.frost,next.wind.x,1.0/120.0,age,releases);
    return next;
}
HumanAppearance weatherLook(const HumanAppearance& source,const FaceWeather& sample){
    auto result=source;
    const auto speed=length(sample.wind);
    if(!(sample.film>=0 && sample.film<=1 && sample.frost>=0 && sample.frost<=1 &&
         sample.film+sample.frost<=1.000001f && std::isfinite(sample.celsius) && std::isfinite(speed)))
        throw std::invalid_argument("Invalid face exposure");
    result.values["portrait.temperature"]=std::clamp(sample.celsius,-50.f,60.f);
    result.values["portrait.wind"]=std::clamp(sample.wind.x,-35.f,35.f);
    result.values["portrait.frost"]=sample.frost;
    result.values["skin.wetness"]=float(vivid_response(0,source.get("skin.wetness"),sample.celsius,sample.film,speed,0));
    return result;
}
}
