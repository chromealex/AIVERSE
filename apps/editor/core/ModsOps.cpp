// What the operations of apps/editor/fledge/mods_ops.fdg ask of the engine (engine/mods/Mods.h): the policy of the open game and the mods in a
// folder of the project. Files stay inside the project.
#include "ModsOps.h"
#include <filesystem>
#include <fstream>
#include "engine/mods/Mods.h"

namespace nemi::editor {

namespace {
namespace fs = std::filesystem;
using namespace nemi::mods;

fs::path inProject(const Workspace& ws, const std::string& relative) {
    if (ws.project.dir.empty()) throw std::runtime_error("open a project first");
    const fs::path given(relative);
    if (relative.empty() || given.is_absolute() || given.has_root_name() || given.has_root_directory() || relative[0] == '/' || relative[0] == '\\')
        throw std::runtime_error("expected a project-relative path");
    const auto root = fs::weakly_canonical(ws.project.dir), target = fs::weakly_canonical(root / relative);
    const auto rel = target.lexically_relative(root);
    if (rel.empty() || *rel.begin() == "..") throw std::runtime_error("path escapes the project");
    return target;
}

bool readFile(const fs::path& p, std::string& out) {
    std::ifstream f(p, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), {});
    return true;
}

std::string readText(const fs::path& p) {
    std::string out;
    readFile(p, out);
    return out;
}

Policy projectPolicy(const Workspace& ws) {
    Policy policy{ws.project.manifest, {}};
    if (const std::string t = ws.project.manifest["mods"].getStr("trust"); !t.empty()) policy.trust = readText(inProject(ws, t));
    return policy;
}

ModSet resolveFolder(const Workspace& ws, const Json& p) {
    Policy policy = projectPolicy(ws);
    policy.always = p.getBool("always");
    const fs::path folder = inProject(ws, p.getStr("folder"));
    Json order = Json::parse(cleanOrder(readText(folder / "order.json")));
    for (const char* key : {"order", "disabled"})
        if (p.has(key)) order.set(key, p[key]);
    return resolve(policy, {folder.string()}, order.dump(-1));
}

// A content file as the game reads it with these mods; at most 256 KiB of a text.
Json readWithMods(const Workspace& ws, const Json& p) {
    const std::string rel = p.getStr("path");
    inProject(ws, rel);
    const FileReader own = [&ws](const std::string& r, std::string& out) { return readFile(inProject(ws, r), out); };
    std::string text;
    const bool fromMods = resolveFolder(ws, p).read(rel, own, text);
    if (!fromMods && !own(rel, text)) throw std::runtime_error("no such content file: " + rel);
    const bool binary = text.find('\0') != std::string::npos;
    Json out = Json::object(), kept = Json::object();
    out.set("path", Json::string(rel));
    out.set("fromMods", Json::fromBool(fromMods));
    out.set("bytes", Json::number(int64_t(text.size())));
    if (binary) out.set("binary", Json::fromBool(true));
    kept.set("text", Json::string(binary ? std::string() : text.substr(0, 256 * 1024)));
    out.set("kept", std::move(kept));
    return out;
}

// mod.json for a new mod, whose folders are there then.
Json start(const Workspace& ws, const Json& p) {
    const std::string id = p.getStr("id"), text = newManifest(id, p.getStr("title"), p.getStr("author"), ws.project.manifest);
    const fs::path dir = inProject(ws, p.getStr("mod"));
    if (fs::exists(dir / "mod.json")) throw std::runtime_error("the mod " + id + " already exists");
    for (const char* sub : {"files", "patches", "logic"}) fs::create_directories(dir / sub);
    return Json::string(text);
}
} // namespace

std::optional<Json> modsAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "mods.state") return projectPolicy(ws).state();
    if (what == "mods.wrong") return Json::string(wrongPolicy(with));
    if (what == "mods.resolve") return resolveFolder(ws, with).report();
    if (what == "mods.read") return readWithMods(ws, with);
    if (what == "mods.new") return start(ws, with);
    if (what == "mods.list") return listFiles(inProject(ws, with.str()).string());
    return std::nullopt;
}

} // namespace nemi::editor
