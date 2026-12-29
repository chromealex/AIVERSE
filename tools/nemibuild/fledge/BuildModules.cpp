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
    const BuildMemory memory;
    return nemi_build_fdg_modules_of_rules(bytes(rules));
}

int32_t modulesOfMap(std::string_view map) {
    const BuildMemory memory;
    return nemi_build_fdg_modules_of_map(bytes(map));
}

bool namesFx(std::string_view document) {
    const BuildMemory memory;
    return nemi_build_fdg_modules_fx(bytes(document));
}

ModuleList modulesAsked(const std::string& game, const std::string& target) {
    const BuildMemory memory;
    int32_t made = 0;
    needBuild(nemi_build_fdg_modules_asked(given(game), given(target), &made));
    return ModuleList(made);
}

ModuleOptions moduleOptions(const std::string& game, const std::string& target, const ShownModules& shown) {
    const BuildMemory memory;
    fl_arr_str made{};
    needBuild(nemi_build_fdg_modules_options(given(game), given(target), value(shown), &made));
    return options(made);
}

ModuleOptions sceneModuleOptions() {
    const BuildMemory memory;
    return options(nemi_build_fdg_modules_of_scene());
}

// ---- the files

namespace {
enum Pass : int32_t { Texts = 1, Kinds = 2 };                            // LOOK_ of project_use.fdg
enum Shows : int32_t { Materials = 1, Physis = 2, Mesh = 4 };            // and what a pass finds
} // namespace

int32_t ProjectUse::files(int32_t want) {
    if (want & ~looked_) {
        const BuildMemory memory;
        found_ |= nemi_build_fdg_project_files(given(root_), want & ~looked_);
        looked_ |= want;
    }
    return found_;
}

// One pass for all texts, and for the kinds of files too where the target needs them.
int32_t ProjectUse::texts() {
    int32_t want = Texts;
    try {
        if (modulesAsked(game_, target_) == ModuleList::Automatic) want |= Kinds;
    } catch (const std::runtime_error&) {} // modules() says it
    return files(want);
}

bool ProjectUse::engineMaterials() { return texts() & Materials; }
bool ProjectUse::physisFx() { return texts() & Physis; }
bool ProjectUse::meshPhysics() { return texts() & Mesh; }

bool ProjectUse::roads() {
    if (roads_ < 0) {
        const BuildMemory memory;
        bool found = false;
        needBuild(nemi_build_fdg_project_roads(given(root_), given(game_), &found));
        roads_ = found;
    }
    return roads_ != 0;
}

ModuleOptions ProjectUse::modules() {
    const ModuleList asked = modulesAsked(game_, target_);
    const int32_t shown = asked == ModuleList::Automatic ? files(Texts | Kinds) : 0;
    const BuildMemory memory;
    if (asked != ModuleList::All && parts_ < 0) needBuild(nemi_build_fdg_project_parts(given(root_), given(game_), &parts_));
    fl_arr_str made{};
    needBuild(nemi_build_fdg_project_options(given(root_), given(game_), given(target_), shown, asked == ModuleList::All ? 0 : parts_, &made));
    return options(made);
}

} // namespace nemi::fledge
