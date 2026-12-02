// Deterministic moving light sets for LumaWeave (presentation only, no ECS
// authority): every light is a pure function of (description, seconds), so a
// fixed-step offline render (renderbench --video) is reproducible frame by
// frame and a live view never accumulates drift. Keys are
// (namespace << 32) | index: stable for the whole run, always >= 2^32 as
// LumaHost::setDynamicLights requires.
//
// JSON (renderbench recipe "movingLights", any host may parse the same block):
// { "namespace": 7, "switch": "corridor", "cell": "hall-corridor", "region": {"min":[..],"max":[..]},
//   "groups": [
//     {"type":"lane",  "from":[x,y,z], "to":[x,y,z], "count":120, "speed":2.5,
//      "wobble":[side, up], "wobbleHz":0.3, "side":[x,y,z], "fade":1.5, ...},
//     {"type":"orbit", "center":[x,y,z], "radius":1.2, "count":12,
//      "angularSpeed":0.8, "bob":0.3, "bobHz":0.25, ...},
//     {"type":"pulse", "from":[..], "to":[..], "count":60, "wavelength":8,
//      "waveSpeed":6, "sharpness":4, ...}],
//   common per group: "radius" (m), "intensity", "colors": [[r,g,b] linear..],
//   "sourceRadius" (m, sphere source), "shadows": false, "halo" (glow size m)}
// lane: `count` lights evenly spaced along from->to, all moving at `speed`
//   (m/s, negative = backwards) and wrapping; they fade in/out over `fade`
//   metres at both ends, so a wrap never pops. Optional sinusoidal wobble.
// orbit: `count` lights on a horizontal circle, rotating at angularSpeed rad/s.
// pulse: fixed lights along a segment whose brightness follows a travelling
//   wave (cos^sharpness), a pulse running along a ceiling or floor line.
// All motion is C-infinity in time: no step changes, hence no strobing.
#pragma once
#include "engine/data/Json.h"
#include "LumaWeaveLights.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::render {

struct LumaLightChoreography {
    enum class Kind : uint8_t { Lane, Orbit, Pulse, Tube };
    struct Group {
        Kind kind=Kind::Lane;
        float3 from{},to{},side{0,0,1};        // lane / pulse segment; lateral axis
        float3 center{};                       // orbit
        uint32_t count=0;
        float speed=0,fade=1;                  // lane
        float wobbleSide=0,wobbleUp=0,wobbleHz=.3f;
        float orbitRadius=1,angularSpeed=1,bob=0,bobHz=.25f;
        float wavelength=8,waveSpeed=4,sharpness=4,floor=0;  // pulse
        float radius=1.5f,intensity=1,sourceRadius=0,halo=0;
        bool shadows=false;
        std::vector<float3> colors{{1,1,1}};
    };
    struct Halo { float3 position,color; float size,alpha; };

    std::vector<Group> groups;
    uint32_t sourceNamespace=1;
    std::string switchId,cellId;   // host hooks: light switch id, streaming cell id
    bool hasRegion=false;
    float3 regionMin{},regionMax{};

    size_t count() const {size_t n=0;for(const auto& g:groups)n+=g.count;return n;}

    static float3 vec(const Json& j,float3 fallback,const char* what) {
        if(j.isNull())return fallback;
        if(!j.isArray()||j.size()!=3)throw std::runtime_error(std::string("movingLights: ")+what+" needs [x,y,z]");
        float3 v{float(j[0].toDouble()),float(j[1].toDouble()),float(j[2].toDouble())};
        if(!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z))throw std::runtime_error(std::string("movingLights: nonfinite ")+what);
        return v;
    }
    static float num(const Json& j,const char* key,float fallback,float lo,float hi) {
        const float v=float(j[key].toDouble(fallback));
        if(!std::isfinite(v)||v<lo||v>hi)throw std::runtime_error(std::string("movingLights: ")+key+" out of range");
        return v;
    }

    static LumaLightChoreography parse(const Json& j) {
        LumaLightChoreography c;
        if(j.isNull())return c;
        const double ns=j["namespace"].toDouble(1);
        if(!(ns>=1&&ns<=4294967295.0)||ns!=std::floor(ns))throw std::runtime_error("movingLights: namespace must be an integer >= 1");
        c.sourceNamespace=uint32_t(ns);
        c.switchId=j.getStr("switch");c.cellId=j.getStr("cell");
        if(j.has("region")) {
            c.hasRegion=true;c.regionMin=vec(j["region"]["min"],{},"region.min");c.regionMax=vec(j["region"]["max"],{},"region.max");
            if(c.regionMin.x>c.regionMax.x||c.regionMin.y>c.regionMax.y||c.regionMin.z>c.regionMax.z)throw std::runtime_error("movingLights: region min > max");
        }
        for(const auto& g:j["groups"].items()) {
            Group out;const auto type=g.getStr("type","lane");
            if(type=="lane")out.kind=Kind::Lane;else if(type=="orbit")out.kind=Kind::Orbit;else if(type=="pulse")out.kind=Kind::Pulse;
            else if(type=="tube")out.kind=Kind::Tube;
            else throw std::runtime_error("movingLights: group type must be lane, orbit, pulse or tube");
            const double n=g["count"].toDouble(out.kind==Kind::Tube?1:0);
            if(!(n>=0&&n<=LumaWeaveRegistry::kMaxSources)||n!=std::floor(n))throw std::runtime_error("movingLights: count must be 0..4096");
            out.count=uint32_t(n);
            out.from=vec(g["from"],{},"from");out.to=vec(g["to"],out.from,"to");
            if(out.kind==Kind::Tube) {
                const float extent=length(out.to-out.from);
                if(n!=1 || !std::isfinite(extent) || extent<1e-5f || extent>2000)
                    throw std::runtime_error("movingLights: tube requires one nonzero segment up to 2000 m");
            }
            out.side=vec(g["side"],{0,0,1},"side");
            const float sl=std::sqrt(dot(out.side,out.side));out.side=sl>1e-6f?out.side*(1/sl):float3{0,0,1};
            out.center=vec(g["center"],{},"center");
            out.speed=num(g,"speed",0,-100,100);out.fade=num(g,"fade",1,0,100);
            if(g.has("wobble")) {
                const auto& w=g["wobble"];
                if(!w.isArray()||w.size()!=2)throw std::runtime_error("movingLights: wobble needs [side, up]");
                out.wobbleSide=float(w[0].toDouble());out.wobbleUp=float(w[1].toDouble());
                if(!std::isfinite(out.wobbleSide)||!std::isfinite(out.wobbleUp)||std::abs(out.wobbleSide)>100||std::abs(out.wobbleUp)>100)
                    throw std::runtime_error("movingLights: wobble out of range");
            }
            out.wobbleHz=num(g,"wobbleHz",.3f,0,20);
            out.orbitRadius=num(g,"orbitRadius",num(g,"ringRadius",1,0,1000),0,1000);
            out.angularSpeed=num(g,"angularSpeed",1,-100,100);
            out.bob=num(g,"bob",0,0,100);out.bobHz=num(g,"bobHz",.25f,0,20);
            out.wavelength=num(g,"wavelength",8,.1f,1000);out.waveSpeed=num(g,"waveSpeed",4,-1000,1000);
            out.sharpness=num(g,"sharpness",4,.5f,64);out.floor=num(g,"floor",0,0,1);
            out.radius=num(g,"radius",1.5f,.05f,1000);out.intensity=num(g,"intensity",1,0,10000);
            out.sourceRadius=num(g,"sourceRadius",0,0,999);
            if(out.sourceRadius>=out.radius)throw std::runtime_error("movingLights: sourceRadius must be below radius");
            out.halo=num(g,"halo",0,0,10);
            out.shadows=g.getBool("shadows",false);
            if(g.has("colors")) {
                out.colors.clear();
                for(const auto& col:g["colors"].items()){auto v=vec(col,{},"colors[]");
                    if(v.x<0||v.y<0||v.z<0||v.x>10000||v.y>10000||v.z>10000)throw std::runtime_error("movingLights: colour out of range");
                    out.colors.push_back(v);}
                if(out.colors.empty())throw std::runtime_error("movingLights: colors must not be empty");
            }
            c.groups.push_back(std::move(out));
        }
        if(c.count()>LumaWeaveRegistry::kMaxSources)throw std::runtime_error("movingLights: more than 4096 lights");
        return c;
    }

    // Appends every light at time `seconds` (scaled by `level`, e.g. a light
    // switch fade); a light whose intensity is zero is still published (stable
    // set), it just adds nothing. `halos` (optional) gets one glow per light.
    void evaluate(double seconds,float level,std::vector<LumaLight>& out,std::vector<Halo>* halos=nullptr) const {
        constexpr double tau=6.283185307179586;
        level=std::clamp(std::isfinite(level)?level:0.f,0.f,1.f);
        uint32_t index=0;
        for(const auto& g:groups) {
            const float3 axis=g.to-g.from;const float length=std::sqrt(dot(axis,axis));
            float3 up=cross(g.side,length>1e-6f?axis*(1/length):float3{1,0,0});
            if(dot(up,up)<1e-8f)up={0,1,0};else up=normalize(up);
            if(up.y<0)up=up*-1.f;
            for(uint32_t i=0;i<g.count;++i,++index) {
                LumaLight l;
                l.key=(uint64_t(sourceNamespace)<<32)|uint64_t(index);
                l.color=g.colors[i%g.colors.size()];
                l.radius=g.radius;l.castsShadows=g.shadows;
                double gain=1;
                const double phase=double(i)/std::max<uint32_t>(g.count,1);
                if(g.kind==Kind::Tube) {
                    l.kind=LumaLightKind::Tube;l.position=(g.from+g.to)*.5f;
                    l.direction=axis*(1/length);l.halfLength=.5f*length;l.sourceRadius=g.sourceRadius;
                } else if(g.kind==Kind::Orbit) {
                    const double a=phase*tau+double(g.angularSpeed)*seconds;
                    const double bob=g.bob*std::sin(tau*(g.bobHz*seconds+phase));
                    l.position={g.center.x+float(g.orbitRadius*std::cos(a)),g.center.y+float(bob),g.center.z+float(g.orbitRadius*std::sin(a))};
                } else {
                    double s=phase;
                    if(g.kind==Kind::Lane&&length>1e-6f) {
                        s=phase+double(g.speed)*seconds/length;s-=std::floor(s);
                        const double d=s*length,e=g.fade;
                        auto smooth=[](double x){x=std::clamp(x,0.0,1.0);return x*x*(3-2*x);};
                        if(e>0)gain=smooth(d/e)*smooth((length-d)/e);
                    } else if(g.count>1) s=double(i)/double(g.count-1);
                    float3 p=g.from+axis*float(s);
                    if(g.kind==Kind::Lane&&(g.wobbleSide!=0||g.wobbleUp!=0)) {
                        const double w=tau*(g.wobbleHz*seconds+phase*7.31);
                        p=p+g.side*float(g.wobbleSide*std::sin(w))+up*float(g.wobbleUp*std::sin(w*1.37+1.1));
                    }
                    if(g.kind==Kind::Pulse) {
                        const double wave=.5+.5*std::cos(tau*(s*length/g.wavelength-double(g.waveSpeed)*seconds/g.wavelength));
                        gain=g.floor+(1-g.floor)*std::pow(wave,double(g.sharpness));
                    }
                    l.position=p;
                }
                l.intensity=float(g.intensity*gain*level);
                if(g.kind!=Kind::Tube && g.sourceRadius>0){l.kind=LumaLightKind::Sphere;l.sourceRadius=g.sourceRadius;}
                if(!lumaValidLight(l))throw std::runtime_error("movingLights: invalid light (check radius/colour)");
                out.push_back(l);
                if(halos&&g.halo>0&&l.intensity>0) {
                    const float m=std::max({l.color.x,l.color.y,l.color.z,1e-4f});
                    halos->push_back({l.position,l.color*(1/m),g.halo,float(std::min(1.0,gain*level))});
                }
            }
        }
    }
};

} // namespace aiverse::render
