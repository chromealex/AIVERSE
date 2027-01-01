#include "BrandFiles.h"
#include "Call.h"
#include <deque>
#include <mutex>

namespace nemi::fledge {
using namespace detail;

BrandFiles brandFiles(const BrandedGame& g, const std::string& platform, const std::string& dir) {
    struct Answers {
        const BrandedGame& game;
        std::mutex one;
        std::deque<std::string> all; // Fledge reads them where they are
    } answers{g, {}, {}};
    const fl_fn_str_str_str__str ask{[](void* c, fl_str what, fl_str a, fl_str b) {
        auto& to = *static_cast<Answers*>(c);
        std::string said = to.game.ask(text(what), text(a), text(b));
        const std::lock_guard lock(to.one);
        return given(to.all.emplace_back(std::move(said)));
    }, &answers};
    const BuildMemory memory;
    fl_arr_str out{};
    needBuild(nemi_build_fdg_brand_files(given(g.project), given(g.json), given(g.name), given(g.program), given(g.id), given(g.orientation),
                                         given(platform), given(dir), ask, &out));
    const auto all = texts(out);
    const auto end = all.begin() + 2 + std::stol(all.at(1));
    return {all[0], {all.begin() + 2, end}, {end, all.end()}};
}

} // namespace nemi::fledge
