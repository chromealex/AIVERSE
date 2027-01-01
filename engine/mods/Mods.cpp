#include "Mods.h"

#include <stdexcept>

#include "engine/fledge/Call.h"
#include "engine/pack/Pack.h"

namespace nemi::mods {

namespace {
using namespace fledge::detail;

std::string made(int32_t failed, const fl_str& out) {
    if (!failed) return text(out);
    const char* why = nemi_fdg_error();
    throw std::runtime_error(why ? why : "mods: stopped");
}
bool isJson(const std::string& path) {
    static constexpr std::string_view end = ".json";
    if (path.size() < end.size()) return false;
    for (size_t i = 0; i < end.size(); ++i)
        if ((path[path.size() - end.size() + i] | 0x20) != end[i]) return false;
    return true;
}
} // namespace

Json Policy::state() const {
    const ThreadMemory memory;
    const std::string source = game.dump(-1);
    fl_str out{};
    const int32_t failed = nemi_fdg_mods_policy(given(source), given(trust), &out);
    return Json::parse(made(failed, out));
}

std::string wrongPolicy(const Json& block) {
    const ThreadMemory memory;
    const std::string source = block.dump(-1);
    return text(nemi_fdg_mods_wrong_policy(given(source)));
}

ModSet resolve(const Policy& policy, const std::vector<std::string>& folders, const std::string& order) {
    Json all;
    {
        const ThreadMemory memory;
        const std::string game = policy.game.dump(-1);
        fl_str out{};
        const int32_t failed = nemi_fdg_mods_resolve(given(game), given(policy.trust), policy.always, GivenTexts(folders), given(order), &out);
        all = Json::parse(made(failed, out));
    }
    ModSet set;
    set.report_ = all["report"];
    for (const auto& [path, files] : all["layers"].members())
        for (const auto& file : files.items()) set.layers_[path].push_back(file.str());
    for (const auto& [module, source] : all["logic"].members()) {
        set.logic_[module] = source.str();
        set.twins_.push_back(module);
        set.twins_.push_back(source.str());
    }
    return set;
}

bool ModSet::read(const std::string& relIn, const FileReader& base, std::string& out) const {
    if (empty()) return false;
    const std::string rel = pack::normalizePath(relIn);
    const auto it = layers_.find(rel);
    if (it == layers_.end() && (logic_.empty() || !isJson(rel) || rel == "game.json")) return false;
    static const std::vector<std::string> none;
    const auto& layers = it == layers_.end() ? none : it->second;
    std::string own;
    if (layers.empty() || layers.front().front() != '=') {
        if (!base(rel, own)) {
            if (layers.empty()) return false;
            own.clear();
        }
    }
    const ThreadMemory memory;
    fl_str whole{};
    if (nemi_fdg_mods_content(given(rel), GivenTexts(layers), GivenTexts(twins_), given(own), &whole) != 0) return false;
    out = text(whole);
    return true;
}

std::string cleanOrder(const std::string& order) {
    const ThreadMemory memory;
    return text(nemi_fdg_mods_order(given(order)));
}

std::string newManifest(const std::string& id, const std::string& title, const std::string& author, const Json& game) {
    const ThreadMemory memory;
    const std::string name = game.getStr("id"), version = game.getStr("version", "1.0.0");
    fl_str out{};
    const int32_t failed = nemi_fdg_mods_started(given(id), given(title), given(author), given(name), given(version), &out);
    return made(failed, out);
}

Json listFiles(const std::string& dir) {
    const ThreadMemory memory;
    fl_str out{};
    const int32_t failed = nemi_fdg_mods_list_files(given(dir), &out);
    return Json::parse(made(failed, out));
}

} // namespace nemi::mods
