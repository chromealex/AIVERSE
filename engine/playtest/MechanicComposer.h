// Mechanics from a description (docs/mechanic-composer.md): finds the ECS systems and components of the engine that already
// do what a sentence asks for, writes the change of the rules that switches them on, and names what it could not place.
//
// A mechanic is an effect (slow, poison, heal, summon ...) and what sets it off (a hit, an ability, a pulse, a death, or
// nothing: it is always on). Both are engine building blocks; nothing here is generated code. The reader is a word
// matcher for Russian and English, the same text always gives the same plan. An agent may skip it and name the parts.
// engine/game/MechanicTrial.h plays the plan. Authoring only: never part of a running match.
#pragma once
#include "engine/data/Json.h"
#include <string>
#include <vector>

namespace aiverse::playtest {

struct MechanicPart {
    std::string effect;              // id of mechanicEffects()
    std::string trigger;             // hit | cast | pulse | death | always
    std::string type;                // the unit type that gets it
    std::string target;              // enemies | allies | self
    std::string other;               // the type an effect needs: who is summoned or trained
    double amount = 0, percent = 0, seconds = 0, radius = 0, chance = 0, every = 0, range = 0;   // 0: the default of the effect
    int count = 0;
    std::string text;                // the words it was read from
    std::vector<std::string> notes;  // what was assumed
};
struct MechanicReading {
    std::vector<MechanicPart> parts;
    std::vector<std::string> unknown;   // clauses no building block answers to
};
struct MechanicChange { std::vector<std::string> path; Json before, after; };   // null: absent
struct MechanicPlan {
    std::vector<MechanicPart> parts;    // with every number filled in
    Json rules;                         // the rules with the change
    std::vector<MechanicChange> changes;
};

// Building blocks for agents: [{id, title, titleRu, triggers, target, systems, components, numbers, shows}].
Json mechanicEffects();
Json mechanicTriggers();

// `type`: who the text is about when it does not say. Throws when no unit type can be told.
MechanicReading readMechanic(const std::string& text, const Json& rules, const std::string& type = {});
// Throws with the reason when a part does not fit the type (no weapon for "hit", nine abilities ...).
MechanicPlan planMechanic(const Json& rules, std::vector<MechanicPart> parts);

Json mechanicPartJson(const MechanicPart& p);
MechanicPart mechanicPartFrom(const Json& j);       // throws on unknown keys and values
Json mechanicChangesJson(const std::vector<MechanicChange>& changes);
std::vector<MechanicChange> mechanicChangesFrom(const Json& j);
// Writes the changes into `rules`. Throws, changing nothing, when a value is no longer what the plan saw.
void applyMechanic(Json& rules, const std::vector<MechanicChange>& changes, bool undo = false);

// Systems and components of a part, from the tables above.
std::vector<std::string> mechanicSystems(const MechanicPart& p);
std::vector<std::string> mechanicComponents(const MechanicPart& p);
// What a trial must show: {"what": measure, "more": bool, "who": foe|ally|self} (MechanicTrial.h).
struct MechanicSign { std::string measure; bool more = true; };
MechanicSign mechanicSign(const MechanicPart& p);

} // namespace aiverse::playtest
