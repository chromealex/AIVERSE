#pragma once
#include <aiverselib/BehaviorMemory.h>
#include "engine/sim/Simulation.h"

namespace aiverse::lib {
struct AiMemoryComponent {AiMemory memory;};
inline void io(Archive& a,AiMemoryComponent& component) {
    auto& m=component.memory;
    if (a.writing() && !validAiMemory(m)) {a.fail();return;}
    a(m.config.capacity,m.config.decayInterval,m.config.decayPerInterval,
      m.revision,m.lastEvent,m.lastTick);
    std::uint32_t count=static_cast<std::uint32_t>(m.episodes.size());
    a(count);
    if (!a.ok() || count>aiEpisodeLimit || count>m.config.capacity) {a.fail();return;}
    if (!a.writing()) m.episodes.resize(count);
    for (auto& e:m.episodes) {
        auto origin=static_cast<std::uint8_t>(e.origin);
        a(e.id,e.subject,e.source,e.occurredAt,e.learnedAt,e.topic,e.importance,e.confidence,origin);
        if (!a.ok()) return;
        e.origin=static_cast<AiEpisodeOrigin>(origin);
    }
    if (!validAiMemory(m)) a.fail();
}
inline void registerAiMemoryComponent(Simulation& sim) {
    sim.registerPersistentComponent<AiMemoryComponent>("ai.episodic_memory",1);
}
// Call from the existing observation/event owner in authoritative tick order.
// Authorization must be a pure predicate checking the actual observed/received event.
template<class Authorize>
AiRememberResult recordAiEpisode(Simulation& sim,Entity observer,std::uint64_t revision,
                                 AiEpisode event,Authorize authorize) {
    auto& world=sim.world();
    const World& read=world;
    const auto* memory=read.tryGetConst<AiMemoryComponent>(observer);
    if (!memory || !authorize(observer,event)) return AiRememberResult::Invalid;
    event.learnedAt=sim.tick();
    auto staged=memory->memory;
    const auto result=rememberAiEpisode(staged,revision,event,sim.tick());
    if (result==AiRememberResult::Invalid) return result;
    auto* write=world.tryGet<AiMemoryComponent>(observer);
    if (!write) return AiRememberResult::Invalid;
    write->memory=std::move(staged);
    return result;
}
inline std::optional<std::vector<AiMemoryRecall>> recallAiEpisodes(
    const Simulation& sim,Entity observer,std::uint64_t subject,std::uint32_t topic,std::size_t top) {
    const auto* m=sim.world().tryGetConst<AiMemoryComponent>(observer);
    if (!m) return {};
    return recallAiEpisodes(m->memory,sim.tick(),subject,topic,top);
}
} // namespace aiverse::lib
