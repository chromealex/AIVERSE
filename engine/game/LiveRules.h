// LivePatch rules tuning (docs/livepatch.md, Stage 33): the "rules" live data target of GameCore.
//
// Payload: UTF-8 JSON {"set":[{"type":"<rules type id>","field":"<field>","value":<number>}, ...]}, 1..64 ops.
// Fields (numeric leaves of a type block; the parent block must already exist in the game's rules):
//   health.max (>0)  health.armor  health.regen  move.speed (>0, mobile types only)  sight
//   cost.time (>0)   cost.<resource id already in the type's cost>
//   weapons.<n>.range (>0)  weapons.<n>.minRange  weapons.<n>.damage  weapons.<n>.cooldown (>0)
// Other values must be >= 0. Numbers are plain decimals (Fixed).
//
// The state blob is the canonical overlay {"<type>":{"<field>":<number>}} over the rules JSON that setup parsed.
// Each fold re-runs loadRules on the overlaid JSON (the owner parser), requires the same structure (types, ids,
// structures, mobility, weapon count and cadence mode, cost resources) and then copies only these UnitType
// values into the live Rules in place: maxHp, armor, regen, speed, transitSpeed, sight, weapon range, minRange,
// damage, cooldown, cost amounts and buildTime. No vector is reallocated, so references into the rules stay valid.
// Not migrated: current object state (hp, cooldowns in progress) keeps its value; values that other owners
// copied at setup from the rules (AI configs, mech blocks, sensors) keep their setup values.
#pragma once
#include <string>
#include <string_view>
#include "GameData.h"
#include "engine/data/Json.h"

namespace aiverse::game {

inline constexpr std::size_t kRulesTuningMaxBytes = 64u * 1024u;
inline constexpr std::size_t kRulesTuningMaxOps = 64;

// Pure: validates the payload over `state` (the current overlay) and returns the next overlay.
bool foldRulesTuning(const Json& base, const Rules& live, const std::string& state, std::string_view payload,
                     std::string& next, std::string* why);
// Parses base + overlay with loadRules and checks the structure against `live`.
bool rulesFromTuning(const Json& base, const Rules& live, const std::string& state, Rules& out, std::string* why);
// Copies the tunable UnitType values (same structure required) in place.
void copyRulesTuning(const Rules& from, Rules& to);
// Read model for MARKUP/MCP: the tunable fields of every type with their current values.
Json rulesTuningSchema(const Rules& rules);

} // namespace aiverse::game
