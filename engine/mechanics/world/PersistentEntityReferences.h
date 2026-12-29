#pragma once
#include "RegionEcsBridge.h"
#include "engine/core/ECS.h"
#include "RegionRest.h"
#include <vector>
namespace nemi::world {
// Derived mapping scoped to one materialized World. Never serialize runtime
// handles as durable identities. Rebuild after restore or allocator changes.
class PersistentEntityReferences {
    std::vector<RegionTie> byId_,byHandle_; // id and handle, handle and id: in order
    static bool holds(const std::vector<RegionTie>& list,ptrdiff_t at,uint64_t other){return at>=0&&list[size_t(at)].other==other;}
    bool take(const World& world,const RegionEntityLedger* ledger){
        std::vector<RegionTie> ids,handles;
        world.eachExistingConst<RegionStableIdentity>([&](Entity entity,const RegionStableIdentity& identity){
            ids.push_back({identity.id,entity.packed()});
        });
        if(!regionTies(ledger,ids,handles))return false;
        byId_.swap(ids);byHandle_.swap(handles);
        return true;
    }
public:
    bool bind(const World& world,RegionEntityId id,Entity entity){
        if(!id||!world.alive(entity))return false;
        const auto a=regionTie(byId_,id),b=regionTie(byHandle_,entity.packed());
        if(a>=0||b>=0)return holds(byId_,a,entity.packed())&&holds(byHandle_,b,id);
        byHandle_.reserve(byHandle_.size()+1);
        byId_.insert(byId_.begin()+(-1-a),{id,entity.packed()});
        byHandle_.insert(byHandle_.begin()+(-1-b),{entity.packed(),id});
        return true;
    }
    bool unbind(RegionEntityId id){
        const auto at=regionTie(byId_,id);if(at<0)return false;
        byHandle_.erase(byHandle_.begin()+regionTie(byHandle_,byId_[size_t(at)].other));byId_.erase(byId_.begin()+at);return true;
    }
    bool encode(const World& world,Entity entity,RegionEntityId& out)const{
        if(entity==kNullEntity){out=0;return true;}
        if(!world.alive(entity))return false;
        const auto at=regionTie(byHandle_,entity.packed());if(at<0)return false;
        out=byHandle_[size_t(at)].other;return true;
    }
    bool resolve(const World& world,RegionEntityId id,Entity& out)const{
        if(!id){out=kNullEntity;return true;}
        const auto at=regionTie(byId_,id);
        if(at<0||!world.alive(Entity::fromPacked(byId_[size_t(at)].other)))return false;
        out=Entity::fromPacked(byId_[size_t(at)].other);return true;
    }
    // Build privately and publish only a complete, conflict-free mapping.
    // A live ledger record may be unmaterialized; that is not an error.
    bool rebuild(const World& world,const RegionEntityLedger& ledger){return take(world,&ledger);}
    // For a private durable projection whose authoritative ledger is held
    // externally. Callers must separately validate the projection against it.
    bool rebuildTagged(const World& world){return take(world,nullptr);}
    enum class Resolution { Null, Materialized, Unmaterialized, Missing, Retired, Stale };
    Resolution classify(const World& world,const RegionEntityLedger& ledger,RegionEntityId id,Entity& out)const{
        if(!id){out=kNullEntity;return Resolution::Null;}
        const auto* record=ledger.find(id);
        if(!record)return ledger.isRetired(id)?Resolution::Retired:Resolution::Missing;
        if(!record->live)return Resolution::Retired;
        const auto at=regionTie(byId_,id);
        if(at<0)return Resolution::Unmaterialized;
        const Entity entity=Entity::fromPacked(byId_[size_t(at)].other);
        if(!world.alive(entity))return Resolution::Stale;
        const auto* tag=world.tryGetConst<RegionStableIdentity>(entity);
        if(!tag||tag->id!=id)return Resolution::Stale;
        out=entity;return Resolution::Materialized;
    }
    void clear(){byId_.clear();byHandle_.clear();}
    size_t size()const{return byId_.size();}
};
// Explicit adapter helper: use in durable component codecs, not native
// rollback Archive Entity IO. Missing references fail closed.
inline bool ioPersistentEntity(Archive& archive,const World& world,
    const PersistentEntityReferences& refs,Entity& entity){
    RegionEntityId id=0;
    if(archive.writing()&&!refs.encode(world,entity,id)){archive.fail();return false;}
    archive(id);
    if(!archive.ok())return false;
    if(!archive.writing()&&!refs.resolve(world,id,entity)){archive.fail();return false;}
    return true;
}
}
