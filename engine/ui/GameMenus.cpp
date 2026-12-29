#include "GameMenus.h"
#include <RmlUi/Core/ElementDocument.h>
#include <cstdio>
#include <cstring>
#include <ctime>
#include "JsonModel.h"
#include "UiLua.h"
#include "engine/ui/fledge/MenuHost.h"
#include "engine/ui/fledge/generated/nemi_menus_fdg.h"
#include "third_party/rmlui/Source/Lua/Document.h"

namespace nemi::ui {

namespace {
// Whether the Lua value on top of the stack is this JSON
bool same(lua_State* L, const Json& j) {
    switch (lua_type(L, -1)) {
    case LUA_TBOOLEAN: return j.type() == Json::Type::Bool && j.boolean() == bool(lua_toboolean(L, -1));
    case LUA_TNUMBER: return j.type() == Json::Type::Number && std::strtod(j.numberLiteral().c_str(), nullptr) == lua_tonumber(L, -1);
    case LUA_TSTRING: { size_t n; const char* s = lua_tolstring(L, -1, &n); return j.isString() && std::string_view(s, n) == j.str(); }
    case LUA_TTABLE: {
        if (!j.isObject() && !j.isArray()) return false;
        luaL_checkstack(L, 3, "table too deep");
        const size_t count = j.isArray() ? j.items().size() : j.members().size();
        size_t there = 0;
        for (lua_pushnil(L); lua_next(L, -2); lua_pop(L, 1)) ++there;
        bool fine = there == count;
        for (size_t i = 0; fine && i < count; ++i) {
            if (j.isArray()) lua_rawgeti(L, -1, lua_Integer(i + 1)); else lua_getfield(L, -1, j.members()[i].first.c_str());
            fine = same(L, j.isArray() ? j.items()[i] : j.members()[i].second);
            lua_pop(L, 1);
        }
        return fine;
    }
    default: return false;
    }
}
// By the clock of the device
std::string today() {
    const std::time_t now = std::time(nullptr);
    char out[16];
    return std::string(out, std::strftime(out, sizeof out, "%Y-%m-%d", std::localtime(&now)));
}
} // namespace

struct GameMenus::Impl {
    Rml::Context* context = nullptr;
    lua_State* L = nullptr;
    int table = LUA_NOREF;              // `menus` of meta.lua
    Host host;
    JsonModel model;
    fl_fn_str_str_str__bool ask{};
    std::map<std::string, std::string, std::less<>> sent;   // the last texts of values: most asks send the same again
    std::string given;                  // the last text for the Fledge code, which copies it
    std::string* answer = nullptr;      // of the ask that runs
    static thread_local Impl* running;

    // What asks leave in the memory of the library (up to 16 KB each) goes when the menus open again with their state
    static constexpr int ASKS = 512;
    int asks = 0;
    static thread_local int open;       // menus of this thread, which share that memory

    ~Impl() { if (ask.fn && --open == 0) nemi_menus_fdg_thread_end(); }

    void start(const std::string& state) {
        Impl* before = std::exchange(running, this);
        nemi_menus_fdg_keep();
        ask = nemi_menus_fdg_open({state.data(), int64_t(state.size())});
        nemi_menus_fdg_keep();
        running = before;
        asks = 0;
        report();
    }
    void tidy() {
        std::string state;
        if (!tell("state", "", "null", &state) || state.empty()) { asks = 0; return; }
        nemi_menus_fdg_thread_end();
        start(state);
    }

    bool tell(const std::string& what, const std::string& name, const std::string& value, std::string* out = nullptr) {
        if (!ask.fn) return false;
        Impl* before = std::exchange(running, this);
        std::string* asked = std::exchange(answer, out);
        const auto text = [](const std::string& s) { return fl_str{s.data(), int64_t(s.size())}; };
        const bool fine = ask.fn(ask.ctx, text(what), text(name), text(value));
        answer = asked;
        running = before;
        report();
        if (++asks >= ASKS && !running && open == 1 && what != "state") tidy();
        return fine;
    }
    static void report() { if (const char* error = nemi_menus_fdg_error()) std::fprintf(stderr, "[ui] menus: %s\n", error); }
    static Rml::ElementDocument* document(int64_t id) { return reinterpret_cast<Rml::ElementDocument*>(intptr_t(id)); }

    // menus.on(what, ...) of meta.lua. `push` puts the arguments; the result, if one is wanted, stays on the stack
    template <class Push> bool script(const char* what, int results, Push push) {
        if (!L || table == LUA_NOREF) return false;
        lua_rawgeti(L, LUA_REGISTRYINDEX, table);
        lua_getfield(L, -1, "on");
        lua_remove(L, -2);
        if (!lua_isfunction(L, -1)) { lua_pop(L, 1); return false; }
        lua_pushstring(L, what);
        const int some = push();
        if (lua_pcall(L, 1 + some, results, 0) == LUA_OK) return true;
        std::fprintf(stderr, "[lua] menus: %s\n", lua_tostring(L, -1));
        lua_pop(L, 1);
        return false;
    }
    void pushText(const char* json) { luaPushJson(L, Json::parse(json)); }
    // A function of the game's scripts, "table.name". false: there is none
    bool callLua(const std::string& name, const Json& args) {
        const int count = int(args.items().size());
        if (!script("call", 1, [&] {
                luaL_checkstack(L, count + 4, "arguments");
                lua_pushstring(L, name.c_str());
                for (const Json& a : args.items()) luaPushJson(L, a);
                return 1 + count;
            })) return L && table != LUA_NOREF;   // it failed
        const bool found = lua_toboolean(L, -1);
        lua_pop(L, 1);
        return found;
    }
    void openLua();
};
thread_local GameMenus::Impl* GameMenus::Impl::running = nullptr;
thread_local int GameMenus::Impl::open = 0;

GameMenus::GameMenus() : impl_(std::make_unique<Impl>()) {}
GameMenus::~GameMenus() = default;

// menus.ask(what, name, value) -> fine, answer; menus.value(key [, value]): of the data model; menus.document(name)
void GameMenus::Impl::openLua() {
    lua_newtable(L);
    const auto add = [&](const char* name, lua_CFunction fn) {
        lua_pushlightuserdata(L, this);
        lua_pushcclosure(L, fn, 1);
        lua_setfield(L, -2, name);
    };
    add("ask", [](lua_State* s) {
        auto& im = *static_cast<Impl*>(lua_touserdata(s, lua_upvalueindex(1)));
        std::string answer;
        const bool fine = im.tell(luaL_checkstring(s, 1), luaL_optstring(s, 2, ""), lua_isnoneornil(s, 3) ? "null" : luaToJson(s, 3).dump(-1), &answer);
        lua_pushboolean(s, fine);
        if (answer.empty()) return 1;
        luaPushJson(s, Json::parse(answer));
        return 2;
    });
    add("value", [](lua_State* s) {
        auto& im = *static_cast<Impl*>(lua_touserdata(s, lua_upvalueindex(1)));
        const std::string key = luaL_checkstring(s, 1);
        const auto at = im.model.kept.find(key);
        if (at == im.model.kept.end()) return 0;
        if (lua_gettop(s) > 1) {
            std::erase_if(im.sent, [&](const auto& s) { return s.first == key || s.first.starts_with(key + "."); });
            im.model.set(key, luaToJson(s, 2));
        }
        luaPushJson(s, at->second);
        return 1;
    });
    add("document", [](lua_State* s) {
        auto& im = *static_cast<Impl*>(lua_touserdata(s, lua_upvalueindex(1)));
        std::string id;
        im.tell("document", luaL_checkstring(s, 1), "null", &id);
        auto* found = document(std::strtoll(id.c_str(), nullptr, 10));
        if (!found) return 0;
        Rml::Lua::LuaType<Rml::Lua::Document>::push(s, found, false);
        return 1;
    });
    lua_pushvalue(L, -1);
    table = luaL_ref(L, LUA_REGISTRYINDEX);
    lua_setglobal(L, "_menus");
}

bool GameMenus::init(Rml::Context* context, lua_State* L, Host asked) {
    using Run = Impl;
    static const nemi_menu_host table = {
        .load = [](const char* name) -> int64_t {
            return int64_t(reinterpret_cast<intptr_t>(Run::running->context->LoadDocument("engine/ui/screens/" + std::string(name) + ".rml")));   // the game's ui/screens/<name>.rml
        },
        .show = [](int64_t id, bool visible) { if (visible) Run::document(id)->Show(); else Run::document(id)->Hide(); },
        .front = [](int64_t id) { Run::document(id)->PullToFront(); },
        .close = [](int64_t id) { Run::document(id)->Close(); },
        .part = [](int64_t id) -> const char* {
            Impl& im = *Run::running;
            im.given = Run::document(id)->GetAttribute<Rml::String>("menu", "");
            return im.given.c_str();
        },
        .value = [](const char* key, const char* json) {
            Impl& im = *Run::running;
            std::string& last = im.sent[key];
            if (last == json) return;
            Json value = Json::parse(json);
            // a document may change parameters by itself, so only empty ones are surely the same
            last = std::string_view(key) == "params" && !value.members().empty() ? "" : json;
            if (const char* part = std::strchr(key, '.')) im.model.set(std::string(key, part), part + 1, std::move(value));
            else im.model.set(key, std::move(value));
        },
        .profile = [](const char* json, bool save) {
            Impl& im = *Run::running;
            Json profile = Json::parse(json);
            if (save && !im.host.is("preview")) im.host.save(profile);
            im.script("profile", 0, [&] { luaPushJson(im.L, profile); return 1; });
            im.model.set("profile", std::move(profile));
        },
        .changed = []() -> const char* {
            Impl& im = *Run::running;
            im.given.clear();
            if (im.script("changed", 1, [] { return 0; })) {
                if (lua_istable(im.L, -1) && !same(im.L, im.model.kept["profile"])) im.given = luaToJson(im.L, -1).dump(-1);
                lua_pop(im.L, 1);
            }
            return im.given.c_str();
        },
        .params = [](const char* name, const char* json, bool asked) {
            Impl& im = *Run::running;
            im.script("params", 0, [&] { lua_pushstring(im.L, name); if (asked) return 1; im.pushText(json); return 2; });
        },
        .hook = [](const char* name, const char* what) {
            Impl& im = *Run::running;
            if (!im.script("hook", 1, [&] { lua_pushstring(im.L, name); lua_pushstring(im.L, what); return 2; })) return false;
            const bool done = lua_toboolean(im.L, -1);
            lua_pop(im.L, 1);
            return done;
        },
        .call = [](const char* name) { return Run::running->callLua(name, Json::array()); },
        .choice = [](const char* name, const char* which) {
            Impl& im = *Run::running;
            im.script("choice", 0, [&] { lua_pushstring(im.L, name); lua_pushstring(im.L, which); return 2; });
        },
        .event = [](const char* name, const char* json) {
            Impl& im = *Run::running;
            im.script("event", 0, [&] {
                lua_pushstring(im.L, name);
                if (std::string_view(name) == "profile") return 1;   // it has the profile already
                im.pushText(json);
                return 2;
            });
        },
        .current = [](const char* name) {
            Impl& im = *Run::running;
            im.script("current", 0, [&] { if (*name) lua_pushstring(im.L, name); else lua_pushnil(im.L); return 1; });
        },
        .answer = [](const char* json) { if (Run::running->answer) *Run::running->answer = json; },
        .done = [](int32_t done, const char* json) {
            Impl& im = *Run::running;
            if (done) im.script("done", 0, [&] { lua_pushinteger(im.L, done); im.pushText(json); return 2; });
        },
        .data = [](const char* what) -> const char* {
            Impl& im = *Run::running;
            const std::string name = what;
            im.given.clear();
            if (name == "saved") im.given = im.host.saved();
            else if (name.starts_with("ui/")) { if (!im.host.file(name, im.given)) im.given.clear(); }
            else if (name == "today") im.given = today();
            else im.given = im.host.facts(name).dump(-1);
            return im.given.c_str();
        },
        .text = [](const char* key, const char* name, double n) -> const char* {
            Impl& im = *Run::running;
            im.given = im.host.text(key, name, n);
            return im.given.c_str();
        },
        .has_text = [](const char* key) { return Run::running->host.hasText(key); },
        .is = [](const char* what) { return Run::running->host.is(what); },
        .engine_menu = [](bool on) { Run::running->host.engineMenu(on); },
        .now = [] { return double(std::time(nullptr)); },
        .service = [](const char* what, const char* id, int32_t done) { Run::running->host.service(what, id, done); },
        .log = [](const char* text) { std::printf("[ui] %s\n", text); std::fflush(stdout); }};
    Impl& im = *impl_;
    im.context = context;
    im.host = std::move(asked);
    if (!im.model.open(context, "meta")) return false;
    // data-event-click="call('shop.buy', it.id)", "open('shop')", "back()"
    const auto bind = [&im](const char* event, const char* action) {
        im.model.rml.BindEventCallback(event, [&im, action](Rml::DataModelHandle, Rml::Event&, const Rml::VariantList& given) {
            Json args = Json::array();
            for (size_t i = action ? 0 : 1; i < given.size(); ++i) args.push(fromVariant(given[i]));
            const std::string name = action ? action : given.empty() ? "" : given[0].Get<Rml::String>();
            if (!im.callLua(name, args)) im.tell("act", name, args.dump(-1));
        });
    };
    bind("call", nullptr);
    bind("open", "ui.open");
    bind("back", "ui.back");
    nemi_menus_bind(&table);
    im.start("");
    if (!im.ask.fn) return false;
    ++Impl::open;
    if ((im.L = L)) im.openLua();
    return true;
}

void GameMenus::closeLua() {
    impl_->L = nullptr;
    impl_->table = LUA_NOREF;
}
void GameMenus::event(const std::string& name, const Json& data) { impl_->tell("event", name, data.dump(-1)); }
void GameMenus::answer(const std::string& what, const std::string& id, const Json& result) { impl_->tell(what, id, result.dump(-1)); }
Json GameMenus::act(const std::string& action, const Json& args) {
    std::string answer;
    impl_->tell("act", action, args.dump(-1), &answer);
    return answer.empty() ? Json() : Json::parse(answer);
}

} // namespace nemi::ui
