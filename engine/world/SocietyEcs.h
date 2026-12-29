// SOCIETY: persistent ECS knowledge, trusted one-hop communication and rumors.
// Does not duplicate dialogue, quests, social AI or relationships owned by games.
// In Fledge: engine/fledge/society.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include <cstdint>
#include <string>
#include <utility>

namespace nemi::society {
using Mask=std::uint64_t;
inline constexpr std::size_t kMaxPeople=8192,kMaxContacts=32768,kMaxMessages=8192;
struct Person {
    Mask knowledge=0;
    std::uint16_t credibility=1000; // 0..1000
    std::uint32_t acceptance=250000; // trust * credibility threshold, 0..1e6
    bool enabled=true;
    std::uint32_t sampledTick=UINT32_MAX;
};
struct Contact {
    Entity source=kNullEntity,target=kNullEntity;
    std::uint16_t trust=1000; // 0..1000; directed relationship
    bool enabled=true;
};
// Optional owner-authored topic scope; missing component preserves legacy
// propagation. Opted-in source defaults to sharing nothing. No revocation of
// knowledge previously received; only future propagation is filtered.
struct DisclosureScope {Mask shareTopics=0,receiveTopics=~Mask{0};};
inline void io(Archive& a,DisclosureScope& c){a(c.shareTopics,c.receiveTopics);}
inline void registerDisclosurePersistence(Simulation& sim){
    sim.registerPersistentComponent<DisclosureScope>("society.disclosure.scope",1);
}
struct Message {
    Entity source=kNullEntity;
    Mask topics=0;
    bool enabled=true;
};
inline bool valid(const Person& p){
    return p.credibility<=1000&&p.acceptance<=1000000;
}
inline bool valid(const Contact& c){return c.trust<=1000;}
inline void io(Archive& a,Person& p){
    a(p.knowledge,p.credibility,p.acceptance,p.enabled,p.sampledTick);
    if(!a.writing()&&!valid(p))a.fail();
}
inline void io(Archive& a,Contact& c){
    a(c.source,c.target,c.trust,c.enabled);
    if(!a.writing()&&!valid(c))a.fail();
}
inline void io(Archive& a,Message& m){a(m.source,m.topics,m.enabled);}
// One-hop per tick, snapshot-isolated: Alice->Bob->Carol needs two ticks.
// Message sources authorize topics, trusted directed contacts propagate
// all currently known bits; recipients filter via acceptance threshold.
// No identity assumptions, private profile inference or content semantics.
bool advance(World& world,std::uint32_t tick);
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<Person>("society.person",1);
    sim.registerPersistentComponent<Contact>("society.contact",1);
    sim.registerPersistentComponent<Message>("society.message",1);
}
inline void install(Simulation& sim,std::string name="society.knowledge"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<Message, Contact, DisclosureScope>()
        .write<Person>().stage("society"),
        [](Simulation& s){(void)advance(s.world(),s.tick());});
}
} // namespace nemi::society
