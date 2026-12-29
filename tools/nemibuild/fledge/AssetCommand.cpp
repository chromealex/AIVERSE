#include "AssetCommand.h"
#include "Call.h"
#include <deque>

namespace nemi::fledge {
using namespace detail;

int assetCommand(const AssetWork& work, const std::vector<std::string>& args) {
    struct Calls {
        const AssetWork& work;
        std::deque<std::string> answers; // Fledge reads them where they are
    } calls{work, {}};
    const fl_fn_str__void say{[](void* c, fl_str s) { static_cast<Calls*>(c)->work.say(text(s)); }, &calls};
    const fl_fn_str__void note{[](void* c, fl_str s) { static_cast<Calls*>(c)->work.note(text(s)); }, &calls};
    const fl_fn_str_str_str__str ask{[](void* c, fl_str what, fl_str a, fl_str b) {
        auto& to = *static_cast<Calls*>(c);
        return given(to.answers.emplace_back(to.work.ask(text(what), text(a), text(b))));
    }, &calls};
#if defined(_WIN32)
    constexpr bool windows = true;
#else
    constexpr bool windows = false;
#endif
    const BuildMemory memory;
    GivenTexts line(args);
    return nemi_build_fdg_assets(given(work.engine), line, windows, say, note, ask);
}

} // namespace nemi::fledge
