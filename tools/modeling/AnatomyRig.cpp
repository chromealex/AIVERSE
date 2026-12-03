#include "AnatomyRig.h"
#include "Inspector.h"
#include "engine/animation/MotionWeave.h"
#include <cmath>

namespace aiverse::modeling::anatomy {
namespace {
Json vector(float3 p) {
    auto v=Json::array();
    for (float x:{p.x,p.y,p.z}) v.push(Json::number(double(x),8));
    return v;
}
Json turn(float3 axis,float degrees) {
    float a=degrees*3.14159265f/360.f;
    auto q=vector(axis*std::sin(a));
    q.push(Json::number(double(std::cos(a)),8));
    return q;
}
void limits(float v,float lo,float hi,const char* key) {
    require(std::isfinite(v)&&v>=lo&&v<=hi,std::string("invalid posture ")+key);
}
}

Json rigDocument(const Catalog& catalog,const View& view,const vivid::HumanDNA& dna,const Posture& p) {
    dna.validate();
    limits(p.armDegrees,0,160,"arm");limits(p.elbowDegrees,0,145,"elbow");
    limits(p.kneeDegrees,0,120,"knee");limits(p.breath,0,1,"breath");
    limits(p.headDegrees,-65,65,"head");limits(p.tremorDegrees,-5,5,"tremor");
    auto doc=document(catalog,view);
    auto& a=dna.anatomy;
    float height=a.heightMeters/1.7194712f;
    float width=1+.4f*(a.shoulderWidth-.5f), buildFactor=1+.5f*(a.bodyBuild-.5f);
    for (auto& m:doc.member("materials").itemsMut()) if (m.getStr("id")=="skin") {
        auto& color=m.member("color");
        for (int i=0;i<3;++i) color.at(i)=Json::number(double(dna.skin.melaninColor[i]),6);
    }
    auto channels=Json::array();
    auto key=[&](const std::string& id,const char* path,Json from,Json to) {
        auto track=Json::object(),values=Json::array();
        track.set("node",Json::string(id));track.set("path",Json::string(path));
        track.set("times",Json::parse("[0,1]"));
        values.push(std::move(from));values.push(std::move(to));
        track.set("values",std::move(values));channels.push(std::move(track));
    };
    auto& nodes=doc.member("nodes");
    std::map<std::string,float3> pivots;
    auto joint=[&](std::string id,std::string parent,float3 pivot,float3 axis,float angle) {
        auto node=Json::object();
        node.set("id",Json::string(id));
        float3 local=pivot;
        if (!parent.empty()) {
            node.set("parent",Json::string(parent));local=local-pivots.at(parent);
        } else node.set("scale",vector({height,height,height}));
        if (id=="head") node.set("scale",vector({a.headScale*a.headWidth,a.headScale,a.headScale}));
        node.set("translation",vector(local));nodes.push(std::move(node));pivots[id]=pivot;
        if (angle!=0 || id=="head") key(id,"rotation",turn(axis,0),turn(axis,angle));
    };
    joint("root","",{0,0,0},{},0);
    joint("chest","root",{0,.94f,0},{},0);
    joint("head","chest",{0,1.48f,0},{0,1,0},p.headDegrees);
    for (float s:{-1.f,1.f}) {
        std::string side=s>0?".L":".R";
        float x=.163f*s*width;
        joint("shoulder"+side,"chest",{x,1.39f,-.019f},{0,0,s},p.armDegrees+p.tremorDegrees);
        joint("elbow"+side,"shoulder"+side,{s*(.219f+.163f*(width-1)),1.11f,-.018f},{-1,0,0},p.elbowDegrees);
        joint("hip"+side,"root",{s*.096f,.89f,-.02f},{},0);
        joint("knee"+side,"hip"+side,{s*.077f,.45f,.005f},{1,0,0},p.kneeDegrees);
    }
    for (size_t i=0;i<catalog.parts.size();++i) {
        auto& part=catalog.parts[i];
        auto& node=nodes.at(i);
        require(pivots.count(part.joint),"unmapped teaching joint "+part.joint);
        auto center=part.center, radius=part.radii;
        if (part.joint.starts_with("shoulder")||part.joint.starts_with("elbow"))
            center.x+=(part.joint.ends_with(".L")?.163f:-.163f)*(width-1);
        if (part.joint=="chest" && part.geometry[0].has("q16")) {
            center.x*=width;radius.x*=width;
        }
        if (part.layer=="muscle"||part.layer=="fat"||(part.layer=="skin"&&part.joint!="head")) {
            radius.x*=buildFactor;radius.z*=buildFactor;
        }
        node.set("parent",Json::string(part.joint));
        auto local=center-pivots.at(part.joint);
        node.set("translation",vector(local));node.set("scale",vector(radius));
        float3 target=radius;
        if (part.id.starts_with("biceps.") || part.id.starts_with("quadriceps.")) {
            float flex=part.id.starts_with("biceps.")?p.elbowDegrees/145:p.kneeDegrees/120;
            float bulge=1+.12f*flex;
            target={radius.x*bulge,radius.y/(bulge*bulge),radius.z*bulge};
        }
        if (part.id.starts_with("lung.")||part.id.starts_with("bronchi.")||part.id=="torso"||part.id.starts_with("rib")||part.id=="sternum") {
            float k=p.breath*((part.id.starts_with("lung.")||part.id.starts_with("bronchi."))?.06f:.035f);
            target={radius.x*(1+k),radius.y*(1+k*.5f),radius.z*(1+k)};
            float forward=part.id=="sternum"?.0075f:.004f;
            key(part.id,"translation",vector(local),vector(local+float3{0,.006f*p.breath,forward*p.breath}));
        }
        if (length(target-radius)>0) key(part.id,"scale",vector(radius),vector(target));
    }
    auto clip=Json::parse(R"({"id":"Posture"})");
    clip.set("channels",std::move(channels));doc.member("clips").push(std::move(clip));
    doc.set("graph",Json::parse(R"({"nodes":[{"id":"pose","kind":"clip","loop":false,"clip":"Posture"}],"output":"pose"})"));
    return doc;
}

Pose evaluateRig(const Model& model,const Json& graph,float phase) {
    limits(phase,0,1,"phase");
    using namespace motionweave;
    World presentation;
    auto entity=presentation.create();
    auto& asset=presentation.add<AnimationAssetComponent>(entity);
    asset.model=&model;asset.graph=AnimationGraph::compile(model,graph);
    presentation.add<AnimationInputsComponent>(entity);
    presentation.add<AnimationPlayerComponent>(entity);
    presentation.add<AnimationPoseComponent>(entity);
    presentation.add<AnimationBudgetComponent>(entity);
    presentation.add<AnimationDiagnosticsComponent>(entity);
    MotionWeave::update(presentation,phase);
    auto& pose=presentation.get<AnimationPoseComponent>(entity);
    require(pose.valid,"MotionWeave failed to publish atlas pose");
    return pose.local;
}

Json inspectRig(const Json& doc,float phase) {
    auto source=doc;
    source.erase("inspector");
    auto built=build(source);
    auto pose=evaluateRig(*built.model,doc["graph"],phase);
    auto frame=inspectPose(*built.model,doc["inspector"],pose,phase);
    std::vector<mat4> world;
    worldMatrices(*built.model,pose,world);
    for (auto& part:frame.member("parts").itemsMut()) {
        auto matrix=Json::array();
        auto& transform=world.at(built.model->findNode(part.getStr("node")));
        for (auto v:transform.m) matrix.push(Json::number(double(v),9));
        part.set("world",std::move(matrix));
    }
    return frame;
}
} // namespace aiverse::modeling::anatomy
