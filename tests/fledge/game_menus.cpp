// The menus of a game (engine/ui/GameMenus.h) in RmlUi: profile, shop, screens, popups and the scripts of a game in Lua over them.
// Two games: one from the templates of engine/ui/templates, one from the kit of the game wizard. Then clicks by chance.
// The templates also play without any Lua: their screens have no scripts.
// With arguments, the Lua that did this before (engine/assets/ui/lib/meta.lua), the folder of the templates and the kit of the wizard
// with scripts in Lua, it plays the same with both and compares.
#include <RmlUi/Core.h>
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <sstream>
#include <vector>
#include "engine/ui/GameMenus.h"
#include "engine/ui/UiLua.h"
#include "ui_host.h"
extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

using namespace nemi;

namespace {
bool read(const std::string& path, std::string& out) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    out.assign(std::istreambuf_iterator<char>(in), {});
    return true;
}

// What the client gives to scripts, with a store and ads that answer when the test says so
const char* const HOST = R"lua(
log, queue = {}, {}
local function canon(v, key)
    if key == "_watched" then return "times" end
    if type(v) == "table" then
        local names, out = {}, {}
        for k in pairs(v) do if k ~= "rewarded" and k ~= "settled" then names[#names + 1] = k end end   -- notes of old screens for results in their parameters
        table.sort(names, function(a, b) return tostring(a) < tostring(b) end)
        for _, k in ipairs(names) do out[#out + 1] = tostring(k) .. "=" .. canon(v[k], k) end
        return "{" .. table.concat(out, ",") .. "}"
    end
    if type(v) == "number" then return string.format("%.10g", v) end
    return type(v) == "function" and "fn" or tostring(v)
end
function say(...) local out = {} for _, v in ipairs({...}) do out[#out + 1] = canon(v) end log[#log + 1] = table.concat(out, " ") end
print = say
function game.languages() return {{id = "en", name = "English"}, {id = "ru", name = "Русский"}} end
function game.setLanguage(l) if type(l) ~= "string" then error("no language") end setLanguage(l) emit("language", l) end
function game.name() return "Test" end
function game.maps() return {"One", "Two", "Three"} end
function game.touch() return false end
function game.safeArea() return {left = 0, top = safeTop or 10.5, right = 3, bottom = 0} end
function game.engineMenu(on) say("engineMenu", on) end
function game.start(i, o) say("start", i, o) end
function game.notice(t) say("notice", t) end
function game.howto(o) say("howto", o) end
function saved(t) say("save", t) end
store = {}
function store.available() return not is("noStore") end
function store.products(fn) fn({{id = "pack", price = "1.99 $"}, {id = "noads", price = "3 $"}}) end
local token = 0
function store.buy(id, fn) say("buy", id); token = token + 1; local t = "t" .. token
    queue[#queue + 1] = function() fn({product = id, state = is("noPay") and "cancelled" or "purchased", token = t, error = is("noPay") and "no" or nil}) end end
function store.finish(t) say("finish", t) end
function store.restore(fn) queue[#queue + 1] = function() fn({{product = "noads", state = "purchased", token = "old"}, {product = "pack", state = "pending", token = "p"}}) end end
ads = {}
function ads.available() return not is("noAds") end
function ads.show(f, fn, place) say("ad", f, place); queue[#queue + 1] = function() fn({shown = true, rewarded = not is("noReward")}) end end
sound = {play = function(n) say("sound", n) end}
-- The ready screens change the profile once where their scripts did it piece by piece: the last state of a step counts
function brief()
    local last, out = {}, {}
    for i, line in ipairs(log) do local kind = line:match("^save ") or line:match("^event profile ") if kind then last[kind] = i end end
    for i, line in ipairs(log) do
        local kind = line:match("^save ") or line:match("^event profile ")
        if not kind or last[kind] == i then out[#out + 1] = line end
    end
    table.sort(out)
    return out
end
function answerAll() local q = queue; queue = {}; for _, fn in ipairs(q) do fn() end end
)lua";

// The menus call the same functions, through these
const char* const BRIDGE = R"lua(
function hostFacts(what) if what == "safe" then return game.safeArea() end
    return {name = game.name(), maps = game.maps(), language = game.language(), touch = false} end
local facts = hostFacts
function hostFacts(what) if what == "languages" then return game.languages() end return facts(what) end
function hostService(what, id, done)
    if what == "finish" then store.finish(id)
    elseif what == "products" then store.products(function(list) answer("prices", "", list) end)
    elseif what == "buy" then store.buy(id, function(p) answer("bought", id, {done = done, purchase = p}) end)
    elseif what == "notice" then game.notice(id)
    elseif what == "howto" then game.howto(true)
    elseif what == "language" then game.setLanguage(id)
    elseif what == "start" then
        local m = decodeText(id)
        if type(m) == "table" then game.start(m.map, {difficulty = done, initialVars = m.initialVars}) else game.start(m, {difficulty = done}) end
    elseif what == "sound" then sound.play(id)
    elseif what == "interstitial" then ads.show("interstitial", function() end, id)
    elseif what == "restore" then store.restore(function(list) answer("restored", "", {done = done, list = list}) end)
    else ads.show("rewarded", function(r) answer("watched", id, {done = done, rewarded = r.rewarded}) end, id) end
end
)lua";

struct Game {
    std::string root, screens, scripts;
    std::vector<std::pair<std::string, std::string>> data;
    std::map<std::string,int>* startupLoads = nullptr;
    bool operator()(const std::string& path, std::string& out) const {
        for (const auto& [name, text] : data) if (name == path) { out = text; return true; }
        if (startupLoads && path.starts_with("ui/screens/")) {
            const auto name = std::filesystem::path(path).stem().string();
            const auto attempt = ++(*startupLoads)[name];
            if (name == "missing" || (name == "transient" && attempt == 1)) return false;
            out = "<rml><head><title>Startup</title></head><body/></rml>";
            return true;
        }
        if (path.starts_with("ui/screens/")) {
            if (!read(screens + path.substr(10), out)) return false;
            std::string name = std::filesystem::path(path).stem().string();
            for (const auto& [from, to] : {std::pair<std::string, std::string>{"$NAME", name}, {"$TITLE", name}})
                for (size_t at; (at = out.find(from)) != std::string::npos;) out.replace(at, from.size(), to);
            return true;
        }
        if (path == "engine/fonts/ui.ttf" || path == "fonts/title.ttf") return read(root + "/engine/assets/fonts/ui.ttf", out);
        if (path == "engine/ui/keyboard.rml" || path.ends_with("keyboard.rml")) { out = "<rml><body/></rml>"; return true; }
        if (path.ends_with(".rcss")) return read(root + "/engine/assets/ui/" + std::filesystem::path(path).filename().string(), out);
        return !scripts.empty() && path.ends_with(".lua") && read(scripts + path.substr(2), out);
    }
};

struct Player {
    ui::UiLayer& ui;
    ui::GameMenus* menus = nullptr;
    lua_State* L = luaL_newstate();
    std::string out, profile, language = "en";
    std::set<std::string> flags;
    bool quiet = false, brief = false, lua = true;

    static bool hasText(std::string_view key) { return key == "price.gems" || key == "currency.gold"; }
    std::string text(const std::string& key, const std::string& name, int64_t n) const { return language + ":" + key + (name.empty() ? "" : "{" + name + "=" + std::to_string(n) + "}"); }
    void save(const Json& kept) {
        profile = kept.dump(2);
        if (!quiet) call("saved", {kept});
    }

    // an empty `meta`: menus without Lua
    Player(ui::UiLayer& layer, const Game& game, const std::string& meta, ui::GameMenus* fledge) : ui(layer), menus(fledge) {
        lua = !meta.empty();
        ui::luaSandbox(L, game);
        lua_newtable(L);
        lua_setglobal(L, "game");
        ui.attachLua(L);
        add("click", [](lua_State* s) { lua_pushboolean(s, self(s).click(luaL_checkstring(s, 1), int(luaL_optinteger(s, 2, 1)))); return 1; });
        add("rename", [](lua_State* s) { self(s).rename(luaL_checkstring(s, 1)); return 0; });
        add("emit", [](lua_State* s) { self(s).emit(luaL_checkstring(s, 1), ui::luaToJson(s, 2)); return 0; });
        add("answer", [](lua_State* s) { self(s).menus->answer(luaL_checkstring(s, 1), luaL_checkstring(s, 2), ui::luaToJson(s, 3)); return 0; });
        add("flag", [](lua_State* s) { if (lua_toboolean(s, 2)) self(s).flags.insert(lua_tostring(s, 1)); else self(s).flags.erase(lua_tostring(s, 1)); return 0; });
        add("is", [](lua_State* s) { lua_pushboolean(s, self(s).flags.count(lua_tostring(s, 1)) != 0); return 1; });
        add("setLanguage", [](lua_State* s) { self(s).language = lua_tostring(s, 1); return 0; });
        add("language", [](lua_State* s) { lua_pushstring(s, self(s).language.c_str()); return 1; });
        add("preview", [](lua_State* s) { lua_pushboolean(s, self(s).flags.count("preview") != 0); return 1; });
        add("hasText", [](lua_State* s) { lua_pushboolean(s, hasText(luaL_checkstring(s, 1))); return 1; });
        add("tr", [](lua_State* s) {
            std::string name;
            int64_t n = 0;
            if (lua_istable(s, 2)) {
                lua_pushnil(s);
                if (lua_next(s, 2)) { name = lua_tostring(s, -2); n = int64_t(lua_tonumber(s, -1)); lua_pop(s, 2); }
            }
            lua_pushstring(s, self(s).text(luaL_checkstring(s, 1), name, n).c_str());
            return 1;
        });
        add("save", [](lua_State* s) { self(s).save(ui::luaToJson(s, 2)); return 0; });
        add("load", [](lua_State* s) {
            if (self(s).profile.empty()) return 0;
            ui::luaPushJson(s, Json::parse(self(s).profile));
            return 1;
        });
        add("decodeText", [](lua_State* s) { ui::luaPushJson(s, Json::parse(luaL_checkstring(s, 1))); return 1; });
        add("encodeText", [](lua_State* s) { lua_pushstring(s, ui::luaToJson(s, 1).dump(-1).c_str()); return 1; });
        for (const auto& [name, text] : game.data) { lua_pushstring(L, text.c_str()); lua_setglobal(L, ("file:" + name).c_str()); }
        run("game.decode, game.encode = decodeText, encodeText function game.json(p) local t = _G['file:' .. p] return t and decodeText(t) end");
        run("game.preview, game.hasText, game.tr, game.language, storage = preview, hasText, tr, language, {save = save, load = load}");
        run(HOST);
        if (menus) {
            run(BRIDGE);
            ui::GameMenus::Host host;
            host.file = [game](const std::string& path, std::string& text) { return game(path, text); };
            host.saved = [this] { return profile; };
            host.save = [this](const Json& kept) { save(kept); };
            host.text = [this](const std::string& key, const std::string& name, double n) { return text(key, name, int64_t(n)); };
            host.hasText = [](const std::string& key) { return hasText(key); };
            host.is = [this](const std::string& what) { return what == "preview" ? flags.count(what) != 0 : flags.count(what == "store" ? "noStore" : "noAds") == 0; };
            host.facts = [this](const std::string& what) { return call("hostFacts", {Json::string(what)}); };
            host.engineMenu = [this](bool on) { call("game.engineMenu", {Json::fromBool(on)}); };
            host.service = [this](const std::string& what, const std::string& id, int done) { call("hostService", {Json::string(what), Json::string(id), Json::number(int64_t(done))}); };
            if (!menus->init(ui.context(), lua ? L : nullptr, std::move(host))) out += "NO MENUS\n";
        }
        run(meta);
        add("ask", [](lua_State* s) { self(s).menus->answer(luaL_checkstring(s, 1), "", ui::luaToJson(s, 2)); return 0; });
        run(lua ? "function boot() ui.boot(false) end function home() ui.home() end" : "function boot() ask('boot', false) end function home() ask('home', {}) end");
    }
    static Player& self(lua_State* s) { return *static_cast<Player*>(lua_touserdata(s, lua_upvalueindex(1))); }
    void add(const char* name, lua_CFunction fn) {
        lua_pushlightuserdata(L, this);
        lua_pushcclosure(L, fn, 1);
        lua_setglobal(L, name);
    }
    void run(const std::string& code) {
        std::string error;
        if (!ui::luaRunString(L, code, "=test", &error)) out += "error " + error + "\n";
    }
    Json call(const std::string& name, const std::vector<Json>& args) {
        const int base = lua_gettop(L);
        const auto dot = name.find('.');
        lua_getglobal(L, name.substr(0, dot).c_str());
        if (dot != std::string::npos) lua_getfield(L, -1, name.c_str() + dot + 1);
        for (const Json& a : args) ui::luaPushJson(L, a);
        Json result;
        if (lua_pcall(L, int(args.size()), 1, 0) == LUA_OK) result = ui::luaToJson(L, -1);
        else out += std::string("error ") + lua_tostring(L, -1) + "\n";
        lua_settop(L, base);
        return result;
    }
    void emit(const std::string& name, const Json& data) {   // GameClient::luaEmit
        if (menus) menus->event(name, data);
        if (lua) call("game._emit", {Json::string(name), data});
    }

    template <class F> static void each(Rml::Element* e, F f) {
        if (!e->IsVisible()) return;
        f(e);
        for (int i = 0; i < e->GetNumChildren(); ++i) each(e->GetChild(i), f);
    }
    template <class F> void each(F f) {
        for (int i = 0; i < ui.context()->GetNumDocuments(); ++i)
            if (auto* d = ui.context()->GetDocument(i); d->GetNumChildren()) each(static_cast<Rml::Element*>(d), f);
    }
    // The templates with scripts named the same actions differently
    static std::string action(Rml::Element* e) {
        std::string text = e->GetAttribute<Rml::String>("onclick", "") + e->GetAttribute<Rml::String>("data-event-click", "");
        for (const auto& [from, to] : {std::pair<std::string, std::string>{"Shop_tab", "shop.tab"}, {"Shop_press", "shop.press"}, {"Levels_play", "levels.play"},
                 {"Settings_reset()", "call('settings.reset')"}, {"Dialog_close(", "call('dialog.close', "}, {"game.howto(true)", "call('game.howto', true)"},
                 {"ui.home(); WizMeta.play()", "call('wizard.home_play')"}, {"WizMeta.resetTutorial(); WizMeta.startTutorial()", "call('wizard.tutorial_again')"},
                 {"WizMeta.play()", "call('wizard.play')"}, {"WizMeta.startTutorial", "wizard.tutorial"}, {"WizMeta.startLevel", "wizard.level"}, {"WizMeta.buyUpgrade", "wizard.buy"},
                 {"WizMeta.claimDaily()", "call('wizard.claim')"}, {"WizMeta.toggleHints()", "call('wizard.hints')"}, {"WizSettings_lang()", "call('settings.language')"},
                 {"WizResult_double()", "call('wizard.double')"}, {"WizResult_next()", "call('wizard.next')"}, {"ui.popup('daily')", "call('ui.popup', 'daily')"},
                 {"ui.closePopup('daily')", "call('ui.closePopup', 'daily')"},
                 {"ui.open(", "open("}, {"ui.back()", "back()"}, {"ui.home()", "call('ui.home')"}})
            if (const size_t at = text.find(from); at != std::string::npos) text.replace(at, from.size(), to);
        return text;
    }
    bool click(const std::string& text, int n) {
        Rml::Element* found = nullptr;
        each([&](Rml::Element* e) { if (action(e).find(text) != std::string::npos && n-- == 1) found = e; });
        if (found) found->Click();
        return found != nullptr;
    }
    std::string clickAny(unsigned chance) {
        std::vector<Rml::Element*> all;
        each([&](Rml::Element* e) { if (!action(e).empty()) all.push_back(e); });
        if (all.empty()) return "nothing";
        Rml::Element* e = all[chance % all.size()];
        const std::string what = action(e);
        e->Click();
        return what;
    }
    void rename(const std::string& name) {
        each([&](Rml::Element* e) {
            if (e->GetTagName() != "input") return;
            e->SetAttribute("value", name);
            e->DispatchEvent("change", {{"value", Rml::Variant(name)}});
        });
    }
    void look(const std::string& name) {
        ui.update();
        ui.update();
        out += "--- " + name + "\n";
        run(brief ? "said = table.concat(brief(), '\\n') log = {}" : "said = table.concat(log, '\\n') log = {}");
        lua_getglobal(L, "said");
        out += lua_tostring(L, -1);
        lua_pop(L, 1);
        std::vector<std::string> shown;
        for (int i = 0; i < ui.context()->GetNumDocuments(); ++i) {
            auto* d = ui.context()->GetDocument(i);
            if (!d->GetNumChildren()) continue;
            std::string line = d->GetSourceURL().substr(d->GetSourceURL().rfind('/') + 1) + (d->IsVisible() ? " shows " : " hidden ");
            if (d->IsVisible()) each(static_cast<Rml::Element*>(d), [&](Rml::Element* e) {
                line += "<" + e->GetTagName() + "." + e->GetClassNames() + (e->IsPseudoClassSet("focus") ? " focus" : "") + ">" + e->GetAttribute<Rml::String>("style", "") + e->GetAttribute<Rml::String>("value", "");
                if (auto* text = rmlui_dynamic_cast<Rml::ElementText*>(e)) line += text->GetText();
            });
            shown.push_back(line);
        }
        std::sort(shown.begin(), shown.end());   // by chance in Lua after a language changed
        for (const std::string& line : shown) out += "\n" + line;
        out += "\n";
    }
};

const char* const SHOP = R"({"items":[{"id":"sword","name":"@sword","description":"Cuts","price":{"gold":120},"give":{"skins.sword":true},"once":true},
    {"id":"gems","price":{"gold":50,"xp":2},"give":{"gems":5},"icon":"g"},{"id":"dear","name":"Dear","price":{"gems":7},"give":{"gold":1.5}}],
    "products":[{"id":"pack","name":"Pack","give":{"gems":100}},{"id":"noads","name":"No ads","give":{"no_ads":true},"once":true}],
    "rewarded":[{"id":"free","name":"Free","give":{"gold":25},"cooldown":300},{"id":"more","label":"Again","give":{"gold":5}}]})";

Game templates(const std::string& root, const std::string& screens) {
    return {root, screens, "", {
        {"ui/profile.json", R"({"gold":100,"gems":3,"level":1,"xp":0,"name":"Ann","list":[1,2],"stats":{"wins":0,"matches":0},"skins":{}})"},
        {"ui/shop.json", SHOP},
        {"ui/screens.json", R"({"start":"home","afterMatch":"result","screens":{"dialog":{"popup":true}}})"}}};
}
// `kit`: the folder of the kit; that of before had scripts in Lua, which games made with it have copies of
Game wizard(const std::string& root, const std::string& kit) {
    return {root, kit + "/ui/screens", kit + "/ui", {
        {"ui/profile.json", R"({"gold":100,"gems":0,"level":1,"xp":0,"name":"Bo"})"}, {"ui/shop.json", SHOP},
        {"ui/wizard.json", R"({"currencies":[{"id":"gold"},{"id":"gems"}],"levels":[{"map":2,"title":"@first","reward":{"gold":40},"firstReward":{"gold":90,"gems":1}},
            {"map":3,"stars":[10,20],"boss":true}],"upgrades":[{"id":"hp","name":"Health","max":2,"cost":{"gold":30},"growth":10}],
            "tutorial":{"map":1,"reward":{"gold":10}},"daily":{"rewards":[{"gold":50},{"gems":2}]},"ads":{"interstitialEvery":2,"rewardedDouble":true},"winReward":{"gold":3}})"},
        {"ui/screens.json", R"({"start":"home","afterMatch":"result","screens":{"daily":{"popup":true}}})"}}};
}

using Steps = std::vector<const char*>;
const Steps FIRST{
    "for _, e in ipairs({'open', 'close', 'profile', 'shop', 'matchEnd', 'back'}) do game.on(e, function(d) say('event ' .. e, d) end) end",
    "ui.boot(false)", "emit('screen', 'menu')",
    "say(ui.current(), ui.root(), ui.isOpen('home'), ui.isOpen('shop'), ui.params(), ui.document() ~= nil, ui.document('shop') == nil)",
    "say(click('open(\\'shop\\')'))", "click('shop.press', 1)", "click('shop.press', 2)", "click('shop.press', 3)",
    "say(click('\\'product\\')'))", "flag('noPay', true) click('shop.press', 4) answerAll()", "flag('noPay') click('shop.press', 4) click('shop.press', 5) answerAll()",
    "click('\\'rewarded\\')')", "flag('noReward', true) click('shop.press', 6) answerAll()", "flag('noReward') click('shop.press', 6) answerAll()", "click('shop.press', 6) answerAll()",
    "say(shop.cooldown('free') > 290, shop.cooldown('more'), shop.cooldown('nobody'))",
    "shop.watch('nobody', function(ok) say('watched', ok) end)", "shop.restore(function(ok) say('restored', ok) end) answerAll()",
    "emit('purchase', {product = 'pack', state = 'purchased', token = 'late'}) emit('purchase', {product = 'pack', state = 'purchased', token = 'late'})",
    "say(shop.buy('nobody')) say(shop.buy('free')) say(shop.list('item')) say(#shop.list())",
    "flag('noStore', true) flag('noAds', true) profile.save() ui.refresh('shop') profile.set('a.b.c', 5)", "flag('noStore') flag('noAds')",
    "say(profile.get('a.b.c'), profile.get('a.b'), profile.get('no.where', 7), profile.get('a.b.c.d', 8), profile.add('a.b.c', -2.5), profile.add('new.one'), profile.set('x', nil))",
    "say(profile.can({gold = 1, gems = 2}), profile.can({gold = 1e9}), profile.can({}), profile.can(nil)) say(profile.spend({gold = 1e9})) say(profile.spend({gold = 1}))",
    "profile.give({gold = 5, ['stats.best'] = {1, 2, {x = 'y'}}, title = 'Sir'}) profile.merge({stats = {wins = 4, best = {9}}, list = {}, more = {deep = {er = true}}})",
    "local d = profile.data d.gold = 777 d.stats.wins = 9 profile.save() say(profile.get('gold'), profile.can({gold = 777})) profile.add('gold', 1) say(d.gold, d == profile.data)",
    "local s = profile.get('stats') s.matches = 55 profile.set('q', 1) say(profile.get('stats.matches'), s.matches)",
    "ui.back()", "say(ui.back())", "click('\\'levels\\')')", "click('levels.play') click('levels.play', 2)", "click('back()')",
    "emit('screen', 'playing')", "emit('matchEnd', {won = true, seconds = 90, map = 1, mapTitle = 'One'}) emit('screen', 'menu')", "ui.back()", "click('ui.home')",
    "emit('matchEnd', {won = false, seconds = 9, map = 2, mapTitle = 'Two'})", "ui.open('settings')", "click('settings.reset')",
    "say(ui.current(), ui.isOpen('dialog'), ui.root(), ui.params('dialog'))", "click('dialog.close\\', \\'cancel')", "click('settings.reset') click('dialog.close\\', \\'ok')",
    "click('setLanguage', 2)", "ui.popup('dialog', {title = 'T', text = 'x', alert = true}) ui.popup('dialog', {title = 'U'})", "game.setLanguage('en')",
    "ui._reload()", "say(ui.back())", "say(ui.closePopup(), ui.closePopup('dialog'), ui.closePopup('nobody'))",
    "ui.open('profile') rename('Bob')", "ui.back()",
    "ui.screen('settings', {open = function(p, d) say('open', p, d ~= nil) p.seen = true end, close = function(d) say('close', d ~= nil) end, back = function() say('asked') return stay end})",
    "ui.open('settings', {n = 1, f = function() end})", "say(ui.params().seen, type(ui.params().f)) stay = true say(ui.back())", "stay = nil emit('back')",
    "ui.replace('levels', {a = 1})", "ui.reset('blank')", "say(ui.root(), ui.back())", "say(pcall(ui.open, 'nothing'))", "say(ui.current())", "ui.open('home', {x = {1, 2}}) ui.home({y = 2})",
    "ui.set('state', {n = 1, list = {1, 2}}) ui.set('level', 4) say(ui.get('level'), ui.get('nothing')) local s = ui.get('state') s.n = 2 say(ui.get('state').n)",
    "local fn = game.on('profile', function() error('bad') end) profile.add('gold', 1) game.off('profile', fn) profile.add('gold', 1)",
    "ui.screen('blank', {open = function() error('worse') end}) ui.open('blank')", "safeTop = 44 emit('resize')", "ui.start('shop')", "profile.reset()", "say(profile.data)",
    "flag('preview', true) ui.preview('dialog', {title = 'P'}) profile.add('gold', 3) shop.buyReal('pack', function(...) say('real', ...) end) shop.watch('free', function(...) say('ad', ...) end)", "emit('screen', 'playing')"};
const Steps SECOND{"for _, e in ipairs({'open', 'close', 'shop'}) do game.on(e, function(d) say('event ' .. e, d) end) end", "profile.merge({gold = 500, old = {}})",
    "ui.boot(false) emit('screen', 'menu')", "click('wizard.play')", "emit('matchEnd', {won = true, seconds = 90, map = 1, vars = {}})", "click('ui.home')", "click('\\'daily')", "click('wizard.claim')",
    "click('\\'upgrades')", "click('wizard.buy')", "click('wizard.buy')", "click('back()') click('\\'levels')", "click('wizard.level')", "emit('matchEnd', {won = true, seconds = 400, map = 2, vars = {}})",
    "click('wizard.double') answerAll()", "click('wizard.next')", "click('ui.home')", "click('\\'settings')", "click('wizard.hints')", "click('settings.language')"};

// Without scripts: the ready screens and what happens around them
const Steps THIRD{"boot()", "emit('screen', 'menu')", "click('open(\\'shop\\')')", "click('shop.press', 1)", "click('shop.press', 2)", "click('\\'product\\')')", "click('shop.press', 1) answerAll()",
    "click('\\'rewarded\\')')", "click('shop.press', 1) answerAll()", "click('back()')", "click('\\'levels\\')')", "click('levels.play')", "emit('screen', 'playing')",
    "emit('matchEnd', {won = true, seconds = 90, map = 1, mapTitle = 'One'}) emit('screen', 'menu')", "click('ui.home')", "emit('matchEnd', {won = true, seconds = 400, map = 2, mapTitle = 'Two'})", "click('ui.home')",
    "click('\\'levels\\')')", "click('levels.play', 3)", "emit('back')", "click('\\'profile\\')')", "rename('Ёлка')", "rename('')", "emit('back')", "click('\\'settings\\')')", "click('game.howto')", "click('settings.reset')",
    "click('dialog.close\\', \\'cancel')", "click('settings.reset')", "click('dialog.close\\', \\'ok')", "click('setLanguage', 2)", "emit('matchEnd', {won = false, spectator = true, seconds = 1, map = 1})"};

std::string play(const Game& game, const Steps& steps, const std::string& meta, bool fledge, int chances, double times[4], bool brief = false) {
    NoDevice device;
    ui::GameMenus menus;
    ui::UiLayer ui;
    if (!ui.init(device, nullptr, game)) return "no UI\n";
    ui.setViewport(1280, 720, 1);
    Player player(ui, game, meta, fledge ? &menus : nullptr);
    player.brief = brief;
    if (fledge) {
        const auto args = Json::array();
        const auto ordinary = menus.act("wizard.hints_on", args);
        const auto optional = menus.act("?wizard.hints_on", args);
        if (ordinary.isNull() || optional.dump(-1) != ordinary.dump(-1) ||
            !menus.act("?LevelUp.take", args).isNull()) player.out += "optional menu action failed\n";
    }
    for (const char* step : steps) {
        player.run(step);
        player.look(step);
    }
    player.run("flag('preview') emit('screen', 'menu') home() answerAll()");
    unsigned chance = 12345;
    for (int i = 0; i < chances; ++i) {
        chance = chance * 1103515245u + 12345u;
        const unsigned kind = chance >> 16;
        std::string what;
        if (kind % 16 == 0) { what = "match"; player.run("emit('matchEnd', {won = " + std::string(kind % 32 ? "true" : "false") + ", seconds = 15, map = " + std::to_string(kind / 32 % 3 + 1) + ", vars = {}})"); }
        else if (kind % 16 == 1) { what = "back"; player.run("emit('back')"); }
        else if (kind % 16 == 2) { what = "answers"; player.run("answerAll()"); }
        else what = player.clickAny(kind / 16);
        player.look(std::to_string(i) + " " + what);
    }
    if (times) {
        player.run("emit('screen', 'menu') ui.home() say = function() end log = {}");
        player.quiet = true;
        const char* const work[3] = {"for i = 1, 200 do profile.add('gold', 1) end", "for i = 1, 200 do ui.open('shop') ui.back() end", "for i = 1, 2000 do local a, b = ui.current(), profile.get('gold') end"};
        for (int k = 0; k < 3; ++k) {
            times[k] = 1e9;
            for (int round = 0; round < 7; ++round) {
                const auto begin = std::chrono::steady_clock::now();
                player.run(work[k]);
                ui.context()->Update();
                times[k] = std::min(times[k], std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - begin).count() / (k == 2 ? 2000 : 200));
            }
        }
        times[3] = 1e9;
        player.run("ui.open('shop')");
        ui.update();
        Rml::Element* tabs[2] = {};
        player.each([&](Rml::Element* e) {
            if (Player::action(e).find("'product')") != std::string::npos) tabs[0] = e;
            if (Player::action(e).find("'item')") != std::string::npos) tabs[1] = e;
        });
        for (int round = 0; tabs[0] && tabs[1] && round < 7; ++round) {
            const auto begin = std::chrono::steady_clock::now();
            for (int i = 0; i < 200; ++i) { tabs[i % 2]->Click(); ui.context()->Update(); }
            times[3] = std::min(times[3], std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - begin).count() / 200);
        }
    }
    if (fledge) menus.closeLua();
    ui.shutdown();
    lua_close(player.L);
    return player.out;
}
} // namespace

int main(int count, char** given) {
    int failures = 0;
    std::string now, before;
    if (!read("engine/assets/ui/lib/meta.lua", now)) { std::puts("run it in the folder of the repository"); return 1; }
    if (count == 2 && std::string_view(given[1]) == "--android-startup") {
        std::string test;
        if (!read("tests/android_startup.lua", test)) return 1;
        std::map<std::string,int> loads;
        auto fixture = templates(".", "./engine/ui/templates");
        fixture.startupLoads = &loads;
        NoDevice device;
        ui::GameMenus menus;
        ui::UiLayer ui;
        if (!ui.init(device, nullptr, fixture)) return 1;
        ui.setViewport(1280, 720, 1);
        Player player(ui, fixture, test + "\n" + now, &menus);
        player.run("_nemiStartup = nil; checkStartup()");
        if (!player.out.empty()) { std::fputs(player.out.c_str(), stderr); return 1; }
        if (loads["transient"] != 2 || loads["missing"] != 5 || loads["nested"] != 1) return 1;
        std::puts("Android root screen recovery passed");
        return 0;
    }
    if (count > 1 && !read(given[1], before)) { std::puts("no old meta.lua"); return 1; }
    const auto differ = [&](const std::string& got, const std::string& want) {
        if (got == want) return;
        ++failures;
        std::istringstream a(got), b(want);
        std::string at;
        int shown = 0;
        for (std::string x, y; std::getline(a, x) && std::getline(b, y) && shown < 12;)
            if (x == y) { if (x.starts_with("---")) at = x; }
            else { std::printf("%s\n  Now    %s\n  Before %s\n", at.c_str(), x.substr(0, 700).c_str(), y.substr(0, 700).c_str()); ++shown; }
    };
    // `old`: the game as it was, when its screens differ now
    const auto both = [&](const char* name, const Game& game, const Steps& steps, const Steps& expected, const Game* old = nullptr) {
        double fast[4], slow[4];
        const std::string got = play(game, steps, now, true, 400, fast, old != nullptr);
        if (got.find("optional menu action failed") != std::string::npos) {
            ++failures;
            std::printf("%s: optional menu action failed\n", name);
        }
        for (const char* some : expected)
            if (got.find(some) == std::string::npos) { ++failures; std::printf("%s: no '%s' in\n%s\n", name, some, got.substr(0, 6000).c_str()); return; }
        std::printf("%s: a change of the profile %.1f us, a screen and back %.1f us, two questions %.2f us, a tab %.1f us\n", name, fast[0], fast[1], fast[2], fast[3] < 1e9 ? fast[3] : 0);
        if (before.empty()) return;
        const std::string want = play(old ? *old : game, steps, before, false, 400, slow, old != nullptr);
        std::printf("%s: %s, Lua %.1f us, %.1f us, %.2f us, %.1f us\n", name, got == want ? "same as Lua" : "DIFFERS", slow[0], slow[1], slow[2], slow[3] < 1e9 ? slow[3] : 0);
        differ(got, want);
    };
    const Steps expected{"engineMenu false", "finish t2", "event shop {id=sword,ok=false,reason=price}", "restored true"};
    const Game ready = templates(".", "./engine/ui/templates");
    const std::string scripts = count > 2 ? given[2] : "";   // the templates with scripts in Lua, which games have copies of
    if (!scripts.empty()) {
        const Game old = templates(".", scripts);
        both("templates with scripts", old, FIRST, expected);
        both("templates", ready, FIRST, expected, before.empty() ? nullptr : &old);
    } else both("templates", ready, FIRST, expected);
    const Game made = wizard(".", "./tools/wizard/kit");
    const Steps rewards{"start 1", "sound wiz_buy", "ad rewarded double_reward"};
    if (count > 3) {   // a game made before
        const Game old = wizard(".", given[3]);
        both("wizard with scripts", old, SECOND, rewards);
        both("wizard", made, SECOND, rewards, before.empty() ? nullptr : &old);
    } else both("wizard", made, SECOND, rewards);
    const std::string alone = play(ready, THIRD, "", true, 400, nullptr, true), scripted = play(ready, THIRD, now, true, 400, nullptr, true);
    for (const char* some : {"notice en:meta.thanks", "start 1 {difficulty=1}", "start 3 ", "name=Ёлка", "howto true", "stars={1=3,2=2}", "ad rewarded free", "<button.active><#text.>Русский"})
        if (alone.find(some) == std::string::npos) { ++failures; std::printf("without Lua: no '%s' in\n%s\n", some, alone.substr(0, 9000).c_str()); break; }
    std::printf("without Lua: %s\n", alone == scripted ? "same" : "DIFFERS");
    differ(alone, scripted);
    std::printf("%s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
