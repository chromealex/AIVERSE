#include "PluginFiles.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

PluginBuild preparePlugins(const std::filesystem::path& engine, const std::filesystem::path& project, const std::string& game,
                           const std::string& platform, const std::string& only, const std::filesystem::path& dir) {
    const auto utf8 = [](const std::filesystem::path& p) {
        const auto s = p.u8string();
        return std::string(s.begin(), s.end());
    };
    const std::string mark = std::filesystem::path::preferred_separator == '/' ? "/" : "\\", from = utf8(engine), of = utf8(project), to = utf8(dir);
    PluginBuild made;
    const fl_fn_str__void say{[](void* w, fl_str s) { static_cast<PluginBuild*>(w)->warnings.push_back(text(s)); }, &made};
    const BuildMemory memory;
    fl_arr_str out{};
    needBuild(nemi_build_fdg_plugins_prepare(given(mark), given(from), given(of), given(game), given(platform), given(only), given(to), say, &out));
    const auto all = texts(out);
    made.voice = !all.at(0).empty();
    made.camera = !all.at(1).empty();
    for (size_t i = 2; i < 12; i += 2) made.android[all.at(i)] = all.at(i + 1);
    made.podfile = all.at(12);
    const auto end = all.begin() + 14 + std::stol(all.at(13));
    made.names.assign(all.begin() + 14, end);
    made.notes.assign(end, all.end());
    return made;
}

} // namespace nemi::fledge
