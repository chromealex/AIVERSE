// The build of a game for each platform (tools/nemibuild/fledge/Platforms.h) with tools that only write down what they were asked for.
#include "tools/nemibuild/fledge/Platforms.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
using namespace nemi::fledge;
namespace fs = std::filesystem;

static int failed = 0;
static void check(bool ok, const char* what) {
    if (!ok) std::printf("FAIL %s\n", what), ++failed;
}
static void put(const fs::path& p, const std::string& text = "x") {
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << text;
}
static std::string read(const fs::path& p) {
    std::ifstream in(p, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}
static fs::path path(const std::string& s) { return std::u8string(s.begin(), s.end()); }
static std::string utf8(const fs::path& p) {
    const auto s = p.u8string();
    return {s.begin(), s.end()};
}

struct Build {
    fs::path root = fs::temp_directory_path() / "nemi_build_platforms";
    PlatformWork work;
    std::string said, ran, asked; // lines
    std::function<int(const std::string&)> tool = [](const std::string&) { return 0; };

    explicit Build(const std::string& host) {
        std::error_code ec;
        fs::remove_all(root, ec);
        const fs::path out = root / "Builds";
        for (const char* target : {"windows", "linux", "android"}) put(out / target / "THIRD_PARTY_NOTICES.txt", "notices");
        put(root / "engine/platform/android/template/app/build.gradle", "id '@APP_ID@' args @ENGINE_MODULE_ARGS@ abi @ABI_FILTERS@ @PLUGIN_X@ @AR_GRADLE@");
        work.machine = {host, utf8(root / "home"), {{"PATH", utf8(root / "bin")}, {"ANDROID_HOME", ""}, {"ANDROID_SDK_ROOT", ""}, {"LOCALAPPDATA", ""}},
                        false, false, {}};
        for (const char* name : {"team", "jobs given", "generate only", "portable paths", "precompile metal", "ar", "ar probe", "install", "markup",
                                 "markup release", "bridge ca", "bridge home", "small"})
            work.facts[name] = "";
        for (const auto& [name, value] : std::map<std::string, std::string>{{"name", "My Game"}, {"id", "com.a.b"}, {"version", "1.2"}, {"build", "7"},
                 {"orientation", "any"}, {"exe", "My_Game"}, {"config", "Release"}, {"jobs", "16"}, {"memory", "32.0"}, {"pack", "1"},
                 {"engine", utf8(root / "engine")}, {"out", utf8(out)}, {"temp", utf8(out / ".temp")}})
            work.facts[name] = value;
        work.say = [this](const std::string& s) { said += s + "\n"; };
        work.run = [this](const std::string& s) { ran += s + "\n"; return tool(s); };
        work.ask = [this](const std::string& what, const std::string& a, const std::string& b) -> std::string {
            asked += what + " " + a + " " + b + "\n";
            if (what == "remove") fs::remove_all(path(a));
            if (what == "place") put(path(a) / "content.rpak");
            if (what == "plugin texts") return std::string("@PLUGIN_X@\0plugin\0", 18);
            if (what == "export options") return " -DA=1  -DB=2";
            if (what == "abis") return "'arm64-v8a'";
            if (what == "podfile") return "";
            return {};
        };
    }
    // What went wrong, or an empty text.
    std::string run(const std::string& target) {
        try { buildPlatform(work, target); return {}; }
        catch (const std::runtime_error& e) { return e.what(); }
    }
    fs::path out(const char* p) const { return root / "Builds" / p; }
};
static size_t count(const std::string& in, const std::string& what) {
    size_t n = 0;
    for (size_t at = in.find(what); at != std::string::npos; at = in.find(what, at + 1)) ++n;
    return n;
}
static bool has(const std::string& in, const std::string& what) { return in.find(what) != std::string::npos; }

int main() {
    {   // Only what the game runs with, not the folder of the build with every library of the engine; compilers in parallel, but not too many.
        Build b("windows");
        b.tool = [&](const std::string& line) {
            for (const char* f : {"My_Game.exe", "nemi_fdg.dll", "engine.lib", "Old.exe"})
                if (has(line, "--build")) put(b.out(".temp/build/windows/Release") / f);
            return 0;
        };
        check(b.run("windows").empty(), "Windows here");
        const auto game = b.out("windows/My_Game");
        check(fs::exists(game / "My_Game.exe") && fs::exists(game / "nemi_fdg.dll") && fs::exists(game / "content/content.rpak") &&
              read(game / "THIRD_PARTY_NOTICES.txt") == "notices", "the game is whole");
        check(!fs::exists(game / "engine.lib") && !fs::exists(game / "Old.exe"), "and nothing else");
        check(has(b.asked, "plugin runtime windows"), "what plugins load");
        check(has(b.ran, "CMAKE_VS_GLOBALS=UseMultiToolTask=true;EnforceProcessCountAcrossBuilds=true") && has(b.ran, " -j 16 -- /p:CL_MPCount=16"),
              "Visual Studio in parallel");
        b.work.facts["memory"] = "8.0";
        b.ran.clear();
        check(b.run("windows").empty() && has(b.ran, "/p:CL_MPCount=4"), "2 GB for each cl.exe");
    }
    {   // No compiler for Windows: sources with a build.bat that does the same there.
        Build b("linux");
        check(b.run("windows").empty() && b.ran.empty(), "sources for Windows");
        const std::string bat = read(b.out("windows/My_Game-src/build.bat"));
        check(count(bat, "\r\n") == count(bat, "\n") && has(bat, "UseMultiToolTask=true;EnforceProcessCountAcrossBuilds=true") &&
              has(bat, "set MSBUILDDISABLENODEREUSE=1") && has(bat, "_MSPDBSRV_=-shutdowntime 30") && has(bat, "/p:CL_MPCount=%CL_JOBS%") &&
              has(bat, "-j %NUMBER_OF_PROCESSORS%"), "build.bat");
    }
    {   // Linux; a command that fails ends the build.
        Build b("linux");
        b.tool = [&](const std::string& line) { if (has(line, "--build")) put(b.out(".temp/build/linux/My_Game")); return 0; };
        check(b.run("linux").empty() && fs::exists(b.out("linux/My_Game/My_Game")) && has(b.asked, "report linux"), "Linux");
        b.tool = [](const std::string&) { return 1; };
        check(b.run("linux") == "команда завершилась с ошибкой" && count(b.ran, "\n") == 3, "a command that fails");
        check(b.run("psp") == "неизвестная платформа: psp", "an unknown platform");
        b.ran.clear();
        check(b.run("macos").empty() && b.run("ios").empty() && b.ran.empty(), "only on a Mac");
    }
    {   // Without the SDK the Gradle project is the result.
        Build b("linux");
        check(b.run("android").empty() && b.ran.empty(), "Android without an SDK");
        const std::string text = read(b.out("android/My_Game/app/build.gradle"));
        check(has(text, "id 'com.a.b' args , '-DA=1', '-DB=2', '-DCMAKE_JOB_POOLS=compile=6;link=1'") && has(text, "abi 'arm64-v8a' plugin ") &&
              !has(text, "@"), "the template is filled");
        check(fs::exists(b.out("android/My_Game/app/src/main/assets/content/content.rpak")) && !fs::exists(b.out(".temp/build/android/My_Game")), "it moved out");
    }
    {   // iOS: the content has to be inside of the .app.
        Build b("macos");
        b.tool = [&](const std::string& line) { if (has(line, "xcodebuild")) put(b.out("ios/xcode/Release-iphonesimulator/My_Game.app/x")); return 0; };
        check(b.run("ios") == "в .app для симулятора нет content/content.rpak (Release-iphonesimulator)", "content beside the .app");
        put(b.out("ios/xcode/Release-iphonesimulator/My_Game.app/content/content.rpak"));
        check(b.run("ios").empty(), "content inside of it");
    }
    fs::remove_all(fs::temp_directory_path() / "nemi_build_platforms");
    if (!failed) std::puts("PASS builds of a game for each platform");
    return failed != 0;
}
