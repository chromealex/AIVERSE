#pragma once
#include "PhysisSnowContacts.h"
#include "../sim/Simulation.h"

namespace aiverse::physis {
// Setup-only opt-in. The owner tick and column reader are immutable host
// callbacks, reused during staged save validation. Existing snow schemas
// remain unchanged when this feature is disabled.
template<class OwnerTick,class Reader>
inline void registerSnowContactPersistence(Simulation& sim,SnowContactConfig cfg,
        SnowContactTopology topology,OwnerTick ownerTick,Reader reader){
    sim.registerPersistentComponent<SnowLoadContact>("physis.snow_load_contact",1);
    sim.registerPersistentResource<SnowContactState>("physis.snow_contact_state",1);
    sim.addPersistentLoadValidator("physis.snow_contacts.consistency",
        [cfg,topology,ownerTick,reader](const World& w,std::string& error){
            const auto fail=[&](){error="PHYSIS snow contact config, owner, site or tick inconsistent";return false;};
            const auto* s=w.resourceConst<SnowContactState>();
            if(!s||s->config!=cfg||s->topology!=topology||!validSnowContactState(*s)||
               !ownerTick(w,s->lastTick)||w.countExisting<SnowLoadContact>()>snowContactMaxSamples)return fail();
            std::map<uint64_t,SnowContactColumnInput> cache;
            const auto resolve=[&](Entity e)->const SnowContactColumnInput*{
                if(!w.alive(e))return nullptr;
                if(auto it=cache.find(e.packed());it!=cache.end())return &it->second;
                if(cache.size()>=snowContactMaxColumns)return nullptr;
                SnowContactColumnInput input;
                if(!reader(w,e,s->lastTick,input))return nullptr;
                return &cache.emplace(e.packed(),input).first->second;
            };
            for(const auto& t:s->tracks){
                const auto* c=resolve(t.site.column);
                if(!c||!snowContactBinArea(c->bulk.area,cfg.subdivisions,t.site.u,t.site.v))return fail();
            }
            for(const auto& r:s->remainders){
                const auto* c=resolve(r.column);
                if(!c||r.volume>=c->bulk.area||r.volume>c->bulk.bulk-c->bulk.minimum)return fail();
            }
            bool valid=true;
            w.eachExistingConst<SnowLoadContact>([&](Entity e,const SnowLoadContact& load){
                if(!w.alive(e)||!load.active)return;
                if(!validSnowLoadContact(load,cfg)||load.completedTick>s->lastTick){valid=false;return;}
                // Earlier contact samples may refer to a now-retired owner.
                if(load.completedTick!=s->lastTick)return;
                const auto* c=resolve(load.site.column);
                if(!c||load.coveredAreaCm2>snowContactBinArea(c->bulk.area,cfg.subdivisions,
                                                           load.site.u,load.site.v))valid=false;
            });
            return valid?true:fail();
        });
}
} // namespace aiverse::physis
