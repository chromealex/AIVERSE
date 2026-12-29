// Player mods (engine/mods/Mods.h, docs/mods.md) for agents and Studio: the game's mod policy (game.json "mods"),
// mod scaffolding and manifests, and the load order / conflicts a game would see for the mods in a project folder.
// Files stay inside the project; reports name mod folders, never local paths.
#include <filesystem>
#include <fstream>
#include "Workspace.h"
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

Json policyState(const Workspace& ws) {
    Json j = projectPolicy(ws).state();
    const std::string warning = j.getStr("warning");
    j.erase("warning");   // stays the last
    j.set("block", ws.project.manifest["mods"].isObject() ? ws.project.manifest["mods"] : Json::object());
    const bool protectedBuild = ws.project.manifest["protection"].getBool("encryptAssets", false);
    j.set("protectedBuild", Json::fromBool(protectedBuild));
    if (protectedBuild && j.getBool("enabled", false))
        j.set("note", Json::string("Protected build: mods may add files, but the game's own encrypted files cannot be replaced or patched "
                                   "(also no data patches of its rules and no mod logic)."));
    if (!warning.empty()) j.set("warning", Json::string(warning));
    return j;
}

ModSet resolveFolder(const Workspace& ws, const Json& p) {
    Policy policy = projectPolicy(ws);
    policy.always = p.getBool("ignoreEnabled", true);   // preview what players would get once mods are on
    const fs::path folder = inProject(ws, p.getStr("folder", "mods"));
    Json order = Json::parse(cleanOrder(readText(folder / "order.json")));
    for (const char* key : {"order", "disabled"})
        if (p.has(key)) order.set(key, p[key]);
    return resolve(policy, {folder.string()}, order.dump(-1));
}
} // namespace

void registerModsOps(Workspace& ws) {
    ws.registerOp({"mods_policy_get",
        "The game's player-mod policy (game.json mods): whether the shipped game accepts mods, what trusted (signed by an author "
        "the game lists) and sandboxed (all other) mods may change - assets, data, ui, logic - whether unsigned mods run, the "
        "trusted authors, limits, and whether the game is a protected build (then mods cannot replace the game's own files).",
        Json::parse(R"({"type":"object","properties":{}})"),
        [&ws](const Json&) { return policyState(ws); }});

    ws.registerOp({"mods_policy_set",
        "Change the game's player-mod policy (game.json mods, through set_manifest, undoable). Fields left out keep their value. "
        "allow / sandbox: permission lists (assets, data, ui, logic); sandbox is always limited to allow. authors: "
        "[{name, keys:[base64 Ed25519 public keys]}] (tools/mods/nemi_mod.py keygen prints one). trust: content path of a "
        "verified-authors.json style file. Invalid values are refused and nothing changes.",
        Json::parse(R"({"type":"object","properties":{"enabled":{"type":"boolean"},
            "allow":{"type":"array","items":{"type":"string","enum":["assets","data","ui","logic"]}},
            "sandbox":{"type":"array","items":{"type":"string","enum":["assets","data","ui","logic"]}},
            "allowUnsigned":{"type":"boolean"},"authors":{"type":"array"},"trust":{"type":"string"},
            "maxMods":{"type":"integer"},"maxMegabytes":{"type":"integer"}}})"),
        [&ws](const Json& p) {
            Json block = ws.project.manifest["mods"].isObject() ? ws.project.manifest["mods"] : Json::object();
            for (const char* key : {"enabled", "allow", "sandbox", "allowUnsigned", "authors", "trust", "maxMods", "maxMegabytes"})
                if (p.has(key)) block.set(key, p[key]);
            if (const std::string why = wrongPolicy(block); !why.empty()) {
                Json r = Json::object();
                r.set("ok", Json::fromBool(false));
                r.set("error", Json::string(why));
                return r;
            }
            Json q = Json::object();
            q.set("path", Json::string("mods"));
            q.set("value", block);
            const Json r = ws.call("set_manifest", q);
            if (r.has("error") || !r.getBool("ok", true)) return r;
            return policyState(ws);
        }});

    ws.registerOp({"mods_resolve",
        "Resolve the mods in a project folder (default 'mods', one sub-folder per mod) exactly as the shipped game would: "
        "manifest and digest checks, signatures and trust (trusted / sandboxed), granted permissions, requirements, declared "
        "conflicts, load order (the folder's order.json, or 'order' / 'disabled' given here), file / JSON key / logic "
        "conflicts and the set identity (setHash, compared by multiplayer peers). ignoreEnabled (default true) previews the "
        "result as if game.json mods.enabled were on. Nothing is written.",
        Json::parse(R"({"type":"object","properties":{"folder":{"type":"string"},"order":{"type":"array","items":{"type":"string"}},
            "disabled":{"type":"array","items":{"type":"string"}},"ignoreEnabled":{"type":"boolean"}}})"),
        [&ws](const Json& p) {
            Json r = resolveFolder(ws, p).report();
            r.set("policy", policyState(ws));
            return r;
        }});

    ws.registerOp({"mods_preview_file",
        "A content file as the game reads it with the folder's active mods (replacements, JSON merge patches, mod logic in "
        "nativeModules): path is the content path (rules.json, maps/x.json, models/a.glb). fromMods tells whether any mod "
        "changed it. Text files only, at most 256 KiB returned.",
        Json::parse(R"({"type":"object","properties":{"path":{"type":"string"},"folder":{"type":"string"},
            "order":{"type":"array","items":{"type":"string"}},"disabled":{"type":"array","items":{"type":"string"}}},"required":["path"]})"),
        [&ws](const Json& p) {
            const ModSet set = resolveFolder(ws, p);
            const std::string rel = p.getStr("path");
            inProject(ws, rel);   // confinement check of the content path
            FileReader base = [&ws](const std::string& r, std::string& out) { return readFile(inProject(ws, r), out); };
            std::string out;
            const bool fromMods = set.read(rel, base, out);
            if (!fromMods && !base(rel, out)) throw std::runtime_error("no such content file: " + rel);
            Json r = Json::object();
            r.set("path", Json::string(rel));
            r.set("fromMods", Json::fromBool(fromMods));
            r.set("bytes", Json::number(int64_t(out.size())));
            const bool text = out.find('\0') == std::string::npos;
            r.set("text", Json::string(text ? out.substr(0, 256 * 1024) : std::string()));
            if (!text) r.set("binary", Json::fromBool(true));
            return r;
        }});

    ws.registerOp({"mods_new",
        "Create a mod skeleton in the project for testing: <folder>/<id>/mod.json (aiverse-game-mod-1, for this game's id and "
        "major version) with empty files/, patches/ and logic/ folders. Put replacement files under files/<content path>, JSON "
        "merge patches under patches/<content path>.json, a native module's Lua twin under logic/<module>.twin.lua, then call "
        "mods_manifest_update. The project's mods/ folder is never packed into the game.",
        Json::parse(R"({"type":"object","properties":{"id":{"type":"string"},"title":{"type":"string"},"author":{"type":"string"},
            "folder":{"type":"string"}},"required":["id"]})"),
        [&ws](const Json& p) {
            const std::string id = p.getStr("id");
            const std::string text = newManifest(id, p.getStr("title", id), p.getStr("author"), ws.project.manifest);
            const std::string folder = p.getStr("folder", "mods");
            const fs::path dir = inProject(ws, folder + "/" + id);
            if (fs::exists(dir / "mod.json")) throw std::runtime_error("the mod " + id + " already exists");
            for (const char* sub : {"files", "patches", "logic"}) fs::create_directories(dir / sub);
            std::ofstream(dir / "mod.json", std::ios::binary) << text;
            Json r = Json::object();
            r.set("ok", Json::fromBool(true));
            r.set("mod", Json::string(folder + "/" + id));
            return r;
        }});

    ws.registerOp({"mods_manifest_update",
        "Rewrite a mod's mod.json file list from the folder: every file under files/, patches/, logic/ and top-level extras "
        "(README, preview image) with its SHA-256, and the permissions those files need. Other fields are kept. Refuses files "
        "no mod may ship (game.json, native/, packs, gameplay Lua outside ui/). A mod.sig made for the old manifest no longer "
        "matches: re-sign with tools/mods/nemi_mod.py sign.",
        Json::parse(R"({"type":"object","properties":{"mod":{"type":"string"}},"required":["mod"]})"),
        [&ws](const Json& p) {
            const fs::path dir = inProject(ws, p.getStr("mod"));
            const Json listed = listFiles(dir.string());
            Json r = Json::object();
            r.set("ok", Json::fromBool(true));
            for (const auto& [key, value] : listed.members()) r.set(key, value);
            if (listed.getBool("changed", false) && fs::exists(dir / "mod.sig")) r.set("signatureStale", Json::fromBool(true));
            return r;
        }});
}

} // namespace nemi::editor
