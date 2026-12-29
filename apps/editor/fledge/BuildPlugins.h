#pragma once
// Native plugins in a build of a game, for tools/nemibuild: what their plugin.json and game.json ask of CMake, Gradle, CocoaPods,
// Info.plist and the web page. Written in Fledge (build_plugins.fdg); finding and copying files is up to the caller. JSON texts have
// no comments. What is wrong throws std::runtime_error.
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct PluginWishes {
    bool voice = false, camera = false, mocks = false;
    std::string voiceReason, cameraReason;
    std::vector<std::string> names;
};
// `only`: names with commas between them instead of those of game.json.
PluginWishes pluginWishes(const std::string& game, const std::string& only);
bool pluginHasPart(const std::string& manifest, const std::string& platform);
bool fitsPattern(std::string_view name, std::string_view pattern); // with any number of *

class BuildPlugins {
public:
    explicit BuildPlugins(std::string platform) : platform_(std::move(platform)) {}
    // `settings`: those of game.json for the platform.
    void add(const std::string& name, const std::string& manifest, const std::string& settings);
    // The functions below put their warnings here.
    std::vector<std::string> warnings;

    // sources, js (patterns), includeDirs, libraries, runtime, java
    std::vector<std::string> files(int plugin, const std::string& what);
    struct Notices {
        std::vector<std::string> own, game; // from the folders of the plugin and of the game
    };
    Notices notices(int plugin);
    struct Found {
        std::vector<std::string> sources, includes, libraries, runtime;
    };
    std::string cmake(const PluginWishes& wishes, const Found& found);
    std::vector<std::string> android(const PluginWishes& wishes); // dependencies, repositories, root, application, activity
    std::string podfile(const std::string& version);
    // `files`: the copied ones of all plugins, `counts`: how many of them each has.
    std::string webTags(const std::vector<std::string>& files, const std::vector<int>& counts);

private:
    std::string platform_;
    std::vector<std::string> plugins_, env_;
    std::map<std::string, bool> asked_;
    template <class Call> std::vector<std::string> told(Call call, int only = -1); // -1: all plugins
};

// The page with the tags after its marker; nothing if it has none.
std::optional<std::string> pageWithTags(std::string_view page, std::string_view tags);

} // namespace nemi::fledge
