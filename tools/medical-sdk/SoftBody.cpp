#include "SoftBody.h"
#include "tools/modeling/Modeling.h"
#include "engine/core/TimeSeries.h"
#include "engine/gfx/Gfx.h"
#include <box3d/box3d.h>
#include <algorithm>
#include <cmath>

namespace aiverse::medical {
using cloth::Vec;
using modeling::require;
Vec sphereContact(Vec p,cloth::Probe probe){
    b3Sphere a{{probe.center.x,probe.center.y,probe.center.z},probe.radius},b{{p.x,p.y,p.z},0};
    b3LocalManifoldPoint point{};
    b3LocalManifold m{};m.points=&point;
    b3CollideSpheres(&m,1,&a,&b,b3Transform_identity);
    if(!m.pointCount||point.separation>=0)return {};
    return Vec{m.normal.x,m.normal.y,m.normal.z}*(-point.separation);
}
namespace {
Json num(double x){return Json::number(x,7);}
Json xyz(Vec v){auto a=Json::array();for(float x:{v.x,v.y,v.z})a.push(num(x));return a;}
double bounded(const Json& x,double lo,double hi,bool whole=false){
    double v=x.toDouble();
    require(x.isNumber()&&v>=lo&&v<=hi&&(!whole||v==std::floor(v)),"Soft Body Lab value outside limits");
    return v;
}
cloth::Layer layer(const Json& j){
    auto axis=j.getStr("axis");require(axis=="X"||axis=="Y"||axis=="Z","Choose fiber axis X, Y or Z");
    return {float(bounded(j["density"],100,3000)),float(bounded(j["kPa"],1,200)*1000),
        float(bounded(j["viscosity"],0,100)),float(bounded(j["recovery"],0,500)),float(bounded(j["ratio"],1,10)),
        axis=="X"?Vec{1,0,0}:axis=="Y"?Vec{0,1,0}:Vec{0,0,1}};
}
struct Simulator final:HapticSink {
    bool armWatchdog(unsigned ms) noexcept override{return ms==50;}
    bool write(const Cue& value) noexcept override{last=value;return true;}
    void disable() noexcept override{last={};}
    Cue last;
};
Json example(){
    return Json::parse(R"({"version":1,"cells":4,"pin":true,"selfContact":true,"depthMm":9,"bulkKPa":400,
        "lower":{"density":1100,"kPa":24,"viscosity":17,"recovery":65,"ratio":1.5,"axis":"X"},
        "upper":{"density":950,"kPa":9,"viscosity":12,"recovery":40,"ratio":2,"axis":"Z"},
        "hand":"right","openDeg":5,"closedDeg":85,"zeroN":0,"gain":0.4,"limitN":1,"disconnect":-1,"finger":[]})");
}
struct Input {
    std::vector<cloth::Probe> probes;
    std::vector<bool> linked;
};
Input loading(const Json& doc){
    Input result;
    float depth=float(bounded(doc["depthMm"],0,14))*.001f;
    const auto& samples=doc["finger"];
    require(samples.isArray()&&samples.size()<=480,"Invalid finger recording");
    const float open=float(bounded(doc["openDeg"],0,175)),closed=float(bounded(doc["closedDeg"],open+5,180));
    int64_t last=-1;
    for(auto& row:samples.items()){
        require(row.isArray()&&row.size()==2,"Expected [microseconds,angle]");
        auto us=int64_t(bounded(row[0],0,10000000,true));
        require(us>last&&(last!=-1||us==0),"Finger recording must start at zero and increase");last=us;
        if(!row[1].isNull())bounded(row[1],0,180);
    }
    const int drop=int(bounded(doc["disconnect"],-1,239,true));
    size_t cursor=0;
    for(int i=0;i<(samples.size()?240:120);++i){
        bool valid=drop<0||i<drop;
        float drive=std::clamp(std::min((i-10)/35.f,(93-i)/35.f),0.f,1.f);
        if(samples.size()){
            const int64_t us=int64_t(i)*1000000/120;
            while(cursor+1<samples.size()&&samples[cursor+1][0].toDouble()<=us)++cursor;
            auto& row=samples[cursor];
            valid=valid&&!row[1].isNull()&&us-row[0].toDouble()<50000;
            drive=std::clamp((float(row[1].toDouble())-open)/(closed-open),0.f,1.f);
        }
        result.linked.push_back(valid);
        result.probes.push_back({{0,.11f-depth*drive,0},valid?.03f:0.f});
    }
    return result;
}
}
Json softBody(const Json& request){
    require(request.isObject()&&request.dump(-1).size()<=8*1024*1024,"Expected a Soft Body Lab request under 8 MiB");
    Json doc=request.has("document")?request["document"]:example();
    require(doc["version"].toDouble()==1&&doc.isObject(),"Expected version 1 Soft Body Lab document");
    require(doc.getStr("hand")=="left"||doc.getStr("hand")=="right","Select left or right hand");
    bool left=doc.getStr("hand")=="left";
    if(request.has("packets"))doc.set("finger",fingerRecording(request["packets"],left));
    else if(request.getBool("capture"))doc.set("finger",captureFinger(left));
    cloth::Lattice l;
    l.cells=unsigned(bounded(doc["cells"],2,4,true));l.bulkPa=float(bounded(doc["bulkKPa"],10,10000))*1000;
    require(doc["pin"].type()==Json::Type::Bool&&doc["selfContact"].type()==Json::Type::Bool,"Missing contact options");
    l.lower=layer(doc["lower"]);l.upper=layer(doc["upper"]);
    l.pinBase=doc.getBool("pin");l.selfContact=doc.getBool("selfContact");
    auto input=loading(doc);
    Simulator simulator;Feedback feedback(simulator);
    require(feedback.arm({float(bounded(doc["zeroN"],0,10)),float(bounded(doc["gain"],0,5)),
                          float(bounded(doc["limitN"],.01,5)),1}),"Calibration failed");
    auto cpu=cloth::simulateVolume(l,input.probes,sphereContact);
    auto report=Json::object(),frames=Json::array();
    float divergence=0;
    cloth::VolumeRun gpu;
    if(request.getBool("compareGpu")){
#ifdef AIVERSE_VOLUME_METAL
        auto device=gfx::createMetalDevice(nullptr);
        require(bool(device),"Metal unavailable");
        gpu=cloth::simulateVolume(l,input.probes,sphereContact,device.get());
        for(size_t i=0;i<cpu.frames.size();++i)for(size_t j=0;j<cpu.rest.size();++j)
            divergence=std::max(divergence,length(cpu.frames[i].positions[j]-gpu.frames[i].positions[j]));
        report.set("gpuMaxMm",num(divergence*1000));
#else
        throw std::runtime_error("Metal comparison unavailable on this platform");
#endif
    }
    const auto& run=gpu.frames.empty()?cpu:gpu;
    series::Recording channels;
    require(channels.add("reaction","model",units::Unit::Newton,0,10000)&&
            channels.add("vibration","simulator",units::Unit::Ratio,0,10000)&&
            channels.add("force","simulator",units::Unit::Newton,0,10000),"Cannot create haptic channels");
    float drift=0,speed=0,lowest=1,peak=0;
    for(size_t i=0;i<run.frames.size();++i){
        auto& f=run.frames[i];auto& probe=input.probes[i];
        drift=std::max(drift,std::abs(f.volumeRatio-1));speed=std::max(speed,f.peakSpeed);
        lowest=std::min(lowest,f.minRatio);peak=std::max(peak,f.reactionN);
        const auto us=int64_t(i)*1000000/120;
        auto cue=feedback.sample(us,f.reactionN,input.linked[i]&&lowest>0);
        require(channels.record(0,us,num(f.reactionN).fx())&&channels.record(1,us,num(cue.vibration).fx())&&
                channels.record(2,us,num(cue.forceN).fx()),"Cannot record contact");
        auto row=Json::object();
        row.set("us",Json::number(us));row.set("volume",num(f.volumeRatio));row.set("reaction",num(f.reactionN));
        row.set("contacts",num(f.contacts));row.set("selfContacts",num(f.selfPairs));
        row.set("force",num(cue.forceN));row.set("vibration",num(cue.vibration));row.set("index",num(cue.fingers[1]));
        row.set("enabled",Json::fromBool(feedback.active()));row.set("linked",Json::fromBool(input.linked[i]));
        if(probe.radius>0)row.set("probe",xyz(probe.center));
        if(!request.getBool("compact")){
            auto points=Json::array();
            for(auto p:f.positions)points.push(xyz(p));
            row.set("points",std::move(points));
        }
        frames.push(std::move(row));
    }
    auto rest=Json::array();for(auto p:run.rest)rest.push(xyz(p));
    report.set("rest",std::move(rest));report.set("tetrahedra",num(run.tetrahedra.size()));
    report.set("document",std::move(doc));report.set("frames",std::move(frames));
    report.set("maxDriftPct",num(100*drift));report.set("peakSpeed",num(speed));report.set("peakN",num(peak));
    report.set("minRatio",num(lowest));report.set("recording",Json::string(channels.encode()));
    return report;
}
} // namespace aiverse::medical
