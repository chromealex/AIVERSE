#include "Motion.h"
#include "engine/render/AnimationContacts.h"
#include "tools/modeling/AnatomyRig.h"
#include <cmath>
#include <set>

namespace aiverse::medical {
namespace {
using namespace modeling;
using namespace modeling::anatomy;
using Points = std::map<std::string,float3>;
Json num(double v){return Json::number(v,7);}
Json vec(float3 p){
    auto v=Json::array();
    for(float x:{p.x,p.y,p.z}) v.push(num(x));
    return v;
}
float bounded(const Json& v,float min,float max){
    require(v.isNumber()&&v.toDouble()>=min&&v.toDouble()<=max,"Motion value outside bounds");
    return float(v.toDouble());
}
float option(const Json& s,const char* key,float def,float lo,float hi){
    return s.has(key)?bounded(s[key],lo,hi):def;
}
float3 xyz(const Json& v){
    return {bounded(v[0],-100,100),bounded(v[1],-100,100),bounded(v[2],-100,100)};
}
struct Tracker {
    float threshold,alpha,scale;
    float3 origin{};
    Points previous;
    Points update(const Json& data,Json& confidence){
        Points now;
        for(const auto& [id,v]:data.members()){
            require(!id.empty()&&id.size()<=48&&v.isArray()&&v.size()==4,"Expected joint [x,y,z,confidence]");
            const float q=bounded(v[3],0,1);
            confidence.set(id,num(q));
            auto p=(xyz(v)-origin)*scale;
            if(q<=0||q<threshold)continue;
            if(previous.contains(id)) p=previous.at(id)*(1-alpha)+p*alpha;
            now.emplace(id,p);
        }
        previous=now; // lost joints never supply stale coordinates on recovery
        return now;
    }
};

struct Rig {
    std::unique_ptr<Model> model;
    Pose base;
    std::vector<std::pair<std::string,int>> skin;
    Rig(){
        View view;view.lod=1;view.inspector=Json::object();
        auto doc=rigDocument(teachingBody(),view,vivid::HumanDNA{},{});
        doc.erase("inspector");
        for(const std::string side:{".L",".R"}){
            auto end=[&](std::string id,std::string parent,float3 delta){
                auto n=Json::object();
                n.set("id",Json::string(id+side));n.set("parent",Json::string(parent+side));
                n.set("translation",vec(delta));doc.member("nodes").push(std::move(n));
            };
            end("wrist","elbow",{side==".L"?.05f:-.05f,-.25f,0});
            end("ankle","knee",{side==".L"?.013f:-.013f,-.36f,-.025f});
        }
        model=build(doc).model;
        base=evaluateRig(*model,doc["graph"],0);
        for(const auto& part:teachingBody().parts)
            if(part.layer=="skin") skin.emplace_back(part.id,model->findNode(part.id));
    }
};
const Rig& avatar(){static const Rig rig;return rig;}
struct Chain {std::string a,b,c;float mass1,mass2,maxAngle;};
const Chain chains[]={
    {"shoulder.L","elbow.L","wrist.L",.03f,.02f,145},
    {"shoulder.R","elbow.R","wrist.R",.03f,.02f,145},
    {"hip.L","knee.L","ankle.L",.10f,.06f,120},
    {"hip.R","knee.R","ankle.R",.10f,.06f,120}
};
void kinematics(const Points& p,Json& frame,float kg,bool render){
    auto angles=Json::object(),segments=Json::array(),limited=Json::array(),lost=Json::array();
    float3 weighted{};float fraction=0;
    auto segment=[&](std::string id,float3 a,float3 b,float mass){
        auto row=Json::object();auto mid=(a+b)*.5f;
        row.set("id",Json::string(id));row.set("center",vec(mid));row.set("massKg",num(kg*mass));
        row.set("axis",vec(normalize(b-a)));row.set("lengthM",num(length(b-a)));
        segments.push(std::move(row));weighted=weighted+mid*mass;fraction+=mass;
    };
    Pose pose;
    std::vector<mat4> world;
    const Rig* rig=render?&avatar():nullptr;
    if(rig)pose=rig->base;
    if(p.contains("hip.L")&&p.contains("hip.R")){
        auto hips=(p.at("hip.L")+p.at("hip.R"))*.5f;
        if(p.contains("head")&&length(p.at("head")-hips)>1e-4f)
            segment("trunk",hips,p.at("head"),.58f);
        if(rig)pose.at(rig->model->findNode("root")).t=hips-float3{0,.89f,-.02f};
    }
    if(rig)worldMatrices(*rig->model,pose,world);
    std::set<std::string> invalid;
    for(const auto& chain:chains){
        const auto& [a,b,c,ma,mb,maxAngle]=chain;
        if(!p.contains(a)||!p.contains(b)||!p.contains(c)||
            length(p.at(b)-p.at(a))<1e-4f||length(p.at(c)-p.at(b))<1e-4f){
            lost.push(Json::string(b));invalid.insert(a);invalid.insert(b);continue;
        }
        auto u=p.at(b)-p.at(a),v=p.at(c)-p.at(b);
        const float angle=std::acos(std::clamp(dot(normalize(u),normalize(v)),-1.f,1.f))*57.2957795f;
        angles.set(b,num(angle));
        segment(a,p.at(a),p.at(b),ma);segment(b,p.at(b),p.at(c),mb);
        if(angle>maxAngle) limited.push(Json::string(b));
        if(rig){
            const auto& model=*rig->model;
            const int root=model.findNode(a),middle=model.findNode(b),end=model.findNode(c);
            const auto start=world.at(root).transformPoint({});
            auto direction=length(u+v)<1e-5f?normalize(u):normalize(u+v);
            const float upper=length(pose.at(middle).t),lower=length(pose.at(end).t);
            const float flex=std::min(maxAngle,angle)*.01745329252f;
            const float reach=std::sqrt(upper*upper+lower*lower+2*upper*lower*std::cos(flex));
            solveTwoBoneIK(model,pose,world,root,middle,end,start+direction*reach,start+u);
            frame.member("ik").set(c,vec(world.at(end).transformPoint({})));
        }
    }
    frame.set("angles",std::move(angles));frame.set("lost",std::move(lost));
    frame.set("limited",std::move(limited));frame.set("segments",std::move(segments));
    if(fraction>.999f)frame.set("center",vec(weighted*(1/fraction)));
    if(!rig)return;
    auto skin=Json::object();
    for(const auto& [id,index]:rig->skin){
        if(invalid.contains(teachingBody().at(id).joint)) continue;
        auto m=Json::array();
        for(float x:world.at(index).m)m.push(num(x));
        skin.set(id,std::move(m));
    }
    frame.set("skin",std::move(skin));
}
} // namespace

Json analyze(const Json& request){
    using namespace modeling;
    require(request.isObject(),"Expected motion request");
    auto doc=request.has("session")?request["session"]:exampleSession();
    require(doc.dump(-1).size()<=series::Recording::kBytes,"Session exceeds 4 MiB");
    const auto& cfg=request.has("settings")?request["settings"]:doc["settings"];
    require(cfg.isNull()||cfg.isObject(),"Invalid settings");
    const auto gap=int64_t(option(cfg,"maxGapMs",150,1,2000)*1000);
    const auto kg=option(cfg,"massKg",70,1,500);
    Tracker tracker{option(cfg,"confidence",.6f,0,1),option(cfg,"smoothing",.65f,.01f,1),
        option(cfg,"scale",1,.05f,20),cfg.has("origin")?xyz(cfg["origin"]):float3{},{}};
    auto streams=synchronize(doc,gap);
    const float floorY=option(cfg,"floorY",0,-10,10);
    auto report=Json::object(),stats=Json::array(),frames=Json::array();
    const Stream* body=nullptr;
    for(const auto& s:streams){
        if(!s.poses.empty()&&(!body||s.id==cfg.getStr("source")))body=&s;
        auto item=Json::object();
        item.set("id",Json::string(s.id));item.set("kind",Json::string(s.kind));
        item.set("offsetUs",Json::number(s.offsetUs));item.set("residualUs",Json::number(s.residualUs));
        item.set("samples",Json::number(int64_t(s.times.size())));item.set("missing",Json::number(int64_t(s.missing)));
        item.set("synchronized",Json::fromBool(s.residualUs<=gap/2));
        if(request.getBool("exportSeries")&&s.poses.empty())item.set("series",Json::string(s.signals.encode()));
        stats.push(std::move(item));
    }
    if(cfg.has("source"))require(body&&body->id==cfg.getStr("source"),"Unknown pose source");
    const auto& clock=body?*body:streams.front();
    require(!body||clock.times.size()<=600,"Split the primary pose stream into clips of at most 600 frames");
    // Preserve every raw instrument reading. Only limit display frames for high-rate signal-only recordings.
    const size_t preview=std::min<size_t>(600,clock.times.size());
    int64_t previous=0;
    for(size_t tick=0;tick<preview;++tick){
        const size_t i=preview==1?0:tick*(clock.times.size()-1)/(preview-1);
        auto time=clock.times[i];
        auto f=Json::object(),joints=Json::object(),conf=Json::object(),channels=Json::object();
        f.set("us",Json::number(time));f.set("ik",Json::object());
        if(i&&time-previous>gap)tracker.previous.clear();
        previous=time;
        bool contact=false;
        if(body){
            auto points=tracker.update(body->poses[i],conf);
            for(const auto& [id,p]:points)joints.set(id,vec(p));
            for(const std::string side:{".L",".R"}){
                auto key="ankle"+side;
                if(points.contains(key)){
                    IKHit hit;
                    bool supported=ikSpherePlane(points.at(key),.125f,{0,floorY,0},{0,1,0},hit)&&hit.depth<=.07f;
                    f.set("contact"+side,Json::fromBool(supported));contact|=supported;
                }
            }
            kinematics(points,f,kg,request.getBool("render",true)&&!points.empty());
        }
        f.set("joints",std::move(joints));f.set("confidence",std::move(conf));
        double force=0;bool haveForce=false,complete=true;
        for(const auto& s:streams){
            if(!s.poses.empty())continue;
            const auto readings=s.signals.replay(time);
            for(size_t j=0;j<readings.size();++j){
                const auto& ch=s.signals.channels()[j];
                const auto& reading=readings[j];
                auto value=Json::object();
                bool valid=s.residualUs<=gap/2&&reading.quality!=series::Quality::Missing;
                if(valid)value.set("value",Json::number(reading.value));
                value.set("unit",Json::string(std::string(units::symbol(ch.unit))));
                value.set("quality",Json::string(!valid?"missing":reading.quality==series::Quality::Recorded?"recorded":"interpolated"));
                channels.set(ch.id,std::move(value));
                if(s.kind=="plate"){
                    complete&=valid&&reading.quality==series::Quality::Recorded;
                    if(j==1){haveForce=true;force+=reading.value.toDouble();}
                }
            }
        }
        f.set("signals",std::move(channels));
        if(body&&body->residualUs<=gap/2&&complete&&contact&&haveForce&&force>=0&&f.has("center"))
            f.set("supportN",num(force));
        frames.push(std::move(f));
    }
    auto settings=cfg.isObject()?cfg:Json::object();
    if(body)settings.set("source",Json::string(body->id));
    doc.set("settings",std::move(settings));
    report.set("session",std::move(doc));report.set("streams",std::move(stats));report.set("frames",std::move(frames));
    return report;
}
} // namespace aiverse::medical
