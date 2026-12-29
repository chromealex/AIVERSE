// nemibuild — packages a game (content folder with game.json) for every platform.
//
//   nemibuild --project <project dir or .nemi> --target <macos|ios|android|web|windows|linux|all>
//            [--engine <engine dir>] [--out <dir>] [--config Debug|Release]
//            [--generate-only] [--team <Apple team id>] [--jobs N] [--portable-paths] [--numeric-mode M]
//            [--no-pack] [--pack-level N] [--no-atlas] [--audio auto|off|desktop|mobile|web]
//            [--split | --no-split] [--chunk-size 8MB] [--base-size 40MB] [--total-size 1GB] [--fill-base]
//
// Split builds (game.json "packaging", see splitConfig): the app ships only the base pack with
// what the game needs to start; the rest goes to <out>/<target>/chunks/ for upload, downloaded
// at runtime from packaging.sources (engine/pack/Chunks.h).
//
// Content (game folder + engine/assets) ships as one compressed resource pack
// content/content.rpak; --no-pack ships the loose folder instead (debugging). Every build prints
// a size report and writes it to <out>/<target>/size-report.txt (+ size-report.json for the
// editor). Small 2D images are packed into texture atlases per platform profile (= target; page
// size limit from game.json "atlas", see docs/game-format.md); --no-atlas ships them as is.
// Sounds and music are re-encoded per target the same way (audio.json "build" profiles, see
// tools/audiopack): desktop targets use "desktop", ios/android "mobile", web "web"; --audio
// <profile> forces one, --audio off ships the files as they are.
//
// Outputs (default <project>/Builds/<target>):
//   macos    <Name>.app                     (universal arm64+x86_64, ad-hoc signed)
//   ios      Xcode project (self-contained export) + simulator build check
//   android  Gradle project (self-contained export) + APK when the Android SDK is found
//   web      index.html / .js / .wasm / .data
//   windows  <Name>.exe + content (MSVC on Windows; MinGW cross-compiler elsewhere),
//            otherwise a source package with build.bat
//   linux    <Name> + content
//
// Toolchains (tools/nemibuild/Toolchains.h): every build first checks what the target needs
// (cmake, emsdk, JDK, Android SDK, Xcode, ...), also outside PATH, and puts the found folders on
// PATH for its children. Missing tools fail the build with exit code 3 and a line
//   NEMI_MISSING_TOOLCHAIN <target>: <id>,<id>
// (the editor offers to install them); --install-missing installs them first.
//   nemibuild --check-toolchain <target> [--json]      what is there / missing
//   nemibuild --install-toolchain <target|id>          install into ~/.nemi/toolchains
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>   // SetFileAttributesW: hide Builds/.temp
#elif defined(__APPLE__)
#include <sys/sysctl.h>   // hw.memsize: Android compile job limit
#else
#include <unistd.h>       // sysconf: Android compile job limit
#endif
#include "engine/core/UserData.h"
#include "engine/data/JsonCompose.h"
#include "engine/net/lockstep/ProjectMultiplayer.h"
#include "Notices.h"
#include "engine/platform/EngineDir.h"
#include "engine/platform/GpuSettings.h"
#include "engine/core/ApiVersion.h"
#include "tools/migrate/ProjectMigrate.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <iostream>
#include <map>
#include <optional>
#include <regex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "engine/data/Json.h"
#include "engine/data/AssetLicenses.h"
#include "engine/pack/FileCopy.h"
#include "engine/pack/Pack.h"
#include "engine/pack/PackWriter.h"
#include "engine/pack/ProtectedKey.h"
#include "tools/nemibuild/Unpackers.h"
#include "tools/atlas/AtlasBuild.h"
#include "tools/audiopack/AudioPack.h"
#include "tools/nemibuild/Branding.h"
#include "ShellPath.h"
#include "tools/nemibuild/FileRules.h"
#include "tools/nemibuild/TextureCompress.h"
#include "tools/nemibuild/Plugins.h"
#include "tools/nemibuild/fledge/BuildModules.h"
#include "tools/nemibuild/fledge/Platforms.h"
#include "tools/nemibuild/Toolchains.h"
#include "tools/nemibuild/ToolchainUtil.h"
#include "apps/editor/fledge/BuildFiles.h"
#include "apps/editor/fledge/BuildReport.h"
#include "apps/editor/fledge/BuildSettings.h"
#include "tools/models/ModelConvert.h"

#ifndef NEMI_SOURCE_DIR
#define NEMI_SOURCE_DIR "."
#endif

namespace fs = std::filesystem;
using nemi::Json;

namespace {

// ------------------------------------------------------------------ utils
#if defined(_WIN32)
constexpr const char* kHost = "windows";
#elif defined(__APPLE__)
constexpr const char* kHost = "macos";
#else
constexpr const char* kHost = "linux";
#endif

struct Options {
    fs::path project, engine, out;
    std::string target, config = "Release", team;
    std::string shaderWarmup; // --shader-warmup: overrides packaging.targets.web.shaderWarmup
    std::string bridgeOrigin,bridgeBuild,bridgeProject; // nonsecret opt-in Debug identity
    fs::path bridgeCa;      // --bridge-ca: local bridge CA (PEM) trusted by the Android Debug variant only
    bool markup = false;    // --markup: Debug + the bridge profile written by tools/agent_bridge/run_bridge.py
    // --markup-release or game.json "markup.release": MARKUP, LivePatch and the bridge client also in Release
    // (docs/markup.md "MARKUP in a Release build"). Never together with the protected build.
    bool markupRelease = false;
    // --ar or game.json "xr.ar": the phone's AR backend (iOS ARKit; Android ARCore needs ARCORE_SDK_DIR, see
    // docs/agents/xr.md); --ar-probe also logs AR tracking/planes/anchors to the device console (device check).
    bool ar = false, arProbe = false;
    fs::path bridgeHome;    // --bridge-home: the bridge home of run_bridge.py --home (else $NEMI_BRIDGE_HOME)
    bool generateOnly = false;
    bool estimate = false;    // --estimate: content packs and size-report.json only, no app build (editor Build window)
    bool checkEngineModules = false;
    bool pack = true;
    int packLevel = 0;        // 0 = by config: 9 for Release, 3 for Debug
    bool atlas = true;
    std::string profile;      // current target: selects the atlas page size
    Json gameJson;
    std::map<std::string, fs::path> packFiles; // atlas + audio + split settings key -> built pack (shared by targets with equal settings)
    std::string audio = "auto";                 // auto (by target) | off | audio profile name
    std::map<std::string, fs::path> staged;     // game folder with audio re-encoded, per audio profile
    // Split builds: command-line overrides of game.json "packaging" (-1 / empty = not given).
    int split = -1, fillBase = -1;
    std::string chunkSize, baseSize, totalSize;
    std::string plugins;      // --plugins a,b: native plugins instead of game.json "plugins" (tools/nemibuild/Plugins.h)
    unsigned jobs = std::max(2u, std::thread::hardware_concurrency());
    bool jobsGiven = false;        // --jobs on the command line: used as is, also for Android and the MSVC compiler cap
    bool installMissing = false;   // --install-missing: install what the target needs, then build
    bool install = false;          // --install (Android: adb install -r + start; iOS with --team: devicectl install + start); with --markup it also pairs (no code to type)
    bool precompileMetal = false;  // --precompile-metal: macOS ships offline .metallib + pipeline archive
    bool portablePaths = false;    // --portable-paths (or NEMI_PORTABLE_PATHS=ON): no build-machine paths in binaries
    std::string numericMode;       // --numeric-mode deterministic|float; empty: game.json simulation.numericMode, else float
    bool protect = false;          // --protect: protected build (game.json "protection" also turns it on)
    // Protected build key, generated once per invocation (lazy, see protectedKey()): the plaintext
    // key seals the resource pack; the scrambled form is compiled into the game binary.
    bool keyReady = false;
    nemi::pack::Key protectKey{};
    // Debug build of a project whose game.json turns protection on: built unprotected (protection is
    // Release-only), so development, MARKUP and LivePatch keep working.
    bool protectSkip = false;
    // Online ("server") key source: build secret compiled in (scrambled), build id and the grant nonce.
    nemi::pack::Key buildSecret{};
    nemi::pack::BuildId buildId{};
    nemi::pack::GrantNonce grantNonce{};
    // Stage 5: the build's own layout for the key compiled into the binary (random share + byte order).
    nemi::pack::KeyLayout keyLayout{};
    // Stage 6: per-build obfuscation seed (hidden literals / constants, code layout), < 2^63.
    uint64_t obfSeed = 0;
};

// Physical memory in GiB, 0 when unknown.
double physicalMemoryGiB() {
#if defined(_WIN32)
    MEMORYSTATUSEX m{};
    m.dwLength = sizeof(m);
    return GlobalMemoryStatusEx(&m) ? double(m.ullTotalPhys) / (1024.0 * 1024 * 1024) : 0.0;
#elif defined(__APPLE__)
    uint64_t bytes = 0;
    size_t len = sizeof(bytes);
    return sysctlbyname("hw.memsize", &bytes, &len, nullptr, 0) == 0 ? double(bytes) / (1024.0 * 1024 * 1024) : 0.0;
#else
    const long pages = sysconf(_SC_PHYS_PAGES), page = sysconf(_SC_PAGE_SIZE);
    return pages > 0 && page > 0 ? double(pages) * double(page) / (1024.0 * 1024 * 1024) : 0.0;
#endif
}

// game.json "module": "scene": the project has no game module. It ships the minimal scene client
// (apps/client/SceneMain.cpp, CMake NEMI_SCENE_CLIENT) and only its own files, no engine/assets.
bool sceneClient(const Options& o) { return o.gameJson.getStr("module", "") == "scene"; }

// What the project's files show that it needs of the engine: read once, for all targets.
nemi::fledge::ProjectUse& used(const Options& o) {
    static nemi::fledge::ProjectUse use = [&] {
        const auto folder = o.project.generic_u8string();
        return nemi::fledge::ProjectUse(std::string(folder.begin(), folder.end()), o.gameJson.dump(-1));
    }();
    use.target(o.profile);
    return use;
}

struct Game {
    std::string name = "Game", id = "com.example.game", version = "0.1.0", orientation = "landscape";
    int build = 1;
    std::string exe;   // file-system friendly name
    std::string icon;  // relative to project
};

void step(const std::string& s) { std::cout << "\n==> " << s << std::endl; }
void info(const std::string& s) { std::cout << "    " << s << std::endl; }
[[noreturn]] void die(const std::string& s) { std::cout << "ОШИБКА: " << s << std::endl; std::exit(1); }

using nemi::build::quote;
using nemi::build::removeTree;

int shell(const std::string& cmd) {
    std::cout.flush();
    int rc = std::system(nemi::build::tc::sysCmd(cmd).c_str());
#if !defined(_WIN32)
    if (rc != -1 && WIFEXITED(rc)) rc = WEXITSTATUS(rc);
#endif
    return rc;
}
int run(const std::string& cmd) {
    std::cout << "    $ " << cmd << std::endl;
    return shell(cmd);
}
void mustRun(const std::string& cmd) { if (run(cmd) != 0) die("команда завершилась с ошибкой"); }

// Intermediates (CMake build trees, packs, staged audio, Gradle project, xcodebuild data) live in the
// hidden <out>/.temp so <out> (the project's Builds/) holds only finished builds. Inside an output that is
// already hidden (the editor's estimate in Builds/.temp/estimate) they go straight under it.
fs::path tempDir(const Options& o) {
    const std::string leaf = o.out.filename().string();
    if (o.out.parent_path().filename() == ".temp" || (!leaf.empty() && leaf[0] == '.')) return o.out / "work";
    return o.out / ".temp";
}

std::string readText(const fs::path& p) { std::ifstream f(p, std::ios::binary); std::stringstream ss; ss << f.rdbuf(); return ss.str(); }
void writeText(const fs::path& p, const std::string& s) {
    fs::create_directories(p.parent_path());
    std::ofstream f(p, std::ios::binary);
    f << s;
    if (!f) die("не удалось записать " + p.string());
}
std::string replaceAll(std::string s, const std::string& a, const std::string& b) {
    for (size_t pos = 0; (pos = s.find(a, pos)) != std::string::npos; pos += b.size()) s.replace(pos, a.size(), b);
    return s;
}
// fs::copy / copy_file(overwrite_existing) fail on MinGW when the destination exists (see FileCopy.h).
void copyDir(const fs::path& from, const fs::path& to) {
    std::error_code ec;
    // a project's outputs live inside it (Builds/ holds `to` itself when staging the project): never copied
    const bool project = fs::exists(from / "game.json", ec);
    if (!project) {
        if (!nemi::pack::copyTree(from, to, ec)) die("не удалось скопировать " + from.string() + " -> " + to.string() + ": " + ec.message());
        return;
    }
    fs::create_directories(to, ec);
    for (auto it = fs::directory_iterator(from, ec); !ec && it != fs::directory_iterator(); it.increment(ec)) {
        const std::string name = it->path().filename().string();
        if (name == "Builds" || name == "dist" || name == "logs" || name == "Logs" || name == ".nemi" || name == ".aiverse" || name == "asset-licenses.json") continue;
        if (it->path().extension() == ".nemi" || it->path().extension() == ".aiverse" || it->path().extension() == ".rtsproj") continue;   // editor project file (current / legacy)
        std::error_code e2;
        const bool ok = it->is_directory(e2) ? nemi::pack::copyTree(it->path(), to / name, e2) : nemi::pack::copyFileReplace(it->path(), to / name, e2);
        if (!ok) die("не удалось скопировать " + it->path().string() + " -> " + (to / name).string() + ": " + e2.message());
    }
}
void copyFile(const fs::path& from, const fs::path& to) {
    std::error_code ec;
    if (to.has_parent_path()) fs::create_directories(to.parent_path(), ec);   // e.g. Builds/android removed by the user
    if (!nemi::pack::copyFileReplace(from, to, ec)) die("не удалось скопировать " + from.string() + " -> " + to.string() + ": " + ec.message());
}
std::string sanitize(const std::string& s) {
    std::string o;
    for (char c : s) o += (std::isalnum(static_cast<unsigned char>(c)) ? c : (c == ' ' || c == '-' || c == '_') ? '_' : '_');
    while (o.find("__") != std::string::npos) o = replaceAll(o, "__", "_");
    if (o.empty()) o = "Game";
    return o;
}

// ------------------------------------------------------------------ content pack
// "~/x", "${HOME}/x" and paths relative to the project.
fs::path expandPath(const std::string& p, const fs::path& base) {
    std::string s = p;
    for (size_t a; (a = s.find("${")) != std::string::npos;) {
        size_t b = s.find('}', a);
        if (b == std::string::npos) break;
        const char* v = std::getenv(s.substr(a + 2, b - a - 2).c_str());
        s.replace(a, b - a + 1, v ? v : "");
    }
    if (!s.empty() && s[0] == '~') if (const char* h = std::getenv("HOME")) s = h + s.substr(1);
    fs::path r(s);
    return r.is_relative() ? base / r : r;
}

// game.json "imports": third-party archives unpacked into the pack at build time, e.g.
//   {"source": "~/Games/war2/DATA/MAINDAT.WAR", "prefix": "imported/war2", "optional": true}
// Optional sources may be missing (CI, other machines); the build then goes without them.
void addImports(const Options& o, nemi::pack::PackWriter& w, nemi::pack::IgnoreRules& rules, std::vector<std::string>& notes) {
    Json m;
    try { m = Json::parseFile((o.project / "game.json").string()); } catch (const std::exception&) { return; }
    const Json& imports = m["imports"];
    if (imports.size() == 0) return;
    nemi::pack::UnpackerRegistry reg;
    reg.addDefaultDirs(o.engine.string(), o.project.string());
    for (auto& e : reg.errors()) info("предупреждение: плагин пропущен: " + e);
    for (auto& im : imports.items()) {
        std::string src = im.getStr("source");
        if (src.empty()) die("game.json: imports: у элемента нет \"source\"");
        fs::path path = expandPath(src, o.project);
        std::error_code ec;
        if (!fs::exists(path, ec)) {
            if (im.getBool("optional")) { info("импорт пропущен (нет файла): " + path.string()); notes.push_back("пропущен импорт: " + src); continue; }
            die("game.json: imports: не найден " + path.string() + " (добавьте \"optional\": true, если его может не быть)");
        }
        // An archive kept inside the game folder must not also land in the pack as a raw file.
        fs::path rel = fs::relative(path, o.project, ec);
        if (!ec && !rel.empty() && rel.native()[0] != '.') rules.add(rel.generic_string());
        nemi::pack::ImportOptions io;
        io.format = im.getStr("format");
        io.prefix = im.getStr("prefix");
        io.external = im.getBool("external");
        for (auto& g : im["include"].items()) io.include.push_back(g.str());
        nemi::pack::ImportResult r;
        std::string err;
        if (!nemi::pack::importArchive(reg, path.string(), io, w, &r, &err)) die("импорт " + src + ": " + err);
        info("импорт: " + src + " (" + r.format + ") -> " + (io.prefix.empty() ? "/" : io.prefix + "/") + ", файлов " + std::to_string(r.files) +
             (r.external ? ", внешний контент" : ""));
    }
}

nemi::atlas::AtlasConfig atlasConfig(const Options& o) {
    try {
        nemi::atlas::AtlasConfig c = nemi::atlas::AtlasConfig::fromGame(o.gameJson, o.profile);
        if (!o.atlas) c.enabled = false;
        return c;
    } catch (const std::exception& e) {
        die(e.what());
    }
}

// The build report for the Build window of the editor.
nemi::fledge::PackReport packReport(const nemi::pack::WriteStats& st, const nemi::build::FileRulesReport& rules, const std::string& target, int level) {
    nemi::fledge::PackReport r;
    r.whole = st.rawBytes, r.packed = st.packBytes, r.copies = st.duplicates, r.target = target, r.level = level;
    for (const auto& it : st.items) r.files.push_back({it.path, it.rawSize, it.storedSize, it.codec == nemi::pack::Codec::Zstd, it.duplicate});
    for (const auto& it : rules.items) r.changed.push_back({it.path, it.what, it.before, it.after});
    return r;
}

// ------------------------------------------------------------------ split builds
// game.json "packaging" (all optional, the user decides):
//   {"split": true, "chunkSize": "8MB", "baseSize": "40MB", "totalSize": "1GB", "fillBase": false,
//    "base": ["maps/intro.json"], "order": ["maps/scena00*", "sprites/*"],
//    "sources": ["https://cdn.example.com/mygame/{hash}/"],
//    "targets": {"web": {"split": true, "baseSize": "15MB"}, "windows": {"split": false}}}
// Per-target blocks override the common settings; command-line flags override both.
struct SplitConfig {
    bool enabled = false;
    nemi::pack::SplitOptions opt;
    std::vector<std::string> sources;
    std::string settings; // the same for packs that can be shared
    std::string key() const {
        if (!enabled) return "";
        char buf[24];
        std::snprintf(buf, sizeof buf, "split-%08llx", static_cast<unsigned long long>(nemi::pack::hashBytes(settings.data(), settings.size()) & 0xffffffffu));
        return buf;
    }
};

std::vector<std::string> spriteSheets(const Options& o) {
    try {
        const Json rules = nemi::readComposedJson((o.project / o.gameJson.getStr("rules", "rules.json")).string(), nemi::fileReader());
        return nemi::fledge::namedFiles(rules.dump(-1), nemi::fledge::Names::SheetsOfRules);
    } catch (const std::exception&) { return {}; }
}

SplitConfig splitConfig(const Options& o) {
    using nemi::fledge::Names;
    SplitConfig c;
    const std::string game = o.gameJson.dump(-1);
    const nemi::fledge::SplitWords words{o.chunkSize, o.baseSize, o.totalSize, o.split, o.fillBase};
    try {
        c.enabled = nemi::fledge::splitsPack(game, o.profile, words);
        if (!c.enabled) return c;
        std::vector<std::string> needed;
        if (const Json& maps = o.gameJson["maps"]; maps.size() > 0) {
            needed.push_back(maps[size_t(0)].getStr("file"));
            for (const Names what : {Names::TilesetOfMap, Names::AtlasOfTileset}) { // the map, then its tileset
                const auto named = nemi::fledge::namedFiles(readText(o.project / needed.back()), what);
                if (named.empty()) break;
                needed.push_back(named[0]);
            }
        }
        for (auto& sheet : spriteSheets(o)) needed.push_back(sheet);
        auto s = nemi::fledge::packSplit(game, o.profile, words, nemi::build::splashBaseFiles(o.gameJson), needed);
        c.settings = s.key;
        c.sources = std::move(s.sources);
        c.opt.chunkSize = s.chunk;
        c.opt.baseSize = s.base;
        c.opt.totalBudget = s.total;
        c.opt.fillBase = s.fill;
        c.opt.base = std::move(s.first);
        c.opt.priority = std::move(s.order);
    } catch (const std::runtime_error& e) { die(e.what()); }
    return c;
}

// ------------------------------------------------------------------ audio
std::string audioProfile(const Options& o) {
    if (o.audio == "off") return "off";
    return o.audio == "auto" ? nemi::audiopack::profileForTarget(o.profile) : o.audio;
}

// The game folder as it ships for the current target: a copy with sounds and music re-encoded
// for its audio profile (once per profile), or the project itself with --audio off.
fs::path gameContent(Options& o) {
    const std::string profile = audioProfile(o);
    if (profile == "off") return o.project;
    if (auto it = o.staged.find(profile); it != o.staged.end()) return it->second;
    step("Звук: сжатие для профиля " + profile);
    const fs::path dir = tempDir(o) / "audio" / profile;
    nemi::audiopack::Report report;
    std::string err;
    if (!nemi::audiopack::stageGame(o.project.string(), dir.string(), profile, report, &err)) die(err);
    std::stringstream ss(report.items.empty() ? std::string("без изменений\n") : report.text());
    for (std::string line; std::getline(ss, line);) info(line);
    writeText(tempDir(o) / "audio" / (profile + "-report.txt"), report.text());
    o.staged[profile] = dir;
    return dir;
}

// Builds <out>/.temp/pack[/<atlas key>][/audio-<profile>][/<split key>]/content.rpak (+ chunks/) from the
// game folder and engine assets, once per distinct atlas + audio + split setting (targets that agree
// share one pack).
// Per-file rules (packaging.files) of the current target, as a short key for the pack cache.
std::string fileRulesKey(const Options& o) {
    const Json& p = o.gameJson["packaging"];
    std::string k = p["files"].dump(-1) + "|" + p["targets"][o.profile]["files"].dump(-1);
    if (k == "null|null") return "";
    char buf[24];
    std::snprintf(buf, sizeof buf, "files-%08llx", static_cast<unsigned long long>(nemi::pack::hashBytes(k.data(), k.size()) & 0xffffffffu));
    return buf;
}

fs::path packDir(const Options& o) {
    std::string key = atlasConfig(o).key(), audio = audioProfile(o), split = splitConfig(o).key();
    fs::path dir = key == "off" ? tempDir(o) / "pack" : tempDir(o) / "pack" / key;
    if (std::string fk = fileRulesKey(o); !fk.empty()) dir /= fk;
    if (!(audio == "desktop" || audio == "off")) dir /= "audio-" + audio;
    return split.empty() ? dir : dir / split;
}

bool protectionOn(const Options& o);
std::string keySourceOf(const Options& o);
const nemi::pack::Key& protectedKey(Options& o);

fs::path contentPack(Options& o) {
    nemi::atlas::AtlasConfig ac = atlasConfig(o);
    SplitConfig sc = splitConfig(o);
    const std::string audio = audioProfile(o), key = ac.key() + "|" + audio + "|" + sc.key() + "|" + fileRulesKey(o);
    if (auto it = o.packFiles.find(key); it != o.packFiles.end()) return it->second;
    const fs::path game = gameContent(o);
    step("Контент: сборка ресурс-пака" + (ac.key() == "off" ? std::string() : " (атласы: " + o.profile + ", страница до " + std::to_string(ac.pack.maxPage) + ")") +
         (audio == "off" ? std::string() : " (звук: " + audio + ")"));
    nemi::pack::PackWriter w;
    nemi::pack::IgnoreRules rules;
    rules.add("models/source/*"); // editor authoring source/history; games consume exported GLB
    rules.add("native/*"); // compiled game modules are source code, not runtime data (root only: "native/" would match any folder named native, e.g. models/native)
    rules.add("unpackers/"); // the game's own unpacker plugins are build tools, not content
    rules.add(nemi::fledge::kWebGpuPackPath); // WGSL pack: web builds ship it next to index.html, fetched only on WebGPU (root only)
    rules.add("mods/*"); // player mods the author tests with (docs/mods.md): installed by players into their user data folder, never shipped
    for (const char* d : {"Builds/", "Logs/", "logs/", "dist/", ".nemi/", ".aiverse/"}) rules.add(d);   // project outputs and editor state
    rules.add("asset-licenses.json");
    rules.add("*.nemi");   // the editor's project file (double-click target), not game content
    rules.add("*.aiverse");   // its names before 6.0
    rules.add("*.rtsproj");
    std::vector<std::string> notes;
    addImports(o, w, rules, notes);
    // Game folders produced by importers (tools/importers) carry converted third-party data.
    try {
        if (Json::parseFile((o.project / "game.json").string()).getBool("external")) w.markExternal();
    } catch (const std::exception&) {}
    std::string err;
    // Engine assets only some games need: the road paint atlas (RoadView draws a generated one without it).
    nemi::pack::IgnoreRules engineRules;
    if (!used(o).roads()) engineRules.add("roads/markings.png");
    if (!used(o).engineMaterials()) {
        engineRules.add("materials/");
        info("engine/materials не нужен проекту (материалы копируются в проект): не входит в пак");
    }
    if (!used(o).physisFx()) {
        engineRules.add("fx/physis/");
        info("engine/fx/physis (огонь и дым PHYSIS) не нужен проекту — в данных нет блока physis: не входит в пак");
    }
    if (w.addDirectory(game.string(), "", rules, &err) < 0 ||
        (!sceneClient(o) && w.addDirectory((o.engine / "engine" / "assets").string(), "engine", engineRules, &err) < 0))
        die(err);
    // models in formats the runtime doesn't read (.blend, .lwo, .x, ...) ship as glTF sidecars
    // (tools/models/ModelConvert.h); their sources stay out of the pack
    {
        nemi::models::ConvertReport mr;
        if (!nemi::models::applyModelConversion(w, mr, &err)) die(err);
        for (auto& it : mr.items) info(std::string(it.ok ? "модель " : "предупреждение: модель ") + it.path + ": " + it.result);
        for (auto& m : mr.warnings) info("предупреждение: " + m);
    }
    // per-file settings from the Build window (exclude, zstd level, image size) before atlases
    nemi::build::FileRulesReport fr;
    std::vector<std::pair<std::string, int>> levelRules;
    std::vector<std::string> fixedImages = spriteSheets(o);   // frames addressed in pixels: sprite sheets, tile atlases
    std::error_code e3;
    for (auto it = fs::directory_iterator(o.project / "tilesets", e3); !e3 && it != fs::directory_iterator(); it.increment(e3))
        for (auto& atlas : nemi::fledge::namedFiles(readText(it->path()), nemi::fledge::Names::AtlasOfTileset)) fixedImages.push_back(atlas);
    for (const auto& path : w.paths()) {
        if (fs::path(path).extension() != ".rcss") continue;
        std::string css;
        if (!w.readInput(path, css)) continue;
        for (const auto& image : nemi::fledge::spriteSheetImages(css, path)) {
            fixedImages.push_back(image);
            // Engine styles can resolve a game override via the UI file interface.
            if (image.rfind("engine/ui/", 0) == 0) fixedImages.push_back("ui/" + image.substr(10));
        }
    }
    nemi::build::TextureCompressContext tcx;   // ASTC for "compress" rules (mobile targets)
    tcx.encoder = nemi::build::findAstcenc();
    tcx.cacheDir = (tempDir(o) / "astc-cache").string();
    tcx.tmpDir = (tempDir(o) / "astc-tmp").string();
    if (!nemi::build::applyFileRules(w, o.gameJson.dump(-1), o.profile, levelRules, fr, &err, fixedImages, &tcx)) die(err);
    for (auto& m : fr.warnings) info("предупреждение: " + m);
    for (auto& it : fr.items) info("файл " + it.path + ": " + it.what + (it.after ? " (" + nemi::pack::formatBytes(it.before) + " → " + nemi::pack::formatBytes(it.after) + ")" : ""));
    nemi::atlas::AtlasStats as;
    if (!nemi::atlas::applyAtlas(w, ac, as, &err)) die(err);
    for (const auto& path : fixedImages) as.resizeFixes.erase(path);
    for (auto& m : as.warnings) info("предупреждение: " + m);
    nemi::pack::WriteOptions wo;
    wo.level = o.packLevel ? o.packLevel : (o.config == "Debug" ? 3 : 9);
    wo.threads = o.jobs;
    wo.levelRules = levelRules;
    if (protectionOn(o)) { wo.encrypt = true; wo.key = protectedKey(o); info("защищённая сборка: ресурсы шифруются (keySource: " + keySourceOf(o) + ")"); }
    nemi::pack::WriteStats st;
    fs::path dir = packDir(o), out = dir / "content.rpak";
    nemi::pack::SplitResult sr;
    std::error_code ec;
    fs::remove_all(dir / "chunks", ec);
    if (sc.enabled) {
        if (!w.writeSplitFiles(out.string(), (dir / "chunks").string(), wo, sc.opt, &st, &sr, &err)) die(err);
    } else if (!w.write(out.string(), wo, &st, &err)) {
        die(err);
    }
    nemi::atlas::finishStats(as, st);
    for (auto& m : st.warnings) info("предупреждение: " + m);
    std::string report = nemi::pack::sizeReport(st, 15) + as.report();
    nemi::fledge::SplitReport split{sr.baseBytes, sr.totalBytes, sc.opt.chunkSize, {}, sc.sources};
    for (const auto& c : sr.chunks) split.parts.push_back({c.file, c.sha256, c.size, c.files});
    if (sc.enabled) {
        char content[17];
        std::snprintf(content, sizeof content, "%016llx", static_cast<unsigned long long>(st.contentHash));
        report += nemi::fledge::splitText(split, content);
    }
    for (auto& n : notes) report += n + "\n";
    if (w.external())
        report += "ВНИМАНИЕ: сборка содержит внешний контент (импорт из сторонних архивов) — только для личного использования, не распространять.\n";
    std::stringstream ss(report);
    for (std::string line; std::getline(ss, line);) info(line);
    writeText(dir / "size-report.txt", report);
    writeText(dir / "size-report.json",
              nemi::fledge::packJson(packReport(st, fr, o.profile, wo.level), as.summary(), sc.enabled ? &split : nullptr) + "\n");
    o.packFiles[key] = out;
    return out;
}

// Places the content next to a packaged game: content.rpak, or the loose folders with --no-pack.
void placeContent(Options& o, const fs::path& contentDir) {
    if (o.pack) {
        fs::create_directories(contentDir);
        copyFile(contentPack(o), contentDir / "content.rpak");
    } else {
        copyDir(gameContent(o), contentDir);
        std::error_code ec;
        fs::remove(contentDir / nemi::fledge::kWebGpuPackPath, ec);   // as in the pack
        if (!sceneClient(o)) {
            copyDir(o.engine / "engine" / "assets", contentDir / "engine");
            if (!used(o).engineMaterials()) fs::remove_all(contentDir / "engine" / "materials", ec);   // as in the pack
            if (!used(o).physisFx()) fs::remove_all(contentDir / "engine" / "fx" / "physis", ec);              // as in the pack
        }
    }
}

// Size of a built artifact (file or folder), for the report at the end of each target.
uint64_t treeSize(const fs::path& p) {
    std::error_code ec;
    if (fs::is_regular_file(p, ec)) return fs::file_size(p, ec);
    uint64_t n = 0;
    for (auto it = fs::recursive_directory_iterator(p, ec); !ec && it != fs::recursive_directory_iterator(); it.increment(ec))
        if (it->is_regular_file(ec)) n += it->file_size(ec);
    return n;
}
bool releaseSizeOn(const Options& o);   // shipped build size, defined with the CMake variables below
void reportSize(const Options& o, const std::string& target, const fs::path& artifact) {
    std::error_code ec;
    if (!fs::exists(artifact, ec)) return;
    std::string line = target + ": " + artifact.filename().string() + " — " + nemi::pack::formatBytes(treeSize(artifact));
    info("размер: " + line);
    // Split build: the chunks to upload go next to the artifact, not inside it.
    if (o.pack && fs::is_directory(packDir(o) / "chunks", ec)) {
        fs::remove_all(o.out / target / "chunks", ec);
        copyDir(packDir(o) / "chunks", o.out / target / "chunks");
        line += ", докачка: " + nemi::pack::formatBytes(treeSize(o.out / target / "chunks")) + " в " + (o.out / target / "chunks").string();
        info("части для докачки: " + (o.out / target / "chunks").string());
    }
    std::string report = line + "\n";
    if (!releaseSizeOn(o) && o.config == "Release") report += "оптимизация размера выключена (packaging.optimizeSize: false)\n";
    if (o.pack && fs::exists(packDir(o) / "size-report.txt", ec)) report += "\nконтент (content.rpak):\n" + readText(packDir(o) / "size-report.txt");
    if (const std::string p = audioProfile(o); p != "off" && fs::exists(tempDir(o) / "audio" / (p + "-report.txt"), ec))
        report += "\nзвук (профиль " + p + "):\n" + readText(tempDir(o) / "audio" / (p + "-report.txt"));
    writeText(o.out / target / "size-report.txt", report);
    Json j = Json::object();
    j.set("target", Json::string(target));
    j.set("artifact", Json::string(artifact.filename().string()));
    j.set("artifactBytes", Json::number(int64_t(treeSize(artifact))));
    if (o.pack && fs::exists(packDir(o) / "size-report.json", ec)) {
        try {
            Json c = Json::parse(readText(packDir(o) / "size-report.json"));
            j.set("pack", c["pack"]);
            j.set("atlas", c["atlas"]);
            if (c.has("split")) j.set("split", c["split"]);
        } catch (const std::exception&) {}
    }
    writeText(o.out / target / "size-report.json", j.dump(2) + "\n");
}

std::string byteList(const uint8_t* data, size_t size);
// The content pack of the target, plus (protected build, Stage 5) NEMI_PROTECT_CONTENT: the pack's TOC digest,
// so the binary accepts only its own pack. Empty clears a cached value on reconfigure.
std::string packVar(Options& o) {
    if (!o.pack) return " -DNEMI_CONTENT_PACK= -DNEMI_PROTECT_CONTENT=";
    const fs::path pack = contentPack(o);
    std::string out = " -DNEMI_CONTENT_PACK=" + quote(pack), digest;
    if (protectionOn(o) && o.keyReady) {
        std::string err;
        auto p = nemi::pack::Pack::openFile(pack.string(), &o.protectKey, &err);   // the TOC is sealed too
        if (!p) die("защищённая сборка: не открыть ресурс-пак для привязки: " + err);
        if (!p->encrypted()) die("защищённая сборка: ресурс-пак не зашифрован");
        digest = byteList(p->tocDigest().data(), p->tocDigest().size());
    }
    return out + " -DNEMI_PROTECT_CONTENT=" + digest;
}

// Protected build (docs/protected-build.md). On when --protect or game.json "protection.encryptAssets".
bool protectionOn(const Options& o) {
    if (o.protectSkip) return false;
    return o.protect || o.gameJson["protection"].getBool("encryptAssets", false);
}
// Symbol stripping (Stage 3) follows protection unless game.json "protection.stripSymbols" is false.
bool stripOn(const Options& o) {
    return protectionOn(o) && o.gameJson["protection"].getBool("stripSymbols", true);
}
// Offline "derived" key source for now; "server" (online activation) is a later stage.
std::string keySourceOf(const Options& o) {
    std::string ks = o.gameJson["protection"].getStr("keySource", "derived");
    return ks.empty() ? "derived" : ks;
}
// The build's resource key, generated once from OS entropy and reused for the pack seal and the
// scrambled copy compiled into the binary.
const nemi::pack::Key& protectedKey(Options& o) {
    if (!o.keyReady) { o.protectKey = nemi::pack::randomKey(); o.keyReady = true; }
    return o.protectKey;
}
bool serverKeyOn(const Options& o) { return protectionOn(o) && keySourceOf(o) == "server"; }
std::string keyServerOf(const Options& o) { return o.gameJson["protection"].getStr("keyServer", ""); }
bool validKeyServer(const std::string& url) { return nemi::pack::validKeyServerUrl(url); }
std::string byteList(const uint8_t* data, size_t size) {
    std::string bytes;
    for (size_t i = 0; i < size; ++i) { char b[8]; std::snprintf(b, sizeof b, "%s0x%02x", i ? "," : "", data[i]); bytes += b; }
    return bytes;
}
// Native-build variables of the protected build (empty / OFF clears a cached value, so a cached CMake
// tree returns to an ordinary build on reconfigure):
//   NEMI_PROTECT_STRIP        hidden symbol visibility + symbol-table strip (Stage 3)
//   NEMI_PROTECTED_KEY        scrambled resource key ("derived") or scrambled build secret ("server")
//   NEMI_PROTECT_SERVER_URL / _BUILD_ID / _KCV / _CACHE   online key source (Stage 4)
//   NEMI_PROTECT_SHARE / _PERM   the build's own key layout (Stage 5): KEY is wrapped with it
//   NEMI_PROTECT_ANTIDEBUG      refuse to unlock the content under a debugger (game.json protection.antiDebug)
//   NEMI_PROTECT_OBF_SEED       per-build obfuscation seed (game.json protection.obfuscateCode, default on)
// NEMI_PROTECT_CONTENT (the pack's TOC digest) comes with packVar, since it is per target.
// The key material is generated eagerly in main() before any configure, so this reads it const.
std::string protectVar(const Options& o) {
    std::string out = std::string(" -DNEMI_PROTECT_STRIP=") + (stripOn(o) ? "ON" : "OFF");
    std::string key, url, build, kcv, cache, share, perm, antiDebug;
    if (protectionOn(o) && o.keyReady) {
        share = byteList(o.keyLayout.share.data(), o.keyLayout.share.size());
        perm = byteList(o.keyLayout.perm.data(), o.keyLayout.perm.size());
        antiDebug = o.gameJson["protection"].getBool("antiDebug", false) ? "1" : "0";
        if (serverKeyOn(o)) {
            const nemi::pack::Key s = nemi::pack::wrapBuildKey(o.buildSecret, o.keyLayout);
            key = byteList(s.data(), s.size());
            std::string u = keyServerOf(o);
            nemi::pack::maskWithLayout(reinterpret_cast<uint8_t*>(u.data()), u.size(), o.keyLayout);   // not in `strings`
            url = byteList(reinterpret_cast<const uint8_t*>(u.data()), u.size());
            build = byteList(o.buildId.data(), o.buildId.size());
            const nemi::pack::KeyCheck c = nemi::pack::keyCheck(o.protectKey);
            kcv = byteList(c.data(), c.size());
            cache = o.gameJson["protection"].getBool("offlineAfterActivation", true) ? "1" : "0";
        } else {
            const nemi::pack::Key s = nemi::pack::wrapBuildKey(o.protectKey, o.keyLayout);
            key = byteList(s.data(), s.size());
        }
    }
    out += " -DNEMI_PROTECTED_KEY=" + key + " -DNEMI_PROTECT_SERVER_URL=" + url + " -DNEMI_PROTECT_BUILD_ID=" + build +
           " -DNEMI_PROTECT_KCV=" + kcv + " -DNEMI_PROTECT_CACHE=" + cache + " -DNEMI_PROTECT_SHARE=" + share +
           " -DNEMI_PROTECT_PERM=" + perm + " -DNEMI_PROTECT_ANTIDEBUG=" + antiDebug;
    std::string seed;
    if (protectionOn(o) && o.keyReady && o.gameJson["protection"].getBool("obfuscateCode", true)) {
        char b[24];
        std::snprintf(b, sizeof b, "0x%016llx", static_cast<unsigned long long>(o.obfSeed));
        seed = b;
    }
    out += " -DNEMI_PROTECT_OBF_SEED=" + seed;
    return out;
}
// Online key: the grant for the developer's key server, written next to the builds — never inside a
// target folder, so it is not uploaded with the game. Holds the wrapped key, not the key itself.
void writeKeyServerGrant(const Game& g, const Options& o);

// Explicit optional engine modules for packaged clients. Without a declaration
// preserve the historical CMake defaults; an empty array selects none.
static std::string engineModuleSelection(const Options& o);
// Simulation numeric mode of the whole build (docs/numeric-mode.md) plus the module selection. Always explicit, so a
// reused CMake cache follows the project: --numeric-mode, else game.json simulation.numericMode, else float.
std::string engineModuleVars(const Options& o) {
    const bool meshPhysics=!sceneClient(o)&&used(o).meshPhysics();
    return " -DNEMI_NUMERIC_MODE=" + (o.numericMode.empty() ? std::string("float") : o.numericMode) +
           engineModuleSelection(o) + (meshPhysics?" -DNEMI_ENABLE_PHYSICS=ON":" -DNEMI_ENABLE_PHYSICS=OFF");
}

// Since 4.1.0 (user decision 2026-12-12, docs/build-size.md) a project without packaging.engineModules is built as ["auto"]:
// only the optional modules its data needs. ["all"] keeps the earlier default, every module.
static std::string engineModuleSelection(const Options& o) {
    try {
        const auto made = sceneClient(o) ? nemi::fledge::sceneModuleOptions() : used(o).modules();
        for (const auto& note : made.notes) info(note);
        return made.flags;
    } catch (const std::runtime_error& e) {
        die(e.what());
    }
}

// Shipped build size (docs/build-size.md, apps/editor/fledge/BuildSettings.h).
bool releaseSizeOn(const Options& o) {
    try { return nemi::fledge::smallBuild(o.gameJson.dump(-1), o.profile, o.config); }
    catch (const std::exception& e) { die(e.what()); }
}
std::string releaseSizeVar(const Options& o) { return std::string(" -DNEMI_RELEASE_SIZE=") + (releaseSizeOn(o) ? "ON" : "OFF"); }
std::string androidAbiFilters(const Options& o) {
    try { return nemi::fledge::androidAbiFilters(o.gameJson.dump(-1), o.config); }
    catch (const std::exception& e) { die(e.what()); }
}
bool markupReleaseOn(const Options& o) { return o.config == "Release" && o.markupRelease; }

std::string bridgeVars(const Options& o) {
    // Always clear previously cached development identities when not enabled.
    return std::string(" -DNEMI_MARKUP_RELEASE=") + (markupReleaseOn(o) ? "ON" : "OFF") +
           " -DNEMI_BRIDGE_ORIGIN="+o.bridgeOrigin+
           " -DNEMI_BRIDGE_BUILD="+o.bridgeBuild+
           " -DNEMI_BRIDGE_PROJECT="+o.bridgeProject;
}

// View scripts in Fledge are compiled into the game (docs/fledge/clients.md). Always explicit, so that a reused CMake cache follows
// the project.
std::string scriptsVar(const Options& o) {
    fs::path dir = o.engine / "engine" / "fledge" / "scripts" / "generated";
    std::error_code ec;
    bool own = false;
    for (auto it = fs::recursive_directory_iterator(o.project / "scripts", ec); !ec && it != fs::recursive_directory_iterator();
         it.increment(ec))
        own = own || it->path().extension() == ".fdg";
    if (own) {
        dir = tempDir(o) / "scripts";
#if defined(_WIN32)
        const char* py = std::getenv("NEMI_PYTHON") ? std::getenv("NEMI_PYTHON") : "python";
#else
        const char* py = std::getenv("NEMI_PYTHON") ? std::getenv("NEMI_PYTHON") : "python3";
#endif
        mustRun(quote(py) + " " + quote(o.engine / "tools" / "fledge" / "scripts.py") + " --project " + quote(o.project) + " --out " +
                quote(dir));
    }
    return " -DNEMI_SCRIPTS_DIR=" + quote(dir);
}

// The last options of CMake, always there too.
std::string lookVars(const Options& o) {
    for (const std::string& problem : nemi::platform::gpuSettingsProblems(o.gameJson["gpu"])) die("game.json " + problem);
    return " -DNEMI_SPLASH_BACKGROUND=" + nemi::build::splashBackgroundHex(o.gameJson) +   // window colour before the first frame
           " -DNEMI_GPU_PREFERENCE=" + nemi::gfx::gpuPreferenceName(nemi::platform::gpuPreferenceFor(o.gameJson, o.profile));   // docs/gpu-choice.md
}

void writeKeyServerGrant(const Game& g, const Options& o) {
    namespace pk = nemi::pack;
    const pk::ServerGrant grant{o.grantNonce, pk::wrapServerKey(o.buildSecret, o.buildId, o.grantNonce, o.protectKey)};
    const std::string build = pk::toHex(o.buildId.data(), o.buildId.size());
    Json j = Json::object();
    j.set("schema", Json::number(int64_t(1)));
    j.set("game", Json::string(g.id));
    j.set("version", Json::string(g.version));
    j.set("buildNumber", Json::number(int64_t(g.build)));
    j.set("build", Json::string(build));
    j.set("nonce", Json::string(pk::toHex(grant.nonce.data(), grant.nonce.size())));
    j.set("wrapped", Json::string(pk::toHex(grant.wrapped.data(), grant.wrapped.size())));
    j.set("keyServer", Json::string(keyServerOf(o)));
    j.set("note", Json::string("Upload to your key server (docs/protected-build.md). Do not ship this file with the game."));
    const fs::path dir = o.out / "protected-keys";
    fs::create_directories(dir);
    const fs::path file = dir / (g.id + "-" + g.version + "-" + std::to_string(g.build) + "-" + build.substr(0, 8) + ".json");
    writeText(file, j.dump(2) + "\n");
    info("онлайн-ключ: выдача для сервера ключей — " + file.string() + " (загрузите на свой сервер; не публикуйте вместе с игрой)");
}

// ------------------------------------------------------------------ icons + launch screens
// game.json "icons" / "splash" -> per-platform files (tools/nemibuild/Branding.cpp, tools/branding).
nemi::build::BrandingContext branding(const Game& g, const Options& o) {
    return {o.project, o.gameJson, g.name, g.exe, g.id, g.orientation};
}

// ------------------------------------------------------------------ source export
// Copies everything the runtime needs into `dst` so the generated project is self-contained.
// Keep the folder list a literal in this loop: tests/tests_services_build.inc and tests/libraries/*.py read it.
void exportSources(const Options& o, const fs::path& dst) {
    for (const char* d : {"engine", "third_party", "platform", "libraries"}) copyDir(o.engine / d, dst / d);
    copyDir(o.engine / "apps" / "client", dst / "apps" / "client");
    // Actor projects compile apps/actor/client.cpp into the game client (engine/actor/CMakeLists.txt), voxel projects
    // the game code of games/voxel-sandbox (its native/CMakeLists.txt; the root CMakeLists adds it when it is there).
    if (fs::exists(o.engine / "apps" / "actor")) copyDir(o.engine / "apps" / "actor", dst / "apps" / "actor");
    if (o.gameJson.getStr("module") == "voxel") {
        const fs::path voxel = fs::path("games") / "voxel-sandbox";
        if (!fs::exists(o.engine / voxel / "native" / "CMakeLists.txt")) die("проект модуля voxel: в папке движка нет games/voxel-sandbox");
        copyDir(o.engine / voxel, dst / voxel);
    }
    if(fs::exists(o.engine / "tools" / "metal")) copyDir(o.engine / "tools" / "metal", dst / "tools" / "metal"); // optional post-link shader compilation
    // The root CMakeLists always adds nemi_project_migrate (project format migrations, docs/api-versioning.md).
    if (fs::exists(o.engine / "tools" / "migrate")) copyDir(o.engine / "tools" / "migrate", dst / "tools" / "migrate");
    // Desktop exports also get nemi_speech_say (root CMakeLists, editor-time voice line provider).
    if (fs::exists(o.engine / "tools" / "speech" / "say.cpp")) copyFile(o.engine / "tools" / "speech" / "say.cpp", dst / "tools" / "speech" / "say.cpp");
    // Every exported nemi_engine runs the same strict check, even with tests disabled.
    const fs::path ecsCheck = "tools/ecs/check_ecs.py";
    copyFile(o.engine / ecsCheck, dst / ecsCheck);
    copyFile(o.engine / "CMakeLists.txt", dst / "CMakeLists.txt");
    copyFile(o.engine / "LICENSE", dst / "LICENSE");
    copyFile(tempDir(o) / "project-notices.txt", dst / "project-notices.txt");
    // Source exports must retain compiled modules even when runtime data is packed.
    if (fs::exists(o.project / "native" / "CMakeLists.txt"))
        copyDir(o.project / "native", dst / "native");
}

// Native plugins for a target: report what goes in and write plugins.cmake into `dir`.
nemi::build::PluginSet pluginsFor(const Options& o, const std::string& platform) {
    nemi::build::PluginSet set = nemi::build::loadPlugins(o.engine, o.project, readText(o.project / "game.json"), platform, o.plugins);
    for (auto& n : set.notes) info("плагин: " + n);
    return set;
}
// Shared libraries of desktop SDK plugins (steam_api64.dll, libsteam_api.so) next to the executable.
void copyPluginRuntime(const Options& o, const std::string& platform, const fs::path& dir) {
    nemi::build::PluginSet set = nemi::build::loadPlugins(o.engine, o.project, readText(o.project / "game.json"), platform, o.plugins);
    for (const fs::path& f : nemi::build::runtimeFiles(set))
        fs::copy_file(f, dir / f.filename(), fs::copy_options::overwrite_existing);
}

// ------------------------------------------------------------------ targets
// Web + online key: platform/web/protect-activate.js with this build's config, linked with --pre-js. The page
// activates with the key server before main() (the URL and build id are public anyway: the request shows them).
std::string webProtectVar(const Game& g, const Options& o, const fs::path& bdir) {
    if (!serverKeyOn(o) || !o.keyReady) return " -DNEMI_WEB_PRE_JS=";
    Json cfg = Json::object();
    cfg.set("url", Json::string(keyServerOf(o)));
    cfg.set("build", Json::string(nemi::pack::toHex(o.buildId.data(), o.buildId.size())));
    cfg.set("game", Json::string(g.id));
    cfg.set("cache", Json::fromBool(o.gameJson["protection"].getBool("offlineAfterActivation", true)));
    std::string js = readText(o.engine / "platform" / "web" / "protect-activate.js");
    const std::string marker = "/*NEMI_PROTECT_CONFIG*/null";
    if (js.find(marker) == std::string::npos) die("platform/web/protect-activate.js: нет метки конфигурации");
    js = replaceAll(js, marker, cfg.dump());
    const fs::path out = bdir / "gen" / "protect-activate.js";
    std::error_code ec;
    fs::create_directories(out.parent_path(), ec);
    writeText(out, js);
    info("Web: онлайн-ключ — страница активируется на " + keyServerOf(o) + " до старта игры (серверу нужен CORS для домена игры)");
    return " -DNEMI_WEB_PRE_JS=" + quote(out);
}

std::string brand(const std::string& target, const nemi::build::BrandingContext& c, const fs::path& dir) {
    using namespace nemi::build;
    (target == "macos" ? brandMac : target == "ios" ? brandIOS : target == "android" ? brandAndroid : target == "web" ? brandWeb :
     target == "windows" ? brandWindows : brandLinux)(c, dir, info);
    return {};
}

// The build itself is tools/nemibuild/fledge/platforms.fdg; here is what it asks for.
void buildTarget(const Game& g, Options& o, const std::string& target) {
    namespace nb = nemi::build;
    using nb::tc::pathOf, nb::tc::utf8;
    const auto yes = [](bool on) { return std::string(on ? "1" : ""); };
    const std::string game = o.gameJson.dump(-1);
    nb::PluginSet plugins;
    std::optional<nemi::fledge::WebGraphicsPlan> graphics;
    const auto web = [&]() -> nemi::fledge::WebGraphicsPlan& {
        if (!graphics) graphics = nemi::fledge::webGraphicsPlan(game, o.project);
        return *graphics;
    };
    // An empty answer where there is something to do and nothing to say.
    using Answer = std::function<std::string(const std::string&, const std::string&)>;
    const std::map<std::string, Answer> answers = {
        {"remove", [&](auto& path, auto&) { removeTree(pathOf(path)); return ""; }},
        {"brand", [&](auto& what, auto& dir) { return brand(what, branding(g, o), pathOf(dir)); }},
        {"export", [&](auto& dir, auto&) { exportSources(o, pathOf(dir)); return ""; }},
        {"place", [&](auto& dir, auto&) { placeContent(o, pathOf(dir)); return ""; }},
        {"content", [&](auto&, auto&) { return utf8(gameContent(o)); }},
        {"report", [&](auto& what, auto& made) { reportSize(o, what, pathOf(made)); return ""; }},
        {"options", [&](auto&, auto&) { return engineModuleVars(o) + scriptsVar(o) + bridgeVars(o) + protectVar(o) + releaseSizeVar(o); }},
        {"look options", [&](auto&, auto&) { return lookVars(o); }},
        {"pack options", [&](auto&, auto&) { return packVar(o); }},
        {"export options", [&](auto&, auto&) { return engineModuleVars(o) + bridgeVars(o) + releaseSizeVar(o); }},
        {"module options", [&](auto&, auto&) { return engineModuleVars(o) + bridgeVars(o); }},
        {"plugins", [&](auto& what, auto&) { plugins = pluginsFor(o, what); return ""; }},
        {"plugins cmake", [&](auto& dir, auto&) { return utf8(nb::writePluginsCMake(plugins, pathOf(dir))); }},
        {"plugins java", [&](auto& dir, auto&) { nb::copyAndroidJava(plugins, pathOf(dir)); return ""; }},
        {"plugin runtime", [&](auto& what, auto& dir) { copyPluginRuntime(o, what, pathOf(dir)); return ""; }},
        {"plugin camera", [&](auto&, auto&) { return yes(plugins.camera); }},
        {"plugin texts", [&](auto&, auto&) {
            std::string all;
            for (const auto& [name, text] : nb::androidPlaceholders(plugins)) all += name + '\0' + text + '\0';
            return all;
        }},
        {"podfile", [&](auto& ios, auto&) { return nb::podfile(plugins, ios); }},
        {"abis", [&](auto&, auto&) { return androidAbiFilters(o); }},
        {"bridge network", [&](auto& release, auto&) { return nemi::fledge::bridgeNetworkSecurityXml(release == "1"); }},
        {"web exceptions", [&](auto&, auto&) { return nemi::fledge::webExceptions(game); }},
        {"web warmup", [&](auto&, auto&) { return nemi::fledge::webShaderWarmup(game, o.shaderWarmup); }},
        {"web graphics", [&](auto&, auto&) { return web().note; }},
        {"web graphics options", [&](auto&, auto&) { return web().cmakeVars(); }},
        {"web key options", [&](auto& dir, auto&) { return webProtectVar(g, o, pathOf(dir)); }},
        {"web plugins", [&](auto& dir, auto&) { nb::installWebPlugins(plugins, pathOf(dir)); return ""; }},
        {"splash colour", [&](auto&, auto&) { return nb::splashBackgroundHex(o.gameJson); }},
    };
    nemi::fledge::PlatformWork work;
    work.machine = nb::tc::machine(nb::ToolEnv::current());
    work.facts = {
        {"name", g.name}, {"id", g.id}, {"version", g.version}, {"build", std::to_string(g.build)}, {"orientation", g.orientation}, {"exe", g.exe},
        {"config", o.config}, {"jobs", std::to_string(o.jobs)}, {"jobs given", yes(o.jobsGiven)}, {"memory", std::to_string(physicalMemoryGiB())},
        {"engine", utf8(o.engine)}, {"out", utf8(o.out)}, {"temp", utf8(tempDir(o))}, {"team", o.team}, {"pack", yes(o.pack)},
        {"generate only", yes(o.generateOnly)}, {"portable paths", yes(o.portablePaths)}, {"precompile metal", yes(o.precompileMetal)},
        {"ar", yes(o.ar)}, {"ar probe", yes(o.arProbe)}, {"install", yes(o.install)}, {"markup", yes(o.markup)},
        {"markup release", yes(markupReleaseOn(o))}, {"bridge ca", utf8(o.bridgeCa)}, {"bridge home", utf8(o.bridgeHome)},
        {"small", yes(releaseSizeOn(o))},
    };
    work.say = [](const std::string& line) { std::cout << line << std::endl; };
    work.run = [](const std::string& line) { return shell(pathOf(line).string()); };
    work.ask = [&](const std::string& what, const std::string& a, const std::string& b) -> std::string {
        try { return answers.at(what)(a, b); }
        catch (const std::exception& e) { die(e.what()); }
    };
    nemi::fledge::buildPlatform(work, target);
}

void usage() {
    std::cout << "usage: nemibuild --project <project dir or .nemi> --target <macos|ios|android|web|windows|linux|all>\n"
                 "                [--engine <dir>] [--out <dir>] [--config Debug|Release] [--generate-only] [--team <AppleTeamID>] [--jobs N]\n"
                 "                [--bridge-origin HTTPS_ORIGIN --bridge-build SHA --bridge-project HASH [--bridge-ca CA.pem]] (Debug only)\n"
                 "                [--markup]  (Debug build with MARKUP Send to Agent: the bridge profile of tools/agent_bridge/run_bridge.py)\n"
                 "                [--bridge-home DIR]  (the bridge home of run_bridge.py --home; default $NEMI_BRIDGE_HOME or ~/.nemi/agent-bridge)\n"
                 "                [--markup-release]  (MARKUP, LivePatch and the bridge client also in Release: testers only, never with protection; game.json markup.release)\n"
                 "                [--ar] [--ar-probe]  (phone AR, game.json xr.ar: iOS ARKit; Android ARCore, needs ARCORE_SDK_DIR = arcore-android-sdk clone;\n"
                 "                                      --ar-probe logs AR tracking/planes to the console / logcat nemi-ar)\n"
                 "                [--no-pack] [--pack-level 1..9] [--no-atlas] [--audio auto|off|desktop|mobile|web]\n"
                 "                [--shader-warmup all|visible|after-first-frame]  (web: shader links before the first map frame)\n"
              "                [--plugins name,name]   (native plugins; default: game.json \"plugins\")\n"
                 "                [--split | --no-split] [--chunk-size 8MB] [--base-size 40MB] [--total-size 1GB] [--fill-base]\n"
                 "                [--portable-paths]  (no source/build/home paths in binaries: release packages; env NEMI_PORTABLE_PATHS=ON)\n"
                 "                [--numeric-mode deterministic|float]  (simulation numbers; default game.json simulation.numericMode, else float)\n"
                 "                [--estimate]  (content pack + size-report.json per target only, for the editor)\n"
                 "                [--check-engine-modules]  (show selected optional client modules without building)\n"
                 "                [--install]  (android: adb install -r on the connected phone and start it; with --markup it pairs with the Agent Bridge by itself;\n"
                 "                              ios with --team: signed device build, devicectl install and start; without --install ios builds only the simulator)\n"
                 "                [--install-missing]  (install missing toolchains into ~/.nemi/toolchains first)\n"
                 "                [--precompile-metal]  (macOS: offline Metal libraries + pipeline archive; Metal Toolchain, GUI)\n"
                 "       nemibuild --project <dir> --migrate [--dry-run] [--json]  (bring a 4.x project to format 5, docs/api-versioning.md)\n"
                 "       nemibuild --version [--json]  (engine version and API version)\n"
                 "       nemibuild --check-toolchain <target> [--json]\n"
                 "       nemibuild --install-toolchain <target|emsdk|cmake|jdk|android-sdk|android-ndk|android-cmake|gradle|xcode-clt>\n";
}

// What the target needs; installs it with --install-missing. false: missing (already reported).
bool ensureToolchain(const std::string& target, const Options& o) {
    if (o.generateOnly && target == "android") return true;   // a Gradle project needs no SDK
    const nemi::build::ToolEnv env = nemi::build::ToolEnv::current();
    nemi::build::ToolchainStatus st = nemi::build::checkToolchain(target, env);
    nemi::build::applyToolchainEnv(st);
    if (!st.hostSupported || st.ok()) return true;
    if (o.installMissing) {
        step("Установка недостающих инструментов для " + target);
        std::string err = nemi::build::installToolchain(target, env, info);
        st = nemi::build::checkToolchain(target, env);
        nemi::build::applyToolchainEnv(st);
        if (st.ok()) return true;
        if (!err.empty()) { std::stringstream ss(err); for (std::string l; std::getline(ss, l);) info("ОШИБКА: " + l); }
    }
    step("Не хватает инструментов для " + target);
    std::stringstream ss(st.table());
    for (std::string l; std::getline(ss, l);) info(l);
    std::string names;
    for (auto& id : st.missing()) names += (names.empty() ? "" : ", ") + st.find(id)->name;
    std::cout << "ОШИБКА: для сборки " << target << " не хватает: " << names << ".\n"
              << "  Установить автоматически (в " << nemi::build::toolchainsDir(env).string() << "): nemibuild --install-toolchain " << target
              << "  или сборка с --install-missing\n"
              << nemi::build::machineLine(st) << std::endl;
    return false;
}

} // namespace

int main(int argc, char** argv) {
    Options o;
    o.engine = nemi::platform::resolveEngineDir(NEMI_SOURCE_DIR, argc > 0 ? argv[0] : nullptr);
    std::string checkTarget, installWhat;
    bool json = false, migrate = false, dryRun = false, version = false;
    if (const char* e = std::getenv("NEMI_PORTABLE_PATHS")) {
        const std::string v = e;
        o.portablePaths = v == "1" || v == "ON" || v == "on" || v == "true" || v == "TRUE" || v == "YES" || v == "yes";
    }
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto next = [&]() -> std::string { if (i + 1 >= argc) { usage(); std::exit(2); } return argv[++i]; };
        if (a == "--project") o.project = next();
        else if (a == "--engine") o.engine = next();
        else if (a == "--out") o.out = next();
        else if (a == "--target") o.target = next();
        else if (a == "--config") o.config = next();
        else if (a == "--shader-warmup") o.shaderWarmup = next();
        else if (a == "--bridge-origin") o.bridgeOrigin = next();
        else if (a == "--bridge-build") o.bridgeBuild = next();
        else if (a == "--bridge-project") o.bridgeProject = next();
        else if (a == "--bridge-ca") o.bridgeCa = next();
        else if (a == "--markup") o.markup = true;
        else if (a == "--markup-release") o.markupRelease = true;
        else if (a == "--ar") o.ar = true;
        else if (a == "--ar-probe") o.ar = o.arProbe = true;
        else if (a == "--bridge-home") o.bridgeHome = next();
        else if (a == "--team") o.team = next();
        else if (a == "--jobs") { o.jobs = unsigned(std::atoi(next().c_str())); o.jobsGiven = true; }
        else if (a == "--generate-only") o.generateOnly = true;
        else if (a == "--estimate") o.estimate = true;
        else if (a == "--check-engine-modules") o.checkEngineModules = true;
        else if (a == "--no-pack") o.pack = false;
        else if (a == "--pack-level") o.packLevel = std::atoi(next().c_str());
        else if (a == "--no-atlas") o.atlas = false;
        else if (a == "--plugins") o.plugins = next();
        else if (a == "--split") o.split = 1;
        else if (a == "--no-split") o.split = 0;
        else if (a == "--chunk-size") o.chunkSize = next();
        else if (a == "--base-size") o.baseSize = next();
        else if (a == "--total-size") o.totalSize = next();
        else if (a == "--fill-base") o.fillBase = 1;
        else if (a == "--audio") o.audio = next();
        else if (a == "--install-missing") o.installMissing = true;
        else if (a == "--install") o.install = true;
        else if (a == "--precompile-metal") o.precompileMetal = true;
        else if (a == "--protect") o.protect = true;
        else if (a == "--portable-paths") o.portablePaths = true;
        else if (a == "--numeric-mode") {
            o.numericMode = next();
            if (o.numericMode != "deterministic" && o.numericMode != "float") die("--numeric-mode must be deterministic or float");
        }
        else if (a == "--check-toolchain") checkTarget = next();
        else if (a == "--install-toolchain") installWhat = next();
        else if (a == "--json") json = true;
        else if (a == "--migrate") migrate = true;
        else if (a == "--dry-run") dryRun = true;
        else if (a == "--version") version = true;
        else if (a == "-h" || a == "--help") { usage(); return 0; }
        else { usage(); return 2; }
    }
    if (version) {   // build/api-version-policy: one API version for native ABI, Lua, MCP, plugins and projects
        if (json) {
            Json j = Json::object();
            j.set("engine", Json::string(NEMI_ENGINE_VERSION));
            j.set("apiVersion", Json::string(nemi::kApiVersionString));
            j.set("projectFormat", Json::number(int64_t(nemi::migrate::currentProjectFormat())));
            std::cout << j.dump(2) << std::endl;
        } else {
            std::cout << "Nemi " << NEMI_ENGINE_VERSION << " (API " << nemi::kApiVersionString << ", project format "
                      << nemi::migrate::currentProjectFormat() << ")" << std::endl;
        }
        return 0;
    }
    if (migrate) {   // build/project-migrate-5: same library as the MCP operation project_migrate
        if (o.project.empty()) { usage(); return 2; }
        const nemi::migrate::MigrationReport rep = nemi::migrate::migrateProject(o.project, dryRun, NEMI_ENGINE_VERSION);
        if (json) std::cout << rep.toJson().dump(2) << std::endl;
        else std::cout << rep.text();
        return rep.errors.empty() ? 0 : 1;
    }
    if (!checkTarget.empty()) {
        const nemi::build::ToolEnv env = nemi::build::ToolEnv::current();
        nemi::build::ToolchainStatus st = nemi::build::checkToolchain(checkTarget, env);
        if (json) {
            Json j = st.toJson();
            j.set("toolchainsDir", Json::string(nemi::build::toolchainsDir(env).string()));
            std::cout << j.dump(2) << std::endl;
            return 0;
        }
        std::cout << st.table() << "каталог установки: " << nemi::build::toolchainsDir(env).string() << std::endl;
        if (!st.ok()) std::cout << nemi::build::machineLine(st) << std::endl;
        return st.ok() ? 0 : nemi::build::kExitMissingToolchain;
    }
    if (!installWhat.empty()) {
        std::string err = nemi::build::installToolchain(installWhat, nemi::build::ToolEnv::current(), info);
        if (err.empty()) { std::cout << "\nУстановка завершена." << std::endl; return 0; }
        std::stringstream ss(err);
        for (std::string l; std::getline(ss, l);) std::cout << "ОШИБКА: " << l << std::endl;
        return 1;
    }
    if (o.project.empty() || o.target.empty()) { usage(); return 2; }
    std::error_code ec;
    // --project takes the folder, its game.json or its .nemi / legacy .aiverse, .rtsproj (the file the editor opens)
    if (fs::is_regular_file(o.project, ec) && (o.project.extension() == ".nemi" || o.project.extension() == ".aiverse" || o.project.extension() == ".rtsproj" || o.project.filename() == "game.json"))
        o.project = fs::absolute(o.project, ec).parent_path();
    o.project = fs::canonical(o.project, ec);
    if (ec) die("папка проекта не найдена");
    o.engine = fs::canonical(o.engine, ec);
    if (ec || !fs::exists(o.engine / "engine" / "core" / "Fixed.h")) die("папка движка не найдена: " + o.engine.string());
    if (o.out.empty()) o.out = o.project / "Builds";   // inside the project (like Unity); never packed
    try {   // Studio's "MARKUP in Release" checkbox (game.json "markup.release"); read before the bridge checks
        if (Json::parseFile((o.project / "game.json").string())["markup"].getBool("release", false)) o.markupRelease = true;
        if (Json::parseFile((o.project / "game.json").string())["xr"].getBool("ar", false)) o.ar = true;
    } catch (const std::exception&) {}   // game.json errors are reported below
    if (o.markupRelease && o.config == "Release") {
        std::cout << "\033[1;31m  ВНИМАНИЕ: MARKUP в Release-сборке. В игре есть MARKUP, LivePatch (живые правки идущей игры)"
                     " и клиент Agent Bridge. Только для тестеров: не публикуйте эту сборку в магазинах и не"
                     " совмещайте с защищённой сборкой.\033[0m" << std::endl;
    }
    o.out = fs::absolute(o.out);
    if (o.markup) {
        // MARKUP is a Debug-only development tool: never compiled into Release.
        if (o.config != "Debug" && !o.markupRelease)
            die("--markup builds Debug only (MARKUP and the Agent Bridge stay out of Release): add --config Debug, or turn on \"MARKUP in Release\" (--markup-release / game.json markup.release)");
        fs::path home;
        if (!o.bridgeHome.empty()) home = o.bridgeHome;
        else if (const char* h = std::getenv("NEMI_BRIDGE_HOME"); h && *h) home = h;
#if defined(_WIN32)
        else if (const char* u = std::getenv("USERPROFILE")) home = nemi::userData(u, "agent-bridge");
#else
        else if (const char* u = std::getenv("HOME")) home = nemi::userData(u, "agent-bridge");
#endif
        o.bridgeHome = home;   // --install hands the pairing code over with the same bridge home
        Json prof;
        try { prof = Json::parseFile((home / "build.json").string()); }
        catch (const std::exception&) { die("--markup: no Agent Bridge profile in the bridge home; start the bridge first (tools/agent_bridge/run_bridge.py start --project <game>). A bridge started with run_bridge.py --home DIR: pass --bridge-home DIR or set NEMI_BRIDGE_HOME=DIR"); }
        if (o.bridgeOrigin.empty()) o.bridgeOrigin = prof.getStr("origin");
        if (o.bridgeBuild.empty()) o.bridgeBuild = prof.getStr("build");
        if (o.bridgeProject.empty()) o.bridgeProject = prof.getStr("project");
        if (o.bridgeCa.empty() && !prof.getStr("ca").empty()) o.bridgeCa = prof.getStr("ca");
        std::cout << "  MARKUP: Debug build with Send to Agent via " << o.bridgeOrigin << std::endl;
    }
    if (!o.bridgeCa.empty()) {
        std::error_code cec;
        const auto size = fs::file_size(o.bridgeCa, cec);
        if (cec || size == 0 || size > 16384 || o.bridgeOrigin.empty() ||
            readText(o.bridgeCa).rfind("-----BEGIN CERTIFICATE-----", 0) != 0)
            die("--bridge-ca: a PEM CA certificate (<=16 KiB) together with --bridge-origin is required");
    }
    if(!o.bridgeOrigin.empty()||!o.bridgeBuild.empty()||!o.bridgeProject.empty()) {
        if((o.config!="Debug"&&!o.markupRelease)||
           o.bridgeOrigin.size()>253||
           !std::regex_match(o.bridgeOrigin,std::regex("https://[A-Za-z0-9][A-Za-z0-9.-]*(:[0-9]{1,5})?"))||
           !std::regex_match(o.bridgeBuild,std::regex("[0-9a-f]{40}"))||
           !std::regex_match(o.bridgeProject,std::regex("[0-9a-f]{64}")))
            die("Agent Bridge requires Debug (or MARKUP in Release), HTTPS origin, build SHA and project hash");
    }
    if (o.config != "Debug" && o.config != "Release") die("--config должен быть Debug или Release");
    {   // intermediates moved to <out>/.temp: drop the old visible ones (caches written by earlier nemibuild)
        std::error_code ec;
        for (const char* old : {"_build", "_pack", "_audio", "_estimate"})
            if (fs::is_directory(o.out / old, ec)) { removeTree(o.out / old, ec); std::cout << "  убран старый промежуточный каталог " << (o.out / old).string() << std::endl; }
        fs::create_directories(tempDir(o), ec);
#if defined(_WIN32)
        SetFileAttributesW(tempDir(o).wstring().c_str(), GetFileAttributesW(tempDir(o).wstring().c_str()) | FILE_ATTRIBUTE_HIDDEN);   // dot folders aren't hidden by Explorer
#endif
    }

    Game g;
    try {
        Json m = Json::parseFile((o.project / "game.json").string());
        o.gameJson = m;
        g.name = m.getStr("name", g.name);
        g.id = m.getStr("id", g.id);
        g.version = m.getStr("version", g.version);
        g.build = int(m.getInt("build", 1));
        g.orientation = m.getStr("orientation", g.orientation);
        g.icon = m.getStr("icon", "icon.png");
        if (o.team.empty()) o.team = m.getStr("appleTeamId", "");
        if (!o.packLevel) o.packLevel = int(m["packaging"]["level"].integer(0));   // Build window setting
    } catch (const std::exception& e) {
        die(std::string("game.json: ") + e.what());
    }
    // Lockstep multiplayer needs the deterministic numeric mode, named explicitly (engine/net/lockstep/Lockstep.h).
    if (o.config == "Release") {
        const auto report = nemi::licenses::audit(o.project, true);
        if (report.getBool("blocked")) die("asset-licenses.json " + report["issues"].dump(-1));
        if (!report.getBool("ok")) info("asset-licenses.json " + report["issues"].dump(-1));
    }
    if (const auto mp = nemi::net::lockstep::checkProjectMultiplayer(o.gameJson); !mp.ok()) die("game.json: " + mp.error);
    else if (o.numericMode.empty()) o.numericMode = nemi::numericModeName(mp.numericMode);
    else if (mp.mode == nemi::net::lockstep::MultiplayerMode::Lockstep && o.numericMode != "deterministic")
        die("--numeric-mode float: game.json multiplayer.mode \"lockstep\" needs the deterministic numeric mode");

    // Protected build: generate the key material up front so the pack seal and the native build
    // (protectVar / cmakeVars) use the same one. Release only.
    if (protectionOn(o)) {
        if (o.config == "Debug") {
            if (o.protect) die("--protect: защищённая сборка только для Release (Debug — LivePatch / Agent Bridge / MARKUP); соберите с --config Release");
            o.protectSkip = true;
            info("защита из game.json не применяется: Debug-сборки не защищаются (только Release)");
        } else {
            if (markupReleaseOn(o))
                die("защищённая сборка несовместима с \"MARKUP в Release\": MARKUP, LivePatch и Agent Bridge открывают живые правки игры. Выключите одно из двух (game.json markup.release или protection.encryptAssets)");
            const std::string ks = keySourceOf(o);
            if (ks != "derived" && ks != "server") die("protection.keySource: ожидается \"derived\" (офлайн) или \"server\" (онлайн), получено \"" + ks + "\"");
            // A protected game reads only its own encrypted pack (no loose files), so it needs content.rpak.
            if (!o.pack) die("защищённая сборка: --no-pack несовместим с защитой (игра читает только свой зашифрованный content.rpak)");
            if (o.precompileMetal) die("защищённая сборка: --precompile-metal собирает с распакованным контентом и несовместим с защитой");
            protectedKey(o);   // eager: fills o.protectKey / keyReady
            o.keyLayout = nemi::pack::randomKeyLayout();
            {
                const nemi::pack::Key r = nemi::pack::randomKey();
                std::memcpy(&o.obfSeed, r.data(), sizeof o.obfSeed);
                o.obfSeed &= 0x7fffffffffffffffull;
                if (!o.obfSeed) o.obfSeed = 1;
            }
            if (ks == "server") {
                const std::string url = keyServerOf(o);
                if (!validKeyServer(url))
                    die("protection.keyServer: нужен адрес https://… сервера ключей (http допустим только для localhost / 127.0.0.1), получено \"" + url + "\"");
                const nemi::pack::Key a = nemi::pack::randomKey(), b = nemi::pack::randomKey();
                o.buildSecret = nemi::pack::randomKey();
                std::memcpy(o.buildId.data(), a.data(), o.buildId.size());
                std::memcpy(o.grantNonce.data(), b.data(), o.grantNonce.size());
            }
            info("защищённая сборка включена (keySource: " + ks + (stripOn(o) ? ", символы срезаются" : ", символы не срезаются") + ")");
        }
    }
    g.exe = sanitize(g.name);
    for (char c : g.id) if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '_')) die("id в game.json может содержать только латиницу, цифры, точки и _");
    if (serverKeyOn(o) && !o.estimate) writeKeyServerGrant(g, o);

    std::cout << "nemibuild: " << g.name << " " << g.version << " (" << g.id << ")\n"
              << "  проект: " << o.project.string() << "\n  движок: " << o.engine.string() << "\n  вывод:  " << o.out.string()
              << "\n  хост:   " << kHost << ", конфигурация " << o.config << std::endl;
    if (o.checkEngineModules) {
        const auto targets = o.target == "all" ? std::vector<std::string>{"macos", "ios", "android", "web", "windows", "linux"}
                                                : std::vector<std::string>{o.target};
        for (const auto& target : targets) {
            o.profile = target;
            const std::string flags = engineModuleVars(o);
            std::cout << target << ": " << (flags.find("NEMI_BUILD_STRATA") == std::string::npos ? "legacy defaults" : flags) << '\n';
        }
        return 0;
    }
    if (o.estimate) { // editor Build window: only the content as it would ship, per target
        std::vector<std::string> ts = o.target == "all" ? std::vector<std::string>{"macos", "ios", "android", "web", "windows", "linux"} : std::vector<std::string>{o.target};
        for (auto& t : ts) {
            o.profile = t;
            fs::path pack = contentPack(o);
            std::error_code e2;
            fs::create_directories(o.out / t, e2);
            nemi::pack::copyFileReplace(pack.parent_path() / "size-report.json", o.out / t / "size-report.json", e2);
            std::cout << "оценка " << t << ": " << (o.out / t / "size-report.json").string() << std::endl;
        }
        return 0;
    }
    try {
    nemi::build::collectProjectNotices(o.project, o.out, tempDir(o) / "project-notices.txt");
    std::vector<std::string> targets;
    if (o.target == "all") targets = {"macos", "ios", "android", "web", "windows", "linux"};
    else targets = {o.target};
    std::vector<std::string> missing;
    for (auto& t : targets) {
        o.profile = t;
        if (!ensureToolchain(t, o)) { missing.push_back(t); continue; }
        const auto noticePlugins = pluginsFor(o, t);
        const auto pluginNotices = nemi::build::writePluginNotices(noticePlugins, tempDir(o) / "notices" / t);
        std::string toolchainNotices;
        if (t == "android") {
            const fs::path ndk = nemi::build::tc::pathOf(nemi::fledge::androidNdk(nemi::build::tc::machine(nemi::build::ToolEnv::current())));
            for (const char* name : {"NOTICE", "NOTICE.toolchain"}) if (fs::exists(ndk / name)) {
                if (!toolchainNotices.empty()) toolchainNotices += ";";
                toolchainNotices += (ndk / name).string();
            }
        }
        mustRun("cmake -DNEMI_NOTICE_ROOT=" + quote(o.engine) +
                " -DNEMI_NOTICE_OUTPUT=" + quote(o.out / t / "THIRD_PARTY_NOTICES.txt") +
                " -DNEMI_PROJECT_NOTICES=" + quote(tempDir(o) / "project-notices.txt") +
                " -DNEMI_PLUGIN_NOTICES=" + quote(pluginNotices) +
                " -DNEMI_TOOLCHAIN_NOTICES=" + quote(toolchainNotices) +
                " -P " + quote(o.engine / "platform" / "cmake" / "GenerateNotices.cmake"));
        buildTarget(g, o, t);
    }
    if (!missing.empty()) {
        std::string list;
        for (auto& t : missing) list += " " + t;
        std::cout << "\nСборка НЕ завершена: не хватает инструментов для" << list << std::endl;
        return nemi::build::kExitMissingToolchain;
    }
    std::cout << "\nСборка завершена." << std::endl;
    } catch (const std::exception& e) { die(e.what()); }
    return 0;
}
