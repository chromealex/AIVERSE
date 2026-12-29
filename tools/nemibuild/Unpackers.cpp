// Between tools/nemibuild/fledge/unpackers.fdg and the packs of the engine.
#include "tools/nemibuild/Unpackers.h"
#include "engine/fledge/Call.h"
#include "engine/pack/Chunks.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace nemi_build_c {
#include "tools/nemibuild/fledge/generated/nemi_build_fdg.h"
}
using namespace nemi_build_c;

namespace nemi::pack {
using namespace fledge::detail;
namespace fs = std::filesystem;

namespace {

struct BuildMemory {
    ~BuildMemory() { nemi_build_fdg_thread_end(); }
};
#if defined(_WIN32)
constexpr bool kWindows = true;
#else
constexpr bool kWindows = false;
#endif

bool fail(std::string* err, const std::string& msg) { if (err) *err = msg; return false; }

// A call gives 0 or has failed.
bool worked(int32_t code, std::string* err) {
    if (!code) return true;
    const char* why = nemi_build_fdg_error();
    return fail(err, why ? why : "unpackers: unknown error");
}

// What programs write for people goes to the terminal.
const fl_fn_str__void kSay{[](void*, fl_str s) { std::fwrite(s.ptr, 1, size_t(s.len), stderr); }, nullptr};

struct Row {
    std::vector<std::string> all;
    void list(const std::vector<std::string>& from) {
        all.push_back(std::to_string(from.size()));
        all.insert(all.end(), from.begin(), from.end());
    }
    void add(const UnpackerInfo& u) {
        for (const auto* s : {&u.name, &u.title, &u.version, &u.license, &u.dir, &u.manifest}) all.push_back(*s);
        all.push_back(u.external ? "1" : "");
        all.push_back(u.builtin ? "1" : "");
        list(u.extensions);
        std::vector<std::string> places, bytes;
        for (const auto& m : u.magic) places.push_back(std::to_string(m.offset)), bytes.push_back(m.bytes);
        list(places);
        list(bytes);
        list(u.command);
        list(u.capabilities);
    }
};
Row rowOf(const UnpackerInfo& u) { Row r; r.add(u); return r; }

std::vector<UnpackerInfo> infos(std::vector<std::string> all) {
    std::vector<UnpackerInfo> out;
    size_t at = 0;
    const auto next = [&] { return std::move(all.at(at++)); };
    const auto list = [&] {
        std::vector<std::string> l(std::stoul(next()));
        for (auto& s : l) s = next();
        return l;
    };
    while (at < all.size()) {
        UnpackerInfo u;
        for (auto* s : {&u.name, &u.title, &u.version, &u.license, &u.dir, &u.manifest}) *s = next();
        u.external = !next().empty();
        u.builtin = !next().empty();
        u.extensions = list();
        const auto places = list();
        auto bytes = list();
        for (size_t i = 0; i < bytes.size(); ++i) u.magic.push_back({std::stoll(places[i]), std::move(bytes[i])});
        u.command = list();
        u.capabilities = list();
        out.push_back(std::move(u));
    }
    return out;
}

std::unique_ptr<Pack> openPack(const std::string& archive, std::string* error) {
    auto p = Pack::openFile(archive, error);
    if (p) attachChunksNextTo(*p, archive);   // split pack: its chunks, if they are at hand
    return p;
}

} // namespace

std::string jsonEscape(const std::string& s) {
    const BuildMemory memory;
    const std::string quoted = text(nemi_build_fdg_quoted(given(s)));
    return quoted.substr(1, quoted.size() - 2);
}

bool UnpackerInfo::can(const std::string& cap) const { return std::find(capabilities.begin(), capabilities.end(), cap) != capabilities.end(); }

UnpackerRegistry::UnpackerRegistry() { look({}, ""); }

void UnpackerRegistry::look(const std::vector<std::string>& dirs, const std::string& manifest) {
    Row known;
    for (const auto& u : list_) known.add(u);
    GivenTexts rows(known.all), folders(dirs);
    const fl_fn_str__void errors{[](void* to, fl_str s) { static_cast<std::vector<std::string>*>(to)->push_back(text(s)); }, &errors_};
    const size_t before = errors_.size();
    const BuildMemory memory;
    auto found = infos(texts(nemi_build_fdg_unpackers_find(rows, folders, given(manifest), kWindows, errors)));
    if (manifest.empty() || errors_.size() == before) list_ = std::move(found);
}

bool UnpackerRegistry::loadManifest(const std::string& manifestPath, std::string* error) {
    const size_t before = errors_.size();
    look({}, manifestPath);
    if (errors_.size() == before) return true;
    fail(error, errors_.back());
    errors_.pop_back();
    return false;
}

void UnpackerRegistry::addSearchDir(const std::string& dir) { look({dir}, ""); }

void UnpackerRegistry::addDefaultDirs(const std::string& engineDir, const std::string& projectDir) {
    std::vector<std::string> dirs;
    {
        const BuildMemory memory;
        dirs = texts(nemi_build_fdg_unpackers_usual(given(engineDir), given(projectDir), kWindows));
    }
    look(dirs, "");
}

const UnpackerInfo* UnpackerRegistry::byName(const std::string& name) const {
    for (auto& u : list_) if (u.name == name) return &u;
    return nullptr;
}

const UnpackerInfo* UnpackerRegistry::detect(const std::string& archive, std::string* why) const {
    Row known;
    for (const auto& u : list_) known.add(u);
    GivenTexts rows(known.all);
    const BuildMemory memory;
    int32_t at = 0;
    return worked(nemi_build_fdg_unpackers_detect(rows, given(archive), kSay, &at), why) ? &list_[size_t(at)] : nullptr;
}

bool UnpackerRegistry::handshake(const UnpackerInfo& u, std::string* error) const {
    const Row row = rowOf(u);
    GivenTexts r(row.all);
    const BuildMemory memory;
    bool ok = false;
    return worked(nemi_build_fdg_unpacker_check(r, kSay, &ok), error);
}

bool UnpackerRegistry::probe(const UnpackerInfo& u, const std::string& archive, bool& match, std::string* error) const {
    const Row row = rowOf(u);
    GivenTexts r(row.all);
    const BuildMemory memory;
    match = false;
    return worked(nemi_build_fdg_unpacker_probe(r, given(archive), kSay, &match), error);
}

bool UnpackerRegistry::list(const UnpackerInfo& u, const std::string& archive, std::vector<ArchiveEntryInfo>& out, std::string* error) const {
    out.clear();
    if (u.builtin) {
        auto p = openPack(archive, error);
        if (!p) return false;
        for (size_t i = 0; i < p->size(); ++i) out.push_back({std::string(p->entry(i).path), p->entry(i).rawSize});
        return true;
    }
    const Row row = rowOf(u);
    GivenTexts r(row.all);
    const BuildMemory memory;
    fl_arr_str found{};
    if (!worked(nemi_build_fdg_unpacker_list(r, given(archive), kSay, &found), error)) return false;
    auto all = texts(found);
    for (size_t i = 0; i + 1 < all.size(); i += 2) out.push_back({std::move(all[i]), std::stoull(all[i + 1])});
    return true;
}

bool UnpackerRegistry::extract(const UnpackerInfo& u, const std::string& archive, const std::string& outDir, std::string* error) const {
    if (!u.builtin) {
        const Row row = rowOf(u);
        GivenTexts r(row.all);
        const BuildMemory memory;
        bool ok = false;
        return worked(nemi_build_fdg_unpacker_extract(r, given(archive), given(outDir), kSay, &ok), error);
    }
    auto p = openPack(archive, error);
    if (!p) return false;
    std::error_code ec;
    fs::create_directories(outDir, ec);
    // Entry paths are untrusted: "..", a root or a drive would write outside outDir. Check all first.
    for (size_t i = 0; i < p->size(); ++i) {
        const fs::path rel(std::string(p->entry(i).path));
        if (rel.empty() || rel.has_root_path() || std::find(rel.begin(), rel.end(), fs::path("..")) != rel.end())
            return fail(error, "unsafe entry path in pack: " + std::string(p->entry(i).path));
    }
    std::string data;
    for (size_t i = 0; i < p->size(); ++i) {
        const Entry& e = p->entry(i);
        if (!p->read(e, data, true)) return fail(error, p->lastError());
        fs::path f = fs::path(outDir) / std::string(e.path);
        fs::create_directories(f.parent_path(), ec);
        std::ofstream o(f, std::ios::binary);
        o.write(data.data(), std::streamsize(data.size()));
        if (!o) return fail(error, "cannot write " + f.string());
    }
    return true;
}

namespace {

std::string inside(const ImportOptions& opt, const std::string& path) { return opt.prefix.empty() ? path : opt.prefix + "/" + path; }

// Adds the files under `root`, never behind links. They are read at once, as `root` may be a scratch folder.
int addTree(const std::string& root, const ImportOptions& opt, PackWriter& w, const IgnoreRules* rules, std::string* error) {
    std::vector<std::string> files;
    {
        const std::vector<std::string> patterns = rules ? rules->patterns() : std::vector<std::string>{};   // `without` only points at them
        GivenTexts keep(opt.include), without(patterns);
        const BuildMemory memory;
        fl_arr_str found{};
        if (!worked(nemi_build_fdg_folder_files(given(root), keep, without, &found), error)) return -1;
        files = texts(found);
    }
    for (size_t i = 0; i < files.size(); i += 2) {
        std::ifstream f(files[i + 1], std::ios::binary);
        std::ostringstream ss; ss << f.rdbuf();
        if (!f && !f.eof()) { fail(error, "cannot read " + files[i + 1]); return -1; }
        if (!w.addData(inside(opt, files[i]), ss.str(), error)) return -1;
    }
    return int(files.size() / 2);
}

} // namespace

bool importArchive(const UnpackerRegistry& reg, const std::string& archive, const ImportOptions& opt, PackWriter& w,
                   ImportResult* result, std::string* error) {
    const auto done = [&](const std::string& format, int files, bool external) {
        if (files < 0) return false;
        if (external) w.markExternal();
        if (result) { result->format = format; result->files += files; result->external = external; }
        return true;
    };
    std::error_code ec;
    if (fs::is_directory(archive, ec)) { // a plain folder (unpacked game, loose files)
        const IgnoreRules rules;
        return done("dir", addTree(archive, opt, w, &rules, error), opt.external);
    }
    std::string why;
    const UnpackerInfo* u = opt.format.empty() ? reg.detect(archive, &why) : reg.byName(opt.format);
    if (!u) return fail(error, opt.format.empty() ? why : "unknown format '" + opt.format + "' (assetpipe formats)");
    if (u->builtin) {
        auto p = openPack(archive, error);
        if (!p) return false;
        int files = 0;
        for (size_t i = 0; i < p->size(); ++i) {
            const Entry& e = p->entry(i);
            const std::string path(e.path);
            if (!opt.include.empty() && std::none_of(opt.include.begin(), opt.include.end(), [&](const auto& g) { return globMatch(g.c_str(), path.c_str()); })) continue;
            std::string data;
            if (!p->read(e, data, true)) return fail(error, p->lastError());
            if (!w.addData(inside(opt, path), std::move(data), error)) return false;
            ++files;
        }
        return done(u->name, files, p->external() || opt.external);
    }
    struct Scratch {
        std::string path;
        ~Scratch() { std::error_code ignored; if (!path.empty()) fs::remove_all(path, ignored); }
    } scratch;
    {
        const BuildMemory memory;
        fl_str made{};
        if (!worked(nemi_build_fdg_scratch(given(opt.tempDir), &made), error)) return false;
        scratch.path = text(made);
    }
    const std::string out = scratch.path + "/out";
    if (!reg.extract(*u, archive, out, error)) return false;
    // The plugin's output is untrusted: scan it ourselves, skip links, never trust reported paths.
    return done(u->name, addTree(out, opt, w, nullptr, error), u->external || opt.external);
}

bool scaffoldUnpacker(const std::string& dir, const std::string& name, const std::string& engineDir, std::string* error) {
    const BuildMemory memory;
    bool ok = false;
    return worked(nemi_build_fdg_unpacker_new(given(dir), given(name), given(engineDir), &ok), error);
}

} // namespace nemi::pack
