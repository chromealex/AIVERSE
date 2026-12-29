// Nemi World Processes: document authoring contract for self-contained ECS components.
// Project native setup explicitly applies validated map data to real ECS entities;
// this header has no Studio/Editor/game dependencies and performs no runtime writes
// on behalf of the UI. Persistent map changes remain owned by MapDoc.
// The rules of the documents are Fledge (engine/fledge/process_forms.fdg).
#pragma once
#include "EchoEcs.h"
#include "engine/world/FractureEcs.h"
#include "AetherEcs.h"
#include "engine/data/Json.h"
#include "engine/world/fledge/ProcessForms.h"
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <utility>

namespace nemi::lib::worldprocess::authoring {
inline bool supports(std::string_view id){return fledge::processGroup(id)==fledge::ProcessGroup::Alone;}
inline Json defaults(std::string_view id) {return supports(id)?fledge::processDefaults(id):Json::object();}
inline bool validValue(std::string_view id,std::string_view key,const Json& v){return supports(id)&&fledge::processValue(id,key,v);}
// `error` gets what is wrong, if anything is.
inline bool said(std::string wrong,std::string* error){
    const bool fine=wrong.empty();
    if(error&&!fine)*error=std::move(wrong);
    return fine;
}
inline bool validate(std::string_view id,const Json& values,std::string* error=nullptr) {
    return said(supports(id)?fledge::processWrong(id,values):"Unknown authorable world-process component",error);
}
inline bool edit(std::string_view id,std::string_view key,const Json& value,Json& document,std::string* error=nullptr) {
    return said(supports(id)?fledge::processEdit(id,key,value,document):"Invalid authoring component or field",error);
}
// Call explicitly from project-native entity creation after the spawn's
// stable authored-document-id -> runtime Entity mapping has been resolved.
// Component is constructed only after full validation. Not installed
// automatically: legacy hosts without this adapter do not claim support.
inline bool apply(World& world,Entity entity,std::string_view id,
                  const Json& document,std::string* error=nullptr) {
    if(!world.alive(entity) || !validate(id,document,error))return false;
    if(id=="EchoZone"){
        if(world.has<echo::AcousticZone>(entity))return false;
        world.add<echo::AcousticZone>(
            entity,echo::AcousticZone{document["enabled"].boolean()});
    }else if(id=="FractureMember"){
        if(world.has<fracture::Member>(entity))return false;
        world.add<fracture::Member>(
            entity,fracture::Member{document["anchored"].boolean(),false,false});
    }else if(id=="AetherGasCell"){
        if(world.has<aether::GasCell>(entity))return false;
        world.add<aether::GasCell>(entity,aether::GasCell{
            document["smoke"].integer(),document["toxin"].integer(),
            document["oxygen"].integer(),
            std::numeric_limits<std::uint32_t>::max(),
            document["enabled"].boolean()
        });
    }else return false;
    return true;
}
} // namespace nemi::lib::worldprocess::authoring
