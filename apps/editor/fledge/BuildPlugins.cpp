#include "BuildPlugins.h"
#include "Call.h"
#include <cstdlib>

namespace nemi::fledge {
using namespace detail;

namespace {
struct Texts {
    std::vector<fl_str> list;
    explicit Texts(std::span<const std::string> from) {
        list.reserve(from.size());
        for (const auto& x : from) list.push_back(given(x));
    }
    auto out() { return items(std::span(list)); }
};

Asked asked(const PluginWishes& w) { return {w.voice, w.camera, w.mocks}; }
} // namespace

PluginWishes pluginWishes(const std::string& game, const std::string& only) {
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_plugins_wished(given(game), given(only), &made));
    const auto all = texts(made);
    return {all.at(0) == "1", all.at(2) == "1", all.at(4) == "1", all.at(1), all.at(3), {all.begin() + 5, all.end()}};
}

bool pluginHasPart(const std::string& manifest, const std::string& platform) {
    const EditorMemory memory;
    bool made = false;
    need(nemi_editor_fdg_plugins_fit(given(manifest), given(platform), &made));
    return made;
}

bool fitsPattern(std::string_view name, std::string_view pattern) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_plugins_fits(given(name), given(pattern));
}

void BuildPlugins::add(const std::string& name, const std::string& manifest, const std::string& settings) {
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_plugins_env(given(manifest), given(settings), &made));
    for (const auto& variable : texts(made)) {
        const char* value = std::getenv(variable.c_str());
        if (!asked_.emplace(variable, true).second || !value || !*value) continue;
        env_.push_back(variable);
        env_.push_back(value);
    }
    for (const auto& text : {name, manifest, settings}) plugins_.push_back(text);
}

template <class Call> std::vector<std::string> BuildPlugins::told(Call call, int only) {
    const std::span<const std::string> every(plugins_);
    Texts plugins(only < 0 ? every : every.subspan(3 * size_t(only), 3)), env(env_);
    const EditorMemory memory;
    fl_arr_str made{};
    need(call(given(platform_), plugins.out(), env.out(), &made));
    auto all = texts(made);
    const auto end = all.begin() + 1 + std::stol(all.at(0));
    warnings.insert(warnings.end(), end, all.end());
    return {all.begin() + 1, end};
}

std::vector<std::string> BuildPlugins::files(int plugin, const std::string& what) {
    return told([&](auto platform, auto one, auto env, auto* out) {
        return nemi_editor_fdg_plugins_files(platform, one, env, given(what), out);
    }, plugin);
}

BuildPlugins::Notices BuildPlugins::notices(int plugin) {
    const auto all = told([&](auto platform, auto one, auto env, auto* out) {
        return nemi_editor_fdg_plugins_notices(platform, one, env, out);
    }, plugin);
    const auto end = all.begin() + 1 + std::stol(all.at(0));
    return {{all.begin() + 1, end}, {end, all.end()}};
}

std::string BuildPlugins::cmake(const PluginWishes& w, const Found& f) {
    Texts sources(f.sources), includes(f.includes), libraries(f.libraries), runtime(f.runtime);
    return told([&](auto platform, auto plugins, auto env, auto* out) {
        return nemi_editor_fdg_plugins_cmake(platform, plugins, env, asked(w), given(w.voiceReason), given(w.cameraReason), sources.out(),
                                             includes.out(), libraries.out(), runtime.out(), out);
    }).at(0);
}

std::vector<std::string> BuildPlugins::android(const PluginWishes& w) {
    return told([&](auto platform, auto plugins, auto env, auto* out) {
        return nemi_editor_fdg_plugins_android(platform, plugins, env, asked(w), out);
    });
}

std::string BuildPlugins::podfile(const std::string& version) {
    return told([&](auto platform, auto plugins, auto env, auto* out) {
        return nemi_editor_fdg_plugins_podfile(platform, plugins, env, given(version), out);
    }).at(0);
}

std::string BuildPlugins::webTags(const std::vector<std::string>& files, const std::vector<int>& counts) {
    Texts list(files);
    return told([&](auto platform, auto plugins, auto env, auto* out) {
        return nemi_editor_fdg_plugins_tags(platform, plugins, env, list.out(), items(std::span(counts)), out);
    }).at(0);
}

std::optional<std::string> pageWithTags(std::string_view page, std::string_view tags) {
    const EditorMemory memory;
    fl_str made{};
    const int32_t status = nemi_editor_fdg_plugins_page(given(page), given(tags), &made);
    if (status == 1) return {}; // no marker
    need(status);
    return text(made);
}

} // namespace nemi::fledge
