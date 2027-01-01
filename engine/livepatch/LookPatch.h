#pragma once
#include <map>
// LivePatch Stage 40 — type appearance authoring (Kind Material, target look:<type id>). The payload edits the
// rules type's existing "view" authoring block (docs/view.md): named materials from materials.json per slot or for
// all slots ("materials": {"*": "steel", "Body": {...}}), node assignments ("assign"), the model variant, team
// colour slots and placement keys. The owner is the view's appearance hot-reload (GameView::reloadAppearanceTypes),
// the same transaction that serves edited project files: a choice that fails to stage keeps the last good look.
// Rollback puts the previous view block back and reloads again. Presentation only: no simulation state changes.
//
// Payload: UTF-8 JSON object, at most 64 KiB: {"set": {KEY: VALUE, ...}, "remove": [KEY, ...]} (at least one).
#include "LivePatchSession.h"
#include "engine/data/Json.h"
#include "engine/fledge/PatchPayloads.h"
#include <functional>
#include <memory>
#include <optional>
#include <string>

namespace nemi::livepatch {

inline std::optional<std::string> parseLookAddress(std::string_view s) { return fledge::patchLookType(s); }

// Applies the edit to a copy of `view`; nullopt when the payload is malformed or touches a key it may not.
inline std::optional<Json> applyLookEdit(const Json& view, std::span<const std::uint8_t> bytes) {
    const auto next = fledge::patchLook(view.dump(-1), bytes);
    return next ? std::optional(Json::parse(*next)) : std::nullopt;
}

struct LookPatchHost {
    std::function<bool()> barrier;
    std::function<std::optional<Json>(const std::string& type)> read;          // the type's current view block
    std::function<bool(const std::string& type, const Json& view)> write;       // publish + reload; false = refused
    // Optional: stage `view` without publishing (GPU pipelines warm up). Unset = always ready.
    std::function<Preparation(const std::string& type, const Json& view)> ready{};
};

class LookPatchAdapter final : public Adapter {
public:
    explicit LookPatchAdapter(LookPatchHost h) : host_(std::move(h)) {}
    bool supports(Kind k, std::string_view target) const noexcept override {
        try { return k == Kind::Material && parseLookAddress(target).has_value(); } catch (...) { return false; }
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const std::uint8_t> bytes) override {
        if (e.kind != Kind::Material || !host_.barrier || !host_.read || !host_.write) return {};
        auto type = parseLookAddress(e.target);
        if (!type || !host_.barrier()) return {};
        auto old = host_.read(*type);
        if (!old) return {};
        auto next = applyLookEdit(*old, bytes);
        if (!next) return {};
        return std::make_unique<Change>(host_, std::move(*type), std::move(*old), std::move(*next));
    }

private:
    class Change final : public PreparedPatch {
    public:
        Change(LookPatchHost h, std::string type, Json old, Json next)
            : h_(std::move(h)), type_(std::move(type)), old_(std::move(old)), next_(std::move(next)) {}
        Preparation poll() noexcept override {
            if (!h_.ready || ready_) return Preparation::Ready;
            try {
                const auto r = h_.ready(type_, next_);
                ready_ = r == Preparation::Ready;
                return r;
            } catch (...) { return Preparation::Failed; }
        }
        Mutation publish() noexcept override {
            if (applied_) return Mutation::Unchanged;
            try {
                if (!h_.barrier()) return Mutation::Unchanged;
                if (!h_.write(type_, next_)) return Mutation::Unchanged;   // the owner kept the last good look
                applied_ = true;
                return Mutation::Done;
            } catch (...) { return Mutation::Indeterminate; }
        }
        Mutation rollback() noexcept override {
            if (!applied_) return Mutation::Unchanged;
            try {
                if (!h_.write(type_, old_)) return Mutation::Indeterminate;
                applied_ = false;
                return Mutation::Done;
            } catch (...) { return Mutation::Indeterminate; }
        }
    private:
        LookPatchHost h_;
        std::string type_;
        Json old_, next_;
        bool applied_ = false, ready_ = false;
    };
    LookPatchHost host_;
};
} // namespace nemi::livepatch

// ---------------------------------------------------------------- one object's look (presentation only)
// Target entity-look:INDEX:GENERATION. Payload {"type": TYPE_ID|null, "variant": N|null, "scale": [x,y,z]|null}:
// show the object with another rules type's model, pick one of the shown type's model choices, scale it. A key that
// is absent keeps its value, null clears it. The owner is the view's per-entity look table: the simulation (stats,
// footprint, collision) is untouched, so this is the object's appearance only. Rollback restores the previous entry.
namespace nemi::livepatch {
struct EntityLookValue {
    int type = -1, variant = -1;
    float scale[3] = {1, 1, 1};
    // Stage 43: this object's own materials: material slot name (or "*" = every slot) -> materials.json name.
    std::map<std::string, std::string> materials;
    bool empty() const {
        return type < 0 && variant < 0 && scale[0] == 1 && scale[1] == 1 && scale[2] == 1 && materials.empty();
    }
};
inline std::optional<std::pair<std::uint32_t, std::uint32_t>> parseEntityLookAddress(std::string_view s) {
    const auto n = fledge::patchNumbers(s, "entity-look:", 2, UINT32_MAX);
    if (n.empty()) return {};
    return std::pair{std::uint32_t(n[0]), std::uint32_t(n[1])};
}
struct EntityLookHost {
    using Address = std::pair<std::uint32_t, std::uint32_t>;
    std::function<bool()> barrier;
    std::function<bool(Address)> alive;                                     // the entity exists with this generation
    std::function<int(const std::string& type)> findType;                   // rules index, -1 unknown
    std::function<std::optional<EntityLookValue>(Address)> read;            // current entry (nullopt = none)
    std::function<bool(Address, const std::optional<EntityLookValue>&)> write;   // validates (variant range, loaded)
};
inline std::optional<EntityLookValue> applyEntityLookEdit(const std::optional<EntityLookValue>& current,
        std::span<const std::uint8_t> bytes, const std::function<int(const std::string&)>& findType) {
    using Edit = fledge::PatchEntityLook;
    const auto e = fledge::patchEntityLook(bytes);
    if (!e) return {};
    EntityLookValue v = current.value_or(EntityLookValue{});
    if (e->type == Edit::Clear) v.type = -1;
    else if (e->type == Edit::Set && (v.type = findType(e->typeName)) < 0) return {};
    if (e->variant != Edit::Keep) v.variant = e->variant == Edit::Set ? e->variantIndex : -1;
    if (e->scale != Edit::Keep)
        for (std::size_t i = 0; i < 3; ++i) v.scale[i] = e->scale == Edit::Set ? float(e->size[i]) : 1.f;
    if (e->materials == Edit::Clear) v.materials.clear();
    for (const auto& [slot, name] : e->slots) {
        if (name.empty()) v.materials.erase(slot);
        else v.materials[slot] = name;
    }
    return v;
}
class EntityLookAdapter final : public Adapter {
public:
    explicit EntityLookAdapter(EntityLookHost h) : host_(std::move(h)) {}
    bool supports(Kind k, std::string_view target) const noexcept override {
        try { return k == Kind::Material && parseEntityLookAddress(target).has_value(); } catch (...) { return false; }
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const std::uint8_t> bytes) override {
        if (e.kind != Kind::Material || !host_.barrier || !host_.alive || !host_.findType || !host_.read || !host_.write)
            return {};
        const auto a = parseEntityLookAddress(e.target);
        if (!a || !host_.barrier() || !host_.alive(*a)) return {};
        auto old = host_.read(*a);
        auto next = applyEntityLookEdit(old, bytes, host_.findType);
        if (!next) return {};
        std::optional<EntityLookValue> stored;
        if (!next->empty()) stored = *next;
        return std::make_unique<Change>(host_, *a, std::move(old), std::move(stored));
    }
private:
    class Change final : public PreparedPatch {
    public:
        Change(EntityLookHost h, EntityLookHost::Address a, std::optional<EntityLookValue> old,
               std::optional<EntityLookValue> next) : h_(std::move(h)), a_(a), old_(old), next_(next) {}
        Mutation publish() noexcept override {
            if (applied_) return Mutation::Unchanged;
            try {
                if (!h_.barrier() || !h_.alive(a_) || !h_.write(a_, next_)) return Mutation::Unchanged;
                applied_ = true;
                return Mutation::Done;
            } catch (...) { return Mutation::Indeterminate; }
        }
        Mutation rollback() noexcept override {
            if (!applied_) return Mutation::Unchanged;
            try {
                if (!h_.write(a_, old_)) return Mutation::Indeterminate;
                applied_ = false;
                return Mutation::Done;
            } catch (...) { return Mutation::Indeterminate; }
        }
    private:
        EntityLookHost h_;
        EntityLookHost::Address a_;
        std::optional<EntityLookValue> old_, next_;
        bool applied_ = false;
    };
    EntityLookHost host_;
};
} // namespace nemi::livepatch
