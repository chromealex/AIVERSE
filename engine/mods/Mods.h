// Player mods (docs/mods.md): a game accepts content, data, UI and logic changes from its players. The rules are in
// engine/fledge/mods.fdg; here is what the client and the Studio call.
//
// A mod is a folder `<id>/` with `mod.json` (format aiverse-game-mod-1), its files and an optional signature
// `mod.sig`. The game decides in game.json "mods" whether it accepts mods at all, what a mod may change, and whose
// signatures it trusts. Trust works like Studio plugins (docs/handoff/studio-html5/plugin-extensions.md, P6): an
// Ed25519 signature by an author the game lists makes a mod *trusted* (every permission the game allows); any
// other mod runs *sandboxed* (only the permissions the game opens to unsigned mods, by default assets and data).
//
// Mods change content through an overlay of the game's content reader (platform::setContentOverlay):
//   files/<path>       replaces or adds the content file <path> (models, textures, sounds, maps, UI documents...)
//   patches/<path>     JSON merge patch (RFC 7386) applied to the content JSON file <path> (rules, types, maps)
//   logic/<module>.twin.lua  replaces the gameplay hooks of the game's native module <module> with its Lua twin
//                      (engine/game/NativeLua.h): the deterministic simulation Lua the engine already runs for
//                      LivePatch. Mods never ship native code: shipped games load no code on any platform.
// Permissions: "assets" (files/ that are not JSON), "data" (JSON in files/ and patches/), "ui" (files/ui/ and
// patches/ui/), "logic" (logic/).
// Never moddable: game.json, native/, mods/, protected-keys/ and, in a protected build, every file of the game's
// encrypted pack (docs/protected-build.md): mods may add files there but cannot replace or patch the game's own.
//
// Load order: the player's order (mods/order.json), then id; `requires` and `loadAfter` move a mod after the mods
// it names, `loadBefore` before. Later mods win: a file two mods replace, a JSON key two mods patch and a module two
// mods give logic to are reported as conflicts (the later one wins). A mod listed in another active mod's
// `conflicts` (or that lists it) is turned off, as is a mod with a missing, disabled or out-of-range requirement.
// The active set has an identity (setHash): multiplayer peers and replays compare it like the content pack hash.
// GPU-TWIN: exempt — start-up file resolution and overlay lookups (control / I/O, no bulk computation).
#pragma once
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "engine/data/Json.h"

namespace nemi::mods {

struct Policy {
    Json game;           // game.json; its "mods" says what is allowed
    std::string trust;   // the text of the content file mods.trust (verified-authors.json format, schema 3), or empty
    bool always = false; // as if mods.enabled were on, for a preview

    // {"enabled", "allow", "sandbox", "allowUnsigned", "trustedAuthors", "authorNames", "maxMods", "maxMegabytes", "warning"}
    Json state() const;
};
// Why the block "mods" of a game.json is wrong; empty when it is right.
std::string wrongPolicy(const Json& modsBlock);

using FileReader = std::function<bool(const std::string& path, std::string& out)>;

class ModSet {
public:
    // {"setHash", "active", "mods": [{"id", "version", "title", "folder", "trust", "signedBy", "permissions", "granted",
    // "enabled", "active", "error", "warnings", "logic", "files"}], "conflicts": [{"kind", "target", "winner", "loser"}],
    // "errors"}: mods in load order, those that do not run keep their place. Names folders, never local paths.
    const Json& report() const { return report_; }
    std::string setHash() const { return report_.getStr("setHash"); }   // empty when no mod is active
    size_t activeCount() const { return size_t(report_.getInt("active")); }
    bool empty() const { return activeCount() == 0; }
    // Overlay read of content path `rel`. `base` reads the game's own content. False when no active mod touches
    // the path (the caller then reads its own content). Patches of a file the game does not have start from {}.
    bool read(const std::string& rel, const FileReader& base, std::string& out) const;
    // Lua twin sources by native module id (the winning mod's), for engine/game/Native.cpp ("modTwin").
    const std::map<std::string, std::string>& logic() const { return logic_; }

private:
    friend ModSet resolve(const Policy&, const std::vector<std::string>&, const std::string&);
    Json report_;
    std::map<std::string, std::vector<std::string>> layers_;   // content path -> the files that make it
    std::map<std::string, std::string> logic_;
    std::vector<std::string> twins_;                           // `logic_` as id, source, id, source...
};

// Finds the mods in `folders` (each holds mod sub-folders), checks manifests, digests, signatures, permissions,
// requirements, conflicts and order. `order`: the text of the player's order.json, may be empty or damaged.
ModSet resolve(const Policy& policy, const std::vector<std::string>& folders, const std::string& order);

// {"schema":1,"order":[ids...],"disabled":[ids...]} with only valid ids.
std::string cleanOrder(const std::string& order);
// mod.json of a new mod for this game; throws std::runtime_error for a wrong id.
std::string newManifest(const std::string& id, const std::string& title, const std::string& author, const Json& game);
// Lists the files of a mod folder in its mod.json: {"files": count, "permissions", "changed"}. Throws std::runtime_error.
Json listFiles(const std::string& dir);

} // namespace nemi::mods
