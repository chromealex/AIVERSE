#pragma once
// LivePatch Stage 31 — object edits (Kind::Object). Owner decision (2026-12-05, option A): at the paused
// barrier take an authoritative snapshot, apply the edit immediately as a player-0 system command recorded at
// the current tick (engine/sim/LiveEdit.h), so saves and replays stay valid; the paused-refresh check compares
// against the expected post-edit state; rollback restores the snapshot exactly. Network and ambient hosted
// sessions refuse. A native Studio host may supply the explicit local-owner lease documented in Stage 31's
// 12H-B2-B extension; the same editable barrier and command-sink refusal still apply.
//
// Targets: entity:INDEX:GENERATION (set/remove ops on that entity) and world (spawn ops).
// Payload: UTF-8 JSON, at most 16 KiB:
//   {"ops":[{"op":"set","component":"Transform","field":"pos","value":[x,y,z]},
//           {"op":"remove"},
//           {"op":"spawn","type":"<rules type id>","owner":0,"point":[x,y,z]}]}
// At most 16 ops, applied in order, all or nothing. Numbers are plain decimals (Fixed, no floating point).
//
// Stage 41 — any registered persistent ECS component (Simulation::registerPersistentComponent) on an entity target:
//   {"op":"add-component","component":"<schema id>"}                     default value
//   {"op":"add-component","component":"<schema id>","value":[slots...]}  or "hex":"<bytes>"
//   {"op":"set-component","component":"<schema id>","slots":{"3":120}}  or "value":[...] or "hex"
//   {"op":"remove-component","component":"<schema id>"}
// A value is the component's own io(Archive&) field order: one integer per primitive slot (objectComponentValues
// lists them with widths; Fixed fields are their raw integer). Slot lists keep the current shape (container
// lengths included); "hex" sets the whole encoding for shape changes. The value must decode and re-encode to the
// same bytes and every persistent ECS load validator must accept the result, otherwise nothing changes.
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fledge/ObjectEdits.h"
#include "engine/fledge/PatchPayloads.h"
#include "engine/sim/Simulation.h"
#include <functional>
#include <optional>
#include <vector>

namespace nemi::livepatch {

inline std::optional<Entity> parseEntityAddress(std::string_view s) {
    const auto n = fledge::patchNumbers(s, "entity:", 2, UINT32_MAX);
    if (n.empty()) return {};
    Entity e;
    e.index = uint32_t(n[0]); e.gen = uint32_t(n[1]);
    return e.valid() ? std::optional(e) : std::nullopt;
}
inline std::string entityAddress(Entity e) {
    return "entity:" + std::to_string(e.index) + ":" + std::to_string(e.gen);
}

// Slot form of a component value (Stage 41). Widths 1, 2 and 4 read unsigned, 8 signed (Fixed raw, int64).
inline std::vector<int64_t> componentSlots(const PersistentEcsRegistry::ComponentValue& v) {
    return fledge::componentSlots(v.bytes, v.widths);
}
inline bool packComponentSlots(std::span<const uint8_t> widths, std::span<const int64_t> slots, std::string& out) {
    return fledge::packedSlots(widths, slots, out);
}
inline std::string componentHex(std::string_view bytes) { return fledge::bytesHex(bytes); }

// What the rules of engine/fledge/object_patch.fdg ask of the simulation.
class ObjectPatchGame final : public fledge::EditedGame {
public:
    ObjectPatchGame(const Simulation& sim, Entity entity) : sim_(sim), entity_(entity) {}
    int fieldKind(const std::string& component, const std::string& field) override {
        const auto* f = sim_.liveEditField(component, field);
        return !f ? 0 : f->kind == LiveEditValue::Integer ? 1 : f->kind == LiveEditValue::Fixed ? 2 : 3;
    }
    bool canRemove() override { return sim_.liveEditCanRemove(); }
    bool canSpawn() override { return sim_.liveEditCanSpawn(); }
    int64_t players() override { return int64_t(sim_.players().size()); }
    int component(const std::string& id, Value& out) override {
        PersistentEcsRegistry::ComponentValue v;
        const auto state = sim_.persistentEcs().componentValue(sim_.world(), id, entity_, v);
        if (state == EntityComponent::Failed) return -1;
        out = {std::move(v.bytes), std::move(v.widths), v.traced};
        return state == EntityComponent::Present;
    }
    bool usual(const std::string& id, Value& out) override {
        PersistentEcsRegistry::ComponentValue v;
        if (!sim_.persistentEcs().componentDefault(id, v)) return false;
        out = {std::move(v.bytes), std::move(v.widths), v.traced};
        return true;
    }

private:
    const Simulation& sim_;
    Entity entity_;
};

// Converts the JSON payload into typed edits against the simulation's registered writers. No mutation.
inline std::optional<std::vector<LiveEdit>> parseObjectPatch(const Simulation& sim, std::string_view target,
                                                             std::span<const uint8_t> bytes,
                                                             std::string* why = nullptr) {
    using fledge::EditsOf;
    const auto entity = target == "world" ? std::optional<Entity>{} : parseEntityAddress(target);
    const auto whose = target == "world" ? EditsOf::World : !entity ? EditsOf::NoAddress
                     : sim.world().alive(*entity) ? EditsOf::Entity : EditsOf::GoneEntity;
    ObjectPatchGame game(sim, entity.value_or(kNullEntity));
    std::vector<fledge::ObjectEdit> said;
    std::string reason;
    if (!fledge::objectEdits(whose, {reinterpret_cast<const char*>(bytes.data()), bytes.size()}, game, said, reason)) {
        if (why) *why = reason;
        return std::nullopt;
    }
    std::vector<LiveEdit> edits;
    for (auto& s : said) {
        LiveEdit e;
        e.op = LiveEditOp(s.what);
        if (entity) e.entity = *entity;
        e.component = std::move(s.component);
        e.field = std::move(s.field);
        e.value = std::move(s.values);
        e.point = {fromQ16(s.point[0]), fromQ16(s.point[1]), fromQ16(s.point[2])};
        e.bytes = std::move(s.bytes);
        edits.push_back(std::move(e));
    }
    return edits;
}

// Host conditions checked at every publication/rollback. All must hold: local authority (no network sink is
// also checked by the simulation), not a replay playback, the same simulation that was prepared against.
struct ObjectPatchHost {
    Simulation* sim = nullptr;
    std::function<bool()> editable;   // local, not playback; standalone or explicit Studio owner lease; paused barrier
    // Optional: authoritative checksum the paused-refresh check must now see at this tick (post-edit after
    // publication, pre-edit after rollback); also the cue to re-extract the presented scene.
    std::function<void(uint64_t tick, uint64_t checksum)> changed{};
};

class PreparedObjectPatch final : public PreparedPatch {
public:
    PreparedObjectPatch(ObjectPatchHost host, uint64_t tick, std::vector<LiveEdit> edits)
        : host_(std::move(host)), tick_(tick), edits_(std::move(edits)) {}
    Mutation publish() noexcept override {
        try {
            Simulation& sim = *host_.sim;
            if (published_ || !allowed()) return Mutation::Unchanged;
            sim.saveState(before_);
            beforeChecksum_ = sim.checksum();
            spawned_.clear();
            for (const auto& e : edits_) {
                Entity made;
                const auto r = sim.applyLiveEdit(e, &made);
                if (r != LiveEditResult::Ok) {
                    lastRefusal_ = r;
                    sim.loadState(before_);
                    return sim.checksum() == beforeChecksum_ ? Mutation::Unchanged : Mutation::Indeterminate;
                }
                if (made.valid()) spawned_.push_back(made);
            }
            afterChecksum_ = sim.checksum();
            afterExecuted_ = sim.executedCommands().size();
            published_ = true;
            if (host_.changed) host_.changed(sim.tick(), afterChecksum_);
            return Mutation::Done;
        } catch (...) {
            return Mutation::Indeterminate;
        }
    }
    Mutation rollback() noexcept override {
        try {
            Simulation& sim = *host_.sim;
            // Exact restoration only from the same paused tick with nothing executed or changed since publication.
            if (!published_ || !allowed() || sim.executedCommands().size() != afterExecuted_ ||
                sim.checksum() != afterChecksum_)
                return Mutation::Unchanged;
            sim.loadState(before_);
            if (sim.checksum() != beforeChecksum_) return Mutation::Indeterminate;
            published_ = false;
            if (host_.changed) host_.changed(sim.tick(), beforeChecksum_);
            return Mutation::Done;
        } catch (...) {
            return Mutation::Indeterminate;
        }
    }
    // The paused-refresh authority check compares against this after preview (not the pre-edit state).
    std::optional<uint64_t> expectedChecksum() const { return published_ ? std::optional(afterChecksum_) : std::nullopt; }
    uint64_t beforeChecksum() const { return beforeChecksum_; }
    const std::vector<Entity>& spawned() const { return spawned_; }
    const std::vector<LiveEdit>& edits() const { return edits_; }
    LiveEditResult lastRefusal() const { return lastRefusal_; }

private:
    bool allowed() const {
        return host_.sim && host_.editable && host_.editable() && host_.sim->liveEditsAllowed() &&
               host_.sim->tick() == tick_;
    }
    ObjectPatchHost host_;
    uint64_t tick_ = 0;
    std::vector<LiveEdit> edits_;
    SimSnapshot before_;
    uint64_t beforeChecksum_ = 0, afterChecksum_ = 0;
    std::size_t afterExecuted_ = 0;
    std::vector<Entity> spawned_;
    LiveEditResult lastRefusal_ = LiveEditResult::Ok;
    bool published_ = false;
};

class ObjectPatchAdapter final : public Adapter {
public:
    explicit ObjectPatchAdapter(ObjectPatchHost host) : host_(std::move(host)) {}
    bool supports(Kind k, std::string_view target) const noexcept override {
        return k == Kind::Object && (target == "world" || parseEntityAddress(target).has_value());
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const uint8_t> payload) override {
        if (!host_.sim || !host_.editable || !host_.editable() || !host_.sim->liveEditsAllowed() ||
            e.tick != host_.sim->tick() || !supports(e.kind, e.target))
            return nullptr;
        auto edits = parseObjectPatch(*host_.sim, e.target, payload, &lastError_);
        if (!edits) return nullptr;
        auto p = std::make_unique<PreparedObjectPatch>(host_, e.tick, std::move(*edits));
        last_ = p.get();
        return p;
    }
    // Non-owning view of the most recently prepared transaction (owned by the Session).
    PreparedObjectPatch* last() const { return last_; }
    const std::string& lastError() const { return lastError_; }
    void forget() { last_ = nullptr; }

private:
    ObjectPatchHost host_;
    PreparedObjectPatch* last_ = nullptr;
    std::string lastError_;
};

// Current values of the writable fields of one entity (MARKUP inspector): {"Component":{"field":value}} where a
// value is a decimal number (Fixed), an integer or [x,y,z]. Fields without a reader or absent on the entity are
// left out; a stale entity yields an empty object.
inline Json objectFieldValues(const Simulation& sim, Entity entity) {
    Json out = Json::object();
    if (!sim.world().alive(entity)) return out;
    for (const auto& f : sim.liveEditFields()) {
        if (!f.read) continue;
        std::vector<int64_t> v;
        if (!f.read(sim, entity, v) || v.size() != liveEditArity(f.kind)) continue;
        Json value;
        if (f.kind == LiveEditValue::Integer) value = Json::number(v[0]);
        else if (f.kind == LiveEditValue::Fixed) value = Json::number(fromQ16(v[0]));
        else {
            value = Json::array();
            for (auto x : v) value.push(Json::number(fromQ16(x)));
        }
        Json component = out[f.component].isObject() ? out[f.component] : Json::object();
        component.set(f.field, std::move(value));
        out.set(f.component, std::move(component));
    }
    return out;
}

// Stage 41: the registered persistent components present on one entity:
// {"<schema id>":{"slots":[...],"widths":[...]}} or {"<schema id>":{"hex":"..."}} for opaque codecs.
inline Json objectComponentValues(const Simulation& sim, Entity entity) {
    Json out = Json::object();
    if (!sim.world().alive(entity)) return out;
    for (const auto& id : sim.persistentEcs().componentsOf(sim.world(), entity)) {
        PersistentEcsRegistry::ComponentValue v;
        if (sim.persistentEcs().componentValue(sim.world(), id, entity, v) != EntityComponent::Present) continue;
        Json row = Json::object();
        if (v.traced && v.widths.size() <= 512) {
            Json slots = Json::array(), widths = Json::array();
            for (int64_t x : componentSlots(v)) slots.push(Json::number(x));
            for (uint8_t w : v.widths) widths.push(Json::number(int64_t(w)));
            row.set("slots", std::move(slots));
            row.set("widths", std::move(widths));
        } else {
            row.set("hex", Json::string(componentHex(v.bytes)));
        }
        out.set(id, std::move(row));
    }
    return out;
}

// Read model for MARKUP/MCP: the writable fields of the running simulation.
inline Json objectPatchSchema(const Simulation& sim) {
    Json fields = Json::array();
    for (const auto& f : sim.liveEditFields()) {
        Json row = Json::object();
        row.set("component", Json::string(f.component));
        row.set("field", Json::string(f.field));
        row.set("title", Json::string(f.title));
        row.set("kind", Json::string(f.kind == LiveEditValue::Integer ? "integer"
                                     : f.kind == LiveEditValue::Vec3 ? "vec3" : "number"));
        row.set("readable", Json::fromBool(bool(f.read)));
        fields.push(std::move(row));
    }
    Json out = Json::object();
    out.set("fields", std::move(fields));
    out.set("spawn", Json::fromBool(sim.liveEditCanSpawn()));
    out.set("remove", Json::fromBool(sim.liveEditCanRemove()));
    Json components = Json::array();
    for (const auto& id : sim.persistentEcs().componentIds())
        if (liveEditName(id)) components.push(Json::string(id));
    out.set("components", std::move(components));
    return out;
}

} // namespace nemi::livepatch
