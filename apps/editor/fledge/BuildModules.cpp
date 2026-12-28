#include "BuildModules.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::string_view list) { // only read
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(list.data())), int64_t(list.size())};
}

ModuleOptions options(const fl_arr_str& made) {
    auto all = texts(made);
    ModuleOptions out{std::move(all.at(0)), {}};
    out.notes.assign(all.begin() + 1, all.end());
    return out;
}
} // namespace

int32_t modulesOfRules(std::string_view rules) {
    const EditorMemory memory;
    return nemi_editor_fdg_modules_of_rules(bytes(rules));
}

int32_t modulesOfMap(std::string_view map) {
    const EditorMemory memory;
    return nemi_editor_fdg_modules_of_map(bytes(map));
}

bool namesFx(std::string_view document) {
    const EditorMemory memory;
    return nemi_editor_fdg_modules_fx(bytes(document));
}

ModuleList modulesAsked(const std::string& game, const std::string& target) {
    const EditorMemory memory;
    int32_t made = 0;
    need(nemi_editor_fdg_modules_asked(given(game), given(target), &made));
    return ModuleList(made);
}

ModuleOptions moduleOptions(const std::string& game, const std::string& target, const ShownModules& shown) {
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_modules_options(given(game), given(target), value(shown), &made));
    return options(made);
}

ModuleOptions sceneModuleOptions() {
    const EditorMemory memory;
    return options(nemi_editor_fdg_modules_of_scene());
}

} // namespace nemi::fledge
