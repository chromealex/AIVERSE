#pragma once
// LivePatch Stage 49 — add, replace or remove data-declared SpectraFX entity effects on a paused frame
// (Kind Effect, target "fx-entities").
//
// Payload: UTF-8 JSON {"version": "<current layer version>", "spectraFx": {"entities": {...}} | null}.
// The block uses the documented "spectraFx" schema (docs/spectrafx-entity-effects.md) and becomes the host's live
// layer, read after the rules and the map, so it overrides them selector by selector: a selector's "attach" list
// replaces the inherited list ("attach": [] removes every attachment of that selector), "on" cue bindings replace
// or switch off (null) the inherited cue. null clears the live layer. Presentation only: no simulation state,
// no code, no rebuild; the host restarts the attachments of every presented entity with the new table, and the
// particles move once ticks run again (after Resume). The version is a stale-edit guard: it must equal the
// layer version the task text listed. Effect names must already resolve to fx/gpu/<name>.gpu.json or
// fx/<name>.json; upload a new effect file first (Kind Asset) to use a new name.
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fledge/PatchPayloads.h"
#include "engine/fx/SpectraFxEntityEffects.h"
#include <functional>
#include <optional>
#include <string>

namespace nemi::livepatch {

inline constexpr std::string_view kEntityEffectsTarget = "fx-entities";

struct EntityEffectsCandidate {
    uint64_t version = 0;   // layer version the edit was written against
    Json block;             // the "spectraFx" object, or null to clear the layer
};

inline std::optional<EntityEffectsCandidate> parseEntityEffectsCandidate(std::span<const uint8_t> bytes,
                                                                         std::string* why = nullptr) {
    EntityEffectsCandidate out;
    const auto block = fledge::patchEntityEffects(bytes, out.version, why);
    if (!block) return {};
    out.block = Json::parse(*block);
    fx::SpectraFxEntityTable probe;   // strict schema: unknown fields and bad references are refused
    std::string error;
    if (!out.block.isNull() && !probe.read(out.block, &error)) { if (why) *why = error; return {}; }
    return out;
}

// Host: prepare() returns the transaction (preview/accept/rollback) or null when the edit is refused.
class EntityEffectsAdapter final : public Adapter {
public:
    using Begin = std::function<std::unique_ptr<PreparedPatch>(const EntityEffectsCandidate&)>;
    explicit EntityEffectsAdapter(Begin begin) : begin_(std::move(begin)) {}
    bool supports(Kind kind, std::string_view target) const noexcept override {
        return kind == Kind::Effect && target == kEntityEffectsTarget && bool(begin_);
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const uint8_t> bytes) override {
        if (!supports(e.kind, e.target)) return {};
        std::string why;
        const auto candidate = parseEntityEffectsCandidate(bytes, &why);
        if (!candidate) { lastError_ = why; return {}; }
        return begin_(*candidate);
    }
    const std::string& lastError() const { return lastError_; }
private:
    Begin begin_;
    std::string lastError_;
};

} // namespace nemi::livepatch
