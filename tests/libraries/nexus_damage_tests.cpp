#include "engine/mechanics/EcsDamageSystems.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace aiverse;
using namespace aiverse::lib::mechanics;

static void check(bool result,const char* message) {
    if(!result)throw std::runtime_error(message);
}

static void archiveTest() {
    NexusDamageLink link{{8,3},5000};
    std::string bytes;
    Archive write(&bytes);
    write(link);
    check(write.ok() && bytes.size()==11,"v1 link size");
    NexusDamageLink restored;
    Archive read(bytes);
    read(restored);
    check(read.ok() && !read.remaining() && restored.peer==link.peer &&
          restored.shareBps==link.shareBps,"link roundtrip");
    for(int i=0;i<3;++i) {
        auto malformed=bytes;
        if(i==0)malformed.pop_back();
        if(i==1)malformed[0]=2;
        if(i==2)malformed.back()=127;
        NexusDamageLink previous{{7,2},7500};
        Archive bad(malformed);
        bad(previous);
        check(!bad.ok() && previous.peer==Entity{7,2} && previous.shareBps==7500,
              "bad data changed a valid link");
    }
    Hasher a,b;
    Archive first(a),second(b);
    first(link);
    ++link.peer.gen;
    second(link);
    check(a.value()!=b.value(),"generation missing from checksum");
}

static void stageTest(bool cow) {
    World world;
    const auto target=world.create(),peer=world.create(),source=world.create();
    world.add<HitPointsComponent>(target);
    world.add<HitPointsComponent>(peer);
    world.add<NexusDamageLink>(target,NexusDamageLink{peer,5000});
    world.add<NexusDamageLink>(peer,NexusDamageLink{target,5000});
    const DamageRequest hit{target,source,73,35};
    check(!enqueueNexusDamage(world,hit),"missing queue");
    world.setResource<DamageQueue>();
    world.enableCowSnapshots(cow);
    const World start=world;

    WorldAccessAudit audit;
    world.setAccessAudit(&audit);
    check(enqueueNexusDamage(world,hit),"reciprocal link");
    world.setAccessAudit(nullptr);
    const auto access=nexusDamageAccess();
    check(!audit.structural && audit.components.empty() && access.orderedSideEffects,
          "unexpected structural or component writes");
    for(auto id:audit.reads)check(access.mayRead(id),"undeclared component read");
    for(auto id:audit.resources)check(access.mayWriteResource(id),"undeclared resource write");
    for(auto id:audit.resourceReads)check(access.mayWriteResource(id),"undeclared resource read");

    const auto& batch=world.resourceConst<DamageQueue>()->pending;
    check(batch.size()==2 && batch[0].target==target && batch[0].amount==18 &&
          batch[1].target==peer && batch[1].amount==17,"split order, rounding or cycle");
    for(auto req:batch)check(req.source==source && req.shotId==73,"lost credit");
    check(world.get<HitPointsComponent>(peer).current==100,"early health write");
    const auto bytes=saveDamageQueue(*world.resourceConst<DamageQueue>());
    check(!bytes.empty() && start.resourceConst<DamageQueue>()->pending.empty(),"snapshot isolation");
    world=start;
    check(enqueueNexusDamage(world,hit) && saveDamageQueue(*world.resourceConst<DamageQueue>())==bytes,
          "replay differs");

    auto& pending=world.resource<DamageQueue>()->pending;
    pending.clear();
    auto& link=world.get<NexusDamageLink>(target);
    link.shareBps=10001;
    check(!enqueueNexusDamage(world,hit) && pending.empty(),"invalid ratio");
    link.shareBps=10000;
    check(enqueueNexusDamage(world,hit) && pending.size()==1 && pending[0].target==peer &&
          pending[0].amount==35,"full redirect");
    pending.clear();
    link.shareBps=9999;
    constexpr int32_t max=std::numeric_limits<int32_t>::max();
    check(enqueueNexusDamage(world,{target,source,74,max}) && pending.size()==2 &&
          pending[0].amount==214749 && int64_t(pending[0].amount)+pending[1].amount==max,
          "overflow or loss");
    pending.resize(DamageQueue::kMaxRequests-1);
    check(!enqueueNexusDamage(world,hit) && pending.size()==DamageQueue::kMaxRequests-1,
          "capacity lost one half");
    pending.clear();
    auto fullHit=[&] {
        check(enqueueNexusDamage(world,hit) && pending.size()==1 &&
              pending[0].target==target && pending[0].amount==35,"direct fallback");
        pending.clear();
    };
    link.shareBps=0;
    fullHit();
    link={target,5000};
    fullHit();
    link={peer,5000};
    world.get<HitPointsComponent>(peer).current=0;
    fullHit();
    world.destroy(peer);
    const auto replacement=world.create();
    check(peer.index==replacement.index && peer!=replacement,"test needs a recycled index");
    world.add<HitPointsComponent>(replacement);
    fullHit();
    world.remove<NexusDamageLink>(target);
    fullHit();
    check(!enqueueNexusDamage(world,{target,source,75,-1}) && pending.empty(),"negative hit");
    world.destroy(target);
    check(!enqueueNexusDamage(world,hit) && pending.empty(),"stale target");
}

int main() {
    archiveTest();
    stageTest(false);
    stageTest(true);
    std::cout<<"PASS NEXUS one-hop damage, generation safety, queue limits, access, archive and replay\n";
}
