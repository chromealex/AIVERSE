// Plays a mechanic composed from a description (engine/playtest/MechanicComposer.h, docs/mechanic-composer.md) in the
// real simulation: the same small match twice, with the part and without it, same seed and same orders. The part passes when
// the thing it promises (the foe walks less, the ally keeps more health ...) differs between the two matches.
#pragma once
#include "engine/playtest/MechanicComposer.h"
#include "engine/sim/Simulation.h"
#include <map>
#include <memory>

namespace aiverse::game {

// One of the two matches. A demo or an editor view may step and draw it; mechanicTrial() below runs both to the end.
class MechanicStage {
public:
    MechanicStage(const Json& rules, const playtest::MechanicPart& part, uint64_t seed = 1);
    void step();
    bool done() const { return sim_->tick() >= ticks_; }
    Simulation& sim() { return *sim_; }
    const Simulation& sim() const { return *sim_; }
    Entity self() const { return self_.e; }
    Entity foe() const { return foe_.e; }           // null when the scene has none
    Entity ally() const { return ally_.e; }
    uint32_t ticks() const { return ticks_; }
    // foe|ally|self . walked, thrown, hp, lost, joined; mine (most own units at once); stock (of the resource earned)
    double measure(const std::string& name) const;

private:
    struct Body { Entity e; Vec3 start{}, last{}; double walked = 0, thrown = 0, lost = 0, hp = 0; bool joined = false; };
    void follow(Body& b, uint8_t owner);
    void order(uint16_t type, Entity unit, Entity target, Vec3 point, int64_t param = 0, uint8_t player = 1);
    playtest::MechanicPart part_;
    std::unique_ptr<Simulation> sim_;
    Body self_, foe_, ally_;
    uint32_t ticks_ = 0;
    int ability_ = -1, resource_ = -1, mine_ = 0;
    std::string shows_;
};

// {passed, parts: [{part, systems, components, shows, with, without, pass, text}]}
Json mechanicTrial(const Json& rules, const playtest::MechanicPlan& plan, uint64_t seed = 1);

} // namespace aiverse::game
