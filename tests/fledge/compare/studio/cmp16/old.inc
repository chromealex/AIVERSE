
inline constexpr std::size_t kObjectPatchMaxBytes = 16u * 1024u;
inline constexpr std::size_t kObjectPatchMaxOps = 16;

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
    std::vector<int64_t> out;
    std::size_t at = 0;
    for (uint8_t w : v.widths) {
        uint64_t u = 0;
        for (std::size_t k = 0; k < w && at + k < v.bytes.size(); ++k) u |= uint64_t(uint8_t(v.bytes[at + k])) << (8 * k);
        at += w;
        out.push_back(int64_t(u));
    }
    return out;
}
inline bool packComponentSlots(std::span<const uint8_t> widths, std::span<const int64_t> slots, std::string& out) {
    if (widths.size() != slots.size()) return false;
    out.clear();
    for (std::size_t i = 0; i < widths.size(); ++i) {
        const uint8_t w = widths[i];
        if (w == 0 || w > 8) return false;
        const int64_t v = slots[i];
        if (w < 8) {
            const int64_t lo = -(int64_t(1) << (8 * w - 1)), hi = (int64_t(1) << (8 * w)) - 1;
            if (v < lo || v > hi) return false;
        }
        const uint64_t u = uint64_t(v);
        for (uint8_t k = 0; k < w; ++k) out.push_back(char((u >> (8 * k)) & 0xff));
    }
    return true;
}
inline std::string componentHex(std::string_view bytes) {
    static constexpr char d[] = "0123456789abcdef";
    std::string out;
    for (char c : bytes) { out.push_back(d[uint8_t(c) >> 4]); out.push_back(d[uint8_t(c) & 15]); }
    return out;
}
inline bool parseComponentHex(std::string_view hex, std::string& out) {
    if (hex.size() % 2 || hex.size() / 2 > kLiveEditMaxComponentBytes) return false;
    auto nib = [](char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; };
    out.clear();
    for (std::size_t i = 0; i < hex.size(); i += 2) {
        const int a = nib(hex[i]), b = nib(hex[i + 1]);
        if (a < 0 || b < 0) return false;
        out.push_back(char(a * 16 + b));
    }
    return true;
}
// Exact integer literal (int64, or uint64 above INT64_MAX as its two's complement); no decimals.
inline bool componentSlotNumber(const Json& j, int64_t& out) {
    if (!j.isNumber()) return false;
    const std::string t = j.dump(-1);
    const char* first = t.data();
    const char* last = first + t.size();
    if (auto [end, ec] = std::from_chars(first, last, out); ec == std::errc{} && end == last) return true;
    uint64_t u = 0;
    if (auto [end, ec] = std::from_chars(first, last, u); ec == std::errc{} && end == last) { out = int64_t(u); return true; }
    return false;
}

// Converts the JSON payload into typed edits against the simulation's registered writers. No mutation.
inline std::optional<std::vector<LiveEdit>> parseObjectPatch(const Simulation& sim, std::string_view target,
                                                             std::span<const uint8_t> bytes,
                                                             std::string* why = nullptr) {
    auto fail = [&](const char* reason) -> std::optional<std::vector<LiveEdit>> {
        if (why) *why = reason;
        return std::nullopt;
    };
    if (bytes.empty() || bytes.size() > kObjectPatchMaxBytes) return fail("payload size");
    const bool world = target == "world";
    const auto entity = world ? std::optional<Entity>{} : parseEntityAddress(target);
    if (!world && !entity) return fail("target");
    if (entity && !sim.world().alive(*entity)) return fail("stale entity");
    try {
        const auto j = Json::parse(std::string(reinterpret_cast<const char*>(bytes.data()), bytes.size()));
        if (!j.isObject() || j.size() != 1 || !j["ops"].isArray()) return fail("payload shape");
        const auto& ops = j["ops"];
        if (ops.size() == 0 || ops.size() > kObjectPatchMaxOps) return fail("op count");
        auto fixedArray = [](const Json& a, std::size_t n, std::vector<int64_t>& out) {
            if (n == 1) {
                if (!a.isNumber()) return false;
                out.push_back(q16(a.fx()));
                return true;
            }
            if (!a.isArray() || a.size() != n) return false;
            for (std::size_t i = 0; i < n; ++i) {
                if (!a[i].isNumber()) return false;
                out.push_back(q16(a[i].fx()));
            }
            return true;
        };
        std::vector<LiveEdit> edits;
        bool removed = false;
        for (const auto& op : ops.items()) {
            if (!op.isObject() || removed) return fail(removed ? "op after remove" : "op shape");
            const std::string kind = op.getStr("op");
            LiveEdit e;
            if (kind == "set") {
                if (!entity || op.size() != 4) return fail("set needs an entity target and component, field, value");
                e.op = LiveEditOp::SetField;
                e.entity = *entity;
                e.component = op.getStr("component");
                e.field = op.getStr("field");
                const auto* f = sim.liveEditField(e.component, e.field);
                if (!f) return fail("unknown field");
                if (f->kind == LiveEditValue::Integer) {
                    const auto& v = op["value"];
                    if (!v.isNumber() || q16(v.fx()) % kQ16One != 0) return fail("integer value");
                    e.value.push_back(v.fx().toInt());
                } else if (!fixedArray(op["value"], liveEditArity(f->kind), e.value)) {
                    return fail("value");
                }
            } else if (kind == "remove") {
                if (!entity || op.size() != 1 || !sim.liveEditCanRemove()) return fail("remove");
                e.op = LiveEditOp::Remove;
                e.entity = *entity;
                removed = true;
            } else if (kind == "spawn") {
                if (!world || op.size() != 4 || !sim.liveEditCanSpawn()) return fail("spawn needs the world target");
                e.op = LiveEditOp::Spawn;
                e.component = op.getStr("type");
                const auto& owner = op["owner"];
                if (!owner.isNumber() || q16(owner.fx()) % kQ16One != 0 || owner.fx() < Real{} ||
                    owner.fx().toInt() > int64_t(sim.players().size()))
                    return fail("owner");
                e.value.push_back(owner.fx().toInt());
                std::vector<int64_t> p;
                if (!fixedArray(op["point"], 3, p)) return fail("point");
                e.point = {fromQ16(p[0]), fromQ16(p[1]), fromQ16(p[2])};
            } else if (kind == "add-component" || kind == "set-component" || kind == "remove-component") {
                if (!entity) return fail("component ops need an entity target");
                e.entity = *entity;
                e.component = op.getStr("component");
                if (!liveEditName(e.component)) return fail("component id");
                PersistentEcsRegistry::ComponentValue current;
                const auto state = sim.persistentEcs().componentValue(sim.world(), e.component, *entity, current);
                if (state == EntityComponent::Failed) return fail("unknown persistent component");
                if (kind == "remove-component") {
                    if (op.size() != 2) return fail("remove-component takes only component");
                    if (state != EntityComponent::Present) return fail("component absent");
                    e.op = LiveEditOp::RemoveComponent;
                } else {
                    const bool add = kind == "add-component";
                    if (add != (state == EntityComponent::Absent))
                        return fail(add ? "component already present" : "component absent");
                    e.op = add ? LiveEditOp::AddComponent : LiveEditOp::SetComponent;
                    const bool hasValue = op.has("value"), hasSlots = op.has("slots"), hasHex = op.has("hex");
                    if (int(hasValue) + int(hasSlots) + int(hasHex) > 1 || op.size() != 2u + (hasValue || hasSlots || hasHex))
                        return fail("one of value, slots or hex");
                    if (!add && !hasValue && !hasSlots && !hasHex) return fail("set-component needs value, slots or hex");
                    if (add && hasSlots) return fail("add-component takes value or hex");
                    if (add && (hasValue || hasSlots) && !sim.persistentEcs().componentDefault(e.component, current))
                        return fail("component has no default value shape");
                    if (hasHex) {
                        if (!op["hex"].isString() || !parseComponentHex(op["hex"].str(), e.bytes)) return fail("hex");
                    } else if (hasValue || hasSlots) {
                        if (!current.traced) return fail("opaque component codec: use hex");
                        std::vector<int64_t> slots = componentSlots(current);
                        if (hasValue) {
                            const auto& v = op["value"];
                            if (!v.isArray() || v.size() != slots.size()) return fail("value slot count");
                            for (std::size_t i = 0; i < slots.size(); ++i)
                                if (!componentSlotNumber(v[i], slots[i])) return fail("slot value");
                        } else {
                            const auto& m = op["slots"];
                            if (!m.isObject() || m.size() == 0) return fail("slots");
                            for (const auto& [key, val] : m.members()) {
                                std::size_t index = 0;
                                const auto r = std::from_chars(key.data(), key.data() + key.size(), index);
                                if (r.ec != std::errc{} || r.ptr != key.data() + key.size() || index >= slots.size() ||
                                    !componentSlotNumber(val, slots[index]))
                                    return fail("slot index or value");
                            }
                        }
                        if (!packComponentSlots(current.widths, slots, e.bytes)) return fail("slot range");
                    }
                    if (e.bytes.size() > kLiveEditMaxComponentBytes) return fail("value too large");
                }
            } else {
                return fail("unknown op");
            }
            if (encodeLiveEdit(e).type != kLiveEditCommand) return fail("names");
            edits.push_back(std::move(e));
        }
        return edits;
    } catch (...) {
        return fail("json");
    }
}

