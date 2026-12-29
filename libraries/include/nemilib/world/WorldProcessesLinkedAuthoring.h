// Bounded authored object links for ECHO / FRACTURE / AETHER.
// Document IDs are stable map entity IDs, NOT ECS pool indices or asset paths.
#pragma once
#include "WorldProcessesAuthoring.h"
#include <map>
#include <string>
#include <string_view>
#include <utility>

namespace nemi::lib::worldprocess::linked {

inline bool supports(std::string_view id){return fledge::processGroup(id)==fledge::ProcessGroup::Linked;}
inline Json defaults(std::string_view id){return supports(id)?fledge::processDefaults(id):Json::object();}
inline bool validValue(std::string_view id,std::string_view key,const Json& v){return supports(id)&&fledge::processValue(id,key,v);}
inline bool validate(std::string_view id,const Json& doc,std::string* error=nullptr){
    return authoring::said(supports(id)?fledge::processWrong(id,doc):"Unknown linked component",error);
}
inline bool edit(std::string_view id,std::string_view key,const Json& v,Json& doc,std::string* error=nullptr){
    return authoring::said(supports(id)?fledge::processEdit(id,key,v,doc):"Invalid linked field",error);
}
inline std::string_view targetType(std::string_view id){
    if(id=="EchoPortal"||id=="EchoEmitter"||id=="EchoReceiver")return "EchoZone";
    if(id=="FractureBond")return "FractureMember";
    if(id=="AetherDuct"||id=="AetherFlux")return "AetherGasCell";
    return {};
}
inline bool isReference(std::string_view id,std::string_view key){return supports(id)&&!fledge::processTarget(id,key).empty();}
inline bool resolveOne(const World& world,const std::map<std::string,Entity>& ids,
                       const std::string& name,std::string_view type,Entity& result){
    result=kNullEntity;
    if(name.empty())return true;
    const auto it=ids.find(name);
    if(it==ids.end()||!world.alive(it->second))return false;
    const Entity e=it->second;
    if(type=="EchoZone"&&!world.has<echo::AcousticZone>(e))return false;
    if(type=="FractureMember"&&!world.has<fracture::Member>(e))return false;
    if(type=="AetherGasCell"&&!world.has<aether::GasCell>(e))return false;
    result=e;
    return true;
}
inline bool apply(World& world,Entity entity,std::string_view id,
                  const Json& doc,const std::map<std::string,Entity>& ids,
                  std::string* error=nullptr){
    if(!world.alive(entity)||!validate(id,doc,error))return false;
    Entity a=kNullEntity,b=kNullEntity;
    const auto type=targetType(id);
    const std::string first=id=="FractureBond"?"first":
                            id=="AetherFlux"?"cell":
                            id=="EchoEmitter"||id=="EchoReceiver"?"zone":"from";
    const std::string second=id=="FractureBond"?"second":"to";
    if(!resolveOne(world,ids,doc[first].str(),type,a)||
       ((id=="EchoPortal"||id=="FractureBond"||id=="AetherDuct") &&
         !resolveOne(world,ids,doc[second].str(),type,b))){
        if(error)*error="Unresolved or incompatible map entity reference";
        return false;
    }
    if(id=="EchoPortal"){
        if(world.has<echo::AcousticPortal>(entity))return false;
        world.add<echo::AcousticPortal>(entity,
            echo::AcousticPortal{a,b,doc["loss"].integer(),
                                 doc["bidirectional"].boolean(),doc["enabled"].boolean()});
    }else if(id=="EchoEmitter"){
        if(world.has<echo::AcousticEmitter>(entity))return false;
        world.add<echo::AcousticEmitter>(entity,
            echo::AcousticEmitter{a,doc["intensity"].integer(),doc["enabled"].boolean()});
    }else if(id=="EchoReceiver"){
        if(world.has<echo::AcousticReceiver>(entity))return false;
        world.add<echo::AcousticReceiver>(entity,
            echo::AcousticReceiver{a,doc["threshold"].integer(),doc["enabled"].boolean()});
    }else if(id=="FractureBond"){
        if(world.has<fracture::Bond>(entity))return false;
        world.add<fracture::Bond>(entity,
            fracture::Bond{a,b,doc["strength"].integer(),doc["damage"].integer(),
                           doc["enabled"].boolean()});
    }else if(id=="AetherDuct"){
        if(world.has<aether::GasDuct>(entity))return false;
        world.add<aether::GasDuct>(entity,
            aether::GasDuct{a,b,doc["maximumPerTick"].integer(),
                            doc["oneWay"].boolean(),doc["enabled"].boolean()});
    }else if(id=="AetherFlux"){
        if(world.has<aether::GasFlux>(entity))return false;
        world.add<aether::GasFlux>(entity,
            aether::GasFlux{a,doc["smoke"].integer(),doc["toxin"].integer(),
                            doc["oxygen"].integer(),doc["enabled"].boolean()});
    }else return false;
    return true;
}
} // namespace nemi::lib::worldprocess::linked
