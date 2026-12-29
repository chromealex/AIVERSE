// Authored graph edges and producers for the seven additional ECS mechanics.
// All refs are immutable stable map IDs in JSON, resolved at game setup into
// generation-safe ECS Entity handles. No runtime ECS indices enter map files.
#pragma once
#include "WorldProcessesExtendedAuthoring.h"
#include "ImprintTrails.h"
#include "CircuitDevices.h"
#include "SocietyNpcTriggers.h"
#include "WorldProcessesLinkedAuthoring.h"
#include <map>
#include <string>
#include <string_view>
#include <utility>

namespace nemi::lib::worldprocess::extendedLinks {
inline bool supports(std::string_view id){return fledge::processGroup(id)==fledge::ProcessGroup::ExtendedLinks;}
inline Json defaults(std::string_view id){return supports(id)?fledge::processDefaults(id):Json{};}
inline bool validValue(std::string_view id,std::string_view key,const Json& v){return supports(id)&&fledge::processValue(id,key,v);}
inline bool validate(std::string_view id,const Json& doc,std::string* error=nullptr){
    return authoring::said(supports(id)?fledge::processWrong(id,doc):"Unknown world-process link type",error);
}
inline bool edit(std::string_view id,std::string_view key,const Json& v,Json& doc,std::string* error=nullptr){
    return authoring::said(supports(id)?fledge::processEdit(id,key,v,doc):"Invalid linked field",error);
}
// "" if the field is no link.
inline std::string referenceTarget(std::string_view id,std::string_view key){return supports(id)?fledge::processTarget(id,key):std::string{};}
inline bool isReference(std::string_view id,std::string_view key){return !referenceTarget(id,key).empty();}
inline bool hasExisting(const World& w,Entity e,std::string_view id){
    if(id=="MorphSpring")return w.has<morph::Spring>(e);
    if(id=="MorphForce")return w.has<morph::Force>(e);
    if(id=="CrowdSlot")return w.has<crowd::Slot>(e);
    if(id=="CrowdPreference")return w.has<crowd::Preference>(e);
    if(id=="ImprintLink")return w.has<imprint::Link>(e);
    if(id=="ImprintDeposit")return w.has<imprint::Deposit>(e);
    if(id=="ImprintTracker")return w.has<imprint::Tracker>(e);
    if(id=="CircuitWire")return w.has<circuit::Wire>(e);
    if(id=="CircuitGate")return w.has<circuit::Gate>(e);
    if(id=="CircuitSwitch")return w.has<circuit::Switch>(e);
    if(id=="CircuitDevice")return w.has<circuit::Device>(e);
    if(id=="GranularSource")return w.has<granular::Source>(e);
    if(id=="EvolvePressure")return w.has<evolve::Pressure>(e);
    if(id=="SocietyContact")return w.has<society::Contact>(e);
    if(id=="SocietyMessage")return w.has<society::Message>(e);
    if(id=="SocietyNpcTrigger")return w.has<society::NpcTrigger>(e);
    return false;
}
inline bool hasCompatible(const World& w,Entity e,std::string_view type){
    if(type=="CrowdSlot")return w.has<crowd::Slot>(e);
    if(type=="Entity")return w.alive(e);
    return extended::hasExisting(w,e,type);
}
inline bool apply(World& w,Entity e,std::string_view id,const Json& doc,
                  const std::map<std::string,Entity>& references,std::string* error=nullptr){
    if(!w.alive(e)||!validate(id,doc,error)||hasExisting(w,e,id))return false;
    std::map<std::string,Entity> links;
    for(const auto& [key,v]:doc.members()){
        const auto type=referenceTarget(id,key);
        if(type.empty())continue;
        Entity target=kNullEntity;
        if(!v.str().empty()){
            const auto it=references.find(v.str());
            if(it==references.end()||!w.alive(it->second)||
               !hasCompatible(w,it->second,type)){
                if(error)*error="Unresolved map ID or incompatible target: "+v.str();
                return false;
            }
            target=it->second;
        }
        links.emplace(key,target);
    }
    const auto n=[&](const char* key){return doc[key].integer();};
    const auto enabled=doc["enabled"].boolean();
    const auto ref=[&](const char* key){auto it=links.find(key);return it==links.end()?kNullEntity:it->second;};
    if(id=="MorphSpring")
        w.add<morph::Spring>(e,morph::Spring{ref("a"),ref("b"),
            n("restDx"),n("restDy"),n("restDz"),n("stiffness"),enabled});
    else if(id=="MorphForce")
        w.add<morph::Force>(e,morph::Force{ref("node"),n("x"),n("y"),n("z"),enabled});
    else if(id=="CrowdSlot")
        w.add<crowd::Slot>(e,crowd::Slot{n("x"),n("z"),enabled});
    else if(id=="CrowdPreference"){
        crowd::Preference p;
        p.agent=ref("agent");
        p.options[0]=ref("slot0");p.options[1]=ref("slot1");
        p.options[2]=ref("slot2");p.options[3]=ref("slot3");
        p.enabled=enabled;w.add<crowd::Preference>(e,p);
    }else if(id=="ImprintLink")
        w.add<imprint::Link>(e,imprint::Link{ref("a"),ref("b"),n("transfer"),enabled});
    else if(id=="ImprintDeposit")
        w.add<imprint::Deposit>(e,imprint::Deposit{ref("cell"),
            n("footprint"),n("scent"),n("residue"),enabled});
    else if(id=="ImprintTracker"){
        imprint::Tracker t;
        t.source=ref("source");t.cell=ref("cell");
        t.minimumDistance=n("minimumDistance");
        t.footprint=n("footprint");t.scent=n("scent");
        t.residue=n("residue");t.enabled=enabled;
        w.add<imprint::Tracker>(e,t);
    }
    else if(id=="CircuitWire")
        w.add<circuit::Wire>(e,circuit::Wire{ref("from"),ref("to"),
            doc["bidirectional"].boolean(),enabled});
    else if(id=="CircuitGate")
        w.add<circuit::Gate>(e,circuit::Gate{ref("inputA"),ref("inputB"),
            ref("output"),circuit::Op(std::uint8_t(n("op"))),enabled});
    else if(id=="CircuitSwitch")
        w.add<circuit::Switch>(e,circuit::Switch{
            ref("node"),doc["closed"].boolean(),enabled});
    else if(id=="CircuitDevice"){
        circuit::Device device;
        device.node=ref("node");device.enabled=enabled;
        device.requireSignal=doc["requireSignal"].boolean();
        device.kind=circuit::DeviceKind(std::uint8_t(n("kind")));
        w.add<circuit::Device>(e,device);
    }
    else if(id=="GranularSource")
        w.add<granular::Source>(e,granular::Source{ref("field"),
            std::uint16_t(n("x")),std::uint16_t(n("y")),n("delta"),enabled});
    else if(id=="EvolvePressure")
        w.add<evolve::Pressure>(e,evolve::Pressure{ref("region"),n("wear"),
            n("recovery"),n("enrichment"),n("consumption"),n("contamination"),
            n("purification"),n("growth"),n("regression"),enabled});
    else if(id=="SocietyContact")
        w.add<society::Contact>(e,society::Contact{ref("source"),ref("target"),
            std::uint16_t(n("trust")),enabled});
    else if(id=="SocietyNpcTrigger"){
        society::NpcTrigger t;
        t.person=ref("person");t.enabled=enabled;
        t.actionId=std::uint32_t(n("actionId"));
        t.mode=society::TriggerMode(std::uint8_t(n("mode")));
        t.once=doc["once"].boolean();
        if(!extended::hexKnowledge(doc["topicsHex"],&t.topics))return false;
        w.add<society::NpcTrigger>(e,t);
    }else if(id=="SocietyMessage"){
        society::Message m;
        m.source=ref("source");m.enabled=enabled;
        if(!extended::hexKnowledge(doc["topicsHex"],&m.topics))return false;
        w.add<society::Message>(e,m);
    }else return false;
    return true;
}
} // namespace nemi::lib::worldprocess::extendedLinks
