// View scripts in Fledge (docs/fledge/clients.md): part of GameViewScript.cpp. The scripts of a game are compiled with it
// (tools/fledge/scripts.py); this file finds them by a hash of their text, calls them and answers what they ask.

struct ViewScripts::Impl::Compiled {
    std::string file;
    fl_fn_str__bool call{};
    std::set<std::string, std::less<>> events;
    std::thread::id thread = std::this_thread::get_id();
    bool disabled = false;
};

namespace {
thread_local ViewScripts::Impl* running = nullptr;                  // the scripts that run now
thread_local ViewScripts::Impl::Compiled* starting = nullptr;       // the one whose start() runs
thread_local std::string given;                                     // the last text for a script, which copies it

struct Running {
    ViewScripts::Impl* before = running;
    explicit Running(ViewScripts::Impl& now) { running = &now; }
    ~Running() { running = before; }
};

using StartScript = fl_fn_str__bool (*)();
StartScript compiledScript(const std::string& text) {
    uint64_t hash = 0xCBF29CE484222325u;   // FNV-1a without carriage returns, as in tools/fledge/scripts.py
    for (unsigned char c : text) if (c != '\r') hash = (hash ^ c) * 0x100000001B3u;
    static constexpr std::pair<uint64_t, StartScript> all[] = {
#define NEMI_SCRIPT(hash, start) {hash, start},
#include "scripts.inc"
#undef NEMI_SCRIPT
        {0, nullptr}};
    for (auto& [key, start] : all) if (start && key == hash) return start;
    return nullptr;
}

// The error of the last call on this thread as one line, empty when it worked
std::string scriptError() {
    const char* error = nemi_scripts_error();
    if (!error) return {};
    try {
        const Json j = Json::parse(error);
        return j["at"].str() + ": " + j["message"].str() + " (" + j["code"].str() + ")";
    } catch (const std::exception&) { return error; }
}

const char* give(std::string_view text) { given = text; return given.c_str(); }

// The value of a field of the event, or `none` when it has no such field of that type
template <class T, class Take> T eventField(std::string_view wanted, T none, Take take) {
    auto& im = *running;
    if (im.event)
        eachEventField(*im.vm.sim, im.vm.module->rules(), *im.event, [&](std::string_view key, const auto& value) {
            if (key == wanted) take(none, value);
        });
    return none;
}

void hostListen(const char* event) {
    if (starting) starting->events.insert(event);
    else running->logLine(true, std::string("view.listen(\"") + event + "\"): only in start()");
}
double hostNumber(const char* key) {
    if (!running->event && !running->args) {
        if (std::strcmp(key, "dt") == 0) return running->dt;
        if (!starting && std::strcmp(key, "tick_rate") == 0) return running->vm.sim->tickRate();
        return 0;
    }
    if (running->args) { const Json& v = (*running->args)[key]; return v.fx().toDouble(); }
    // Lua treats an empty string as present, unlike a missing field.
    if (std::strcmp(key, "has_text") == 0)
        return eventField("text", 0.0, [](double& out, const auto&) { out = 1.0; });
    return eventField(key, 0.0, [](double& out, const auto& v) {
        if constexpr (std::is_arithmetic_v<std::decay_t<decltype(v)>>) out = double(v);
    });
}
int64_t hostEntity(const char* key) {
    return eventField(key, int64_t(0), [](int64_t& out, const auto& v) {
        if constexpr (std::is_same_v<std::decay_t<decltype(v)>, Entity>) out = int64_t(v.packed());
    });
}
const char* hostText(const char* key) {
    if (running->args) { const Json& v = (*running->args)[key]; return give(v.isString() ? v.str() : std::string()); }
    return give(eventField(key, std::string(), [](std::string& out, const auto& v) {
        if constexpr (std::is_same_v<std::decay_t<decltype(v)>, std::string_view>) out = v;
    }));
}
int32_t hostPlayer() { return running->player; }
const char* hostScreen() { return give(running->screen); }

void request(ViewRequest r) {
    if (running->requests.size() < 256) running->requests.push_back(std::move(r));
}
void hostNotice(const char* text, double seconds, const char* style) {
    ViewRequest r;
    r.text = text;
    r.duration = float(seconds);
    r.style = style;
    request(std::move(r));
}
void place(ViewRequest::Kind kind, const char* name, double x, double z, float y) {
    ViewRequest r;
    r.kind = kind;
    r.text = name;
    r.x = float(x); r.z = float(z); r.y = y;
    r.positioned = true;
    if (!std::isfinite(r.x) || !std::isfinite(r.z) || !std::isfinite(r.y))
        return running->logLine(true, std::string(name) + ": the place of an effect or a sound has to be finite");
    request(std::move(r));
}
void hostEffect(const char* name, double x, double z, double y) { place(ViewRequest::Effect, name, x, z, float(y)); }
void hostSound(const char* name, double x, double z) { place(ViewRequest::Sound, name, x, z, 0.5f); }
bool hostCamera(double* out) {
    const ViewCamera& c = running->camera;
    if (c.width <= 0) return false;
    const double values[] = {c.x, c.z, c.zoom, c.pitch, c.yaw, double(c.width), double(c.height), c.ortho ? 1.0 : 0.0};
    std::copy(std::begin(values), std::end(values), out);
    return true;
}
void hostSetCamera(double x, double z, double zoom, double pitch, double yaw) {
    for (double v : {x, z, zoom, pitch, yaw})
        if (!std::isfinite(v)) return running->logLine(true, "view.set_camera: the values have to be finite");
    if (std::string wrong = running->requestCamera({float(x), float(z), float(zoom), float(pitch), float(yaw)}); !wrong.empty())
        running->logLine(true, wrong);
}
void giveEntities(const std::vector<Entity>& from, int64_t* out, int32_t n) {
    for (size_t i = 0; i < from.size() && i < size_t(std::max(n, 0)); ++i) out[i] = int64_t(from[i].packed());
}
int32_t hostSelectionCount() {
    auto& im = *running;
    im.found.clear();
    for (Entity e : im.selection) if (im.vm.sim->world().alive(e)) im.found.push_back(e);
    return int32_t(im.found.size());
}
void hostFound(int64_t* out, int32_t n) { giveEntities(running->found, out, n); }
void hostSelect(const int64_t* units, int32_t n) {
    std::vector<Entity> selected;
    for (int32_t i = 0; i < n; ++i) {
        const Entity e = Entity::fromPacked(uint64_t(units[i]));
        if (!e.valid()) return running->logLine(true, "view.select: not a unit");
        if (std::find(selected.begin(), selected.end(), e) == selected.end()) selected.push_back(e);
    }
    if (selected.size() > 256) return running->logLine(true, "view.select: at most 256 units");
    running->select(std::move(selected));
}
bool hostPosition(int64_t unit, double* out) {
    const Entity e = Entity::fromPacked(uint64_t(unit));
    render::float3 p{};
    if (!e.valid() || !running->visualPosition || !running->visualPosition(e.packed(), p)) return false;
    out[0] = p.x; out[1] = p.z; out[2] = p.y;
    return true;
}
bool hostToScreen(double x, double z, double y, double* out) {
    render::float2 p{0, 0};
    const bool seen = toWindow(running->camera, float(x), float(y), float(z), p);
    out[0] = p.x; out[1] = p.y;
    return seen;
}
void hostDraw(const double* points, const uint32_t* colors, int32_t n, int32_t layer) {
    auto& im = *running;
    if (n % 3 != 0) return im.logLine(true, "view.draw: not a whole number of triangles");
    if (im.drawVerts + size_t(n) > (size_t(1) << 20)) return im.logLine(true, "view.draw: more than 1048576 corners this frame");
    std::vector<ViewDrawVertex> corners(size_t(std::max(n, 0)));   // validated first: a failed call adds nothing
    for (size_t i = 0; i < corners.size(); ++i) {
        corners[i].x = float(points[i * 2]); corners[i].y = float(points[i * 2 + 1]); corners[i].rgba = colors[i];
        if (!std::isfinite(corners[i].x) || !std::isfinite(corners[i].y)) return im.logLine(true, "view.draw: a corner has to be finite");
    }
    if (!corners.empty()) im.draw({}, layer, corners);
}
void hostGround(const double* points, const uint32_t* colors, int32_t n, int32_t layer) {
    if (n < 0 || n % 3 != 0) return running->logLine(true, "view.draw_ground: not a whole number of triangles");
    if (n == 0) return;
    if (const char* error = appendGround(*running, {}, layer, size_t(n), [&](size_t i) {
        const double* v = points + 3 * i;
        return ViewGroundVertex{float(v[0]), float(v[1]), float(v[2]), 0, 0, colors[i]};
    })) running->logLine(true, error);
}

// Five words for the frame. Spectators see the same pickups and circles but have no player progress.
bool hostProgression(double* out) {
    auto& im = *running;
    const auto* store = im.vm.sim ? progressionStore(*im.vm.sim) : nullptr;
    if (!store) return false;
    const auto& config = *progressionConfig(im.vm.sim->world());
    const auto* p = lib::mechanics::progressOf(store->perks, im.player);
    out[0] = p ? 1 : 0;
    out[1] = p ? p->level : 0;
    out[2] = p ? Real::fromRatio(lib::mechanics::levelProgressMilli(config.rules->defs, config.rules->perk, *p), 1000).toDouble() : 0;
    out[3] = double(store->pickups.orbs.size());
    out[4] = double(config.points.size());
    return true;
}
void hostProgressionItems(double* out, int32_t n) {
    auto& im = *running;
    const auto* store = im.vm.sim ? progressionStore(*im.vm.sim) : nullptr;
    if (!store || n < 0) return;
    const auto& config = *progressionConfig(im.vm.sim->world());
    const auto& orbs = store->pickups.orbs;
    if (orbs.size() > size_t(n) / 3 || config.points.size() > (size_t(n) - orbs.size() * 3) / 5)
        return im.logLine(true, "view.progression_items: buffer too small");
    const uint32_t now = im.vm.sim->tick() + 1;
    // Same truncation as fx.int(v * 1000) / 1000, including negative positions.
    const auto number = [](Real v) { return double((v * 1000_fx).toInt()) / 1000; };
    for (const auto& orb : orbs) {
        *out++ = number(orb.position.x);
        *out++ = number(orb.position.z);
        *out++ = now >= orb.readyAt;
    }
    for (const auto& point : config.points) {
        int64_t milli = 0;
        const auto seen = lib::mechanics::summonPointView(config.summon, point, store->summons, im.player, now, &milli);
        *out++ = number(point.position.x);
        *out++ = number(point.position.z);
        *out++ = number(point.radius);
        *out++ = seen == lib::mechanics::SummonView::Ready || seen == lib::mechanics::SummonView::Progress;
        *out++ = number(Real::fromRatio(milli, 1000));
    }
}
const char* hostOffer() {
    const auto* p = openOffer(*running);
    if (!p) return "";
    const auto& rules = *progressionConfig(running->vm.sim->world())->rules;
    const auto& offer = p->offer;
    Json data = Json::object(), cards = Json::array();
    data.set("revision", Json::number(int64_t(offer.revision)));
    data.set("level", Json::number(int64_t(offer.level)));
    data.set("rerolls", Json::number(int64_t(offer.rerollsLeft)));
    for (const auto& item : offer.items) {
        Json card = Json::object();
        const bool recruit = item.type == lib::mechanics::OfferVariant::Recruit;
        card.set("kind", Json::string(recruit ? "recruit" : "perk"));
        card.set("letter", Json::string(recruit ? "R" : item.slot < 0 ? "G" : item.slot == 0 ? "H" : "P"));
        card.set("slot", Json::number(int64_t(item.slot)));
        if (const auto* slot = lib::mechanics::deckSlot(*p, item.slot)) {
            const auto type = rules.unitType.find(slot->unit);
            card.set("unit", Json::string(type == rules.unitType.end() ? "" : running->vm.module->rules().types[type->second].id));
        }
        if (!recruit) {
            const auto& def = rules.defs.perks.at(item.perk);
            card.set("id", Json::number(item.perk));
            card.set("perk", Json::string(def.key.empty() ? std::to_string(item.perk) : def.key));
            card.set("hook", Json::string(def.hook));
            card.set("scope", Json::string(def.scope == lib::mechanics::PerkScope::Slot ? "slot" : "player"));
        }
        cards.push(std::move(card));
    }
    data.set("cards", std::move(cards));
    return give(data.dump(-1));
}
bool hostChoose(int32_t card) {
    const auto* p = openOffer(*running);
    return p && queueProgression(*running, p->offer, card == 0 ? kProgReroll : kProgChoose, card == 0 ? 1 : card);
}
bool hostSend(const char* id, const double* args, int32_t n, const int64_t* units, int32_t many) {
    auto& im = *running;
    const auto wrong = [&](const std::string& what) { im.logLine(true, "view.send '" + std::string(id) + "': " + what); return false; };
    ScriptEngine* engine = im.vm.module->scripts();
    const int k = engine ? engine->findCommand(id) : -1;
    if (k < 0) return wrong("no such command");
    const ScriptCommandDef& command = engine->commands()[size_t(k)];
    if (n != argSlots(command)) return wrong("needs " + std::to_string(argSlots(command)) + " values, got " + std::to_string(n));
    for (int32_t i = 0; i < n; ++i) if (!(std::abs(args[i]) < 1e14)) return wrong("a value is out of range");
    Command c;
    c.type = kCmdScript;
    c.param = k;
    for (const auto& a : command.args) {
        if (a.kind == ScriptArgDef::Point) appendScriptPoint(c, realFromDouble(args[0]), realFromDouble(args[1]));
        else c.args.push_back(int64_t(args[0]));
        args += a.slots();
    }
    for (int32_t i = 0; i < many; ++i) c.units.push_back(Entity::fromPacked(uint64_t(units[i])));
    if (im.commands.size() < 64) im.commands.push_back(std::move(c));
    return true;
}
const char* hostTranslate(const char* key) { return give(running->translate ? running->translate(key) : std::string()); }
const char* hostMenu(const char* action, const char* args) {
    if (!running->menu) return "";
    try {
        const Json answer = running->menu(action, Json::parse(args));
        return give(answer.isNull() ? std::string() : answer.dump(-1));
    } catch (const std::exception& e) { running->logLine(true, std::string("view.menu '") + action + "': " + e.what()); return ""; }
}
// A table that a file of the simulation scripts in Lua returns. Goes when those are in Fledge
std::string luaTable(const std::string& file, const std::string& text) {
    const std::unique_ptr<lua_State, decltype(&lua_close)> L(luaL_newstate(), lua_close);
    if (luaL_loadbufferx(L.get(), text.data(), text.size(), ("@" + file).c_str(), "t") != LUA_OK || lua_pcall(L.get(), 0, 1, 0) != LUA_OK) {
        running->logLine(true, std::string("view.data: ") + (lua_tostring(L.get(), -1) ? lua_tostring(L.get(), -1) : file));
        return {};
    }
    return toUiJson(L.get(), -1).dump(-1);
}
const char* hostData(const char* name) {
    const std::string file = std::string("scripts/") + name;
    std::string text;
    if (!starting) { running->logLine(true, "view.data: only in start()"); return ""; }
    if ((running->animationRead ? running->animationRead : platform::readContentFile)(file + ".json", text)) return give(text);
    const Json& lua = (*running->sources)[file + ".lua"];
    return give(lua.isString() ? luaTable(file + ".lua", lua.str()) : std::string());
}
const ScriptStore* scriptStore() {
    const auto* store = running->vm.sim->world().resource<ScriptStore>();
    return store && store->userScripts ? store : nullptr;
}
int64_t hostStateVersion() {
    const ScriptStore* store = scriptStore();
    return store ? int64_t(store->serial << 32 ^ running->vm.sim->tick()) & INT64_MAX : 0;
}
int32_t hostStateSize() {
    if (ScriptEngine* engine = running->vm.module->scripts()) engine->flush(*running->vm.sim);   // changes no outcome
    const ScriptStore* store = scriptStore();
    return store ? int32_t(store->state.size()) : 0;
}
void hostStateBytes(uint8_t* out, int32_t n) {
    if (const ScriptStore* store = scriptStore()) std::copy_n(store->state.data(), std::min(size_t(std::max(n, 0)), store->state.size()), out);
}
double hostStateReal(int64_t bits) { return realFromBits(uint64_t(bits)).toDouble(); }
void hostLog(const char* text) { running->logLine(false, text); }

// JSON of a script; an error goes to the log
bool readJson(const char* what, const char* text, Json& out) {
    try { out = Json::parse(text); return true; }
    catch (const std::exception& e) { running->logLine(true, std::string(what) + ": " + e.what()); return false; }
}
void hostUiOpen(const char* name, const char* params) {
    Json values = Json::object();
    if (*params && !readJson("ui.open_with", params, values)) return;
    running->ui.push_back({UiRequest::Open, name, std::move(values)});
}
void hostUiClose(const char* name) { running->ui.push_back({UiRequest::Close, name, Json()}); }
void hostUiText(const char* key, const char* value) { running->setUi(key, Json::string(value)); }
void hostUiNumber(const char* key, double value) {
    const bool whole = std::abs(value) < 9e15 && value == std::floor(value);
    running->setUi(key, whole ? Json::number(int64_t(value)) : Json::number(value, 4));
}
void hostUiFlag(const char* key, bool value) { running->setUi(key, Json::fromBool(value)); }
void hostUiData(const char* key, const char* json) {
    Json value;
    if (readJson("ui.data", json, value)) running->setUi(key, std::move(value));
}
const Json* argument(int32_t at) {
    const Json* args = running->args;
    return args && args->isArray() && at >= 0 && size_t(at) < args->items().size() ? &args->items()[size_t(at)] : nullptr;
}
double hostArgNumber(int32_t at) { const Json* v = argument(at); return v ? v->fx().toDouble() : 0; }
const char* hostArgText(int32_t at) { const Json* v = argument(at); return give(v && v->isString() ? v->str() : std::string()); }

int32_t hostFindUnits(int32_t owner, const char* kind) {
    auto& im = *running;
    im.found.clear();
    const World& world = im.vm.sim->world();
    const Rules& rules = im.vm.module->rules();
    int type = -1;
    if (*kind) {
        const auto named = std::find_if(rules.types.begin(), rules.types.end(), [&](const auto& t) { return t.id == kind; });
        if (named == rules.types.end()) { im.logLine(true, std::string("game.units: no type '") + kind + "'"); return 0; }
        type = int(named - rules.types.begin());
    }
    world.eachExistingConst<Unit>([&](Entity e, const Unit& u) {
        if (u.hp <= Real{} || (u.flags & kUnitOffMap) || (type >= 0 && u.type != type)) return;
        const Owner* o = world.tryGetConst<Owner>(e);
        if (o && (owner < 0 || o->player == owner) && world.tryGetConst<Transform>(e)) im.found.push_back(e);
    });
    std::sort(im.found.begin(), im.found.end(), [](Entity a, Entity b) { return a.index < b.index; });
    return int32_t(im.found.size());
}

const World* livingUnit(int64_t id, Entity& e) {
    e = Entity::fromPacked(uint64_t(id));
    const World& world = running->vm.sim->world();
    return e.valid() && world.alive(e) && world.tryGetConst<Unit>(e) && world.tryGetConst<Owner>(e) && world.tryGetConst<Transform>(e) ? &world : nullptr;
}
bool hostUnit(int64_t id, double* out) {
    Entity e;
    const World* world = livingUnit(id, e);
    if (!world) return false;
    const Vec3 at = world->tryGetConst<Transform>(e)->pos;
    out[0] = world->tryGetConst<Owner>(e)->player;
    out[1] = at.x.toDouble();
    out[2] = at.z.toDouble();
    out[3] = world->tryGetConst<Unit>(e)->hp.toDouble();
    out[4] = running->vm.module->stat(*running->vm.sim, e, Stat::MaxHp).toDouble();
    return true;
}
const char* hostUnitKind(int64_t id) {
    Entity e;
    const World* world = livingUnit(id, e);
    return give(world ? running->vm.module->rules().types[world->tryGetConst<Unit>(e)->type].id : std::string());
}
double hostResource(int32_t player, const char* name) {
    const World& world = running->vm.sim->world();
    const int at = running->vm.module->rules().findResource(name);
    if (at < 0) { running->logLine(true, std::string("game.resource: no resource '") + name + "'"); return 0; }
    return player >= 0 && size_t(player) < sideEconomySlots(world) ? sideEconomy(world, uint8_t(player)).stock[size_t(at)].toDouble() : 0;
}
bool hostIdle(int64_t id) {
    Entity e;
    const World* world = livingUnit(id, e);
    if (!world) return false;
    const auto* orders = world->tryGetConst<Orders>(e);
    const auto* mobile = world->tryGetConst<Mobile>(e);
    const auto* combat = world->tryGetConst<Combat>(e);
    const auto* production = world->tryGetConst<Production>(e);
    return !(orders && !orders->queue.empty()) && !(mobile && mobile->moving) && !(combat && world->alive(combat->target)) && !(production && !production->queue.empty());
}
bool hostSupply(int32_t player, double* out) {
    const World& world = running->vm.sim->world();
    if (player < 0 || size_t(player) >= sideEconomySlots(world)) return false;
    const auto& economy = sideEconomy(world, uint8_t(player));
    out[0] = economy.supplyUsed.toDouble();
    out[1] = economy.supplyCap.toDouble();
    return true;
}
int32_t hostTick() { return int32_t(running->vm.sim->tick()); }

int32_t hold(const Json& value) {
    if (value.isNull()) return 0;
    running->values.push_back(&value);
    return int32_t(running->values.size());
}
const Json& held(int32_t value) {
    static const Json nothing;
    return value > 0 && size_t(value) <= running->values.size() ? *running->values[size_t(value) - 1] : nothing;
}
int32_t hostSnapshot(const char* module) {
    auto& im = *running;
    im.shown.push_back(im.vm.module->native().viewSnapshot(*im.vm.module, *im.vm.sim, im.player, module));
    return hold(im.shown.back());
}
int32_t hostField(int32_t value, const char* key) { return hold(held(value)[key]); }
int32_t hostItem(int32_t value, int32_t at) {
    const Json& list = held(value);
    return list.isArray() && at >= 0 && size_t(at) < list.items().size() ? hold(list.items()[size_t(at)]) : 0;
}
int32_t hostCount(int32_t value) { const Json& list = held(value); return list.isArray() ? int32_t(list.items().size()) : 0; }
double hostValueNumber(int32_t value) {
    const Json& v = held(value);
    return v.boolean() ? 1 : v.fx().toDouble();
}
int64_t hostWhole(int32_t value) {
    const Json& v = held(value);
    return v.isString() ? std::strtoll(v.str().c_str(), nullptr, 10) : int64_t(hostValueNumber(value));
}
const char* hostValueText(int32_t value) { return give(held(value).str()); }

int32_t hostSay(const char* text, const char* voice, int32_t seed, double pitch, int64_t speaker, const char* label, bool interrupt) {
    if (!running->sound) return 0;
    ScriptSpeech s;
    s.voice = voice;
    s.seed = uint32_t(seed);
    s.play.pitch = float(pitch);
    s.speaker = uint64_t(speaker);
    s.label = label;
    s.interrupt = interrupt;
    return int32_t(running->sound->say(text, s));
}
void hostSilence(int64_t speaker, double fade) { if (running->sound) running->sound->silence(uint64_t(speaker), float(fade)); }
int32_t hostSpeaker(int64_t speaker) { return running->sound ? int32_t(running->sound->speakerVoice(uint64_t(speaker))) : 0; }
int32_t hostQueued(int64_t speaker) {
    size_t queued = 0;
    if (running->sound) running->sound->speakerVoice(uint64_t(speaker), &queued);
    return int32_t(queued);
}
bool spoken(int32_t line, ScriptSpeechState& out) { return running->sound && line && running->sound->speaking(uint32_t(line), out); }
bool hostSpeaking(int32_t line, double* out) {
    ScriptSpeechState s;
    if (!spoken(line, s) || !s.playing) return false;
    out[0] = s.time;
    out[1] = s.word + 1;
    for (int i = 1; i < 6; ++i) out[i + 1] = s.visemes[i];   // without that of silence
    return true;
}
const char* hostCaption(int32_t line, int32_t part) {
    ScriptSpeechState s;
    if (!spoken(line, s)) return "";
    const std::string_view text = s.lineText;
    size_t begin = std::min<size_t>(s.wordBegin, text.size()), end = std::min<size_t>(std::max(s.wordEnd, s.wordBegin), text.size());
    if (s.word < 0) begin = end = text.size();
    return give(part == 0 ? text.substr(0, begin) : part == 1 ? text.substr(begin, end - begin) : text.substr(end));
}

const nemi_script_host kScriptHost = {
    .view_listen = hostListen, .view_number = hostNumber, .view_entity = hostEntity, .view_text = hostText,
    .view_player = hostPlayer, .view_screen = hostScreen, .view_notice = hostNotice, .view_effect = hostEffect,
    .view_sound = hostSound, .view_camera = hostCamera, .view_set_camera = hostSetCamera,
    .view_selection_count = hostSelectionCount, .view_selection = hostFound, .view_select = hostSelect, .view_log = hostLog,
    .view_position = hostPosition, .view_to_screen = hostToScreen, .view_draw = hostDraw, .view_send = hostSend,
    .view_translate = hostTranslate, .view_menu = hostMenu, .view_data = hostData,
    .state_version = hostStateVersion, .state_size = hostStateSize, .state_bytes = hostStateBytes, .state_real = hostStateReal,
    .ui_open = hostUiOpen, .ui_close = hostUiClose, .ui_text = hostUiText, .ui_number = hostUiNumber, .ui_flag = hostUiFlag,
    .ui_data = hostUiData, .ui_arg_number = hostArgNumber, .ui_arg_text = hostArgText,
    .game_find_units = hostFindUnits, .game_found = hostFound, .game_unit = hostUnit,
    .game_unit_kind = hostUnitKind, .game_resource = hostResource, .game_tick = hostTick, .game_idle = hostIdle, .game_supply = hostSupply,
    .native_snapshot = hostSnapshot, .native_field = hostField, .native_item = hostItem, .native_count = hostCount,
    .native_number = hostValueNumber, .native_whole = hostWhole, .native_text = hostValueText,
    .sound_say = hostSay, .sound_silence = hostSilence, .sound_speaker = hostSpeaker, .sound_queued = hostQueued,
    .sound_speaking = hostSpeaking, .sound_caption = hostCaption,
    .view_progression = hostProgression, .view_progression_items = hostProgressionItems,
    .view_offer = hostOffer, .view_choose = hostChoose, .view_ground = hostGround};
} // namespace

bool ViewScripts::Impl::startCompiled(const std::string& file, const std::string& text) {
    const StartScript start = compiledScript(text);
    if (!start) {
        logLine(true, file + ": not compiled into this program, or changed since: run tools/fledge/scripts.py and build again");
        return false;
    }
    nemi_scripts_bind(&kScriptHost);
    auto script = std::make_unique<Compiled>();
    script->file = file;
    const Running now(*this);
    starting = script.get();
    // Memory of the scripts stays until endCompiled. Without the first line a start would free what others stored since the last one.
    nemi_scripts_keep();
    script->call = start();
    const std::string error = scriptError();
    nemi_scripts_keep();
    starting = nullptr;
    holdScripts();
    if (!script->call.fn || !error.empty()) {
        logLine(true, file + " " + error + " [view script disabled]");
        script->disabled = true;
    }
    framed = framed || script->events.contains("frame");
    compiled.push_back(std::move(script));
    return !compiled.back()->disabled;
}

bool ViewScripts::Impl::callCompiled(std::string_view name) {
    bool taken = false;
    for (auto& script : compiled) {
        if (script->disabled || !script->events.contains(name)) continue;
        const Running now(*this);
        taken = script->call.fn(script->call.ctx, {name.data(), int64_t(name.size())}) || taken;
        values.clear();
        shown.clear();
        if (const std::string error = scriptError(); !error.empty()) {
            logLine(true, script->file + " " + error + " [view script disabled]");
            script->disabled = true;
        }
    }
    return taken;
}

bool ViewScripts::Impl::listens(std::string_view name) const {
    return std::any_of(compiled.begin(), compiled.end(), [&](auto& s) { return !s->disabled && s->events.contains(name); });
}

void ViewScripts::Impl::endCompiled() {
    // What a thread that has ended or another one kept cannot be freed from here.
    for (auto& script : compiled)
        if (script->thread == std::this_thread::get_id() ) letScriptsGo();
    compiled.clear();
    framed = false;
    event = nullptr;
    args = nullptr;
    found.clear();
}
