// The host side of engine/fledge/input_file.fdg: turns its bytes into Asset and Profile and back.
#include "engine/platform/EnhancedInputPresets.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/ReflectBytes.h"

namespace nemi::platform::enhanced_config {
namespace {

using fledge::detail::SmallMemory;
using fledge::detail::given;
using fledge::detail::items;
using fledge::detail::text;

struct Reading : fledge::ReflectReader {
    template <class E> void kind(E& e) { e = E(number<int32_t>()); }
    ei::Control control() {
        ei::Control c;
        kind(c.device);
        c.code = number<int32_t>();
        c.deviceIndex = number<int32_t>();
        return c;
    }
    void rows(std::vector<ei::Modifier>& modifiers, std::vector<ei::Trigger>& triggers) {
        modifiers.resize(count());
        for (ei::Modifier& m : modifiers) {
            kind(m.kind);
            for (float* f : {&m.scalar.x, &m.scalar.y, &m.scalar.z, &m.threshold}) number(*f);
            for (int& axis : m.swizzle) axis = number<int32_t>();
        }
        triggers.resize(count());
        for (ei::Trigger& t : triggers) {
            kind(t.kind);
            number(t.seconds);
            t.chordAction = word();
        }
    }
};

struct Writing : fledge::ReflectWriter {
    void whole(int64_t v) { number(int32_t(v)); }
    void control(const ei::Control& c) {
        whole(int(c.device));
        whole(c.code);
        whole(c.deviceIndex);
    }
    void rows(std::span<const ei::Modifier> modifiers, std::span<const ei::Trigger> triggers) {
        number(uint32_t(modifiers.size()));
        for (const ei::Modifier& m : modifiers) {
            whole(int(m.kind));
            for (float f : {m.scalar.x, m.scalar.y, m.scalar.z, m.threshold}) number(f);
            for (int axis : m.swizzle) whole(axis);
        }
        number(uint32_t(triggers.size()));
        for (const ei::Trigger& t : triggers) {
            whole(int(t.kind));
            number(t.seconds);
            word(t.chordAction);
        }
    }
};

bool failed(std::string fault, std::string* error) {
    if (fault.empty()) return false;
    if (error) *error = std::move(fault);
    return true;
}

Asset asset(Reading& r) {
    Asset a;
    a.actions.resize(r.count());
    for (ei::Action& x : a.actions) {
        x.name = r.word();
        r.kind(x.type);
        r.rows(x.modifiers, x.triggers);
    }
    a.contexts.resize(r.count());
    for (ContextConfig& c : a.contexts) {
        c.context.name = r.word();
        c.priority = r.number<int32_t>();
        r.number(c.active);
        c.context.mappings.resize(r.count());
        for (ei::Mapping& m : c.context.mappings) {
            r.number(m.id);
            m.action = r.word();
            m.control = r.control();
            r.rows(m.modifiers, m.triggers);
            r.number(m.consume);
        }
    }
    return a;
}

// Text that is no JSON: the parser of the engine throws and says at which line.
void check(const std::string& fault, const std::string& json) {
    if (fault.ends_with(": no JSON")) Json::parse(json);
}

} // namespace

std::string canonicalContextName(const std::string& name) {
    const SmallMemory memory;
    return text(nemi_fdg_input_context_name(given(name)));
}

namespace detail {
std::string deviceName(ei::Device device) {
    const SmallMemory memory;
    return text(nemi_fdg_input_device_name(int32_t(device)));
}
std::vector<std::string> controlNames(ei::Device device) {
    const SmallMemory memory;
    const std::string all = text(nemi_fdg_input_control_names(int32_t(device)));
    std::vector<std::string> names;
    for (size_t from = 0; from < all.size();) {
        const size_t to = std::min(all.find(' ', from), all.size());
        names.push_back(all.substr(from, to - from));
        from = to + 1;
    }
    return names;
}
Json writeControl(const ei::Control& control) {
    const SmallMemory memory;
    return Json::parse(text(nemi_fdg_input_control_text(int32_t(control.device), control.code, control.deviceIndex)));
}
} // namespace detail

bool readAssetText(const std::string& json, Asset& out, std::string* error) {
    const SmallMemory memory;
    const auto bytes = nemi_fdg_input_read(given(json));
    Reading r{{bytes.ptr, size_t(bytes.len)}};
    std::string fault = r.word();
    check(fault, json);
    if (failed(std::move(fault), error)) return false;
    out = asset(r);
    return true;
}

bool readAsset(const Json& json, Asset& out, std::string* error) { return readAssetText(json.dump(-1), out, error); }

bool installAsset(ei::InputFlow& input, const Asset& asset, std::string* error) {
    // Built off to the side: an invalid asset must not destroy the caller's current mapping.
    ei::InputFlow replacement;
    for (const auto& action : asset.actions)
        if (!replacement.defineAction(action)) return !failed("input: invalid action name", error);
    for (const auto& c : asset.contexts)
        if (!replacement.registerContext(c.context)) return !failed("input: invalid context or mapping id", error);
    for (const auto& c : asset.contexts)
        if (c.active && !replacement.activateContext(c.context.name, c.priority)) return !failed("input: failed activating context", error);
    input = std::move(replacement);
    return true;
}

std::string writeAssetText(const Asset& asset) {
    Writing w;
    w.word("");
    w.number(uint32_t(asset.actions.size()));
    for (const ei::Action& a : asset.actions) {
        w.word(a.name);
        w.whole(int(a.type));
        w.rows(a.modifiers, a.triggers);
    }
    w.number(uint32_t(asset.contexts.size()));
    for (const ContextConfig& c : asset.contexts) {
        w.word(c.context.name);
        w.whole(c.priority);
        w.number(c.active);
        w.number(uint32_t(c.context.mappings.size()));
        for (const ei::Mapping& m : c.context.mappings) {
            w.number(m.id);
            w.word(m.action);
            w.control(m.control);
            w.rows(m.modifiers, m.triggers);
            w.number(m.consume);
        }
    }
    const SmallMemory memory;
    return text(nemi_fdg_input_write(items(std::span(w.bytes))));
}

Json writeAsset(const Asset& asset) { return Json::parse(writeAssetText(asset)); }

bool readProfileText(const std::string& json, Profile& out, std::string* error) {
    const SmallMemory memory;
    const auto bytes = nemi_fdg_input_profile_read(given(json));
    Reading r{{bytes.ptr, size_t(bytes.len)}};
    std::string fault = r.word();
    check(fault, json);
    if (failed(std::move(fault), error)) return false;
    Profile p;
    p.rebindings.resize(r.count());
    for (Rebind& e : p.rebindings) {
        e.context = r.word();
        r.number(e.mappingId);
        e.control = r.control();
    }
    if (r.number<bool>()) {
        haptics::Settings h;
        r.number(h.enabled);
        r.number(h.strength);
        r.number(h.gamepad);
        r.number(h.phone);
        p.haptics = h;
    }
    out = std::move(p);
    return true;
}

bool readProfile(const Json& json, Profile& out, std::string* error) { return readProfileText(json.dump(-1), out, error); }

Json writeProfile(const Profile& profile) {
    Writing w;
    w.word("");
    w.number(uint32_t(profile.rebindings.size()));
    for (const Rebind& e : profile.rebindings) {
        w.word(e.context);
        w.number(e.mappingId);
        w.control(e.control);
    }
    const haptics::Settings h = profile.haptics.value_or(haptics::Settings{});
    w.number(profile.haptics.has_value());
    w.number(h.enabled);
    w.number(h.strength);
    w.number(h.gamepad);
    w.number(h.phone);
    const SmallMemory memory;
    return Json::parse(text(nemi_fdg_input_profile_write(items(std::span(w.bytes)))));
}

bool applyProfile(ei::InputFlow& input, const Profile& profile, std::string* error) {
    // Every override is checked before anything changes: an unknown id is reported, never half applied.
    for (const Rebind& o : profile.rebindings) {
        const auto* context = input.context(o.context);
        if (!context) return !failed("inputProfile." + o.context + ": unknown context", error);
        if (std::ranges::none_of(context->mappings, [&](const auto& m) { return m.id == o.mappingId; }))
            return !failed("inputProfile." + o.context + ": unknown mapping id", error);
    }
    for (const Rebind& o : profile.rebindings)
        if (!input.rebind(o.context, o.mappingId, o.control)) return !failed("inputProfile: rebinding failed", error);
    return true;
}

} // namespace nemi::platform::enhanced_config

namespace nemi::platform::enhanced_presets {

static ecfg::Asset preset(int kind) {
    const fledge::detail::SmallMemory memory;
    const auto bytes = nemi_fdg_input_preset(kind);
    ecfg::Reading r{{bytes.ptr, size_t(bytes.len)}};
    r.word();
    return ecfg::asset(r);
}

// Each is made once.
ecfg::Asset characterReference() {
    static const ecfg::Asset made = preset(0);
    return made;
}
ecfg::Asset unitsReference() {
    static const ecfg::Asset made = preset(1);
    return made;
}
ecfg::Asset xrReference() {
    static const ecfg::Asset made = preset(2);
    return made;
}
ecfg::Asset xrSimulator() {
    static const ecfg::Asset made = preset(3);
    return made;
}

} // namespace nemi::platform::enhanced_presets
