#pragma once
// LivePatch Stage 46 — new object types from scratch on a paused frame (Kind Logic, target "types").
//
// Payload: UTF-8 JSON {"add": {"<new type id>": {<rules type block, with its "view" block>}, ...},
//                      "spawn": [{"type": "<id>", "owner": N, "x": X, "z": Z}, ...]}   ("spawn" optional)
// The new types are appended after the game's existing types, so every existing type index, entity and saved
// value keeps its meaning. The host reopens the running match at the same tick with the extended rules (the
// save-state path of the Stage 36 relaunch, in process: no rebuild, no code), checks that the restored state hash
// equals the paused one, then spawns the listed objects as recorded live edits. Rollback reopens the paused state
// with the previous rules. Existing types are never changed here (rules tuning, look:, model: and entity edits
// own that); ids already in the rules are refused.
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fledge/PatchPayloads.h"
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace nemi::livepatch {

using TypeSpawn = fledge::PatchNewTypes::Thing;
struct TypesCandidate {
    std::vector<std::pair<std::string, Json>> add;   // payload order = append order
    std::vector<TypeSpawn> spawn;
};

inline std::optional<TypesCandidate> parseTypesCandidate(std::span<const uint8_t> bytes, std::string* why = nullptr) {
    auto found = fledge::patchNewTypes(bytes, why);
    if (!found) return {};
    TypesCandidate out;
    for (auto& [id, type] : found->types) out.add.emplace_back(std::move(id), Json::parse(type));
    out.spawn = std::move(found->things);
    return out;
}

// Appends the candidate's types after the existing ones of the composed rules JSON. Refuses an id the rules
// already have; a spawn may name any type of the result.
inline bool appendTypes(const Json& rules, const TypesCandidate& c, Json& out, std::string* why = nullptr) {
    std::vector<std::string> ids, types, wanted;
    for (const auto& [id, type] : c.add) { ids.push_back(id); types.push_back(type.dump(-1)); }
    for (const auto& s : c.spawn) wanted.push_back(s.type);
    const auto all = fledge::patchWithTypes(rules.dump(-1), ids, types, wanted, why);
    if (all) out = Json::parse(*all);
    return all.has_value();
}

// Host-owned: everything that touches the running match. Prepare validates without changing anything.
struct TypesPatchHost {
    std::function<std::unique_ptr<PreparedPatch>(const TypesCandidate&, std::string*)> begin;
};

class TypesPatchAdapter final : public Adapter {
public:
    explicit TypesPatchAdapter(TypesPatchHost host) : host_(std::move(host)) {}
    bool supports(Kind k, std::string_view target) const noexcept override {
        return k == Kind::Logic && target == "types" && bool(host_.begin);
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const uint8_t> payload) override {
        if (!supports(e.kind, e.target)) return {};
        std::string why;
        const auto c = parseTypesCandidate(payload, &why);
        if (!c) { lastError_ = why; return {}; }
        auto p = host_.begin(*c, &why);
        if (!p) lastError_ = why;
        return p;
    }
    const std::string& lastError() const noexcept { return lastError_; }
private:
    TypesPatchHost host_;
    std::string lastError_;
};

} // namespace nemi::livepatch
