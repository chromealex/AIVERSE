// What the C++ sides of engine/collab share: their objects of Fledge.
#pragma once
#include <array>
#include <string>
#include <utility>
#include <vector>
#include "engine/collab/Session.h"
#include "engine/fledge/Held.h"

namespace nemi::collab {
using fledge::detail::given;
using fledge::detail::items;

inline std::array<int32_t, 6> numbers(const Limits& l) {
    return {int32_t(l.maxOpsPerChange), int32_t(l.maxLabelBytes), int32_t(l.maxPresenceBytes), int32_t(l.maxSelection), int32_t(l.maxParticipants), int32_t(l.maxNameBytes)};
}

inline Json parsed(const std::string& text) { return text.empty() ? Json() : Json::parse(text); }

// Gives the text of a call that may fail, or throws.
inline std::string need(int32_t code, const fl_str& out) {
    if (code) throw JsonError(nemi_fdg_error());
    return fledge::detail::text(out);
}

using fledge::detail::Held;

// A document that is fetched when somebody asks and the object changed since.
struct Kept {
    Json json;
    bool fresh = false;
};

void chance(void*, void* to, int32_t count);

struct Host::State {
    struct Said { HostSay what; int who; std::string text; };
    using Function = decltype(nemi_fdg_collab_host({}, {}, {}, false, {}, {}));
    State(const Json& document, const std::string& key, const Limits& limits);
    void change(HostDo what, int who = 0, uint64_t n = 0, const std::string& text = {});
    const Json& look(HostDo what, Kept& kept) const;
    // What the host said since the last time, without what was accepted: that goes to `owner`.
    std::vector<Said> take(Host& owner);

    mutable std::vector<Said> said;
    mutable Kept document, facts;
    Held<Function> held;
};

struct Client::State {
    struct Said { GuestSay what; std::string text; };
    using Function = decltype(nemi_fdg_collab_guest({}, {}, {}, {}, {}, {}));
    State(const std::string& name, const std::string& kind, const std::string& color, const Limits& limits);
    bool change(GuestDo what, uint64_t n = 0, const std::string& text = {}, const std::string& label = {});
    const Json& look(GuestDo what, Kept& kept) const;
    std::vector<Said> take() { return std::exchange(said, {}); }
    std::string line();   // the only LINE that was said, or ""

    mutable std::vector<Said> said;
    mutable Kept document, confirmed, facts;
    Held<Function> held;
};

} // namespace nemi::collab
