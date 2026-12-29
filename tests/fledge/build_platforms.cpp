// The build of a game for each platform (tools/nemibuild/fledge/Platforms.h) with tools that only write down what they were asked for.
#include "tools/nemibuild/fledge/Platforms.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <mutex>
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
    std::mutex many;
    std::function<int(const std::string&)> tool = [](const std::string&) { return 0; };

    explicit Build(const std::string& host) {
        std::error_code ec;
        fs::remove_all(root, ec);
        const fs::path out = root / "Builds";
        for (const char* target : {"windows", "linux", "android"}) put(out / target / "THIRD_PARTY_NOTICES.txt", "notices");
        put(root / "engine/platform/android/template/app/build.gradle", "id '@APP_ID@' args @ENGINE_MODULE_ARGS@ abi @ABI_FILTERS@@PLUGIN_MANIFEST_ROOT@@AR_GRADLE@");
        for (const char* f : {"engine/x.cpp", "third_party/x", "platform/x", "libraries/x", "apps/client/x", "tools/ecs/check_ecs.py", "CMakeLists.txt", "LICENSE",
                              "tools/metal/x", "engine/assets/materials/m", "engine/assets/fx/physis/p", "engine/assets/fonts/f"})
            put(root / "engine" / f);
        put(root / "engine/platform/web/protect-activate.js", "start(/*NEMI_PROTECT_CONFIG*/null);");
        put(root / "game/game.json", "{}");
        put(root / "pack/content.rpak");
        put(out / ".temp/project-notices.txt");
        work.machine = {host, utf8(root / "home"), {{"PATH", utf8(root / "bin")}, {"ANDROID_HOME", ""}, {"ANDROID_SDK_ROOT", ""}, {"LOCALAPPDATA", ""}},
                        false, false, {}};
        for (const char* name : {"team", "jobs given", "generate only", "portable paths", "precompile metal", "ar", "ar probe", "install", "markup",
                                 "markup release", "bridge ca", "bridge home", "small", "bridge origin", "bridge build", "bridge project",
                                 "protected", "strip", "key source", "key server", "numeric mode", "plugins", "shader warmup"})
            work.facts[name] = "";
        for (const auto& [name, value] : std::map<std::string, std::string>{{"name", "My Game"}, {"id", "com.a.b"}, {"version", "1.2"}, {"build", "7"},
                 {"orientation", "any"}, {"exe", "My_Game"}, {"config", "Release"}, {"jobs", "16"}, {"memory", "32.0"}, {"pack", "1"},
                 {"engine", utf8(root / "engine")}, {"project", utf8(root / "game")}, {"out", utf8(out)}, {"temp", utf8(out / ".temp")}})
            work.facts[name] = value;
        work.say = [this](const std::string& s) { said += s + "\n"; };
        work.run = [this](const std::string& s) { ran += s + "\n"; return tool(s); };
        work.ask = [this](const std::string& what, const std::string& a, const std::string& b) -> std::string {
            { std::lock_guard lock(many); asked += what + " " + a + " " + b + "\n"; } // pictures are asked for from several threads
            if (what == "remove") fs::remove_all(path(a));
            if (what == "pack folder") return utf8(root / "pack");
            if (what == "audio profile") return "off";
            if (what == "content pack") return utf8(root / "pack/content.rpak");
            if (what == "content") return utf8(root / "game");
            if (what == "pack digest") return "0xd";
            if (what == "key bytes") return "0x1,0x2\n0x3\n0x4\n0x5\n0x6\n0x7\n00000000000000ff";
            if (what == "key grant") return "0123456789abcdef\n77\n88";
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
        check(b.run("linux").empty() && fs::exists(b.out("linux/My_Game/My_Game")) && has(read(b.out("linux/size-report.txt")), "linux: My_Game — "), "Linux");
        b.tool = [](const std::string&) { return 1; };
        check(b.run("linux") == "команда завершилась с ошибкой" && count(b.ran, "\n") == 3, "a command that fails");
        check(b.run("psp") == "неизвестная платформа: psp", "an unknown platform");
        b.ran.clear();
        check(b.run("macos").empty() && b.run("ios").empty() && b.ran.empty(), "only on a Mac");
    }
    {   // Without the SDK the Gradle project is the result; it has all sources that it is built from.
        Build b("linux");
        put(b.root / "game/game.json", R"({"modules":{"fx":false},"packaging":{"targets":{"android":{"abis":["arm64-v8a"]}}}})");
        put(b.root / "game/native/CMakeLists.txt");
        const std::string wrong = b.run("android");
        check(wrong.empty() && b.ran.empty(), "Android without an SDK");
        const fs::path app = b.out("android/My_Game");
        const std::string text = read(app / "app/build.gradle");
        check(has(text, "id 'com.a.b' args , '-DNEMI_NUMERIC_MODE=float', '-D") && has(text, "'-DNEMI_ENABLE_PHYSICS=OFF', '-DNEMI_MARKUP_RELEASE=OFF', '-DNEMI_BRIDGE_ORIGIN=', '-DNEMI_BRIDGE_BUILD=', '-DNEMI_BRIDGE_PROJECT=', '-DNEMI_RELEASE_SIZE=OFF', '-DCMAKE_JOB_POOLS=compile=6;link=1'") &&
              has(text, "abi 'arm64-v8a'") && !has(text, "@"), "the template is filled");
        check(fs::exists(app / "app/src/main/assets/content/content.rpak") && !fs::exists(b.out(".temp/build/android/My_Game")), "it moved out");
        size_t found = 0;
        for (std::error_code ec; const auto& e : fs::recursive_directory_iterator(app, ec))
            if (e.path().filename() == "check_ecs.py" || e.path().filename() == "project-notices.txt" ||
                (e.path().filename() == "x" && e.path().parent_path().filename() == "metal") || e.path().parent_path().filename() == "native") ++found;
        check(found == 4, "sources, tools and the code of the game");
        put(b.root / "game/game.json", R"({"module":"voxel"})");
        check(has(b.run("android"), "нет games/voxel-sandbox"), "a voxel project needs the voxel game");
    }
    {   // Content without a pack: what the project makes itself stays out, the engine gives what the game uses.
        Build b("linux");
        b.tool = [&](const std::string& line) { if (has(line, "--build")) put(b.out(".temp/build/linux/My_Game")); return 0; };
        b.work.facts["pack"] = "";
        for (const char* f : {"a.txt", "sub/b.nemi", "My.nemi", "logs/l", ".nemi/x", "webgpu/shaders.wgslpack"}) put(b.root / "game" / f);
        check(b.run("linux").empty(), "without a pack");
        const fs::path c = b.out("linux/My_Game/content");
        check(fs::exists(c / "a.txt") && fs::exists(c / "game.json") && fs::exists(c / "sub/b.nemi") && fs::exists(c / "engine/fonts/f"), "the files are there");
        check(!fs::exists(c / "My.nemi") && !fs::exists(c / "logs") && !fs::exists(c / ".nemi") && !fs::exists(c / "webgpu/shaders.wgslpack") &&
              !fs::exists(c / "engine/materials") && !fs::exists(c / "engine/fx/physis"), "and nothing else");
        check(has(b.ran, " -DNEMI_CONTENT_PACK= -DNEMI_PROTECT_CONTENT=") && has(b.ran, " -DNEMI_PROTECT_STRIP=OFF -DNEMI_PROTECTED_KEY= -DNEMI_PROTECT_SERVER_URL="),
              "options of a build before are cleared");
    }
    {   // A protected build.
        Build b("linux");
        b.tool = [&](const std::string& line) { if (has(line, "--build")) put(b.out(".temp/build/linux/My_Game")); return 0; };
        for (const char* on : {"protected", "strip"}) b.work.facts[on] = "1";
        b.work.facts["key source"] = "server";
        check(b.run("linux").empty() && has(b.ran, " -DNEMI_PROTECT_CONTENT=0xd") &&
              has(b.ran, " -DNEMI_PROTECT_STRIP=ON -DNEMI_PROTECTED_KEY=0x1,0x2 -DNEMI_PROTECT_SERVER_URL=0x3 -DNEMI_PROTECT_BUILD_ID=0x4"
                         " -DNEMI_PROTECT_KCV=0x5 -DNEMI_PROTECT_CACHE=1 -DNEMI_PROTECT_SHARE=0x6 -DNEMI_PROTECT_PERM=0x7 -DNEMI_PROTECT_ANTIDEBUG=0"
                         " -DNEMI_PROTECT_OBF_SEED=0x00000000000000ff"), "with a server of keys");
        put(b.root / "game/game.json", R"({"protection":{"antiDebug":true,"obfuscateCode":false,"offlineAfterActivation":false}})");
        b.ran.clear();
        check(b.run("linux").empty() && has(b.ran, " -DNEMI_PROTECT_CACHE=0 ") && has(b.ran, "ANTIDEBUG=1 -DNEMI_PROTECT_OBF_SEED= "), "what the game asks for");
        b.work.facts["key source"] = "local";
        b.ran.clear();
        check(b.run("linux").empty() && has(b.ran, " -DNEMI_PROTECT_CACHE= "), "the key inside of the game");
    }
    {   // iOS: the content has to be inside of the .app.
        Build b("macos");
        b.tool = [&](const std::string& line) { if (has(line, "xcodebuild")) put(b.out("ios/xcode/Release-iphonesimulator/My_Game.app/x")); return 0; };
        check(b.run("ios") == "в .app для симулятора нет content/content.rpak (Release-iphonesimulator)", "content beside the .app");
        put(b.out("ios/xcode/Release-iphonesimulator/My_Game.app/content/content.rpak"));
        check(b.run("ios").empty(), "content inside of it");
    }
    {   // The parts of a split pack go next to the game, and Studio reads how large all is.
        Build b("linux");
        b.tool = [&](const std::string& line) { if (has(line, "--build")) put(b.out(".temp/build/linux/My_Game")); return 0; };
        put(b.root / "pack/chunks/a.rpak", "12345");
        put(b.root / "pack/size-report.txt", "all of it\n");
        put(b.root / "pack/size-report.json", R"({"pack":{"a":1},"atlas":{},"split":{"parts":1}})");
        put(b.root / "game/scripts/view/x.fdg");
        check(b.run("linux").empty() && read(b.out("linux/chunks/a.rpak")) == "12345", "the parts of a pack");
        check(has(b.ran, "scripts.py") && has(b.ran, "-DNEMI_SCRIPTS_DIR='" + utf8(b.out(".temp/scripts"))), "scripts of the game");
        const std::string json = read(b.out("linux/size-report.json"));
        check(has(json, "\"artifactBytes\": ") && has(json, "\"split\"") && has(read(b.out("linux/size-report.txt")), "контент (content.rpak):\nall of it"),
              "the report");
    }
    {   // The command.
        Build b("linux");
        std::map<std::string, std::string> set;
        std::string game = R"({"name":"My Game!","id":"com.a.b","build":3})";
        const auto ask = b.work.ask;
        b.work.ask = [&](const std::string& what, const std::string& a, const std::string& to) -> std::string {
            if (what == "set") return set[a] = to, "";
            if (what == "real path") return fs::exists(path(a)) ? a : "";
            if (what == "full path") return a;
            if (what == "game") return game;
            if (what == "numeric mode") return "deterministic lockstep";
            if (what == "pack atlas key") return "off\x1f" "0";
            if (what == "stage audio") return "0\x1f";
            if (what == "pack models" || what == "pack file rules") return "0";
            if (what == "pack write") return "h\x1fpacked\x1f\x1f" "1\x1f" "1\x1f" "0"; // hash, report, for others, bytes of base and all, parts
            if (what == "pack document") return "{}";
            return ask(what, a, to);
        };
        const std::string engine = b.work.facts["engine"];
        const auto run = [&](std::vector<std::string> args) -> std::string {
            b.work.facts = {{"engine", engine}, {"jobs", "8"}, {"memory", "0"}};
            b.said.clear();
            set.clear();
            try { return std::to_string(buildCommand(b.work, args)); }
            catch (const std::runtime_error& e) { return e.what(); }
        };
        put(b.root / "engine/engine/core/Fixed.h");
        put(b.root / "game/game.json", "{}");
        put(b.root / "game/My.nemi");
        const std::string dir = utf8(b.root / "game");
        const auto with = [&](std::vector<std::string> more) {
            more.insert(more.begin(), {"--project", utf8(b.root / "game/My.nemi"), "--target", "linux"});
            return run(more);
        };
        const auto of_host = b.work.ask;
        b.work.ask = [&](const std::string& what, const std::string& a, const std::string& to) {
            return what == "versions" ? std::string("6.0.0\n6.0\n5") : of_host(what, a, to);
        };
        check(run({"--version"}) == "0" && b.said == "Nemi 6.0.0 (API 6.0, project format 5)\n", "the version");
        check(run({"--version", "--json"}) == "0" && b.said == "{\"engine\": \"6.0.0\", \"apiVersion\": \"6.0\", \"projectFormat\": 5}\n", "for programs");
        check(run({}) == "2" && has(b.said, "usage: nemibuild") && run({"--zz"}) == "2" && run({"--jobs"}) == "2" && run({"--help"}) == "0", "how to use it");
        check(run({"--project", "/none", "--target", "web"}) == "папка проекта не найдена", "no such game");
        check(with({"--numeric-mode", "x"}) == "--numeric-mode must be deterministic or float", "a word that does not exist");
        check(has(with({"--numeric-mode", "float"}), "lockstep"), "a game that has to be the same everywhere");
        check(with({}) == "3" && has(b.said, "NEMI_MISSING_TOOLCHAIN linux: cxx,cmake"), "tools are missing");
        check(set["project"] == dir && set["exe"] == "My_Game_" && set["build"] == "3" && set["config"] == "Release" &&
              set["numeric mode"] == "deterministic", "what C++ hears");
        check(with({"--estimate", "--out", dir + "/Builds/.temp/estimate"}) == "0" && read(b.root / "game/Builds/.temp/estimate/linux/size-report.json") == "{}\n" && has(b.said, "packed") &&
              path(set["temp"]) == b.root / "game/Builds/.temp/estimate/work", "an estimate");
        check(has(with({"--protect", "--config", "Debug"}), "--protect") && has(with({"--protect", "--no-pack"}), "--no-pack") &&
              has(with({"--protect", "--markup-release"}), "MARKUP"), "what protection does not go with");
        const std::string sha(40, 'a'), hash(64, 'b');
        const auto bridge = [&](const std::string& origin) {
            return with({"--config", "Debug", "--estimate", "--bridge-origin", origin, "--bridge-build", sha, "--bridge-project", hash});
        };
        check(bridge("https://a.b:5") == "0" && has(bridge("http://a.b"), "HTTPS origin") && has(bridge("https://a b"), "HTTPS origin"), "the Agent Bridge");
        game = R"({"id":"a-b"})";
        check(has(with({}), "id в game.json"), "an id that Android does not take");
    }
    fs::remove_all(fs::temp_directory_path() / "nemi_build_platforms");
    if (!failed) std::puts("PASS builds of a game for each platform");
    return failed != 0;
}
