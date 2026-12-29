// A volume of gas as a document (engine/fledge/volume_records.fdg), and the grid made from it.
#pragma once
#include "SpectraVolumeGrid.h"
#include "SpectraSdfBinary.h"
#include "engine/data/Json.h"
#include <string>
#include <optional>

namespace nemi::spectra::volume {
struct AuthoredLight {
    float3 position{},color{1,1,1};
    float radius=5,intensity=0;
    bool valid()const;
};
inline bool validAttachment(const std::string& mode){return mode=="world"||mode=="follow"||mode=="trail";}
struct Asset {
    Config simulation;
    Material material;
    std::vector<AuthoredLight> lights;
    std::vector<Source> sources;
    std::optional<Source> impulse;
    float impulseSeconds=1;
    std::string obstacle;
    float physisWindResponse=0,physisGravityBlend=0;
    std::string attachment="world";
};
// A document that is not right changes only `error`.
bool readAsset(const Json& root,Asset& output,std::string& error);
Json writeAsset(const Asset& a);
// Every place times `scale` and moved, with at most the 4 lamps and 16 sources that an asset may have. `withBox`: the cells too.
Asset placedAsset(const Asset& a,float3 by,float scale,bool withBox);
// {"eye":[x,y,z],"direction":[x,y,z],"distance":d} as seven numbers.
bool readRay(const Json& ray,std::array<float,7>& out);
// Atomic creation; explicit resource owner; no filesystem or RHI authority.
inline bool initAsset(const Asset& a,GasGrid& out,std::string& error,const fx::SdfResourceReader& reader={}){
    if(!a.simulation.valid()||!a.material.valid()||a.sources.size()>kMaxSources){error="Invalid volume asset";return false;}
    GasGrid next;
    if(!next.init(a.simulation)||!next.setSources(a.sources)){error="Invalid volume simulation or sources";return false;}
    if(!a.obstacle.empty()){
        fx::StaticSdfVolume sdf;
        if(!fx::validSdfResourcePath(a.obstacle)||!reader){error="Volume obstacle requires safe resource reader";return false;}
        if(!fx::loadSdfBinary(a.obstacle,reader,sdf,error)||!next.setObstacle(sdf)){
            if(error.empty())error="Invalid volume obstacle";return false;
        }
    }
    if(a.impulse&&(!between(a.impulseSeconds,.001f,1.f)||!next.inject(*a.impulse,a.impulseSeconds))){error="Invalid volume impulse";return false;}
    out=std::move(next);error.clear();return true;
}
}
