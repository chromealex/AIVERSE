// Native plugins in a build (apps/editor/fledge/BuildPlugins.h). tests/tests_editor.cpp has the same with files.
#include "apps/editor/fledge/BuildPlugins.h"
#include <cstdio>
#include <stdexcept>
using namespace nemi::fledge;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}
static bool has(const std::string& text, const char* part) { return text.find(part) != std::string::npos; }

int main() {
    const PluginWishes w = pluginWishes(R"({"voice":true,"camera":{"pitch":40},"plugins":{"ads":{},"mock-store":{},"b":{}}})", "");
    check(w.voice && !w.camera && w.mocks && w.names == std::vector<std::string>{"ads", "b"} && !w.voiceReason.empty(), "game.json");
    check(pluginWishes("{}", "x,,y").names == std::vector<std::string>{"x", "y"}, "names from the command line");
    check(pluginHasPart(R"({"cpp":{}})", "web") && !pluginHasPart(R"({"ios":{}})", "web"), "platforms");
    check(fitsPattern("Ads.mm", "*.m*") && !fitsPattern("Ads.h", "*.m*"), "patterns");

    const std::string manifest = R"({"ios":{"plist":["<key>Id</key><string>${id}</string>","<key>Id</key><true/>"],"skAdNetworks":["AB.skadnetwork"],
        "pods":["pod 'Ads', '${version}'"],"classes":{"ads":"Ads"}},"android":{"dependencies":["a:b:${version}"]},"web":{"scripts":["/sdk.js"]},
        "defaults":{"version":"1.2"}})";
    BuildPlugins ios("ios");
    ios.add("ads", manifest, R"({"id":"a&b","notices":["ads.txt"]})");
    const std::string cmake = ios.cmake(w, {{"plugins/ads/a.mm"}, {}, {}, {}});
    check(has(cmake, "\"${CMAKE_CURRENT_LIST_DIR}/plugins/ads/a.mm\"") && has(cmake, "<string>a&amp;b</string>") && !has(cmake, "<true/>") &&
              has(cmake, "ab.skadnetwork") && has(cmake, "NSMicrophoneUsageDescription") && has(cmake, "NEMI_MOCK_PLUGINS ON"), "CMake");
    check(ios.warnings.size() == 1, "a key of Info.plist that is there twice");
    check(has(ios.podfile("15.0"), "  pod 'Ads', '1.2'\n") && ios.notices(0).game == std::vector<std::string>{"ads.txt"}, "CocoaPods");

    BuildPlugins android("android");
    android.add("ads", manifest, "{}");
    check(android.android(w).at(0) == "    implementation 'a:b:1.2'\n" && has(android.android(w).at(2), "RECORD_AUDIO"), "Gradle");
    try {
        android.notices(0);
        check(false, "an SDK without notices");
    } catch (const std::runtime_error&) {}

    BuildPlugins web("web");
    web.add("ads", manifest, "{}");
    const auto page = pageWithTags("<meta name=\"aiverse-plugin-scripts\"><b>", web.webTags({"plugins/ads/ads.js"}, {1}));
    check(page && has(*page, "scripts\"><script src=\"/sdk.js\"></script><script src=\"plugins/ads/ads.js\"></script><script>"), "the page");
    check(!pageWithTags("<b>", "x"), "a page without the marker");
    std::printf("build plugins: %d failed\n", failed);
    return failed != 0;
}
