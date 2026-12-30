#include "FaceWeather.h"
#include "engine/physis/PhysisEnvironment.h"
#include "engine/fluid/LiquaMesh.h"
#include "vivid_face.h"
namespace nemi::vivid {
FaceWeather stepFaceWeather(const FaceWeather& previous,const physis::EnvironmentalResponse& air,
                            const fluid::LiquaMeshSample& water,float iso){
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
