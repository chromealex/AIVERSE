// The memory of engine/fledge/region_book.fdg: who owns what in the regions of the world.
#include "engine/mechanics/world/RegionOwners.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstddef>
#include <exception>

namespace nemi::world {
using fledge::detail::items;
namespace {
using Row=RegionEntityLedger::Mutation;
static_assert(sizeof(Row)==sizeof(Owned)&&alignof(Row)==alignof(Owned)&&offsetof(Owned,x)==8&&sizeof(Cell)==12&&
              offsetof(RegionEntityRecord,revision)==offsetof(Owned,revision)-8&&offsetof(RegionEntityRecord,live)==offsetof(Owned,live)-8);
static_assert(sizeof(RegionEntityLedger::Change)==sizeof(OwnedChange)&&offsetof(OwnedChange,id)==8);
Owned owned(RegionEntityId id,Cell c){return {id,c.x,c.y,c.z,0,0};}
constexpr size_t kRows=3,kLive=4,kChanges=5,kBefore=6;
}

struct RegionEntityLedger::Room {
    RegionEntityLedger& l;
    std::vector<Row> none;
    std::vector<Row>& before;
    const fledge::detail::SmallMemory memory;
    size_t first,had;
    // `more` rows may change, `rows` may be new.
    Room(RegionEntityLedger& ledger,Transaction* in,size_t more,size_t rows)
        :l(ledger),before(in?in->before_:none),first(ledger.changes_.size()),had(before.size()) {
        l.book_[kRows]=l.records_.size();l.book_[kLive]=l.live_.size();l.book_[kChanges]=first;l.book_[kBefore]=had;
        try {
            if(in)before.resize(had+more);
            l.changes_.resize(first+more);
            l.live_.resize(l.live_.size()+rows);
            l.records_.resize(l.records_.size()+rows);
        }catch(...){close();throw;}
    }
    ~Room(){close();}
    void close()noexcept{
        l.records_.resize(l.book_[kRows]);l.live_.resize(l.book_[kLive]);l.changes_.resize(l.book_[kChanges]);
        if(&before!=&none)before.resize(l.book_[kBefore]);
    }
    auto rows(){return items(std::span(l.records_));}
    auto live(){return items(std::span(l.live_));}
    auto changes(){return items(std::span(l.changes_));}
    auto kept(){return items(std::span(before));}
    auto book(){return items(std::span(l.book_));}
    // Who looks on gets what the call did.
    void tell(Transaction* in){
        auto* capture=MutationCapture::active_;
        if(capture&&capture->owner_!=&l)capture=nullptr;
        const size_t end=size_t(l.book_[kChanges]);
        if(capture)for(size_t i=first;i<end&&!capture->failed_;++i){
            const auto id=l.changes_[i].id;
            if(capture->records_.size()>=capture->limit_){capture->failed_=true;break;}
            try{capture->records_.emplace_back(id,*l.find(id));}catch(...){capture->failed_=true;}
        }
        if(in&&in->capture_){
            if(end-first>MutationCapture::MaxRecords-in->mutations_.size())
                throw std::length_error("region WAL transaction exceeds frame budget");
            for(size_t i=first;i<end;++i)in->mutations_.emplace_back(l.changes_[i].id,*l.find(l.changes_[i].id));
        }
        if(!activeTransactions_&&end>2*size_t(l.book_[kRows])+64)nemi_fdg_region_sweep(rows(),changes(),book());
    }
};

const RegionEntityRecord* RegionEntityLedger::find(RegionEntityId id)const {
    const fledge::detail::SmallMemory memory;
    const int at=nemi_fdg_region_find(items(std::span(records_)),id);
    return at<0?nullptr:&records_[size_t(at)].second;
}
bool RegionEntityLedger::spawn(RegionEntityId id,Cell owner,Transaction* in) {
    Room r(*this,in,1,1);
    const bool done=nemi_fdg_region_spawn(r.rows(),r.live(),r.changes(),r.kept(),r.book(),owned(id,owner),int(kMaxEntities));
    r.close();
    if(done)r.tell(in);
    return done;
}
bool RegionEntityLedger::despawn(RegionEntityId id,Cell expected,Transaction* in) {
    Room r(*this,in,1,0);
    const bool done=nemi_fdg_region_despawn(r.rows(),r.live(),r.changes(),r.kept(),r.book(),owned(id,expected));
    r.close();
    if(done)r.tell(in);
    return done;
}
bool RegionEntityLedger::move(std::vector<Mutation>& moving,Cell to,bool each,Transaction* in) {
    if(moving.empty()||moving.size()>kMaxEntities)return false;
    Room r(*this,in,moving.size(),0);
    const bool done=nemi_fdg_region_transfer(r.rows(),r.changes(),r.kept(),r.book(),items(std::span(moving)),to.x,to.y,to.z,each);
    r.close();
    if(done)r.tell(in);
    return done;
}
bool RegionEntityLedger::transfer(std::span<const RegionEntityId> ids,Cell expected,Cell destination) {
    std::vector<Mutation> moving;
    moving.reserve(ids.size());
    for(const auto id:ids)moving.push_back({id,{expected,0,0}});
    return move(moving,destination,true,nullptr);
}
bool RegionEntityLedger::transferGroup(std::span<const std::pair<RegionEntityId,Cell>> members,Cell destination,Transaction* in) {
    std::vector<Mutation> moving;
    moving.reserve(members.size());
    for(const auto& [id,owner]:members)moving.push_back({id,{owner,0,0}});
    return move(moving,destination,false,in);
}
size_t RegionEntityLedger::compactRetired(uint64_t through,size_t limit) {
    if(through>lastRevision()||!limit||activeTransactions_)return 0;
    if(const auto* capture=MutationCapture::active_;capture&&capture->owner_==this)return 0;
    Room r(*this,nullptr,0,0);
    return size_t(nemi_fdg_region_compact(r.rows(),r.changes(),r.book(),through,int64_t(std::min(limit,kMaxEntities))));
}
RegionEntityLedger::ChangePage RegionEntityLedger::pageSince(uint64_t after,size_t limit)const {
    ChangePage page;
    page.nextRevision=after;
    if(after<historyFloor()||after>lastRevision()){page.resetRequired=true;return page;}
    if(!limit||after==UINT64_MAX)return page;
    page.changes.resize(std::min({limit,records_.size(),size_t(lastRevision()-after)}));
    const fledge::detail::SmallMemory memory;
    const auto found=size_t(nemi_fdg_region_since(items(std::span(records_)),items(std::span(changes_)),after,items(std::span(page.changes))));
    page.more=found>page.changes.size();
    if(!page.more)page.changes.resize(found);
    if(!page.changes.empty())page.nextRevision=page.changes.back().second.revision;
    return page;
}
std::vector<RegionEntityLedger::Mutation> RegionEntityLedger::since(uint64_t revision)const {
    if(revision<historyFloor())throw std::logic_error("region history compacted: bootstrap required");
    if(revision>=lastRevision())return {};
    return pageSince(revision,kMaxEntities).changes;
}

RegionEntityLedger::Transaction::~Transaction() noexcept {
    --activeTransactions_;
    if(committed_)return;
    auto& l=ledger_;
    l.live_.resize(l.live_.capacity()); // what comes back was there before, so this is enough
    l.book_[kBefore]=before_.size();
    {
        const fledge::detail::SmallMemory memory;
        nemi_fdg_region_undo(items(std::span(l.records_)),items(std::span(l.live_)),items(std::span(l.changes_)),items(std::span(before_)),
                             items(std::span(l.book_)),initialRevision_);
    }
    l.records_.resize(l.book_[kRows]);l.live_.resize(l.book_[kLive]);l.changes_.resize(l.book_[kChanges]);
    auto* capture=MutationCapture::active_;
    if(capture&&capture->owner_==&l)
        while(!capture->records_.empty()&&capture->records_.back().second.revision>initialRevision_)capture->records_.pop_back();
}

void io(Archive& a,RegionEntityLedger& ledger) {
    uint32_t schema=RegionEntityLedger::kSchema;
    a(schema);
    if(!a.ok()||(schema!=1&&schema!=RegionEntityLedger::kSchema)){a.fail();return;}
    auto book=ledger.book_;
    a(book[0]);
    if(!a.writing())book[1]=book[2]=0;
    if(schema>=2)a(book[1],book[2]);
    if(!a.ok()){a.fail();return;}
    const uint32_t n=a.count(a.writing()?ledger.records_.size():0,29);
    if(!a.ok()||n>RegionEntityLedger::kMaxEntities){a.fail();return;}
    if(a.writing()) {
        for(auto [id,record]:ledger.records_)a(id,record);
        return;
    }
    std::vector<Row> rows(n);
    for(auto& [id,record]:rows){
        a(id,record);
        if(!a.ok()){a.fail();return;}
    }
    std::vector<RegionEntityId> live(n);
    std::vector<RegionEntityLedger::Change> changes(n);
    const fledge::detail::ThreadMemory memory;
    if(!nemi_fdg_region_adopt(items(std::span(rows)),items(std::span(live)),items(std::span(changes)),items(std::span(book)))){a.fail();return;}
    live.resize(book[kLive]);
    ledger.book_=book;
    ledger.records_=std::move(rows);
    ledger.live_=std::move(live);
    ledger.changes_=std::move(changes);
}

static_assert(sizeof(RegionOwners::Thing)==sizeof(OwnedNow)&&offsetof(RegionOwners::Thing,cell)==offsetof(OwnedNow,x)&&offsetof(RegionOwners::Thing,parked)==offsetof(OwnedNow,parked));
static_assert(sizeof(RegionOwners::Ride)==sizeof(OwnedRide)&&offsetof(RegionOwners::Ride,cell)==offsetof(OwnedRide,x)&&offsetof(RegionOwners::Ride,typed)==offsetof(OwnedRide,typed));
static_assert(sizeof(RegionOwners::Pair)==sizeof(OwnedPair));

void RegionOwners::reconcile(RegionEntityLedger::Transaction& in) {
    auto& ledger=in.ledger_;
    const std::vector<Pair> none;
    const auto& oldTies=hadTies?*hadTies:none;
    const auto& oldSeats=hadSeats?*hadSeats:none;
    ties=onlyChanges?oldTies:parked;
    std::array<int32_t,7> told{};
    told[5]=int32_t(ties.size());
    ties.resize(ties.size()+things.size());
    seats.resize(members.size()+riders.size()+2*cars.size());
    const auto fresh=size_t(std::count_if(things.begin(),things.end(),[](const Thing& t){return !t.id;}));
    // Each may come, move and go once.
    RegionEntityLedger::Room r(ledger,&in,2*things.size()+(onlyChanges?lost.size():ledger.live_.size()+parked.size())+members.size()+riders.size()+2*cars.size(),fresh);
    std::exception_ptr failure;
    auto ask=[&](int32_t car){
        try{return !ready||ready(size_t(car));}catch(...){failure=std::current_exception();return false;}
    };
    const int error=nemi_fdg_region_owners(r.rows(),r.live(),r.changes(),r.kept(),r.book(),items(std::span(things)),items(std::span(ties)),items(std::span(oldTies)),
        items(std::span(lost)),items(std::span(marks)),items(std::span(cars)),items(std::span(members)),items(std::span(riders)),items(std::span(seats)),
        items(std::span(oldSeats)),(onlyChanges?1:0)|(overflow?2:0)|(audit?4:0)|(hadSeats?8:0),
        {[](void* f,int32_t car){return (*static_cast<decltype(ask)*>(f))(car);},&ask},items(std::span(told)));
    r.close();
    if(failure)std::rethrow_exception(failure);
    if(error) {
        static const char* const why[]={"","missing or duplicate identity key","cannot allocate actor identity","invalid live actor ID","duplicate stable actor ID",
            "conflicting identity index","invalid parked entity identity","invalid or duplicate car id","orphaned vehicle backlink","vehicle group missing stable actor",
            "missing vehicle group owner","duplicate car occupant","car destination collision unready","car transfer","dormant actor crossing","solo transfer failed",
            "tombstone failed","unreported solo crossing","unreported group crossing","unreported lifecycle change"};
        throw std::logic_error(std::string("regionOwnership: ")+why[error]);
    }
    r.tell(&in);
    ties.resize(size_t(told[5]));seats.resize(size_t(told[6]));
    candidateCars=size_t(told[0]);pendingGroups=size_t(told[1]);uncoveredSolo=size_t(told[2]);uncoveredGroups=size_t(told[3]);uncoveredLifecycle=size_t(told[4]);
}
} // namespace nemi::world
