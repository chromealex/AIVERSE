#pragma once
#include <aiverselib/BehaviorCapture.h>
#include <aiverselib/BehaviorData.h>
#include "engine/sim/Simulation.h"
#include <stdexcept>
#include <string>
#include <utility>

namespace aiverse::lib {

inline void io(Archive& a,AiTrainingCapture& c) {
    if (a.writing() && !validAiCapture(c)) {a.fail();return;}
    a(c.capacity);
    std::uint32_t labels=static_cast<std::uint32_t>(c.labels.size());
    a(labels);
    if (!a.ok() || !labels || labels>32 || !c.capacity || c.capacity>4096) {a.fail();return;}
    if (!a.writing()) c.labels.assign(labels,0);
    for (auto& label:c.labels) a(label);
    std::uint32_t rows=static_cast<std::uint32_t>(c.samples.size());
    a(rows);
    if (!a.ok() || rows>c.capacity) {a.fail();return;}
    if (!a.writing()) c.samples.assign(rows,{});
    for (auto& s:c.samples) {
        a(s.id,s.demonstrated);
        for (auto& f:s.features) a(f);
    }
    if (!validAiCapture(c)) a.fail();
}
inline void installAiTrainingCapture(Simulation& sim,std::vector<std::uint32_t> labels,
    std::uint32_t capacity=4096) {
    AiTrainingCapture initial{capacity,std::move(labels),{}};
    if (!validAiCapture(initial) || sim.world().resourceConst<AiTrainingCapture>())
        throw std::invalid_argument("invalid or duplicate AI capture");
    sim.registerPersistentResource<AiTrainingCapture>("ai.training.capture",1);
    sim.addPersistentLoadValidator("ai.training.capture.config",
        [labels=initial.labels,capacity](const World& world,std::string& reason) {
            const auto* c=world.resourceConst<AiTrainingCapture>();
            if (!c || c->labels!=labels || c->capacity!=capacity || !validAiCapture(*c)) {
                reason="AI capture vocabulary or capacity differs";return false;
            }
            return true;
        });
    sim.world().setResource<AiTrainingCapture>(std::move(initial));
}
// Detached, read-only snapshot for an explicitly authorized export at an
// owner barrier. No file writes or training inside simulation. A zero-weight
// seed is vocabulary metadata, NOT a trained model. Exact IDs are strings.
inline Json exportAiTrainingCapture(const Simulation& sim){
    const auto* c=sim.world().resourceConst<AiTrainingCapture>();
    Json out=Json::object();out.set("available",Json::fromBool(c!=nullptr));
    out.set("tick",Json::number(static_cast<std::int64_t>(sim.tick())));
    if(!c){out.set("reason",Json::string("Training capture is not enabled by this project"));return out;}
    if(!validAiCapture(*c))throw std::runtime_error("Invalid training capture state");
    out.set("count",Json::number(static_cast<std::int64_t>(c->samples.size())));
    out.set("capacity",Json::number(static_cast<std::int64_t>(c->capacity)));
    AiFrozenPolicy seed;
    for(auto label:c->labels)seed.actions.push_back({label,{}});
    out.set("seedModel",writeAiModel(seed));
    if(c->samples.empty()){
        out.set("reason",Json::string("No confirmed action samples recorded yet"));return out;
    }
    out.set("dataset",writeAiDataset(c->samples,seed));
    return out;
}
// Explicit opt-in owner hook, called only after an authoritative accepted
// command. Verify must confirm the receipt and authorize the pre-action
// feature sample; the hook does not infer a player's action from AI intent.
// Export a copy of samples outside the simulation via writeAiDataset.
template<class Verify>
AiCaptureStatus recordCommittedAiSample(Simulation& sim,Entity actor,std::uint32_t receiptTick,
    const AiTrainingSample& sample,Verify verify) {
    auto& w=sim.world();
    const World& read=w;
    if (!read.resourceConst<AiTrainingCapture>() || !read.alive(actor) ||
        receiptTick!=sim.tick() || !verify(read,actor,receiptTick,sample))
        return AiCaptureStatus::Refused;
    auto* c=w.resource<AiTrainingCapture>();
    return c?recordAiSample(*c,sample):AiCaptureStatus::Refused;
}

} // namespace aiverse::lib
