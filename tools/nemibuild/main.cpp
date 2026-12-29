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
#include "engine/data/JsonCompose.h"
#include "engine/net/lockstep/ProjectMultiplayer.h"
#include "Notices.h"
#include "engine/platform/EngineDir.h"
#include "engine/platform/GpuSettings.h"
#include "engine/core/ApiVersion.h"
#include "tools/migrate/ProjectMigrate.h"
#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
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

// What command.fdg read from the command line and the game, under the names of the flags without dashes, and what C++ makes of it.
struct Options {
    std::map<std::string, std::string> facts;
    const std::string& at(const char* name) const {
        static const std::string none;
        const auto it = facts.find(name);
        return it == facts.end() ? none : it->second;
    }
    bool is(const char* name) const { return at(name) == "1"; }
    int number(const char* name) const { return std::atoi(at(name).c_str()); }
    fs::path path(const char* name) const { return nemi::build::tc::pathOf(at(name)); }

    Json gameJson;
    std::map<std::string, fs::path> packFiles; // atlas + audio + split settings key -> built pack (shared by targets with equal settings)
    std::map<std::string, fs::path> staged;    // game folder with audio re-encoded, per audio profile
    // Protected build, made once for the whole command ("make keys"): the plaintext key seals the resource pack; the scrambled form is
    // compiled into the game binary.
    nemi::pack::Key protectKey{};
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
        const auto folder = o.path("project").generic_u8string();
        return nemi::fledge::ProjectUse(std::string(folder.begin(), folder.end()), o.gameJson.dump(-1));
    }();
    use.target(o.at("profile"));
    return use;
}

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

fs::path tempDir(const Options& o) { return o.path("temp"); } // hidden, for what only the build needs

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
    try { m = Json::parseFile((o.path("project") / "game.json").string()); } catch (const std::exception&) { return; }
    const Json& imports = m["imports"];
    if (imports.size() == 0) return;
    nemi::pack::UnpackerRegistry reg;
    reg.addDefaultDirs(o.path("engine").string(), o.path("project").string());
    for (auto& e : reg.errors()) info("предупреждение: плагин пропущен: " + e);
    for (auto& im : imports.items()) {
        std::string src = im.getStr("source");
        if (src.empty()) die("game.json: imports: у элемента нет \"source\"");
        fs::path path = expandPath(src, o.path("project"));
        std::error_code ec;
        if (!fs::exists(path, ec)) {
            if (im.getBool("optional")) { info("импорт пропущен (нет файла): " + path.string()); notes.push_back("пропущен импорт: " + src); continue; }
            die("game.json: imports: не найден " + path.string() + " (добавьте \"optional\": true, если его может не быть)");
        }
        // An archive kept inside the game folder must not also land in the pack as a raw file.
        fs::path rel = fs::relative(path, o.path("project"), ec);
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
        nemi::atlas::AtlasConfig c = nemi::atlas::AtlasConfig::fromGame(o.gameJson, o.at("profile"));
        if (o.is("no atlas")) c.enabled = false;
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
        const Json rules = nemi::readComposedJson((o.path("project") / o.gameJson.getStr("rules", "rules.json")).string(), nemi::fileReader());
        return nemi::fledge::namedFiles(rules.dump(-1), nemi::fledge::Names::SheetsOfRules);
    } catch (const std::exception&) { return {}; }
}

SplitConfig splitConfig(const Options& o) {
    using nemi::fledge::Names;
    SplitConfig c;
    const std::string game = o.gameJson.dump(-1);
    const nemi::fledge::SplitWords words{o.at("chunk size"), o.at("base size"), o.at("total size"), o.at("split").empty() ? -1 : o.number("split"), o.is("fill base") ? 1 : -1};
    try {
        c.enabled = nemi::fledge::splitsPack(game, o.at("profile"), words);
        if (!c.enabled) return c;
        std::vector<std::string> needed;
        if (const Json& maps = o.gameJson["maps"]; maps.size() > 0) {
            needed.push_back(maps[size_t(0)].getStr("file"));
            for (const Names what : {Names::TilesetOfMap, Names::AtlasOfTileset}) { // the map, then its tileset
                const auto named = nemi::fledge::namedFiles(readText(o.path("project") / needed.back()), what);
                if (named.empty()) break;
                needed.push_back(named[0]);
            }
        }
        for (auto& sheet : spriteSheets(o)) needed.push_back(sheet);
        auto s = nemi::fledge::packSplit(game, o.at("profile"), words, nemi::build::splashBaseFiles(o.gameJson), needed);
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
    if (o.at("audio") == "off") return "off";
    return o.at("audio") == "auto" ? nemi::audiopack::profileForTarget(o.at("profile")) : o.at("audio");
}

// The game folder as it ships for the current target: a copy with sounds and music re-encoded
// for its audio profile (once per profile), or the project itself with --audio off.
fs::path gameContent(Options& o) {
    const std::string profile = audioProfile(o);
    if (profile == "off") return o.path("project");
    if (auto it = o.staged.find(profile); it != o.staged.end()) return it->second;
    step("Звук: сжатие для профиля " + profile);
    const fs::path dir = tempDir(o) / "audio" / profile;
    nemi::audiopack::Report report;
    std::string err;
    if (!nemi::audiopack::stageGame(o.path("project").string(), dir.string(), profile, report, &err)) die(err);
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
    std::string k = p["files"].dump(-1) + "|" + p["targets"][o.at("profile")]["files"].dump(-1);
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

fs::path contentPack(Options& o) {
    nemi::atlas::AtlasConfig ac = atlasConfig(o);
    SplitConfig sc = splitConfig(o);
    const std::string audio = audioProfile(o), key = ac.key() + "|" + audio + "|" + sc.key() + "|" + fileRulesKey(o);
    if (auto it = o.packFiles.find(key); it != o.packFiles.end()) return it->second;
    const fs::path game = gameContent(o);
    step("Контент: сборка ресурс-пака" + (ac.key() == "off" ? std::string() : " (атласы: " + o.at("profile") + ", страница до " + std::to_string(ac.pack.maxPage) + ")") +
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
        if (Json::parseFile((o.path("project") / "game.json").string()).getBool("external")) w.markExternal();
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
        (!sceneClient(o) && w.addDirectory((o.path("engine") / "engine" / "assets").string(), "engine", engineRules, &err) < 0))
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
    for (auto it = fs::directory_iterator(o.path("project") / "tilesets", e3); !e3 && it != fs::directory_iterator(); it.increment(e3))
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
    if (!nemi::build::applyFileRules(w, o.gameJson.dump(-1), o.at("profile"), levelRules, fr, &err, fixedImages, &tcx)) die(err);
    for (auto& m : fr.warnings) info("предупреждение: " + m);
    for (auto& it : fr.items) info("файл " + it.path + ": " + it.what + (it.after ? " (" + nemi::pack::formatBytes(it.before) + " → " + nemi::pack::formatBytes(it.after) + ")" : ""));
    nemi::atlas::AtlasStats as;
    if (!nemi::atlas::applyAtlas(w, ac, as, &err)) die(err);
    for (const auto& path : fixedImages) as.resizeFixes.erase(path);
    for (auto& m : as.warnings) info("предупреждение: " + m);
    nemi::pack::WriteOptions wo;
    wo.level = o.number("pack level") ? o.number("pack level") : (o.at("config") == "Debug" ? 3 : 9);
    wo.threads = unsigned(std::strtoul(o.at("jobs").c_str(), nullptr, 10));
    wo.levelRules = levelRules;
    if (o.is("protected")) { wo.encrypt = true; wo.key = o.protectKey; info("защищённая сборка: ресурсы шифруются (keySource: " + o.at("key source") + ")"); }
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
              nemi::fledge::packJson(packReport(st, fr, o.at("profile"), wo.level), as.summary(), sc.enabled ? &split : nullptr) + "\n");
    o.packFiles[key] = out;
    return out;
}

// Places the content next to a packaged game: content.rpak, or the loose folders with --no-pack.
void placeContent(Options& o, const fs::path& contentDir) {
    if (o.is("pack")) {
        fs::create_directories(contentDir);
        copyFile(contentPack(o), contentDir / "content.rpak");
    } else {
        copyDir(gameContent(o), contentDir);
        std::error_code ec;
        fs::remove(contentDir / nemi::fledge::kWebGpuPackPath, ec);   // as in the pack
        if (!sceneClient(o)) {
            copyDir(o.path("engine") / "engine" / "assets", contentDir / "engine");
            if (!used(o).engineMaterials()) fs::remove_all(contentDir / "engine" / "materials", ec);   // as in the pack
            if (!used(o).physisFx()) fs::remove_all(contentDir / "engine" / "fx" / "physis", ec);              // as in the pack
        }
    }
}

std::string byteList(const uint8_t* data, size_t size);
// The content pack of the target, plus (protected build, Stage 5) NEMI_PROTECT_CONTENT: the pack's TOC digest,
// so the binary accepts only its own pack. Empty clears a cached value on reconfigure.
std::string packVar(Options& o) {
    if (!o.is("pack")) return " -DNEMI_CONTENT_PACK= -DNEMI_PROTECT_CONTENT=";
    const fs::path pack = contentPack(o);
    std::string out = " -DNEMI_CONTENT_PACK=" + quote(pack), digest;
    if (o.is("protected")) {
        std::string err;
        auto p = nemi::pack::Pack::openFile(pack.string(), &o.protectKey, &err);   // the TOC is sealed too
        if (!p) die("защищённая сборка: не открыть ресурс-пак для привязки: " + err);
        if (!p->encrypted()) die("защищённая сборка: ресурс-пак не зашифрован");
        digest = byteList(p->tocDigest().data(), p->tocDigest().size());
    }
    return out + " -DNEMI_PROTECT_CONTENT=" + digest;
}

// Protected build (docs/protected-build.md): "protected", "strip", "key source" and "key server" are only set for one.
bool serverKeyOn(const Options& o) { return o.at("key source") == "server"; }
void makeKeys(Options& o) {
    o.protectKey = nemi::pack::randomKey();
    o.keyLayout = nemi::pack::randomKeyLayout();
    const nemi::pack::Key r = nemi::pack::randomKey();
    std::memcpy(&o.obfSeed, r.data(), sizeof o.obfSeed);
    o.obfSeed &= 0x7fffffffffffffffull;
    if (!o.obfSeed) o.obfSeed = 1;
    if (!serverKeyOn(o)) return;
    const nemi::pack::Key a = nemi::pack::randomKey(), b = nemi::pack::randomKey();
    o.buildSecret = nemi::pack::randomKey();
    std::memcpy(o.buildId.data(), a.data(), o.buildId.size());
    std::memcpy(o.grantNonce.data(), b.data(), o.grantNonce.size());
}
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
std::string protectVar(const Options& o) {
    std::string out = std::string(" -DNEMI_PROTECT_STRIP=") + (o.is("strip") ? "ON" : "OFF");
    std::string key, url, build, kcv, cache, share, perm, antiDebug;
    if (o.is("protected")) {
        share = byteList(o.keyLayout.share.data(), o.keyLayout.share.size());
        perm = byteList(o.keyLayout.perm.data(), o.keyLayout.perm.size());
        antiDebug = o.gameJson["protection"].getBool("antiDebug", false) ? "1" : "0";
        if (serverKeyOn(o)) {
            const nemi::pack::Key s = nemi::pack::wrapBuildKey(o.buildSecret, o.keyLayout);
            key = byteList(s.data(), s.size());
            std::string u = o.at("key server");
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
    if (o.is("protected") && o.gameJson["protection"].getBool("obfuscateCode", true)) {
        char b[24];
        std::snprintf(b, sizeof b, "0x%016llx", static_cast<unsigned long long>(o.obfSeed));
        seed = b;
    }
    out += " -DNEMI_PROTECT_OBF_SEED=" + seed;
    return out;
}
// Explicit optional engine modules for packaged clients. Without a declaration
// preserve the historical CMake defaults; an empty array selects none.
static std::string engineModuleSelection(const Options& o);
// Simulation numeric mode of the whole build (docs/numeric-mode.md) plus the module selection. Always explicit, so a
// reused CMake cache follows the project: --numeric-mode, else game.json simulation.numericMode, else float.
std::string engineModuleVars(const Options& o) {
    const bool meshPhysics=!sceneClient(o)&&used(o).meshPhysics();
    return " -DNEMI_NUMERIC_MODE=" + (o.at("numeric mode").empty() ? std::string("float") : o.at("numeric mode")) +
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
    try { return nemi::fledge::smallBuild(o.gameJson.dump(-1), o.at("profile"), o.at("config")); }
    catch (const std::exception& e) { die(e.what()); }
}
std::string androidAbiFilters(const Options& o) {
    try { return nemi::fledge::androidAbiFilters(o.gameJson.dump(-1), o.at("config")); }
    catch (const std::exception& e) { die(e.what()); }
}
// The last options of CMake, always there too.
std::string lookVars(const Options& o) {
    for (const std::string& problem : nemi::platform::gpuSettingsProblems(o.gameJson["gpu"])) die("game.json " + problem);
    return " -DNEMI_SPLASH_BACKGROUND=" + nemi::build::splashBackgroundHex(o.gameJson) +   // window colour before the first frame
           " -DNEMI_GPU_PREFERENCE=" + nemi::gfx::gpuPreferenceName(nemi::platform::gpuPreferenceFor(o.gameJson, o.at("profile")));   // docs/gpu-choice.md
}

void writeKeyServerGrant(const Options& o) {
    namespace pk = nemi::pack;
    const pk::ServerGrant grant{o.grantNonce, pk::wrapServerKey(o.buildSecret, o.buildId, o.grantNonce, o.protectKey)};
    const std::string build = pk::toHex(o.buildId.data(), o.buildId.size());
    Json j = Json::object();
    j.set("schema", Json::number(int64_t(1)));
    j.set("game", Json::string(o.at("id")));
    j.set("version", Json::string(o.at("version")));
    j.set("buildNumber", Json::number(int64_t(o.number("build"))));
    j.set("build", Json::string(build));
    j.set("nonce", Json::string(pk::toHex(grant.nonce.data(), grant.nonce.size())));
    j.set("wrapped", Json::string(pk::toHex(grant.wrapped.data(), grant.wrapped.size())));
    j.set("keyServer", Json::string(o.at("key server")));
    j.set("note", Json::string("Upload to your key server (docs/protected-build.md). Do not ship this file with the game."));
    const fs::path dir = o.path("out") / "protected-keys";
    fs::create_directories(dir);
    const fs::path file = dir / (o.at("id") + "-" + o.at("version") + "-" + o.at("build") + "-" + build.substr(0, 8) + ".json");
    writeText(file, j.dump(2) + "\n");
    info("онлайн-ключ: выдача для сервера ключей — " + file.string() + " (загрузите на свой сервер; не публикуйте вместе с игрой)");
}

// ------------------------------------------------------------------ icons + launch screens
// game.json "icons" / "splash" -> per-platform files (tools/nemibuild/Branding.cpp, tools/branding).
nemi::build::BrandingContext branding(const Options& o) {
    return {o.path("project"), o.gameJson, o.at("name"), o.at("exe"), o.at("id"), o.at("orientation")};
}

// ------------------------------------------------------------------ source export
// Copies everything the runtime needs into `dst` so the generated project is self-contained.
// Keep the folder list a literal in this loop: tests/tests_services_build.inc and tests/libraries/*.py read it.
void exportSources(const Options& o, const fs::path& dst) {
    for (const char* d : {"engine", "third_party", "platform", "libraries"}) copyDir(o.path("engine") / d, dst / d);
    copyDir(o.path("engine") / "apps" / "client", dst / "apps" / "client");
    // Actor projects compile apps/actor/client.cpp into the game client (engine/actor/CMakeLists.txt), voxel projects
    // the game code of games/voxel-sandbox (its native/CMakeLists.txt; the root CMakeLists adds it when it is there).
    if (fs::exists(o.path("engine") / "apps" / "actor")) copyDir(o.path("engine") / "apps" / "actor", dst / "apps" / "actor");
    if (o.gameJson.getStr("module") == "voxel") {
        const fs::path voxel = fs::path("games") / "voxel-sandbox";
        if (!fs::exists(o.path("engine") / voxel / "native" / "CMakeLists.txt")) die("проект модуля voxel: в папке движка нет games/voxel-sandbox");
        copyDir(o.path("engine") / voxel, dst / voxel);
    }
    if(fs::exists(o.path("engine") / "tools" / "metal")) copyDir(o.path("engine") / "tools" / "metal", dst / "tools" / "metal"); // optional post-link shader compilation
    // The root CMakeLists always adds nemi_project_migrate (project format migrations, docs/api-versioning.md).
    if (fs::exists(o.path("engine") / "tools" / "migrate")) copyDir(o.path("engine") / "tools" / "migrate", dst / "tools" / "migrate");
    // Desktop exports also get nemi_speech_say (root CMakeLists, editor-time voice line provider).
    if (fs::exists(o.path("engine") / "tools" / "speech" / "say.cpp")) copyFile(o.path("engine") / "tools" / "speech" / "say.cpp", dst / "tools" / "speech" / "say.cpp");
    // Every exported nemi_engine runs the same strict check, even with tests disabled.
    const fs::path ecsCheck = "tools/ecs/check_ecs.py";
    copyFile(o.path("engine") / ecsCheck, dst / ecsCheck);
    copyFile(o.path("engine") / "CMakeLists.txt", dst / "CMakeLists.txt");
    copyFile(o.path("engine") / "LICENSE", dst / "LICENSE");
    copyFile(tempDir(o) / "project-notices.txt", dst / "project-notices.txt");
    // Source exports must retain compiled modules even when runtime data is packed.
    if (fs::exists(o.path("project") / "native" / "CMakeLists.txt"))
        copyDir(o.path("project") / "native", dst / "native");
}

// Native plugins for a target: report what goes in and write plugins.cmake into `dir`.
nemi::build::PluginSet pluginsFor(const Options& o, const std::string& platform) {
    nemi::build::PluginSet set = nemi::build::loadPlugins(o.path("engine"), o.path("project"), readText(o.path("project") / "game.json"), platform, o.at("plugins"));
    for (auto& n : set.notes) info("плагин: " + n);
    return set;
}
// Shared libraries of desktop SDK plugins (steam_api64.dll, libsteam_api.so) next to the executable.
void copyPluginRuntime(const Options& o, const std::string& platform, const fs::path& dir) {
    nemi::build::PluginSet set = nemi::build::loadPlugins(o.path("engine"), o.path("project"), readText(o.path("project") / "game.json"), platform, o.at("plugins"));
    for (const fs::path& f : nemi::build::runtimeFiles(set))
        fs::copy_file(f, dir / f.filename(), fs::copy_options::overwrite_existing);
}

// ------------------------------------------------------------------ targets
// Web + online key: platform/web/protect-activate.js with this build's config, linked with --pre-js. The page
// activates with the key server before main() (the URL and build id are public anyway: the request shows them).
std::string webProtectVar(const Options& o, const fs::path& bdir) {
    if (!serverKeyOn(o)) return " -DNEMI_WEB_PRE_JS=";
    Json cfg = Json::object();
    cfg.set("url", Json::string(o.at("key server")));
    cfg.set("build", Json::string(nemi::pack::toHex(o.buildId.data(), o.buildId.size())));
    cfg.set("game", Json::string(o.at("id")));
    cfg.set("cache", Json::fromBool(o.gameJson["protection"].getBool("offlineAfterActivation", true)));
    std::string js = readText(o.path("engine") / "platform" / "web" / "protect-activate.js");
    const std::string marker = "/*NEMI_PROTECT_CONFIG*/null";
    if (js.find(marker) == std::string::npos) die("platform/web/protect-activate.js: нет метки конфигурации");
    js = replaceAll(js, marker, cfg.dump());
    const fs::path out = bdir / "gen" / "protect-activate.js";
    std::error_code ec;
    fs::create_directories(out.parent_path(), ec);
    writeText(out, js);
    info("Web: онлайн-ключ — страница активируется на " + o.at("key server") + " до старта игры (серверу нужен CORS для домена игры)");
    return " -DNEMI_WEB_PRE_JS=" + quote(out);
}

std::string brand(const std::string& target, const nemi::build::BrandingContext& c, const fs::path& dir) {
    using namespace nemi::build;
    (target == "macos" ? brandMac : target == "ios" ? brandIOS : target == "android" ? brandAndroid : target == "web" ? brandWeb :
     target == "windows" ? brandWindows : brandLinux)(c, dir, info);
    return {};
}

void printVersion(bool json) { // build/api-version-policy: one API version for native ABI, Lua, MCP, plugins and projects
    if (!json) {
        std::cout << "Nemi " << NEMI_ENGINE_VERSION << " (API " << nemi::kApiVersionString << ", project format "
                  << nemi::migrate::currentProjectFormat() << ")" << std::endl;
        return;
    }
    Json j = Json::object();
    j.set("engine", Json::string(NEMI_ENGINE_VERSION));
    j.set("apiVersion", Json::string(nemi::kApiVersionString));
    j.set("projectFormat", Json::number(int64_t(nemi::migrate::currentProjectFormat())));
    std::cout << j.dump(2) << std::endl;
}

// Same library as the MCP operation project_migrate (build/project-migrate-5). Gives an empty text if all went well.
std::string migrate(const Options& o) {
    const nemi::migrate::MigrationReport rep = nemi::migrate::migrateProject(o.path("project"), o.is("dry run"), NEMI_ENGINE_VERSION);
    if (o.is("json")) std::cout << rep.toJson().dump(2) << std::endl;
    else std::cout << rep.text() << std::flush;
    return rep.errors.empty() ? "" : "failed";
}

std::string readGame(Options& o) {
    try { o.gameJson = Json::parseFile((o.path("project") / "game.json").string()); }
    catch (const std::exception& e) { die(std::string("game.json: ") + e.what()); }
    return o.gameJson.dump(-1);
}

void checkLicenses(const Options& o) {
    const auto report = nemi::licenses::audit(o.path("project"), true);
    if (report.getBool("blocked")) die("asset-licenses.json " + report["issues"].dump(-1));
    if (!report.getBool("ok")) info("asset-licenses.json " + report["issues"].dump(-1));
}

// The mode that the game asks for; " lockstep" after it: it must be the deterministic one.
std::string numericMode(const Options& o) {
    const auto mp = nemi::net::lockstep::checkProjectMultiplayer(o.gameJson);
    if (!mp.ok()) die("game.json: " + mp.error);
    return std::string(nemi::numericModeName(mp.numericMode)) + (mp.mode == nemi::net::lockstep::MultiplayerMode::Lockstep ? " lockstep" : "");
}

} // namespace

// The command itself is tools/nemibuild/fledge/command.fdg, the builds are platforms.fdg; here is what they ask for.
int main(int argc, char** argv) {
    namespace nb = nemi::build;
    using nb::tc::pathOf, nb::tc::utf8;
    Options o;
    const auto yes = [](bool on) { return std::string(on ? "1" : ""); };
    const auto game = [&] { return o.gameJson.dump(-1); };
    nb::PluginSet plugins;
    std::map<std::string, nemi::fledge::WebGraphicsPlan> graphics; // of a target
    const auto web = [&]() -> nemi::fledge::WebGraphicsPlan& {
        auto& made = graphics[o.at("profile")];
        if (made.note.empty()) made = nemi::fledge::webGraphicsPlan(game(), o.path("project"));
        return made;
    };
    // An empty answer where there is something to do and nothing to say.
    using Answer = std::function<std::string(const std::string&, const std::string&)>;
    const std::map<std::string, Answer> answers = {
        {"set", [&](auto& name, auto& text) { o.facts[name] = text; return ""; }},
        {"version", [&](auto&, auto&) { printVersion(o.is("json")); return ""; }},
        {"migrate", [&](auto&, auto&) { return migrate(o); }},
        {"java", [&](auto&, auto&) { return nb::tc::javaBehind(nb::ToolEnv::current()); }},
        {"install tools", [&](auto& what, auto&) { return nb::installToolchain(what, nb::ToolEnv::current(), info); }},
        {"full path", [&](auto& path, auto&) { return utf8(fs::absolute(pathOf(path))); }},
        {"real path", [&](auto& path, auto&) { std::error_code ec; const fs::path p = fs::canonical(pathOf(path), ec); return ec ? std::string() : utf8(p); }},
        {"hide", [&](auto& path, auto&) {
#if defined(_WIN32)
            const std::wstring dir = pathOf(path).wstring();
            SetFileAttributesW(dir.c_str(), GetFileAttributesW(dir.c_str()) | FILE_ATTRIBUTE_HIDDEN);
#else
            (void)path;
#endif
            return "";
        }},
        {"remove", [&](auto& path, auto&) { removeTree(pathOf(path)); return ""; }},
        {"game", [&](auto&, auto&) { return readGame(o); }},
        {"licenses", [&](auto&, auto&) { checkLicenses(o); return ""; }},
        {"numeric mode", [&](auto&, auto&) { return numericMode(o); }},
        {"is key server", [&](auto& url, auto&) { return yes(nemi::pack::validKeyServerUrl(url)); }},
        {"make keys", [&](auto&, auto&) { makeKeys(o); return ""; }},
        {"key grant", [&](auto&, auto&) { writeKeyServerGrant(o); return ""; }},
        {"small", [&](auto&, auto&) { return yes(releaseSizeOn(o)); }},
        {"project notices", [&](auto& file, auto&) { nb::collectProjectNotices(o.path("project"), o.path("out"), pathOf(file)); return ""; }},
        {"plugin notices", [&](auto& target, auto& dir) { return utf8(nb::writePluginNotices(pluginsFor(o, target), pathOf(dir))); }},
        {"content pack", [&](auto&, auto&) { return utf8(contentPack(o)); }},
        {"pack folder", [&](auto&, auto&) { return utf8(packDir(o)); }},
        {"audio profile", [&](auto&, auto&) { return audioProfile(o); }},
        {"brand", [&](auto& what, auto& dir) { return brand(what, branding(o), pathOf(dir)); }},
        {"export", [&](auto& dir, auto&) { exportSources(o, pathOf(dir)); return ""; }},
        {"place", [&](auto& dir, auto&) { placeContent(o, pathOf(dir)); return ""; }},
        {"content", [&](auto&, auto&) { return utf8(gameContent(o)); }},
        {"module options", [&](auto&, auto&) { return engineModuleVars(o); }},
        {"protect options", [&](auto&, auto&) { return protectVar(o); }},
        {"look options", [&](auto&, auto&) { return lookVars(o); }},
        {"pack options", [&](auto&, auto&) { return packVar(o); }},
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
        {"web exceptions", [&](auto&, auto&) { return nemi::fledge::webExceptions(game()); }},
        {"web warmup", [&](auto&, auto&) { return nemi::fledge::webShaderWarmup(game(), o.at("shader warmup")); }},
        {"web graphics", [&](auto&, auto&) { return web().note; }},
        {"web graphics options", [&](auto&, auto&) { return web().cmakeVars(); }},
        {"web key options", [&](auto& dir, auto&) { return webProtectVar(o, pathOf(dir)); }},
        {"web plugins", [&](auto& dir, auto&) { nb::installWebPlugins(plugins, pathOf(dir)); return ""; }},
        {"splash colour", [&](auto&, auto&) { return nb::splashBackgroundHex(o.gameJson); }},
    };
    nemi::fledge::PlatformWork work;
    work.machine = nb::tc::machine(nb::ToolEnv::current());
    work.facts = {{"engine", utf8(nemi::platform::resolveEngineDir(NEMI_SOURCE_DIR, argc > 0 ? argv[0] : nullptr))},
                  {"jobs", std::to_string(std::max(2u, std::thread::hardware_concurrency()))},
                  {"memory", std::to_string(physicalMemoryGiB())}};
    o.facts = work.facts;
    work.say = [](const std::string& line) { std::cout << line << std::endl; };
    work.run = [](const std::string& line) { return shell(pathOf(line).string()); };
    work.ask = [&](const std::string& what, const std::string& a, const std::string& b) -> std::string {
        try { return answers.at(what)(a, b); }
        catch (const std::exception& e) { die(e.what()); }
    };
    std::vector<std::string> args;
    for (int i = 1; i < argc; ++i) args.push_back(utf8(fs::path(argv[i])));
    try { return nemi::fledge::buildCommand(work, args); }
    catch (const std::exception& e) { die(e.what()); }
}
