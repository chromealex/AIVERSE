#include "Platforms.h"
#include "Given.h"
#include <deque>
#include <mutex>

namespace nemi::fledge {
using namespace detail;

namespace {
// What both functions of the library take, alive as long as they run.
struct Calls {
    const PlatformWork& work;
    GivenMachine machine;
    GivenTexts facts;
    std::mutex one; // pictures are packed on several threads
    std::deque<std::string> answers; // Fledge reads them where they are
    fl_fn_str__void say{[](void* c, fl_str s) { static_cast<Calls*>(c)->work.say(text(s)); }, this};
    fl_fn_str__int run{[](void* c, fl_str s) -> int32_t { return static_cast<Calls*>(c)->work.run(text(s)); }, this};
    fl_fn_str_str_str__str ask{[](void* c, fl_str what, fl_str a, fl_str b) {
        auto& to = *static_cast<Calls*>(c);
        std::string said = to.work.ask(text(what), text(a), text(b));
        const std::lock_guard lock(to.one);
        return given(to.answers.emplace_back(std::move(said)));
    }, this};

    explicit Calls(const PlatformWork& w) : work(w), machine(w.machine) {
        for (const auto& [name, value] : w.facts) facts.list.push_back(given(name)), facts.list.push_back(given(value));
    }
    Calls(const Calls&) = delete;
};
} // namespace

void buildPlatform(const PlatformWork& work, const std::string& target) {
    Calls c(work);
    GivenMachine& g = c.machine;
    const BuildMemory memory;
    needBuild(nemi_build_fdg_platform_build(given(work.machine.host), given(work.machine.home), g.names, g.values, g.flags, g.system, g.mark,
                                            c.facts, given(target), c.say, c.run, c.ask));
}

int buildCommand(const PlatformWork& work, const std::vector<std::string>& args) {
    Calls c(work);
    GivenMachine& g = c.machine;
    int32_t code = 0;
    const BuildMemory memory;
    needBuild(nemi_build_fdg_command(given(work.machine.host), given(work.machine.home), g.names, g.values, g.flags, g.system, g.mark, c.facts,
                                     GivenTexts(args), c.say, c.run, c.ask, &code));
    return code;
}

} // namespace nemi::fledge
