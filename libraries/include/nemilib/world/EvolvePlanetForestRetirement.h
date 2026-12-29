// Retirement of spent planetary forest bodies. The existing deadwood ledger
// owns mass; the existing consequence owner owns physical records.
#pragma once
#include "engine/fledge/PlanetSteps.h"
#include <algorithm>
#include "engine/world/EvolvePlanetDeadwood.h"
#include "engine/world/PlanetConsequenceOwner.h"

namespace nemi::lib::worldprocess {
struct PlanetForestRetirement {
    std::vector<ConsequenceKey> retired;
};
// Call at the authoritative world barrier, before publishing the next
// native physics frame. A missing ledger entry never means zero mass.
// Stable plant IDs are not reused after a delivered fall.
inline std::optional<PlanetForestRetirement> retireSpentPlanetForestBodies(
        World& world,const game::Surface& surface,uint32_t tick){
    using namespace terraweave;
    const auto* source=world.resourceConst<PlanetConsequenceResource>();
    PlanetForestRetirement result;
    if(tick==UINT32_MAX)return {};
    if(!source||source->bodies.empty())return result;
    const auto* wood=world.resourceConst<evolve::PlanetDeadwoodResource>();
    const auto* roots=world.resourceConst<TerraWeaveAuthorityResource>();
    const auto* delivery=world.resourceConst<evolve::PlanetRootDeliveryResource>();
    if(!wood||!roots||!delivery||!surface.tab||
       source->bodies.size()>kMaxConsequences||
       roots->rooted.size()!=delivery->bindings.size()||
       roots->rooted.size()>evolve::kMaxPlanetRootBindings||
       delivery->events.size()>evolve::kMaxPlanetPlantFallEvents||
       !evolve::validPlanetDeadwood(*wood,surface))return {};
    try{
        std::vector<int64_t> plants,bindings,asked; // the kind and the key of each
        for(const auto& plant:roots->rooted)plants.insert(plants.end(),{int64_t(plant.anchor.speciesId),int64_t(plant.anchor.plantKey)});
        for(const auto& binding:delivery->bindings)bindings.insert(bindings.end(),{int64_t(binding.id.speciesId),int64_t(binding.id.key)});
        for(const auto& record:source->bodies)asked.insert(asked.end(),{int64_t(record.key.species),int64_t(record.key.source)});
        std::vector<int32_t> plantOf(source->bodies.size()),bindingOf(source->bodies.size()),rooted(delivery->bindings.size());
        if(!fledge::keyRows(bindings,plants,rooted)||std::find(rooted.begin(),rooted.end(),-1)!=rooted.end()||
           !fledge::keyRows(asked,plants,plantOf)||!fledge::keyRows(asked,bindings,bindingOf))return {};
        std::map<ConsequenceKey,const evolve::PlanetPlantFallRecord*> receipts;
        for(const auto& receipt:delivery->events){
            if(!evolve::validPlanetPlantFall(receipt.fall)||
               !receipts.emplace(consequenceKey(receipt.fall),&receipt).second)return {};
        }
        auto next=*source;
        std::vector<ConsequenceBody> retained;
        retained.reserve(next.bodies.size());
        for(size_t at=0;at<next.bodies.size();++at){
            const auto& record=next.bodies[at];
            bool remove=false;
            if(record.key.kind==ConsequenceKind::Plant&&plantOf[at]>=0&&bindingOf[at]>=0&&roots->rooted[size_t(plantOf[at])].fallen){
                const AnchoredPlantId id{record.key.species,record.key.source};
                const auto& binding=delivery->bindings[size_t(bindingOf[at])];
                const auto receipt=receipts.find(record.key);
                const auto log=std::lower_bound(wood->ledger.logs.begin(),wood->ledger.logs.end(),id,
                    [](const auto& entry,auto key){return entry.id<key;});
                if(receipt!=receipts.end()&&receipt->second->acknowledged&&
                   log!=wood->ledger.logs.end()&&log->id==id&&
                   fledge::usedUp(record.key.tick,record.lastMotionTick,log->createdTick,log->lastEvaluatedTick,log->remainingUnits,tick)&&
                   record.body==binding.bodyId&&record.body==receipt->second->fall.bodyId&&
                   binding.plantedPosition==receipt->second->fall.plantedPosition){
                    const auto address=evolve::planetDeadwoodAddress(surface,binding);
                    if(!address||!validConsequence(record))return {};
                    remove=address->first==log->xCm&&address->second==log->zCm;
                }
            }
            if(remove)result.retired.push_back(record.key);
            else retained.push_back(record);
        }
        if(result.retired.empty())return result;
        next.bodies=std::move(retained);
        world.setResource<PlanetConsequenceResource>(std::move(next));
        // Do not erase the acknowledged outbox, deadwood tombstone, roots,
        // nutrient accounting, or any structure consequence.
        return result;
    }catch(const std::exception&){return {};}
}
} // namespace nemi::lib::worldprocess
