// The menus of a game around its matches: profile, shop, the screens ui/screens/<name>.rml and the data model "meta"
// (docs/ui-scripting.md). What they do is engine/ui/fledge/menus.fdg; scripts of the game in Lua get to it through
// engine/assets/ui/lib/meta.lua.
#pragma once
#include <functional>
#include <memory>
#include <string>
#include "engine/data/Json.h"

namespace Rml { class Context; }
struct lua_State;

namespace nemi::ui {

class GameMenus {
public:
    struct Host {
        std::function<bool(const std::string& path, std::string& out)> file;   // data files of the game
        std::function<std::string()> saved;                                    // the kept profile or ""
        std::function<void(const Json& profile)> save;
        std::function<std::string(const std::string& key, const std::string& name, double n)> text;   // `name`: an argument or ""
        std::function<bool(const std::string& key)> hasText;
        std::function<bool(const std::string& what)> is;                       // "store", "ads", "preview"
        std::function<Json(const std::string& what)> facts;                    // "game", "languages", "safe"
        std::function<void(bool on)> engineMenu;
        // "products", "buy", "finish", "restore", "watch": results come back through answer() with the same `done`.
        // "notice" with a text, "howto", "language" with a tag, "sound" with a name,
        // "interstitial" with the place of an ad, "start" with its difficulty as `done` and the number of a map from 1 or JSON:
        // {"map": 1, "initialVars": {..}}
        std::function<void(const std::string& what, const std::string& id, int done)> service;
    };
    GameMenus();
    ~GameMenus();
    // Before the first screen loads. The context goes before this object. `L` with RmlUi's plugin: the game's scripts, or null
    bool init(Rml::Context* context, lua_State* L, Host host);
    void closeLua();   // before the state closes
    void event(const std::string& name, const Json& data);
    void answer(const std::string& what, const std::string& id, const Json& result);
    // What call('action', ...) of a document does (docs/ui-scripting.md); null when the action answers nothing
    Json act(const std::string& action, const Json& args);
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace nemi::ui
