// assetpipe — builds and inspects resource packs (.rpak) and imports foreign archives.
//
//   assetpipe pack -o <out.rpak> [pack options] <dir>[=<prefix>]...
//   assetpipe import -o <out.rpak> [pack options] [--format F] [--include <glob>]... [--external] <archive|dir>[=<prefix>]...
//   assetpipe list <archive>               entries (any known format; .rpak also shows codec)
//   assetpipe verify <pack>...             decompress everything and check hashes
//   assetpipe extract <archive> <dir>      unpack any known format to a folder
//   assetpipe diff <old.rpak> <new.rpak>   added / removed / changed files (patch planning)
//   assetpipe formats                      built-in formats and unpacker plugins found
//   assetpipe probe <file>...              which format a file is
//   assetpipe unpackers new <dir> <name>   skeleton of a new unpacker plugin
//   assetpipe unpackers check [<name>...]  validate manifests and run the protocol handshake
//   assetpipe atlas [--profile P] -o <dir> <dir>[=<prefix>]...
//                                          texture atlas preview: pages as PNG + atlas.json + report
//
// pack options: --level N, --store, --threads N, --ignore <glob>, --atlas <profile> (pack 2D images
//               into texture atlases like nemibuild; settings from game.json "atlas" of the root input)
// global: --json (one JSON object on stdout, for the MCP server / editor), --unpackers <dir>
//         (extra plugin folder, repeatable), --project <dir> (also loads <dir>/unpackers),
//         --engine <dir> (default: source tree; plugins in <engine>/tools/unpackers)
//
// Example (what nemibuild does):
//   assetpipe pack -o dist/content.rpak templates/skirmish engine/assets=engine
//
// The command is tools/nemibuild/fledge/asset_command.fdg; here is what it asks the engine for.
#include "engine/platform/EngineDir.h"
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "engine/pack/PackWriter.h"
#include "engine/pack/Chunks.h"
#include "engine/data/Json.h"
#include "tools/nemibuild/Unpackers.h"
#include "tools/nemibuild/fledge/AssetCommand.h"
#include "tools/atlas/AtlasBuild.h"

#ifndef NEMI_SOURCE_DIR
#define NEMI_SOURCE_DIR "."
#endif

namespace fs = std::filesystem;
namespace atlas = nemi::atlas;
using namespace nemi::pack;

namespace {

// Texts of an answer, each with a zero byte at its end.
struct Rows {
    std::string all;
    Rows& operator<<(std::string_view s) { all.append(s).push_back('\0'); return *this; }
    Rows& operator<<(uint64_t n) { return *this << std::string_view(std::to_string(n)); }
    Rows& operator<<(const std::vector<std::string>& list) {
        *this << uint64_t(list.size());
        for (const auto& s : list) *this << std::string_view(s);
        return *this;
    }
};
std::string_view yes(bool on) { return on ? "1" : ""; }
std::string hex64(uint64_t v) { char s[17]; std::snprintf(s, sizeof s, "%016llx", static_cast<unsigned long long>(v)); return s; }
void need(bool worked, const std::string& why) { if (!worked) throw std::runtime_error(why); }

// What the line asks for and the pack that is being made.
struct Order {
    PackWriter writer;
    WriteOptions options;
    SplitOptions split;
    IgnoreRules rules;
    ImportOptions import;
    std::string atlas, chunks, game, engine, project;
    std::vector<std::string> unpackers;

    atlas::AtlasConfig atlasFor(const std::string& profile) const {
        return atlas::AtlasConfig::fromGame(game.empty() ? nemi::Json::object() : nemi::Json::parseFile(game), profile);
    }
};

std::string open(const std::string& path) {
    std::string err;
    const auto p = Pack::openFile(path, &err);
    need(p != nullptr, err);
    std::error_code ec;
    Rows r;
    r << yes(p->external()) << hex64(p->contentHash()) << uint64_t(fs::file_size(path, ec));
    for (size_t i = 0; i < p->size(); ++i) {
        const Entry& e = p->entry(i);
        r << e.path << e.rawSize << e.storedSize << yes(e.codec == Codec::Zstd) << uint64_t(e.chunk) << hex64(e.hash);
    }
    return r.all;
}

std::string check(const std::string& path) {
    std::string err, data;
    const auto p = Pack::openFile(path, &err);
    need(p != nullptr, err);
    std::vector<std::string> problems;
    attachChunksNextTo(*p, path, &problems);
    Rows r;
    for (const auto& m : problems) r << "chunk" << m;
    for (size_t i = 0; i < p->size(); ++i)
        if (p->ready(p->entry(i)) && !p->read(p->entry(i), data, true)) r << "file" << p->lastError(); // a missing chunk is told above
    return r.all;
}

std::string import(Order& o, const std::string& archive, const std::string& prefix) {
    UnpackerRegistry known;
    known.addDefaultDirs(o.engine, o.project);
    for (const auto& dir : o.unpackers) known.addSearchDir(dir);
    o.import.prefix = prefix;
    ImportResult made;
    std::string err;
    need(importArchive(known, archive, o.import, o.writer, &made, &err), err);
    Rows r;
    r << made.format << uint64_t(made.files) << yes(made.external);
    return r.all;
}

std::string write(Order& o, const std::string& out) {
    std::string err;
    atlas::AtlasStats drawn;
    if (!o.atlas.empty()) need(atlas::applyAtlas(o.writer, o.atlasFor(o.atlas), drawn, &err), err);
    WriteStats st;
    SplitResult parts;
    need(o.chunks.empty() ? o.writer.write(out, o.options, &st, &err)
                          : o.writer.writeSplitFiles(out, o.chunks, o.options, o.split, &st, &parts, &err), err);
    atlas::finishStats(drawn, st);
    std::vector<std::string> chunks;
    for (const auto& c : parts.chunks) chunks.insert(chunks.end(), {c.file, std::to_string(c.size), std::to_string(c.files), c.sha256});
    Rows r;
    r << uint64_t(st.items.size()) << st.rawBytes << st.packBytes << uint64_t(st.duplicates) << yes(o.options.external || o.writer.external())
      << hex64(st.contentHash) << sizeReport(st) << (o.atlas.empty() ? "" : drawn.toJson().dump(-1)) << (o.atlas.empty() ? "" : drawn.report())
      << parts.baseBytes << parts.totalBytes << st.warnings << drawn.warnings << chunks;
    return r.all;
}

// The pages as PNG, atlas.json and the report.
std::string drawAtlas(Order& o, const std::string& out, const std::string& profile) {
    auto cfg = o.atlasFor(profile);
    atlas::scanSheets(o.writer, cfg);
    std::vector<atlas::SourceImage> images;
    for (const std::string& path : o.writer.paths()) {
        if (!atlas::isImagePath(path)) continue;
        atlas::SourceImage image;
        image.path = path;
        need(o.writer.readInput(path, image.bytes), "не удалось прочитать " + path);
        images.push_back(std::move(image));
    }
    atlas::AtlasOutput made;
    std::string err;
    need(atlas::buildAtlas(images, cfg, made, &err), err);
    const auto save = [&](const fs::path& f, const std::string& data) {
        fs::create_directories(f.parent_path());
        std::ofstream(f, std::ios::binary).write(data.data(), std::streamsize(data.size()));
    };
    for (size_t i = 0; i < made.pageImages.size(); ++i)
        save((fs::path(out) / made.manifest.pages()[i].file).replace_extension(".png"), atlas::encodePng(made.pageImages[i]));
    save(fs::path(out) / atlas::kManifestPath, made.manifest.serialize());
    save(fs::path(out) / "atlas-report.json", made.stats.toJson().dump(2) + "\n");
    Rows r;
    r << made.stats.toJson().dump(-1) << made.stats.report();
    return r.all;
}

} // namespace

int main(int argc, char** argv) {
    Order o;
    std::string err;
    using Answer = std::function<std::string(const std::string&, const std::string&)>;
    const std::map<std::string, Answer> answers = {
        {"set level", [&](auto& v, auto&) { o.options.level = std::stoi(v); return ""; }},
        {"set threads", [&](auto& v, auto&) { o.options.threads = unsigned(std::stoi(v)); return ""; }},
        {"set store", [&](auto&, auto&) { o.options.compress = false; return ""; }},
        {"set ignore", [&](auto& v, auto&) { o.rules.add(v); return ""; }},
        {"set chunk-size", [&](auto& v, auto&) { o.split.chunkSize = std::stoull(v); return ""; }},
        {"set base-size", [&](auto& v, auto&) { o.split.baseSize = std::stoull(v); return ""; }},
        {"set total-size", [&](auto& v, auto&) { o.split.totalBudget = std::stoull(v); return ""; }},
        {"set fill-base", [&](auto&, auto&) { o.split.fillBase = true; return ""; }},
        {"set base", [&](auto& v, auto&) { o.split.base.push_back(v); return ""; }},
        {"set order", [&](auto& v, auto&) { o.split.priority.push_back(v); return ""; }},
        {"set include", [&](auto& v, auto&) { o.import.include.push_back(v); return ""; }},
        {"set external", [&](auto&, auto&) { o.import.external = o.options.external = true; return ""; }},
        {"set format", [&](auto& v, auto&) { o.import.format = v; return ""; }},
        {"set atlas", [&](auto& v, auto&) { o.atlas = v; return ""; }},
        {"set chunks", [&](auto& v, auto&) { o.chunks = v; return ""; }},
        {"set game", [&](auto& v, auto&) { o.game = v; return ""; }},
        {"set engine", [&](auto& v, auto&) { o.engine = v; return ""; }},
        {"set project", [&](auto& v, auto&) { o.project = v; return ""; }},
        {"set unpackers", [&](auto& v, auto&) { o.unpackers.push_back(v); return ""; }},
        {"add file", [&](auto& path, auto& as) {
            need(o.writer.addFile(as.empty() ? fs::path(path).filename().string() : as, path, &err), err);
            return "";
        }},
        {"add folder", [&](auto& path, auto& prefix) { need(o.writer.addDirectory(path, prefix, o.rules, &err) >= 0, err); return ""; }},
        {"import", [&](auto& archive, auto& prefix) { return import(o, archive, prefix); }},
        {"write", [&](auto& out, auto&) { return write(o, out); }},
        {"draw atlas", [&](auto& out, auto& profile) { return drawAtlas(o, out, profile); }},
        {"open", [&](auto& path, auto&) { return open(path); }},
        {"check", [&](auto& path, auto&) { return check(path); }},
        {"extract", [&](auto& path, auto& dir) {
            const UnpackerRegistry own;
            need(own.extract(*own.byName("rpak"), path, dir, &err), err);
            return "";
        }},
        {"beside", [&](auto& path, auto& name) { return (fs::path(path).parent_path() / name).string(); }},
        {"inside", [&](auto& dir, auto& name) { return (fs::path(dir) / name).string(); }},
        {"name", [&](auto& path, auto&) { return fs::path(path).filename().string(); }},
    };
    nemi::fledge::AssetWork work;
    work.engine = nemi::platform::resolveEngineDir(NEMI_SOURCE_DIR, argc > 0 ? argv[0] : nullptr);
    work.say = [](const std::string& s) { std::cout << s << std::flush; };
    work.note = [](const std::string& s) { std::cerr << s; };
    work.ask = [&](const std::string& what, const std::string& a, const std::string& b) -> std::string {
        try { return answers.at(what)(a, b); }
        catch (const std::exception& e) { return std::string("!") + e.what(); }
    };
    return nemi::fledge::assetCommand(work, {argv + 1, argv + (argc > 0 ? argc : 1)});
}
