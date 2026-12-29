#include "ClientMods.h"

extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>

#include "engine/mods/Mods.h"
#include "engine/platform/Platform.h"

namespace nemi::client {

namespace {
std::mutex g_mutex;
std::shared_ptr<const mods::ModSet> g_set;
bool g_activated = false;

std::string modsFolder() { return platform::userDataDir() + "/mods"; }

int luaList(lua_State* L) {
    std::shared_ptr<const mods::ModSet> set;
    { std::lock_guard<std::mutex> lock(g_mutex); set = g_set; }
    const std::string text = set ? set->report().dump(-1) : std::string("{\"active\":0,\"mods\":[],\"conflicts\":[],\"errors\":[],\"setHash\":\"\"}");
    lua_pushlstring(L, text.data(), text.size());
    return 1;
}

int luaSetOrder(lua_State* L) {
    const std::string order = mods::cleanOrder(luaL_checkstring(L, 1));
    std::error_code ec;
    std::filesystem::create_directories(modsFolder(), ec);
    std::ofstream f(modsFolder() + "/order.json", std::ios::binary | std::ios::trunc);
    f << order;
    f.close();
    platform::syncUserData();
    lua_pushboolean(L, bool(f));
    return 1;
}

int luaFolder(lua_State* L) {
    lua_pushstring(L, "mods");   // inside the game's user data folder; never expose the full local path to scripts
    return 1;
}
} // namespace

void activatePlayerMods() {
    if (g_activated) return;
    g_activated = true;
    std::string text;
    if (!platform::readContentFile("game.json", text)) return;
    Json game;
    try { game = Json::parse(text); } catch (const std::exception&) { return; }
    if (!game["mods"].isObject() || !game["mods"].getBool("enabled", false)) return;
    mods::Policy policy{game, {}};
    if (const std::string path = game["mods"].getStr("trust"); !path.empty()) platform::readContentFile(path, policy.trust);
    if (const std::string warning = policy.state().getStr("warning"); !warning.empty()) std::fprintf(stderr, "[mods] %s\n", warning.c_str());
    std::vector<std::string> folders{modsFolder()};
#if !defined(__ANDROID__) && !defined(__EMSCRIPTEN__)
    if (const char* dev = std::getenv("NEMI_MODS_DIR"); dev && *dev) folders.push_back(dev);   // mod authors' folder
#endif
    std::string orderText;
    if (std::ifstream f(modsFolder() + "/order.json", std::ios::binary); f) orderText.assign(std::istreambuf_iterator<char>(f), {});
    auto set = std::make_shared<const mods::ModSet>(mods::resolve(policy, folders, orderText));
    const Json& report = set->report();
    for (const auto& m : report["mods"].items()) {
        const std::string id = m.getStr("id"), version = m.getStr("version"), signer = m.getStr("signedBy"), error = m.getStr("error");
        if (m.getBool("active", false))
            std::fprintf(stderr, "[mods] %s %s: %s%s\n", id.c_str(), version.c_str(),
                         signer.empty() ? "sandboxed" : "trusted, signed by ", signer.c_str());
        else if (!error.empty())
            std::fprintf(stderr, "[mods] %s: off: %s\n", id.c_str(), error.c_str());
        for (const auto& w : m["warnings"].items()) std::fprintf(stderr, "[mods] %s: %s\n", id.c_str(), w.str().c_str());
    }
    for (const auto& c : report["conflicts"].items())
        std::fprintf(stderr, "[mods] conflict (%s) %s: %s wins over %s\n", c.getStr("kind").c_str(), c.getStr("target").c_str(),
                     c.getStr("winner").c_str(), c.getStr("loser").c_str());
    { std::lock_guard<std::mutex> lock(g_mutex); g_set = set; }
    if (set->empty()) return;
    std::fprintf(stderr, "[mods] %zu active, set %s\n", set->activeCount(), set->setHash().substr(0, 16).c_str());
    platform::setContentOverlay([set](const std::string& rel, const platform::ContentBaseReader& base, std::string& out) {
        return set->read(rel, base, out);
    });
}

void openPlayerModsLua(lua_State* L) {
    lua_newtable(L);
    lua_pushcfunction(L, luaList); lua_setfield(L, -2, "list");
    lua_pushcfunction(L, luaSetOrder); lua_setfield(L, -2, "setOrder");
    lua_pushcfunction(L, luaFolder); lua_setfield(L, -2, "folder");
    lua_setglobal(L, "mods");
}

} // namespace nemi::client
