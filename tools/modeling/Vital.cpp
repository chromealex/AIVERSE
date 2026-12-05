#include "Vital.h"
#include <algorithm>
#include <cmath>

namespace aiverse::modeling::anatomy {
namespace {
const std::map<std::string,vivid::Emotion> reactions={
    {"neutral",vivid::Emotion::Neutral},{"smile",vivid::Emotion::Happy},
    {"surprise",vivid::Emotion::Surprise},{"sad",vivid::Emotion::Sad},
    {"fear",vivid::Emotion::Fear},{"angry",vivid::Emotion::Angry},
    {"disgust",vivid::Emotion::Disgust}};
struct Track {const char* key;units::Unit unit;float lo,hi;};
constexpr Track fields[]={
    {"chestMm",units::Unit::Millimeter,0,6},{"gazeX",units::Unit::Degree,-35,35},
    {"gazeY",units::Unit::Degree,-35,35},{"lidMm",units::Unit::Millimeter,0,10},
    {"tremor",units::Unit::Degree,-5,5}};
float read(const Json& event,const char* key,float lo,float hi,float fallback=0) {
    float x=number(event[key],fallback,key);
    require(x>=lo && x<=hi,std::string("out of range ")+key);
    return x;
}
}

Json Vital::example() {
    return Json::parse(R"([
      {"ms":0},
      {"ms":700,"chestMm":3,"gazeX":15,"emotion":"smile","strength":0.7},
      {"ms":800,"chestMm":3.5,"gazeX":15,"lidMm":10,"emotion":"smile","strength":0.7},
      {"ms":900,"chestMm":4,"gazeX":15,"emotion":"smile","strength":0.7},
      {"ms":1500,"chestMm":6,"gazeY":15,"emotion":"surprise","tint":0.5,"tremor":2},
      {"ms":1600,"chestMm":5.8,"gazeY":15,"emotion":"surprise","tint":0.5,"tremor":-2},
      {"ms":1700,"chestMm":5.6,"gazeY":15,"emotion":"surprise","tint":0.5,"tremor":2},
      {"ms":2600,"chestMm":2,"gazeY":-20,"emotion":"sad","fatigue":0.85,"tint":-0.4},
      {"ms":3600}
    ])");
}

Vital::Vital(const Json& events) {
    require(events.isArray() && events.size()>=2 && events.size()<=1024,"expected 2 to 1024 response cues");
    for (auto& f:fields) require(tracks.add(f.key,"VITAL",f.unit,0,600000000),"invalid VITAL channel");
    for (auto& event:events.items()) {
        auto ms=event.getInt("ms",-1);
        require(event.isObject() && ms>=0 && ms<=600000 && event["ms"].toDouble()==double(ms) &&
                (cues.empty()?ms==0:ms>cues.back().ms),"cue times must increase from zero in whole ms");
        auto emotion=event.getStr("emotion","neutral");
        require(reactions.count(emotion) && (!event.has("emotion")||event["emotion"].isString()),"unknown reaction");
        cues.push_back({ms,emotion,read(event,"strength",0,1,1),read(event,"fatigue",0,1),read(event,"tint",-1,1)});
        for (size_t i=0;i<std::size(fields);++i) {
            auto& f=fields[i];
            auto value=read(event,f.key,f.lo,f.hi);
            require(tracks.record(i,ms*1000,Fixed::fromRaw(std::llround(double(value)*Fixed::kOne))),"invalid VITAL sample");
        }
    }
}

Response Vital::sample(int64_t ms,const vivid::HumanDNA& dna,Posture pose) const {
    require(ms>=0 && ms<=durationMs(),"outside VITAL recording");
    dna.validate();
    auto values=tracks.replay(ms*1000);
    auto value=[&](size_t i){
        require(values[i].quality!=series::Quality::Missing,"missing VITAL channel");
        return float(values[i].value.raw)/Fixed::kOne;
    };
    auto& cue=*std::prev(std::upper_bound(cues.begin(),cues.end(),ms,[](int64_t t,const Cue& c){return t<c.ms;}));
    Response out;
    out.dna=dna;out.reaction=cue.emotion;out.fatigue=cue.fatigue;out.tint=cue.tint;
    pose.breath=value(0)/6;pose.tremorDegrees=value(4);
    pose.headDegrees=std::clamp(pose.headDegrees+value(1)*.25f,-65.f,65.f);
    out.posture=pose;
    auto& rgb=out.dna.skin.melaninColor;
    rgb[0]=std::clamp(rgb[0]+cue.tint*.2f,0.f,1.f);
    for (int i:{1,2}) rgb[i]=std::clamp(rgb[i]-cue.tint*.08f,0.f,1.f);
    out.dna.validate();
    vivid::FaceController face;
    using C=vivid::Channel;
    auto set=[&](C id,float v){face.set(vivid::Layer::Tracking,id,v);};
    for (size_t i=0;i<dna.expressionRest.size();++i) set(C(i),dna.expressionRest[i]);
    const float gaze=std::max(1.f,dna.eyes.gazeLimitDegrees);
    float x=std::clamp(value(1)/gaze,-1.f,1.f), y=std::clamp(value(2)/gaze,-1.f,1.f);
    for (auto id:{C::EyeLookOutLeft,C::EyeLookInRight}) set(id,std::max(0.f,x));
    for (auto id:{C::EyeLookOutRight,C::EyeLookInLeft}) set(id,std::max(0.f,-x));
    for (auto id:{C::EyeLookUpLeft,C::EyeLookUpRight}) set(id,std::max(0.f,y));
    for (auto id:{C::EyeLookDownLeft,C::EyeLookDownRight}) set(id,std::max(0.f,-y));
    for (auto id:{C::EyeBlinkLeft,C::EyeBlinkRight}) set(id,std::max(value(3)/10, cue.fatigue*.45f));
    face.setEmotion(reactions.at(cue.emotion),cue.strength);
    face.snap();out.face=face.frame();
    return out;
}

Json Response::report() const {
    auto result=Json::object(),channels=Json::object(),rgb=Json::array();
    for (size_t i=0;i<face.values.size();++i)
        channels.set(std::string(vivid::channelName(vivid::Channel(i))),Json::number(double(face.values[i]),6));
    for (auto v:dna.skin.melaninColor) rgb.push(Json::number(double(v),6));
    result.set("face",std::move(channels));result.set("skin",std::move(rgb));
    result.set("emotion",Json::string(reaction));result.set("fatigue",Json::number(double(fatigue),6));
    result.set("tint",Json::number(double(tint),6));
    result.set("breath",Json::number(double(posture.breath),6));
    result.set("tremor",Json::number(double(posture.tremorDegrees),6));
    return result;
}
} // namespace aiverse::modeling::anatomy
