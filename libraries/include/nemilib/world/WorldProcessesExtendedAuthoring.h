// Game-independent map/Studio authoring for the seven new ECS mechanics.
// No editor dependency; authored fields are distinct from live outputs.
#pragma once
#include "WorldProcessesAuthoring.h"
#include "WorldProcessesSuite.h"
#include "GranularDocument.h"
#include "engine/world/MorphGravityBinding.h"
#include <charconv>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <utility>

namespace nemi::lib::worldprocess::extended {
inline bool supports(std::string_view id){return fledge::processGroup(id)==fledge::ProcessGroup::Extended;}
inline Json defaults(std::string_view id){return supports(id)?fledge::processDefaults(id):Json{};}
inline bool validValue(std::string_view id,std::string_view key,const Json& v){return supports(id)&&fledge::processValue(id,key,v);}
inline bool validate(std::string_view id,const Json& doc,std::string* error=nullptr){
    return authoring::said(supports(id)?fledge::processWrong(id,doc):"Unknown World Processes authoring component",error);
}
inline bool edit(std::string_view id,std::string_view key,const Json& v,Json& doc,std::string* error=nullptr){
    return authoring::said(supports(id)?fledge::processEdit(id,key,v,doc):"Invalid world-process field",error);
}
inline bool hexKnowledge(const Json& value,std::uint64_t* output=nullptr){
    if(!value.isString()||value.str().size()!=16)return false;
    std::uint64_t bits=0;
    const auto& s=value.str();
    const auto [end,err]=std::from_chars(s.data(),s.data()+s.size(),bits,16);
    if(err!=std::errc{}||end!=s.data()+s.size())return false;
    if(output)*output=bits;
    return true;
}
inline bool hasExisting(const World& world,Entity e,std::string_view id){
    if(id=="MorphNode")return world.has<morph::Node>(e);
    if(id=="CrowdAgent")return world.has<crowd::Agent>(e);
    if(id=="ImprintCell")return world.has<imprint::Cell>(e);
    if(id=="CircuitNode")return world.has<circuit::Node>(e);
    if(id=="GranularField")return world.has<granular::Field>(e);
    if(id=="EvolveRegion")return world.has<evolve::Region>(e);
    if(id=="EvolveArea")return world.has<evolve::Area>(e);
    if(id=="SocietyPerson")return world.has<society::Person>(e);
    return false;
}
inline bool apply(World& world,Entity e,std::string_view id,const Json& doc,
                  std::string* error=nullptr){
    if(!world.alive(e)||!validate(id,doc,error)||hasExisting(world,e,id))return false;
    const auto n=[&](const char* key){return doc[key].integer();};
    const auto flag=[&](const char* key){return doc[key].boolean();};
    if(id=="MorphNode"){
        morph::Node v;
        v.x=v.restX=n("restX");v.y=v.restY=n("restY");v.z=v.restZ=n("restZ");
        v.drag=n("drag");v.anchored=flag("anchored");v.enabled=flag("enabled");
        world.add<morph::Node>(e,v);
        if(doc.has("gravityImpulseMilli")){
            morph::GravityBinding binding{e,100,int32_t(n("gravityImpulseMilli")),doc.getBool("gravityRelative",true),true};
            if(!morph::bindGravity(world,e,binding))return false;
        }
    }else if(id=="CrowdAgent"){
        crowd::Agent v;
        v.x=n("x");v.z=n("z");v.goalX=n("goalX");v.goalZ=n("goalZ");
        v.radius=n("radius");v.speed=n("speed");v.enabled=flag("enabled");
        world.add<crowd::Agent>(e,v);
    }else if(id=="ImprintCell"){
        imprint::Cell v;
        v.footprint=n("footprint");v.scent=n("scent");v.residue=n("residue");
        v.footprintFade=n("footprintFade");v.scentFade=n("scentFade");
        v.residueFade=n("residueFade");v.enabled=flag("enabled");
        world.add<imprint::Cell>(e,v);
    }else if(id=="CircuitNode"){
        circuit::Node v;
        v.supply=n("supply");v.demand=n("demand");
        v.drive=flag("drive");v.enabled=flag("enabled");
        world.add<circuit::Node>(e,v);
    }else if(id=="GranularField"){
        if(doc.has("width"))
            return granular::authoring::apply(world,e,doc,error);
        granular::Field v;
        v.capacity=n("capacity");v.mass[0]=n("initialMass");
        v.enabled=flag("enabled");
        world.add<granular::Field>(e,v);
    }else if(id=="EvolveArea"){
        // Generic standalone callers can set center later via setArea().
        // Map hydration overrides center from the real authored map.pos.
        evolve::Area v;
        v.halfWidthCm=n("halfWidthCm");
        v.halfDepthCm=n("halfDepthCm");
        v.centerXcm=doc.has("offsetXcm")?n("offsetXcm"):0;
        v.centerZcm=doc.has("offsetZcm")?n("offsetZcm"):0;
        v.enabled=flag("enabled");
        if(!evolve::setArea(world,e,v))return false;
    }else if(id=="EvolveRegion"){
        evolve::Region v;
        v.durability=n("durability");v.fertility=n("fertility");
        v.succession=n("succession");v.pollution=n("pollution");
        v.enabled=flag("enabled");
        world.add<evolve::Region>(e,v);
    }else if(id=="SocietyPerson"){
        society::Person v;
        if(!hexKnowledge(doc["knowledgeHex"],&v.knowledge))return false;
        v.credibility=std::uint16_t(n("credibility"));
        v.acceptance=std::uint32_t(n("acceptance"));
        v.enabled=flag("enabled");
        world.add<society::Person>(e,v);
    }else return false;
    return true;
}
} // namespace nemi::lib::worldprocess::extended
