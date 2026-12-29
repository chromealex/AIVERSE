// Finds and copies the files of plugins; what plugin.json and game.json ask for is read in apps/editor/fledge/BuildPlugins.h.
#include "Plugins.h"
#include "apps/editor/fledge/BuildPlugins.h"
#include "engine/pack/FileCopy.h"

#include "engine/platform/PluginJson.h"
#include "engine/platform/Plugins.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::build {
namespace {
namespace json = nemi::plugins::json;

std::string readFile(const fs::path& p) { std::ifstream f(p, std::ios::binary); std::stringstream ss; ss << f.rdbuf(); return ss.str(); }
void writeFile(const fs::path& p, const std::string& s) {
    fs::create_directories(p.parent_path());
    std::ofstream f(p, std::ios::binary);
    f << s;
}

// What loadPlugins() found for a platform, for the functions after it.
struct Loaded {
    fledge::BuildPlugins plugins{""};
    fledge::PluginWishes wishes;
    fs::path project;
    std::vector<std::string> hints; // where to get the SDK of each plugin
};
Loaded& loaded(const PluginSet& set) {
    static std::map<std::string, Loaded> all;
    return all[set.platform];
}

void warn(fledge::BuildPlugins& plugins) {
    for (const auto& w : plugins.warnings) std::cerr << "    [plugins] " << w << "\n";
    plugins.warnings.clear();
}

// Paths of SDKs installed outside the repo: a clear error instead of a compiler/linker one.
std::vector<std::string> requiredFiles(const PluginSet& set, size_t i, const char* what) {
    Loaded& l = loaded(set);
    std::vector<std::string> out;
    for (const auto& path : l.plugins.files(int(i), what)) {
        warn(l.plugins);
        if (path.find("${") != std::string::npos || !fs::exists(path)) {
            std::cout << "ОШИБКА: плагин " << set.names[i] << ": не найден " << path << "\n";
            if (!l.hints[i].empty()) std::cout << "    " << l.hints[i] << "\n";
            std::exit(1);
        }
        out.push_back(fs::path(path).generic_string());
    }
    return out;
}

// "src/*.cpp": relative to the folder of the plugin, any * in the name of the file.
std::vector<fs::path> globFiles(const fs::path& base, const std::string& pattern) {
    std::vector<fs::path> r;
    const fs::path p = base / pattern;
    const std::string name = p.filename().string();
    if (name.find('*') == std::string::npos) { if (fs::exists(p)) r.push_back(p); return r; }
    std::error_code ec;
    for (auto& e : fs::directory_iterator(p.parent_path(), ec))
        if (e.is_regular_file() && fledge::fitsPattern(e.path().filename().string(), name)) r.push_back(e.path());
    std::sort(r.begin(), r.end());
    return r;
}

fs::path copied(const PluginSet& set, size_t i, const fs::path& from, const fs::path& below, const fs::path& to) {
    const fs::path rel = fs::path("plugins") / set.names[i] / below;
    fs::create_directories((to / rel).parent_path());
    nemi::pack::copyFileReplaceOrThrow(from, to / rel);
    return rel;
}
} // namespace

PluginSet loadPlugins(const fs::path& engine, const fs::path& project, const std::string& gameJsonText,
                      const std::string& platform, const std::string& override) {
    PluginSet set;
    set.platform = platform;
    Loaded& l = loaded(set) = {fledge::BuildPlugins(platform), {}, project, {}};
    const json::Value game = json::parseOr(json::stripComments(gameJsonText), json::Value::object());
    l.wishes = fledge::pluginWishes(json::dump(game), override);
    set.voice = l.wishes.voice;
    set.microphoneReason = l.wishes.voiceReason;
    set.camera = l.wishes.camera;
    set.cameraReason = l.wishes.cameraReason;
    set.mocks = l.wishes.mocks;
    for (const auto& name : l.wishes.names) {
        fs::path dir;
        for (const fs::path& base : {project / "plugins", engine / "plugins"})
            if (fs::exists(base / name / "plugin.json")) { dir = base / name; break; }
        if (dir.empty()) { set.notes.push_back(name + ": plugin.json not found in plugins/ — skipped"); continue; }
        std::string err;
        json::Value read;
        if (!json::parse(json::stripComments(readFile(dir / "plugin.json")), read, &err)) {
            set.notes.push_back(name + ": plugin.json: " + err + " — skipped");
            continue;
        }
        const std::string manifest = json::dump(read);
        if (!fledge::pluginHasPart(manifest, platform)) { set.notes.push_back(name + ": no " + platform + " part — not included"); continue; }
        const auto settings = nemi::plugins::detail::resolvePlatformValues(json::dump(game["plugins"][name]), platform);
        l.plugins.add(name, manifest, json::dump(json::parseOr(settings, json::Value::object())));
        l.hints.push_back(read["sdkHint"].str());
        set.names.push_back(name);
        set.dirs.push_back(dir);
        set.notes.push_back(name + " (" + dir.string() + ")");
    }
    return set;
}

fs::path writePluginNotices(const PluginSet& set, const fs::path& dir) {
    Loaded& l = loaded(set);
    std::string text;
    for (size_t i = 0; i < set.names.size(); ++i) {
        const auto notices = l.plugins.notices(int(i));
        warn(l.plugins);
        std::vector<fs::path> files;
        for (const auto& f : notices.own) files.push_back(set.dirs[i] / f);
        for (const auto& f : notices.game) files.push_back(l.project / f);
        for (const auto& f : files) {
            const std::string content = readFile(f);
            if (content.find_first_not_of(" \t\r\n") == std::string::npos)
                throw std::runtime_error("Missing or empty plugin notice: " + f.string());
            text += "\n=== " + set.names[i] + " (" + set.platform + ") / " + f.filename().string() + " ===\n" + content + "\n";
        }
    }
    const fs::path file = dir / "plugin-notices.txt";
    // Always replace it, including after deselecting a plugin.
    fs::create_directories(dir);
    std::ofstream stream(file, std::ios::binary);
    stream << (text.empty() ? "No additional SDK notices for the selected plugins.\n" : text);
    stream.close();
    if (!stream) throw std::runtime_error("Cannot write plugin notices: " + file.string());
    return file;
}

fs::path writePluginsCMake(const PluginSet& set, const fs::path& dir) {
    Loaded& l = loaded(set);
    fledge::BuildPlugins::Found found;
    auto add = [](std::vector<std::string>& to, const std::vector<std::string>& more) { to.insert(to.end(), more.begin(), more.end()); };
    for (size_t i = 0; i < set.names.size(); ++i) {
        // third-party SDKs the developer installs (e.g. Steamworks): must exist at build time
        add(found.includes, requiredFiles(set, i, "includeDirs"));
        add(found.libraries, requiredFiles(set, i, "libraries"));
        add(found.runtime, requiredFiles(set, i, "runtime"));
        std::set<fs::path> sourceDirs;
        for (const auto& pattern : l.plugins.files(int(i), "sources"))
            for (const fs::path& f : globFiles(set.dirs[i], pattern)) {
                found.sources.push_back(copied(set, i, f, fs::relative(f, set.dirs[i]), dir).generic_string());
                sourceDirs.insert(f.parent_path());
            }
        // the plugin's own headers next to its sources (#include "X.h" from the copied .cpp): copied, not compiled
        for (const fs::path& d : sourceDirs) {
            std::error_code ec;
            for (const auto& e : fs::directory_iterator(d, ec)) {
                const std::string ext = e.path().extension().string();
                if (e.is_regular_file() && (ext == ".h" || ext == ".hpp" || ext == ".inc")) copied(set, i, e.path(), fs::relative(e.path(), set.dirs[i]), dir);
            }
        }
    }
    const std::string text = l.plugins.cmake(l.wishes, found);
    warn(l.plugins);
    writePluginNotices(set, dir);
    const fs::path file = dir / "plugins.cmake";
    writeFile(file, text);
    return file;
}

std::vector<fs::path> runtimeFiles(const PluginSet& set) {
    std::vector<fs::path> files;
    for (size_t i = 0; i < set.names.size(); ++i)
        for (const auto& f : requiredFiles(set, i, "runtime")) files.push_back(f);
    return files;
}

std::map<std::string, std::string> androidPlaceholders(const PluginSet& set) {
    Loaded& l = loaded(set);
    const auto made = l.plugins.android(l.wishes);
    warn(l.plugins);
    return {{"@PLUGIN_DEPENDENCIES@", made.at(0)}, {"@PLUGIN_REPOSITORIES@", made.at(1)}, {"@PLUGIN_MANIFEST_ROOT@", made.at(2)},
            {"@PLUGIN_MANIFEST_APPLICATION@", made.at(3)}, {"@PLUGIN_MANIFEST_ACTIVITY@", made.at(4)}};
}

void copyAndroidJava(const PluginSet& set, const fs::path& javaRoot) {
    for (size_t i = 0; i < set.names.size(); ++i) {
        const std::string src = loaded(set).plugins.files(int(i), "java").at(0);
        if (src.empty() || !fs::exists(set.dirs[i] / src)) continue;
        // per file: MinGW's recursive fs::copy fails into an existing folder
        const fs::path from = set.dirs[i] / src;
        fs::create_directories(javaRoot);
        for (auto it = fs::recursive_directory_iterator(from); it != fs::recursive_directory_iterator(); ++it) {
            const fs::path to = javaRoot / fs::relative(it->path(), from);
            if (it->is_directory()) fs::create_directories(to);
            else nemi::pack::copyFileReplaceOrThrow(it->path(), to);
        }
    }
}

std::string podfile(const PluginSet& set, const std::string& iosVersion) {
    Loaded& l = loaded(set);
    const std::string out = l.plugins.podfile(iosVersion);
    warn(l.plugins);
    return out;
}

void installWebPlugins(const PluginSet& set, const fs::path& outDir) {
    Loaded& l = loaded(set);
    std::vector<std::string> files;
    std::vector<int> counts;
    for (size_t i = 0; i < set.names.size(); ++i) {
        const size_t before = files.size();
        for (const auto& pattern : l.plugins.files(int(i), "js"))
            for (const fs::path& f : globFiles(set.dirs[i], pattern)) files.push_back(copied(set, i, f, f.filename(), outDir).generic_string());
        counts.push_back(int(files.size() - before));
    }
    const std::string tags = l.plugins.webTags(files, counts);
    warn(l.plugins);
    const fs::path html = outDir / "index.html";
    if (const auto page = fledge::pageWithTags(readFile(html), tags)) writeFile(html, *page);
    else if (!tags.empty()) std::cerr << "    [plugins] index.html has no aiverse-plugin-scripts marker: web plugins not inserted\n";
}

} // namespace nemi::build
