// Deterministic region ownership for durable dynamic ECS identities.
// This is simulation state, NOT the renderer/asset ChunkStreamer residency list.
#pragma once

#include "engine/core/Archive.h"
#include "SpatialWorld.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <span>
#include <utility>
#include <vector>

namespace nemi::world {

// Never use a transient array index for persistent identity. The host allocates a
// stable nonzero id and stores its mapping to an ECS Entity separately.
using RegionEntityId = uint64_t;

struct RegionEntityRecord {
    Cell owner{};
    uint64_t revision=0;
    uint8_t live=0; // 0 is a durable tombstone; cannot be resurrected by stale work.
    bool operator==(const RegionEntityRecord&) const = default;
};
inline void io(Archive& a,RegionEntityRecord& value) {
    a(value.owner.x,value.owner.y,value.owner.z,value.revision,value.live);
}

// Persistent ownership ledger. This does NOT deactivate, create or destroy
// components by itself: a host must own ECS activation + collision/navmesh fences.
// Unlike view streaming decisions, every mutation must occur on a simulation tick.
// The work is Fledge: engine/fledge/region_book.fdg. This class is its memory, so a copy of the World copies it.
class RegionEntityLedger {
public:
    static constexpr size_t kMaxEntities=1000000;
    static constexpr uint32_t kSchema=2;
    using Mutation=std::pair<RegionEntityId,RegionEntityRecord>;
    struct Change {uint64_t revision;RegionEntityId id;};

    // Explicit transaction wrapper; callers must use its mutation methods.
    class Transaction;

    // Host-owned, thread-confined observation of actual mutation order.
    // No state is embedded in the ledger, copied into ECS snapshots or archived.
    // The caller must hold a quiescent tick boundary and verify the resulting
    // stream against the final ledger (replacement/COW/other lanes can bypass it).
    class MutationCapture {
        const RegionEntityLedger* owner_;
        uint64_t initial_;
        size_t limit_;
        bool failed_=false;
        std::vector<Mutation> records_;
        inline static thread_local MutationCapture* active_=nullptr;
        friend class RegionEntityLedger;
    public:
        static constexpr size_t MaxRecords=(16u*1024u*1024u-16)/29;
        explicit MutationCapture(const RegionEntityLedger& owner,size_t limit=MaxRecords)
            :owner_(&owner),initial_(owner.lastRevision()),limit_(std::min(limit,MaxRecords)){
            if(active_){failed_=true;return;}
            active_=this;
        }
        MutationCapture(const MutationCapture&)=delete;
        MutationCapture& operator=(const MutationCapture&)=delete;
        ~MutationCapture(){stop();}
        void stop()noexcept{if(active_==this)active_=nullptr;}
        bool ok()const{return !failed_;}
        uint64_t initialRevision()const{return initial_;}
        const std::vector<Mutation>& records()const{return records_;}
    };

    bool spawn(RegionEntityId id,Cell owner){return spawn(id,owner,nullptr);}
    bool despawn(RegionEntityId id,Cell expected){return despawn(id,expected,nullptr);}
    // Two-phase validation prevents half-moving an occupied car and its passengers.
    // The resulting revision order is by id, whatever the order of the input.
    bool transfer(std::span<const RegionEntityId> ids,Cell expected,Cell destination);
    bool transfer(RegionEntityId id,Cell expected,Cell destination) {
        return transfer(std::span<const RegionEntityId>(&id,1),expected,destination);
    }
    // Atomic relocation of one graph whose members may come from different
    // cells (e.g. a driver boards a car at the border).
    bool transferGroup(std::span<const std::pair<RegionEntityId,Cell>> members,Cell destination){
        return transferGroup(members,destination,nullptr);
    }
    // By id. The record that `find` gives stays where it is until the next mutation.
    const std::vector<Mutation>& records()const{return records_;}
    const RegionEntityRecord* find(RegionEntityId id)const;
    // A compacted prefix is sealed permanently. Missing IDs at or below
    // the floor cannot be allocated again, including previously unused gaps.
    RegionEntityId retiredFloor()const noexcept{return book_[1];}
    uint64_t historyFloor()const noexcept{return book_[2];}
    uint64_t lastRevision()const noexcept{return book_[0];}
    bool isRetired(RegionEntityId id)const{
        const auto* record=find(id);
        return record?!record->live:(id!=0&&id<=retiredFloor());
    }
    RegionEntityId nextIdentity()const noexcept{
        const auto high=records_.empty()?retiredFloor():std::max(retiredFloor(),records_.back().first);
        return high==UINT64_MAX?0:high+1;
    }
    bool sameState(const RegionEntityLedger& other)const{
        return lastRevision()==other.lastRevision()&&retiredFloor()==other.retiredFloor()&&
            historyFloor()==other.historyFloor()&&records_==other.records_;
    }
    size_t tombstoneCount()const{return records_.size()-live_.size();}
    // Exclusive checkpoint barrier on a private candidate. This is NOT a
    // gameplay mutation or a WAL operation. Do not call inside Transaction,
    // MutationCapture, or while observers reference this ledger. Publish
    // only after the compacted checkpoint is durable.
    size_t compactRetired(uint64_t through,size_t limit=kMaxEntities);
    size_t size() const {return records_.size();}
    // IDs of what is there, in order: tombstones are retained for archives/history,
    // but a gameplay tick never needs to scan them to identify removals.
    const std::vector<RegionEntityId>& liveIds() const {return live_;}
    size_t liveCount() const {return live_.size();}
    // Iteration order is stable across platforms, including after save/restore.
    std::vector<RegionEntityId> activeIn(Cell cell) const {
        std::vector<RegionEntityId> result;
        for(auto id:live_)
            if(find(id)->owner==cell)result.push_back(id);
        return result;
    }
    // Convergent latest-state changes: tombstones and moved-out records remain.
    // Caller persists this whole ledger, not only records active in a visible cell.
    std::vector<Mutation> since(uint64_t revision) const;
    // Bounded latest-state change feed for streaming observers and disk
    // snapshot deltas. Only each ID's current record is represented; this
    // is NOT a full audit of intermediate moves or a crash-safe disk journal.
    struct ChangePage {
        std::vector<Mutation> changes;
        uint64_t nextRevision=0;
        bool more=false;
        bool resetRequired=false;
    };
    ChangePage pageSince(uint64_t after,size_t limit)const;

private:
    struct Room; // makes room for a call and takes back what it did not need
    bool spawn(RegionEntityId id,Cell owner,Transaction* in);
    bool despawn(RegionEntityId id,Cell expected,Transaction* in);
    bool transferGroup(std::span<const std::pair<RegionEntityId,Cell>> members,Cell destination,Transaction* in);
    bool move(std::vector<Mutation>& moving,Cell destination,bool each,Transaction* in);
    inline static thread_local size_t activeTransactions_=0;
    std::array<uint64_t,7> book_{}; // the numbers of region_book.fdg
    std::vector<Mutation> records_;
    std::vector<RegionEntityId> live_; // never separately saved/hashed
    std::vector<Change> changes_; // whose record changed, by revision
    friend void io(Archive&,RegionEntityLedger&);
    friend struct RegionOwners;
};

// Exclusive ledger transaction. No snapshots, observers or external mutations
// may run while active. Rollback needs no memory.
class RegionEntityLedger::Transaction {
    friend class RegionEntityLedger;
    friend struct RegionOwners;
    RegionEntityLedger& ledger_;
    uint64_t initialRevision_;
    std::vector<Mutation> before_;
    bool committed_=false;
    bool capture_=false;
    std::vector<Mutation> mutations_;
public:
    explicit Transaction(RegionEntityLedger& ledger,bool capture=false)
        :ledger_(ledger),initialRevision_(ledger.lastRevision()),capture_(capture) {++activeTransactions_;}
    Transaction(const Transaction&)=delete;
    Transaction& operator=(const Transaction&)=delete;
    ~Transaction() noexcept;
    bool spawn(RegionEntityId id,Cell owner){return ledger_.spawn(id,owner,this);}
    bool despawn(RegionEntityId id,Cell expected){return ledger_.despawn(id,expected,this);}
    bool transfer(RegionEntityId id,Cell expected,Cell destination){
        const std::pair<RegionEntityId,Cell> one{id,expected};
        return ledger_.transferGroup({&one,1},destination,this);
    }
    bool transferGroup(std::span<const std::pair<RegionEntityId,Cell>> members,Cell destination){
        return ledger_.transferGroup(members,destination,this);
    }
    const RegionEntityRecord* find(RegionEntityId id)const{return ledger_.find(id);}
    const RegionEntityLedger& view()const{return ledger_;}
    uint64_t initialRevision()const{return initialRevision_;}
    const auto& mutations()const{return mutations_;}
    bool capturing()const{return capture_;}
    void commit() noexcept {committed_=true;}
};

// Host-side incremental observer. Use it to dispatch the ledger's latest
// state changes to region/collision/streaming adapters without a whole-ledger
// scan. The cursor is derived observer state, NOT gameplay authority.
// Advance only after the callback acknowledges an entry. A callback may fail
// or throw; earlier acknowledged entries are never replayed accidentally.
class RegionChangeCursor {
    uint64_t last_=0;
public:
    explicit RegionChangeCursor(uint64_t after=0):last_(after){}
    uint64_t lastRevision()const{return last_;}
    void reset(uint64_t after=0){last_=after;}
    bool requiresBootstrap(const RegionEntityLedger& ledger)const{
        return last_<ledger.historyFloor()||last_>ledger.lastRevision();
    }

    // Returns true once caught up; false for a refused callback, zero budget
    // or a remaining page. A load/rollback owner must call reset() because a
    // fresh World can have the same revision number with different records.
    template<class Deliver>
    bool consume(const RegionEntityLedger& ledger,size_t budget,Deliver&& deliver) {
        if(!budget)return false;
        if(last_>ledger.lastRevision())return false;
        const auto page=ledger.pageSince(last_,budget);
        if(page.resetRequired)return false;
        for(const auto& [id,record]:page.changes) {
            if(!deliver(id,record))return false;
            last_=record.revision;
        }
        return !page.more;
    }
};

// Transactional decode: an invalid/truncated archive must not mutate an
// existing resource. Archive is already portable and used by native ECS v10.
void io(Archive& a,RegionEntityLedger& ledger);

// Call during Simulation::setup, then create the resource in the ECS World.
// It is serialized/hashed automatically by persistent ECS v10 when enabled.
template<class SimulationT>
void registerRegionEntityLedger(SimulationT& sim) {
    sim.template registerPersistentResource<RegionEntityLedger>(
        "aiverse.world.region_entity_ledger",RegionEntityLedger::kSchema);
    sim.template registerPersistentResourceMigration<RegionEntityLedger>(
        "aiverse.world.region_entity_ledger",1,[](Archive& a,RegionEntityLedger& ledger){io(a,ledger);});
}

} // namespace nemi::world
