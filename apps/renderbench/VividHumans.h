// VIVID digital humans in renderbench recipes ("vivid"): presentation only, no simulation state.
// Every human is authored like the Studio Human Creator / aiversemcp human_edit does it
// (vivid::HumanCreatorWorkbench + applyHumanCreatorEdit: preset, then DNA keys) and built with
// HumanCreatorWorkbench::buildPreview: a procedural bust ("bust") or the full-body figure ("figure").
// Per frame, as a pure function of the bench clock (frame-stepped captures reproduce):
//   body   - bust: humanBustIdleClip (head turns, breathing); figure: MotionWeave's shared walk
//            generator (humanWalkPreviewClip: stance feet baked with two-bone IK) blended with the
//            preview idle (humanPreviewClip: breathing, weight shift) along a closed path with stops
//   face   - humanIdleFace (blinks, saccades, optional emotion / viseme cycle) -> FaceController
//            -> HumanRigBinding (jaw, eyeballs with iris/cornea) + CpuActorStream sparse morphs
//   groom  - the card model rigidly follows the head (no strand simulation here)
// Streaming: with "cell": "<streaming cell id>" the humans follow that cell of BenchStreaming.h:
// CPU assets are built on a worker when the cell starts loading, uploaded on the owner thread, drawn
// while it is resident and released after the GPU fence of the last frame that drew them once it is
// unloaded. Without streaming (or AIVERSE_STREAMING=off) they are built at load.
// Recipe:
//   "vivid": {"groomQuality": "low|medium|high", "cell": "hall-range", "humans": [{
//      "id": "...", "kind": "bust" | "figure", "edit": {human_edit transaction},
//      "seed": 1, "expressions": true, "expressionPeriod": 24,
//      bust:   "head": [x,y,z] head centre or "base": [x,y,z] plinth top, "yawDegrees": a (model +Z = face), "headHeight": 0.235 m
//      figure: "outfit": {"top":[r,g,b],"bottom":[..],"shoes":[..]}, "floorY": y,
//              "path": {"points": [[x,z],...] closed loop, "speed": 1.2 m/s, "offset": seconds,
//                       "stops": [{"at": 0..1 of the loop, "seconds": 4, "lookYawDegrees": a}]}}]}
#pragma once
#ifdef AIVERSE_BENCH_VIVID
#include "engine/character/vivid/CpuActorStream.h"
#include "engine/character/vivid/HumanCreatorWorkbench.h"
#include "engine/character/vivid/HumanIdleFace.h"
#include "engine/character/vivid/HumanWalkPreview.h"
#endif
#include "engine/data/Json.h"
#include "engine/render/Renderer3D.h"
#include <algorithm>
#include <cmath>
#include <chrono>
#include <cstdio>
#include <future>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::bench {
struct VividHumans {
#ifndef AIVERSE_BENCH_VIVID
    Json audit=Json::array();
    std::string cell;
    void load(gfx::Device&,const Json& config,bool=false){if(config.has("vivid"))throw std::runtime_error("recipe \"vivid\" needs renderbench built with AIVERSE::vivid_human");}
    void sync(gfx::Device&,bool,bool){}
    void draw(render::Renderer3D&,float){}
    void release(gfx::Device&){}
#else
    static constexpr float kTau=6.28318530718f;
    struct Stop {float at=0,seconds=0,lookYaw=0;bool look=false;};
    struct Human {
        std::string id;
        bool figure=false;
        vivid::HumanPreviewAsset asset;
        std::unique_ptr<vivid::CpuActorStream> stream;
        vivid::FaceController face{0.06f};
        vivid::HumanIdleFaceSettings idle;
        render::AnimClip bodyIdle,walk;
        render::Pose pose,bind;
        std::vector<render::mat4> motion,facePose;
        render::mat4 model;                                  // model space -> world (without path motion)
        float scale=1,walkUnitsPerMeter=1,lastTime=-1;
        int root=0;
        // figure path: closed polyline (x, z) with cumulative lengths
        std::vector<render::float3> path;std::vector<float> along;
        float floorY=0,speed=1.2f,offset=0,lapLength=0;std::vector<Stop> stops;
        render::float3 head{0,0,0};float yaw=0;
        std::vector<render::ModelVertex> base;   // bind vertices for the facial stream (until publish)
    };
    using Prepared=std::vector<std::unique_ptr<Human>>;
    std::vector<std::unique_ptr<Human>> humans;
    struct Retired {std::vector<std::unique_ptr<Human>> humans;uint64_t fence=0;int polls=0;};
    std::vector<Retired> retired;
    std::future<Prepared> job;
    Json spec;
    std::string cell;                     // streaming cell the humans follow ("" = always resident)
    int publications=0,releases=0;
    gfx::Device* device=nullptr;
    Json audit=Json::array();

    static render::float3 v3(const Json& j,render::float3 f){return j.isArray()&&j.size()==3?render::float3{float(j[0].toDouble()),float(j[1].toDouble()),float(j[2].toDouble())}:f;}

    // Recipe parse; builds now unless the humans follow a streaming cell (`streamed`).
    void load(gfx::Device& d,const Json& config,bool streamed=false) {
        if(!config.has("vivid"))return;
        device=&d;
        spec=config["vivid"];
        cell=spec.getStr("cell");
        if(!streamed)cell.clear();
        if(cell.empty())publish(d,prepare(spec));
    }
    // CPU half (worker-safe): authoring transaction, procedural asset, clips, paths.
    static Prepared prepare(const Json& v) {
        Prepared out;
        const std::string q=v.getStr("groomQuality","medium");
        const auto quality=q=="low"?vivid::GroomQuality::Low:q=="high"?vivid::GroomQuality::High:vivid::GroomQuality::Medium;
        for(const auto& e:v["humans"].items()) {
            auto h=std::make_unique<Human>();
            h->id=e.getStr("id");h->figure=e.getStr("kind","bust")=="figure";
            vivid::HumanCreatorWorkbench creator;
            try{(void)vivid::applyHumanCreatorEdit(creator,e["edit"].isNull()?Json::object():e["edit"]);}
            catch(const std::exception& ex){throw std::runtime_error("vivid "+h->id+": "+ex.what());}
            vivid::HumanFigureOutfit outfit;
            outfit.top=v3(e["outfit"]["top"],outfit.top);outfit.bottom=v3(e["outfit"]["bottom"],outfit.bottom);
            outfit.shoes=v3(e["outfit"]["shoes"],outfit.shoes);
            h->asset=creator.buildPreview(quality,h->figure?&outfit:nullptr,vivid::HumanMaterialQuality::High);
            auto& m=*h->asset.head;
            h->idle.seed=std::uint32_t(e.getInt("seed",1));h->idle.expressions=e.getBool("expressions",false);
            h->idle.expressionPeriod=float(e["expressionPeriod"].toDouble(24));
            if(!h->idle.valid())throw std::runtime_error("vivid "+h->id+": invalid expression settings");
            render::bindPose(m,h->bind);
            const float headHeight=1.8f*creator.dna().anatomy.headScale;
            if(h->figure) {
                const float stature=m.boundsMax.y-m.boundsMin.y;
                h->scale=creator.dna().anatomy.heightMeters/stature;
                h->walkUnitsPerMeter=1/h->scale;
                const auto& p=e["path"];
                h->speed=float(p["speed"].toDouble(1.2));h->offset=float(p["offset"].toDouble(0));
                h->floorY=float(e["floorY"].toDouble(0));
                if(!(h->speed>0.2f&&h->speed<3))throw std::runtime_error("vivid "+h->id+": path speed 0.2..3 m/s");
                buildPath(*h,p);
                render::WalkCycleSettings walk;walk.duration=float(p["cycleSeconds"].toDouble(1.1));
                walk.rootSpeed=h->speed*h->walkUnitsPerMeter;
                h->walk=vivid::humanWalkPreviewClip(m,walk);
                h->bodyIdle=vivid::humanPreviewClip(m,0,true);
                h->root=m.findNode("root");
                h->model=render::mat4::scale({h->scale,h->scale,h->scale})*render::mat4::translate({0,-m.boundsMin.y,0});
            } else {
                h->scale=float(e["headHeight"].toDouble(0.235))/headHeight;
                h->head=v3(e["head"],{0,0,0});
                if(e.has("base")) {   // stand the bust on a plinth: the reference torso ends 1.84 + 0.75 * height/1.74 heads below
                    const auto& an=creator.dna().anatomy;
                    h->head=v3(e["base"],{0,0,0})+render::float3{0,(1.84f+0.75f*an.heightMeters/1.74f)*an.headScale*h->scale,0};
                }
                h->yaw=float(e["yawDegrees"].toDouble(0))*kTau/360;
                h->bodyIdle=vivid::humanBustIdleClip(m,h->asset.rig.head,h->idle.seed);
                h->model=render::mat4::translate(h->head)*render::mat4::rotateY(h->yaw)*render::mat4::scale({h->scale,h->scale,h->scale});
            }
            // Groom in real units for this head size, draped over the scalp (static cards).
            vivid::GroomShape shape;shape.unitsPerMeter=1/h->scale;shape.drape=true;
            shape.cardHalfWidthMeters=float(v["cardHalfWidthMeters"].toDouble(0.006));
            h->asset.groom.generate(creator.dna(),quality,shape);
            h->asset.hair=h->asset.groom.makeCardModel(creator.dna(),vivid::HumanMaterialQuality::High);
            if(!h->asset.hair)throw std::runtime_error("vivid "+h->id+": groom cards failed");
            h->base=m.vertices;
            out.push_back(std::move(h));
        }
        return out;
    }
    // Owner-thread half: GPU upload, CPU facial morph stream (works on every backend), static groom.
    void publish(gfx::Device& d,Prepared prepared) {
        const bool firstAudit=audit.size()==0;
        for(auto& h:prepared) {
            auto& m=*h->asset.head;
            if(!render::uploadModel(d,m,true))throw std::runtime_error("vivid "+h->id+": head upload failed: "+d.lastError());
            h->stream=std::make_unique<vivid::CpuActorStream>();
            if(!h->stream->initialize(d,m,h->asset.facialShapes,h->base))
                throw std::runtime_error("vivid "+h->id+": "+h->stream->lastError());
            h->base.clear();h->base.shrink_to_fit();
            if(h->asset.hair&&!render::uploadModel(d,*h->asset.hair))throw std::runtime_error("vivid "+h->id+": groom upload failed");
            if(firstAudit) {
                Json a=Json::object();
                a.set("id",Json::string(h->id));a.set("kind",Json::string(h->figure?"figure":"bust"));
                a.set("vertices",Json::number(int64_t(m.vertices.size())));a.set("facialTargets",Json::number(int64_t(h->asset.facialShapes.targets())));
                a.set("facialRoutes",Json::number(int64_t(h->asset.facialBinding.routes())));
                a.set("hairTriangles",Json::number(int64_t(h->asset.groom.triangleCount())));
                a.set("scale",Json::number(double(h->scale)));
                if(!cell.empty())a.set("cell",Json::string(cell));
                if(h->figure){a.set("lapMeters",Json::number(double(h->lapLength)));a.set("walkClipChannels",Json::number(int64_t(h->walk.channels.size())));}
                audit.push(a);
                std::fprintf(stderr,"VIVID %s (%s): %zu facial targets, %zu hair triangles%s%s\n",h->id.c_str(),
                             h->figure?"figure":"bust",h->asset.facialShapes.targets(),h->asset.groom.triangleCount(),
                             cell.empty()?"":", cell ",cell.c_str());
            }
            humans.push_back(std::move(h));
        }
        ++publications;
    }
    // Follow the streaming cell (frame start, owner thread): `wanted` = the cell is loading or
    // resident; `block` = a settled view (stills, spawn) that must be complete on its first frame.
    void sync(gfx::Device& d,bool wanted,bool block) {
        if(cell.empty())return;
        collect(d,false);
        if(wanted) {
            if(humans.empty()&&!job.valid())job=std::async(std::launch::async,[v=spec]{return prepare(v);});
            if(job.valid()&&(block||job.wait_for(std::chrono::seconds(0))==std::future_status::ready))publish(d,job.get());
        } else if(!humans.empty()) {
            // Not drawn from this frame on: this frame's fence covers every earlier use.
            Retired r;r.fence=d.gpuSubmissionFence();r.humans=std::move(humans);humans.clear();
            retired.push_back(std::move(r));++releases;
        }
    }
    void collect(gfx::Device& d,bool final) {
        const uint64_t completed=d.gpuCompletedFence();
        for(auto it=retired.begin();it!=retired.end();) {
            bool safe=it->fence&&completed>=it->fence;
            if(!safe&&(!it->fence||final||++it->polls>600))safe=d.waitForResourceIdle()||final;
            if(!safe){++it;continue;}
            for(auto& h:it->humans)releaseHuman(d,*h);
            it=retired.erase(it);
        }
    }
    static void releaseHuman(gfx::Device& d,Human& h) {
        if(h.stream)(void)h.stream->shutdownAfterIdle();
        if(h.asset.head)render::releaseModel(d,*h.asset.head);
        if(h.asset.hair)render::releaseModel(d,*h.asset.hair);
    }
    static void buildPath(Human& h,const Json& p) {
        std::vector<render::float3> pts;
        for(const auto& q:p["points"].items())pts.push_back({float(q[0].toDouble()),0,float(q[1].toDouble())});
        if(pts.size()<3)throw std::runtime_error("vivid "+h.id+": path needs >= 3 points");
        // Closed Catmull-Rom loop, sampled densely: smooth turns for the walk.
        const size_t n=pts.size();
        for(size_t i=0;i<n;++i)for(int k=0;k<32;++k) {
            const float t=float(k)/32;
            const auto& p0=pts[(i+n-1)%n];const auto& p1=pts[i];const auto& p2=pts[(i+1)%n];const auto& p3=pts[(i+2)%n];
            const float t2=t*t,t3=t2*t;
            h.path.push_back((p1*2.0f+(p2-p0)*t+(p0*2.0f-p1*5.0f+p2*4.0f-p3)*t2+(p1*3.0f-p0-p2*3.0f+p3)*t3)*0.5f);
        }
        h.along.assign(h.path.size()+1,0);
        for(size_t i=0;i<h.path.size();++i)h.along[i+1]=h.along[i]+render::length(h.path[(i+1)%h.path.size()]-h.path[i]);
        h.lapLength=h.along.back();
        for(const auto& s:p["stops"].items()) {
            Stop stop;stop.at=float(s["at"].toDouble(0));stop.seconds=float(s["seconds"].toDouble(3));
            stop.look=s.has("lookYawDegrees");stop.lookYaw=float(s["lookYawDegrees"].toDouble(0))*kTau/360;
            if(!(stop.at>=0&&stop.at<1&&stop.seconds>=0&&stop.seconds<60))throw std::runtime_error("vivid "+h.id+": invalid stop");
            h.stops.push_back(stop);
        }
        std::sort(h.stops.begin(),h.stops.end(),[](const Stop& a,const Stop& b){return a.at<b.at;});
    }
    // Position/tangent at distance s along the loop.
    static void sample(const Human& h,float s,render::float3& pos,float& heading) {
        s=std::fmod(s,h.lapLength);if(s<0)s+=h.lapLength;
        const auto it=std::upper_bound(h.along.begin(),h.along.end(),s);
        const size_t i=size_t(std::max<std::ptrdiff_t>(1,it-h.along.begin()))-1;
        const auto& a=h.path[i%h.path.size()];const auto& b=h.path[(i+1)%h.path.size()];
        const float seg=std::max(1e-6f,h.along[i+1]-h.along[i]);
        pos=a+(b-a)*((s-h.along[i])/seg);
        // Heading from a look-ahead chord: smoother than the segment direction.
        const float s2=std::fmod(s+0.35f,h.lapLength);
        const auto it2=std::upper_bound(h.along.begin(),h.along.end(),s2);
        const size_t j=size_t(std::max<std::ptrdiff_t>(1,it2-h.along.begin()))-1;
        const auto& c=h.path[j%h.path.size()];const auto& e=h.path[(j+1)%h.path.size()];
        const render::float3 ahead=c+(e-c)*((s2-h.along[j])/std::max(1e-6f,h.along[j+1]-h.along[j]));
        const auto dir=ahead-pos;heading=std::atan2(dir.x,dir.z);
    }
    // Walking schedule: the loop is cut at its stops (cyclic); each leg starts and ends at rest with
    // 0.5 s linear speed ramps, then the figure stands (idle) and turns by the stop's look yaw.
    // `distance` is along the loop, `walked` the total distance (drives the walk clip phase so stance
    // feet stay planted), `weight` the walk clip weight.
    struct Motion {float distance=0,walked=0,weight=1,look=0;};
    static Motion motionAt(const Human& h,float time) {
        constexpr float ramp=0.5f;
        Motion m;
        if(h.stops.empty()){m.walked=time*h.speed;m.distance=std::fmod(m.walked,h.lapLength);return m;}
        const size_t n=h.stops.size();
        const auto leg=[&](size_t k){
            float d=h.stops[(k+1)%n].at-h.stops[k].at;if(d<=0)d+=1;return d*h.lapLength;};
        float period=0;
        for(size_t k=0;k<n;++k)period+=h.stops[k].seconds+leg(k)/h.speed+ramp;
        const float laps=std::floor(time/period);
        float t=time-laps*period;
        float walked=laps*h.lapLength;
        for(size_t k=0;k<n;++k) {
            const Stop& s=h.stops[k];
            const float at=s.at*h.lapLength;
            if(t<s.seconds) {   // standing at stop k
                m.weight=0;m.distance=at;m.walked=walked;
                if(s.look){const float in=std::min(1.0f,t/1.2f),out=std::min(1.0f,(s.seconds-t)/1.2f);const float w=std::min(in,out);m.look=s.lookYaw*w*w*(3-2*w);}
                return m;
            }
            t-=s.seconds;
            const float D=leg(k),walkTime=D/h.speed+ramp;
            if(t<walkTime) {
                float d;
                if(t<ramp){m.weight=t/ramp;d=0.5f*h.speed*t*m.weight;}
                else if(t>walkTime-ramp){const float r=walkTime-t;m.weight=r/ramp;d=D-0.5f*h.speed*r*m.weight;}
                else{m.weight=1;d=0.5f*h.speed*ramp+h.speed*(t-ramp);}
                m.distance=std::fmod(at+d,h.lapLength);m.walked=walked+d;return m;
            }
            t-=walkTime;walked+=D;
        }
        m.weight=0;m.distance=h.stops[0].at*h.lapLength;m.walked=walked;return m;
    }
    void update(Human& h,float time) {
        auto& m=*h.asset.head;
        h.pose=h.bind;
        render::mat4 world=h.model;
        if(h.figure) {
            const auto motion=motionAt(h,time+h.offset);
            render::float3 pos;float heading;
            sample(h,motion.distance,pos,heading);
            render::sampleClip(h.bodyIdle,std::fmod(time+h.idle.seed*0.7f,h.bodyIdle.duration),h.pose);
            const float clipTime=std::fmod(motion.walked/h.speed,h.walk.duration);
            if(motion.weight>0)render::sampleClip(h.walk,clipTime,h.pose,motion.weight);
            if(h.root>=0)h.pose[size_t(h.root)].t=h.bind[size_t(h.root)].t;   // the path carries the travel
            world=render::mat4::translate({pos.x,h.floorY,pos.z})*render::mat4::rotateY(heading+motion.look)*h.model;
        } else render::sampleClip(h.bodyIdle,std::fmod(time,h.bodyIdle.duration),h.pose);
        render::worldMatrices(m,h.pose,h.motion);
        h.facePose.resize(h.motion.size());
        vivid::humanIdleFace(h.face,time,h.idle);
        const float dt=time-h.lastTime;
        if(h.lastTime<0||dt<0||dt>0.5f)h.face.snap();else h.face.advance(dt);
        h.lastTime=time;
        if(!h.asset.rig.compose(h.motion,h.facePose,h.face.frame()))h.facePose=h.motion;
        (void)h.stream->dispatch(h.face.frame(),h.asset.facialBinding);
        current=world;
    }
    render::mat4 current;
    void draw(render::Renderer3D& renderer,float seconds) {
        for(auto& hp:humans) {
            auto& h=*hp;
            update(h,std::max(0.0f,seconds));
            render::ModelDraw md;md.model=h.asset.head.get();md.world=current;md.nodeWorld=&h.facePose;
            (void)h.stream->attach(md);       // no override (bind face) if this frame's dispatch failed
            renderer.drawModel(md);
            if(h.asset.hair) {
                render::ModelDraw hair;hair.model=h.asset.hair.get();
                hair.world=current*vivid::humanRigidMatrix(h.facePose[size_t(h.asset.rig.head)]);
                renderer.drawModel(hair);
            }
        }
    }
    void release(gfx::Device& d) {
        if(job.valid())job.wait();
        if(!humans.empty()){Retired r;r.humans=std::move(humans);humans.clear();retired.push_back(std::move(r));}
        if(!retired.empty())(void)d.waitForResourceIdle();
        collect(d,true);
    }
#endif
};
}
