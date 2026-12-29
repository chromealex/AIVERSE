// What the C++ sides of engine/collab share: an object of Fledge with a memory of its own (docs/fledge-in-engine.md, "Objects with state").
#pragma once
#include <array>
#include <functional>
#include <memory>
#include <new>
#include <string>
#include <utility>
#include <vector>
#include "engine/collab/Session.h"
#include "engine/fledge/Call.h"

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

// `Function` is what Fledge gave, a C function with a context.
template <class Function> class Held {
public:
    using Make = std::function<Function(const std::string& saved)>;   // "" for a new one, else what the one before wrote down
    explicit Held(Make make) : make_(std::move(make)) { renew({}); }
    ~Held() { nemi_fdg_memory_free(memory_); }
    Held(const Held&) = delete;
    Held& operator=(const Held&) = delete;

    template <class... Args> auto change(Args... args) {
        const Inside inside(memory_);
        return function_.fn(function_.ctx, args...);
    }
    template <class... Args> auto ask(Args... args) const {
        const fledge::detail::ThreadMemory memory;
        return function_.fn(function_.ctx, args...);
    }
    // Makes a new object out of what the old one wrote down, and frees all that the old one left behind.
    void renew(const std::string& saved) {
        fl_memory* fresh = nemi_fdg_memory_new(0);
        if (!fresh) throw std::bad_alloc();
        {
            const Inside inside(fresh);
            function_ = make_(saved);
        }
        if (memory_) nemi_fdg_memory_free(memory_);
        memory_ = fresh;
    }

private:
    struct Inside {
        explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Inside() { nemi_fdg_memory_use(before); }
        Inside(const Inside&) = delete;
        Inside& operator=(const Inside&) = delete;
        fl_memory* before;
    };
    Make make_;
    fl_memory* memory_ = nullptr;
    Function function_{};
};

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
