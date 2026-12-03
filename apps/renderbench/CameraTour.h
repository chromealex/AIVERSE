#pragma once
#include "engine/render/Renderer3D.h"
#include "engine/data/Json.h"
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <vector>

namespace aiverse::bench {
// Presentation-only shot track. Sample absolute time so frame rate cannot change the path.
struct CameraTour {
    struct Shot { render::Camera from, to; double duration; };
    std::vector<Shot> shots;
    double duration=0;
    bool continuousMotion=false;
    static render::float3 vector(const Json& j) {
        if(!j.isArray()||j.size()!=3)throw std::runtime_error("tour: expected xyz");
        render::float3 v{float(j[0].toDouble()),float(j[1].toDouble()),float(j[2].toDouble())};
        if(!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z))throw std::runtime_error("tour: nonfinite position");
        return v;
    }
    static render::Camera pose(const Json& j,float minDistance=.01f) {
        render::Camera c;c.target=vector(j["target"]);auto d=vector(j["eye"])-c.target;
        c.distance=render::length(d);
        const float fov=float(j["fovYDegrees"].toDouble(58.5));
        if(c.distance<minDistance||!std::isfinite(c.distance)||!std::isfinite(fov)||fov<5||fov>150)throw std::runtime_error("tour: invalid camera");
        c.pitch=std::asin(d.y/c.distance);c.yaw=std::atan2(d.x,d.z);c.fovY=fov*3.14159265f/180;
        if(std::abs(c.pitch)>1.55f)throw std::runtime_error("tour: vertical camera is unsupported");
        return c;
    }
    void load(const Json& j) {
        shots.clear();duration=0;continuousMotion=j.getBool("continuousMotion",false);
        if(!j["shots"].isArray()||j["shots"].size()==0)throw std::runtime_error("tour: shots required");
        // Explicit macro-scale tours may approach within 1 mm. All existing
        // tracks retain the 1 cm minimum and vertical-camera guard.
        const double minimum=j["minDistanceMetres"].toDouble(.01);
        if((j.has("minDistanceMetres")&&!j["minDistanceMetres"].isNumber())||
           !std::isfinite(minimum)||minimum<.001||minimum>.01)
            throw std::runtime_error("tour: minDistanceMetres must be in [0.001,0.01]");
        for(const auto& s:j["shots"].items()) {
            double t=s["duration"].toDouble();
            if(!std::isfinite(t)||t<0.1||t>3600)throw std::runtime_error("tour: invalid duration");
            shots.push_back({pose(s["from"],float(minimum)),pose(s["to"],float(minimum)),t});duration+=t;
        }
        if(duration>3600)throw std::runtime_error("tour: duration exceeds one hour");
    }
    bool joinsPrevious(int i) const {
        if(!continuousMotion || i<1 || size_t(i)>=shots.size())return false;
        const auto& a=shots[size_t(i)-1].to;
        const auto& b=shots[size_t(i)].from;
        return render::length(a.eye()-b.eye())<1.e-5f && render::length(a.target-b.target)<1.e-5f &&
               std::abs(a.fovY-b.fovY)<1.e-6f;
    }
    // Monotone cubic Hermite interpolation in seconds. Endpoints of a cut
    // inherit the shot velocity. Matching poses share one derivative.
    template<class Value>
    float continuousValue(int i,float t,Value value,bool angle=false) const {
        auto delta=[&](const Shot& s){
            const float d=value(s.to)-value(s.from);
            return angle?std::remainder(d,6.283185307f):d;
        };
        const auto& s=shots[size_t(i)];
        const float span=delta(s),speed=span/float(s.duration);
        auto tangent=[&](const Shot& other){
            const float v=delta(other)/float(other.duration);
            return speed*v>0.f?2.f*speed*v/(speed+v):0.f;
        };
        const float m0=joinsPrevious(i)?tangent(shots[size_t(i)-1]):speed;
        const float m1=joinsPrevious(i+1)?tangent(shots[size_t(i)+1]):speed;
        return value(s.from)+span*t*t*(3-2*t)+float(s.duration)*t*(1-t)*((1-t)*m0-t*m1);
    }
    render::Camera sample(double time,int& shot) const {
        if(shots.empty())throw std::runtime_error("tour: empty track");
        time=std::clamp(time,0.0,duration);shot=0;
        while(size_t(shot+1)<shots.size()&&time>=shots[size_t(shot)].duration)time-=shots[size_t(shot++)].duration;
        const auto& s=shots[size_t(shot)];float t=float(time/s.duration);
        if(continuousMotion) {
            auto c=s.from;
            const auto eye=render::float3{
                continuousValue(shot,t,[](const auto& p){return p.eye().x;}),
                continuousValue(shot,t,[](const auto& p){return p.eye().y;}),
                continuousValue(shot,t,[](const auto& p){return p.eye().z;})};
            c.yaw=continuousValue(shot,t,[](const auto& p){return p.yaw;},true);
            c.pitch=continuousValue(shot,t,[](const auto& p){return p.pitch;});
            c.fovY=continuousValue(shot,t,[](const auto& p){return p.fovY;});
            c.distance=continuousValue(shot,t,[](const auto& p){return p.distance;});
            c.target={0,0,0};c.target=eye-c.eye();return c;
        }
        // Quintic ease has zero velocity and acceleration at shot boundaries.
        t=t*t*t*(t*(t*6-15)+10);
        auto c=s.from;const auto eye=s.from.eye()*(1-t)+s.to.eye()*t;
        c.yaw+=std::remainder(s.to.yaw-c.yaw,6.2831853f)*t;
        c.pitch+=(s.to.pitch-c.pitch)*t;c.fovY+=(s.to.fovY-c.fovY)*t;
        c.distance+=(s.to.distance-c.distance)*t;
        c.target={0,0,0};c.target=eye-c.eye();return c;
    }
};
}
