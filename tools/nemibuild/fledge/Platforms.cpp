#include "Platforms.h"
#include "Given.h"
#include <deque>

namespace nemi::fledge {
using namespace detail;

namespace {
struct Calls {
    const PlatformWork& work;
    std::deque<std::string> answers; // Fledge reads them where they are
};
} // namespace

void buildPlatform(const PlatformWork& work, const std::string& target) {
    GivenMachine g(work.machine);
    GivenTexts facts;
    for (const auto& [name, value] : work.facts) facts.list.push_back(given(name)), facts.list.push_back(given(value));
    Calls calls{work, {}};
    const fl_fn_str__void say{[](void* c, fl_str s) { static_cast<Calls*>(c)->work.say(text(s)); }, &calls};
    const fl_fn_str__int run{[](void* c, fl_str s) -> int32_t { return static_cast<Calls*>(c)->work.run(text(s)); }, &calls};
    const fl_fn_str_str_str__str ask{[](void* c, fl_str what, fl_str a, fl_str b) {
        auto& to = *static_cast<Calls*>(c);
        return given(to.answers.emplace_back(to.work.ask(text(what), text(a), text(b))));
    }, &calls};
    const BuildMemory memory;
    needBuild(nemi_build_fdg_platform_build(given(work.machine.host), given(work.machine.home), g.names, g.values, g.flags, g.system, g.mark,
                                            facts, given(target), say, run, ask));
}

std::string androidNdk(const ToolMachine& m) {
    GivenMachine g(m);
    const BuildMemory memory;
    return text(nemi_build_fdg_platform_ndk(given(m.host), given(m.home), g.names, g.values, g.flags, g.system, g.mark));
}

} // namespace nemi::fledge
