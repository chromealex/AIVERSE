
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

