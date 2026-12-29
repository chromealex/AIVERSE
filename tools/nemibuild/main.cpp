// nemibuild — packages a game (content folder with game.json) for every platform.
//
//   nemibuild --project <project dir or .nemi> --target <macos|ios|android|web|windows|linux|all>
//            [--engine <engine dir>] [--out <dir>] [--config Debug|Release]
//            [--generate-only] [--team <Apple team id>] [--jobs N] [--portable-paths] [--numeric-mode M]
//            [--no-pack] [--pack-level N] [--no-atlas] [--audio auto|off|desktop|mobile|web]
//            [--split | --no-split] [--chunk-size 8MB] [--base-size 40MB] [--total-size 1GB] [--fill-base]
//
// Split builds (game.json "packaging", see content_pack.fdg): the app ships only the base pack with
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
#include <optional>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "engine/data/Json.h"
#include "engine/data/AssetLicenses.h"
#include "engine/pack/Pack.h"
#include "engine/pack/PackWriter.h"
#include "engine/pack/ProtectedKey.h"
#include "tools/branding/BrandImage.h"
#include "tools/nemibuild/Unpackers.h"
#include "tools/atlas/AtlasBuild.h"
#include "tools/audiopack/AudioPack.h"
#include "ShellPath.h"
#include "tools/nemibuild/FileRules.h"
#include "tools/nemibuild/TextureCompress.h"
#include "tools/nemibuild/fledge/Platforms.h"
#include "tools/nemibuild/Toolchains.h"
#include "tools/nemibuild/ToolchainUtil.h"
#include "apps/editor/fledge/BuildReport.h"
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

// ------------------------------------------------------------------ content pack
// The pack that content_pack.fdg makes, step by step: the answers to its questions "pack ...". Lists have \x1f between their texts.
class Packing {
public:
    explicit Packing(const Options& options) : o(options) {}
    using Texts = std::vector<std::string>;
    static std::string joined(const Texts& all) {
        std::string out;
        for (const auto& s : all) (out += s) += '\x1f';
        if (!out.empty()) out.pop_back();
        return out;
    }
    static Texts parts(const std::string& s) {
        Texts out;
        std::stringstream ss(s);
        for (std::string x; std::getline(ss, x, '\x1f');) out.push_back(x);
        if (!s.empty() && s.back() == '\x1f') out.emplace_back();
        return out;
    }

    std::string atlasKey() { const auto c = atlas(); return joined({c.key(), std::to_string(c.pack.maxPage)}); }
    std::string start() { made = {}; return {}; }
    std::string external() { made.w.markExternal(); return {}; }
    std::string readers() {
        made.readers.emplace().addDefaultDirs(o.at("engine"), o.at("project"));
        return joined(made.readers->errors());
    }
    std::string archive(const std::string& path, const std::string& how) {
        const Texts said = parts(how); // its name in game.json, format, prefix, external, patterns
        nemi::pack::ImportOptions io;
        io.format = said.at(1);
        io.prefix = said.at(2);
        io.external = said.at(3) == "1";
        io.include.assign(said.begin() + 4, said.end());
        nemi::pack::ImportResult r;
        if (!nemi::pack::importArchive(*made.readers, path, io, made.w, &r, &err)) die("импорт " + said[0] + ": " + err);
        return joined({r.format, std::to_string(r.files), r.external ? "1" : ""});
    }
    std::string folder(const std::string& dir, const char* prefix, const std::string& without) {
        nemi::pack::IgnoreRules rules;
        for (const auto& x : parts(without)) rules.add(x);
        must(made.w.addDirectory(dir, prefix, rules, &err) >= 0);
        return {};
    }
    std::string files() const { return joined(made.w.paths()); }
    std::string text(const std::string& path) const { std::string s; return made.w.readInput(path, s) ? s : std::string(); }
    // Formats that the game cannot read (.blend, .lwo, .x, ...) ship as glTF (tools/models/ModelConvert.h).
    std::string models() {
        nemi::models::ConvertReport r;
        must(nemi::models::applyModelConversion(made.w, r, &err));
        Texts out{std::to_string(r.items.size())};
        for (const auto& it : r.items) for (const auto& s : {std::string(it.ok ? "1" : ""), it.path, it.result}) out.push_back(s);
        out.insert(out.end(), r.warnings.begin(), r.warnings.end());
        return joined(out);
    }
    std::string fileRules(const std::string& fixed) {
        nemi::build::TextureCompressContext tcx; // ASTC for "compress" rules (mobile targets)
        tcx.encoder = nemi::build::findAstcenc();
        tcx.cacheDir = (o.path("temp") / "astc-cache").string();
        tcx.tmpDir = (o.path("temp") / "astc-tmp").string();
        auto& r = made.rules;
        must(nemi::build::applyFileRules(made.w, o.gameJson.dump(-1), o.at("profile"), made.levels, r, &err, parts(fixed), &tcx));
        Texts out{std::to_string(r.items.size())};
        for (const auto& it : r.items) for (const auto& s : {it.path, it.what, std::to_string(it.before), std::to_string(it.after)}) out.push_back(s);
        out.insert(out.end(), r.warnings.begin(), r.warnings.end());
        return joined(out);
    }
    std::string atlases(const std::string& fixed) {
        must(nemi::atlas::applyAtlas(made.w, atlas(), made.pages, &err));
        for (const auto& path : parts(fixed)) made.pages.resizeFixes.erase(path);
        return joined(made.pages.warnings);
    }
    std::string write(const std::string& file, const std::string& how) {
        const Texts said = parts(how); // level; for a split pack: sizes of a part, the base and all, whether to fill the base, its patterns, the order
        nemi::pack::WriteOptions wo;
        wo.level = made.level = std::atoi(said.at(0).c_str());
        wo.threads = unsigned(std::strtoul(o.at("jobs").c_str(), nullptr, 10));
        wo.levelRules = made.levels;
        if (o.is("protected")) wo.encrypt = true, wo.key = o.protectKey;
        nemi::pack::WriteStats& st = made.stats;
        nemi::pack::SplitResult& sr = made.split;
        if (said.size() > 1) {
            nemi::pack::SplitOptions so;
            so.chunkSize = made.chunk = std::stoull(said.at(1));
            so.baseSize = std::stoull(said.at(2));
            so.totalBudget = std::stoull(said.at(3));
            so.fillBase = said.at(4) == "1";
            const auto order = said.begin() + 6 + std::stol(said.at(5));
            so.base.assign(said.begin() + 6, order);
            so.priority.assign(order, said.end());
            must(made.w.writeSplitFiles(file, (fs::path(file).parent_path() / "chunks").string(), wo, so, &st, &sr, &err));
        } else {
            must(made.w.write(file, wo, &st, &err));
        }
        nemi::atlas::finishStats(made.pages, st);
        char content[17];
        std::snprintf(content, sizeof content, "%016llx", static_cast<unsigned long long>(st.contentHash));
        Texts out{content, nemi::pack::sizeReport(st, 15) + made.pages.report(), made.w.external() ? "1" : "", std::to_string(sr.baseBytes),
                  std::to_string(sr.totalBytes), std::to_string(sr.chunks.size())};
        for (const auto& c : sr.chunks) for (const auto& s : {c.file, c.sha256, std::to_string(c.size), std::to_string(c.files)}) out.push_back(s);
        out.insert(out.end(), st.warnings.begin(), st.warnings.end());
        return joined(out);
    }
    // For the Build window of the editor.
    std::string document(const std::string& sources) const {
        const auto& st = made.stats;
        nemi::fledge::PackReport r;
        r.whole = st.rawBytes, r.packed = st.packBytes, r.copies = st.duplicates, r.target = o.at("profile"), r.level = made.level;
        for (const auto& it : st.items) r.files.push_back({it.path, it.rawSize, it.storedSize, it.codec == nemi::pack::Codec::Zstd, it.duplicate});
        for (const auto& it : made.rules.items) r.changed.push_back({it.path, it.what, it.before, it.after});
        nemi::fledge::SplitReport split{made.split.baseBytes, made.split.totalBytes, made.chunk, {}, parts(sources)};
        for (const auto& c : made.split.chunks) split.parts.push_back({c.file, c.sha256, c.size, c.files});
        return nemi::fledge::packJson(r, made.pages.summary(), made.chunk ? &split : nullptr);
    }

private:
    void must(bool good) const { if (!good) die(err); }
    nemi::atlas::AtlasConfig atlas() const {
        try {
            auto c = nemi::atlas::AtlasConfig::fromGame(o.gameJson, o.at("profile"));
            if (o.is("no atlas")) c.enabled = false;
            return c;
        } catch (const std::exception& e) { die(e.what()); }
    }

    const Options& o;
    std::string err;
    struct {
        nemi::pack::PackWriter w;
        std::optional<nemi::pack::UnpackerRegistry> readers;
        nemi::build::FileRulesReport rules;
        std::vector<std::pair<std::string, int>> levels;
        nemi::atlas::AtlasStats pages;
        nemi::pack::WriteStats stats;
        nemi::pack::SplitResult split;
        uint64_t chunk = 0; // bytes of a part; 0: the pack is whole
        int level = 0;
    } made;
};

// A copy of the game with sounds and music for a profile: how many there are, and a report.
std::string stageAudio(const Options& o, const std::string& dir, const std::string& profile) {
    nemi::audiopack::Report report;
    std::string err;
    if (!nemi::audiopack::stageGame(o.path("project").string(), dir, profile, report, &err)) die(err);
    return Packing::joined({std::to_string(report.items.size()), report.text()});
}

// Below the project, with / between its parts; empty if there is no such path.
std::string insideGame(const Options& o, const fs::path& path) {
    std::error_code ec;
    const fs::path rel = fs::relative(path, o.path("project"), ec);
    return ec ? std::string() : rel.generic_string();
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
std::string packDigest(const Options& o, const fs::path& file) {
    std::string err;
    auto p = nemi::pack::Pack::openFile(file.string(), &o.protectKey, &err);   // the TOC is sealed too
    if (!p) die("защищённая сборка: не открыть ресурс-пак для привязки: " + err);
    if (!p->encrypted()) die("защищённая сборка: ресурс-пак не зашифрован");
    return byteList(p->tocDigest().data(), p->tocDigest().size());
}

// Lines for `protection` of game_options.fdg: the scrambled key of the pack or, with a server, of the build secret; its address, the build
// and the check of the key; the layout; the seed.
std::string keyBytes(const Options& o) {
    const auto bytes = [](const auto& list) { return byteList(list.data(), list.size()); };
    std::string url, build, check;
    if (serverKeyOn(o)) {
        std::string u = o.at("key server");
        nemi::pack::maskWithLayout(reinterpret_cast<uint8_t*>(u.data()), u.size(), o.keyLayout);   // not in `strings`
        url = byteList(reinterpret_cast<const uint8_t*>(u.data()), u.size());
        build = bytes(o.buildId);
        check = bytes(nemi::pack::keyCheck(o.protectKey));
    }
    char seed[24];
    std::snprintf(seed, sizeof seed, "%016llx", static_cast<unsigned long long>(o.obfSeed));
    return bytes(nemi::pack::wrapBuildKey(serverKeyOn(o) ? o.buildSecret : o.protectKey, o.keyLayout)) + "\n" + url + "\n" + build + "\n" + check + "\n" +
           bytes(o.keyLayout.share) + "\n" + bytes(o.keyLayout.perm) + "\n" + seed;
}

// The last options of CMake, always there too.
std::string lookVars(const Options& o) {
    for (const std::string& problem : nemi::platform::gpuSettingsProblems(o.gameJson["gpu"])) die("game.json " + problem);
    return std::string(" -DNEMI_GPU_PREFERENCE=") + nemi::gfx::gpuPreferenceName(nemi::platform::gpuPreferenceFor(o.gameJson, o.at("profile")));   // docs/gpu-choice.md
}

// Lines: the build, the nonce and the wrapped key.
std::string keyGrant(const Options& o) {
    namespace pk = nemi::pack;
    const auto wrapped = pk::wrapServerKey(o.buildSecret, o.buildId, o.grantNonce, o.protectKey);
    return pk::toHex(o.buildId.data(), o.buildId.size()) + "\n" + pk::toHex(o.grantNonce.data(), o.grantNonce.size()) + "\n" +
           pk::toHex(wrapped.data(), wrapped.size());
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
    Packing pack(o);
    const auto yes = [](bool on) { return std::string(on ? "1" : ""); };
    // An empty answer where there is something to do and nothing to say.
    using Answer = std::function<std::string(const std::string&, const std::string&)>;
    const std::map<std::string, Answer> answers = {
        {"set", [&](auto& name, auto& text) { o.facts[name] = text; return ""; }},
        {"versions", [&](auto&, auto&) {
            return std::string(NEMI_ENGINE_VERSION) + "\n" + nemi::kApiVersionString + "\n" + std::to_string(nemi::migrate::currentProjectFormat());
        }},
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
        {"pack digest", [&](auto& file, auto&) { return packDigest(o, pathOf(file)); }},
        {"key bytes", [&](auto&, auto&) { return keyBytes(o); }},
        {"key grant", [&](auto&, auto&) { return keyGrant(o); }},
        {"project notices", [&](auto& file, auto&) { nb::collectProjectNotices(o.path("project"), o.path("out"), pathOf(file)); return ""; }},
        {"stage audio", [&](auto& dir, auto& profile) { return stageAudio(o, dir, profile); }},
        {"inside the game", [&](auto& path, auto&) { return insideGame(o, pathOf(path)); }},
        {"pack atlas key", [&](auto&, auto&) { return pack.atlasKey(); }},
        {"pack new", [&](auto&, auto&) { return pack.start(); }},
        {"pack external", [&](auto&, auto&) { return pack.external(); }},
        {"pack readers", [&](auto&, auto&) { return pack.readers(); }},
        {"pack archive", [&](auto& path, auto& how) { return pack.archive(path, how); }},
        {"pack folder of game", [&](auto& dir, auto& without) { return pack.folder(dir, "", without); }},
        {"pack folder of engine", [&](auto& dir, auto& without) { return pack.folder(dir, "engine", without); }},
        {"pack files", [&](auto&, auto&) { return pack.files(); }},
        {"pack text", [&](auto& path, auto&) { return pack.text(path); }},
        {"pack models", [&](auto&, auto&) { return pack.models(); }},
        {"pack file rules", [&](auto& fixed, auto&) { return pack.fileRules(fixed); }},
        {"pack atlases", [&](auto& fixed, auto&) { return pack.atlases(fixed); }},
        {"pack write", [&](auto& file, auto& how) { return pack.write(file, how); }},
        {"pack document", [&](auto& sources, auto&) { return pack.document(sources); }},
        {"picture", [&](auto& path, auto&) { return nemi::branding::pictureAnswer("picture", path, ""); }},
        {"png", [&](auto& width, auto& pixels) { return nemi::branding::pictureAnswer("png", width, pixels); }},
        {"look options", [&](auto&, auto&) { return lookVars(o); }},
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
