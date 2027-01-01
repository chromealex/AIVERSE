// Native plugins in a build (tools/nemibuild/fledge/plugin_files.fdg), with files. Tests of the texts are in build_plugins.fdg.
#include "tools/nemibuild/fledge/PluginFiles.h"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
namespace fs = std::filesystem;
using namespace nemi::fledge;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}
static bool has(const std::string& text, const char* part) { return text.find(part) != std::string::npos; }
static void write(const fs::path& p, const std::string& s) {
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << s;
}
static std::string read(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    std::stringstream s;
    s << f.rdbuf();
    return s.str();
}

int main() {
    const fs::path root = fs::temp_directory_path() / "nemi_build_plugins", engine = root / "engine", game = root / "game", out = root / "out";
    fs::remove_all(root);
    write(engine / "plugins/ads/plugin.json", R"({"ios":{"sources":["ios/*.mm"],"plist":["<key>Id</key><string>${id}</string>","<key>Id</key><true/>"],
        "skAdNetworks":["AB.skadnetwork"],"pods":["pod 'Ads', '${version}'"],"classes":{"ads":"Ads"}},
        "android":{"dependencies":["a:b:${version}"]},"linux":{"libraries":["${NEMI_NO_SUCH_SDK}/a.so"]},"defaults":{"version":"1.2"},"sdkHint":"see docs"})");
    write(engine / "plugins/ads/ios/a.mm", "1");
    write(engine / "plugins/ads/ios/a.h", "2");
    write(engine / "plugins/ads/ios/a.txt", "3");
    write(engine / "plugins/own/plugin.json", R"({"cpp":{"sources":["old.cpp"]}})");
    write(engine / "plugins/own/old.cpp", "");
    write(game / "plugins/own/plugin.json", R"({"cpp":{"sources":["new.cpp"]}} // our own)");
    write(game / "plugins/own/new.cpp", "");
    write(game / "plugins/bad/plugin.json", "{");
    write(game / "ads.txt", "license of ads\n");

    const PluginBuild ios = preparePlugins(engine, game, R"(/* a game */{"voice":true,"camera":{"pitch":40},"plugins":{"ads":{"id":{"ios":"a&b","default":"no"},
        "notices":["ads.txt"]},"mock-store":{},"own":{},"bad":{},"none":{}}})", "ios", "", out);
    const std::string cmake = read(out / "plugins.cmake");
    check(ios.voice && !ios.camera && ios.names == std::vector<std::string>{"ads", "own"}, "game.json");
    check(ios.notes.size() == 4 && has(ios.notes[1], "own (") && has(ios.notes[2], "bad: plugin.json: ") && has(ios.notes[3], "none: plugin.json not found"), "what was taken");
    check(has(cmake, "\"${CMAKE_CURRENT_LIST_DIR}/plugins/ads/ios/a.mm\"") && has(cmake, "<string>a&amp;b</string>") && !has(cmake, "<true/>") &&
              has(cmake, "ab.skadnetwork") && has(cmake, "NSMicrophoneUsageDescription") && has(cmake, "NEMI_MOCK_PLUGINS ON"), "CMake");
    check(has(cmake, "plugins/own/new.cpp") && !has(cmake, "old.cpp"), "a plugin of the game goes before one of the engine");
    check(read(out / "plugins/ads/ios/a.h") == "2" && !fs::exists(out / "plugins/ads/ios/a.txt"), "headers go beside the sources");
    check(!ios.warnings.empty() && has(ios.podfile, "  pod 'Ads', '1.2'\n"), "a key of Info.plist that is there twice, CocoaPods");
    check(has(read(out / "plugin-notices.txt"), "=== ads (ios) / ads.txt ===\nlicense of ads\n"), "notices");

    const std::string named = R"({"voice":true,"plugins":{"ads":{"notices":["ads.txt"]}}})";
    const PluginBuild android = preparePlugins(engine, game, named, "android", "", out);
    check(android.android.at("@PLUGIN_DEPENDENCIES@") == "    implementation 'a:b:1.2'\n" && has(android.android.at("@PLUGIN_MANIFEST_ROOT@"), "RECORD_AUDIO"), "Gradle");
    const auto fails = [&](const char* json, const char* platform, const char* why) {
        try {
            preparePlugins(engine, game, json, platform, "", out);
            return false;
        } catch (const std::runtime_error& e) { return has(e.what(), why); }
    };
    check(fails(R"({"plugins":{"ads":{}}})", "android", "notices"), "an SDK without notices");
    check(fails(named.c_str(), "linux", "see docs"), "an SDK that is not installed");
    const PluginBuild none = preparePlugins(engine, game, "{}", "web", "", out);
    check(none.names.empty() && !has(read(out / "plugins.cmake"), "ads") && has(read(out / "plugin-notices.txt"), "No additional"), "no plugins");
    fs::remove_all(root);
    std::printf("build plugins: %d failed\n", failed);
    return failed != 0;
}
