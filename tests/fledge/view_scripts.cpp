// View scripts of games in Fledge (docs/fledge/clients.md): events, documents, the camera, the selection, speech and errors.
// With a second argument, a folder with the old Lua of these scripts, it runs both, compares what they ask of the host and
// measures a frame: that is how each script was checked before its Lua went.
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <set>
#include <sstream>
#include "engine/data/Json.h"
#include "engine/game/GameCore.h"
#include "engine/game/Native.h"
#include "engine/game/Script.h"
#include "engine/game/ScriptInternal.h"
#include "engine/game/Progression.h"
#include "engine/sim/Simulation.h"
#include "engine/view/game/GameOverlayData.h"
#include "engine/view/game/GameViewScript.h"
#include "engine/view/game/ScriptSound.h"
extern "C" {
#include <lua.h>
}

namespace nemi::platform {
bool readContentFile(const std::string&, std::string&) { return false; }   // no content pack in this test
}

using namespace nemi;

namespace {
int failures = 0;
#define CHECK(...) do { if (!(__VA_ARGS__)) { ++failures; std::printf("%s:%d: %s\n", "view_scripts.cpp", __LINE__, #__VA_ARGS__); } } while (0)

std::string read(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::stringstream out;
    out << in.rdbuf();
    if (!in) { std::printf("cannot read %s\n", path.filename().string().c_str()); ++failures; }
    return out.str();
}

// Stands for the module of examples/native/universal_ai_gather: shows what a step of the test gives it
Json community;
struct Community {
    static void setup(game::GameCore&, Simulation&, game::NativeState&, const Json&) {}
    static Json viewSnapshot(game::GameCore&, Simulation&, uint8_t) { return community; }
};
const game::NativeRegistrar registrar({{"ai_gather_lab", 1u, &game::NativeModule::bind<Community>}});

// A mixer that says a line for one second of calls
struct Speech final : game::ScriptSound {
    std::string log;
    int calls = 0;
    bool available() const override { return true; }
    uint32_t play(const std::string&, const game::ScriptSoundPlay&) override { return 0; }
    void set(uint32_t, float, float, float) override {}
    void stop(uint32_t, float) override {}
    void pause(uint32_t, bool) override {}
    void seek(uint32_t, float) override {}
    bool state(uint32_t, float&, bool&) const override { return false; }
    int variants(const std::string&) const override { return 0; }
    float length(const std::string&, int) const override { return 0; }
    bool music(const std::string&, float) override { return false; }
    void musicGain(float) override {}
    std::string currentMusic() const override { return {}; }
    game::ScriptSoundSettings settings() const override { return {}; }
    uint32_t say(const std::string& text, const game::ScriptSpeech& s) override {
        char pitch[32];
        std::snprintf(pitch, sizeof pitch, "%.3f", s.play.pitch);
        log += "say " + text + "|" + s.voice + "|" + std::to_string(s.seed) + "|" + pitch + "|" + std::to_string(s.speaker) + "|" + s.label +
               "|" + std::to_string(s.interrupt) + "\n";
        line = text;
        return 7;
    }
    bool speaking(uint32_t voice, game::ScriptSpeechState& s) const override {
        if (voice != 7 || line.empty()) return false;
        s.playing = true;
        s.time = 1.25f;
        s.word = int(line.size() % 3) - 1;
        s.wordText = "x";
        s.lineText = line;
        s.wordBegin = 0;
        s.wordEnd = uint32_t(std::min<size_t>(line.find(' '), line.size()));
        const float mouth[] = {0, .5f, .25f, .12f, .37f, .62f};
        std::copy(std::begin(mouth), std::end(mouth), s.visemes);
        return true;
    }
    uint32_t speakerVoice(uint64_t, size_t* queued) const override { if (queued) *queued = 2; return line.empty() ? 0 : 7; }
    void silence(uint64_t id, float) override { log += "silence " + std::to_string(id) + "\n"; line.clear(); }
    std::string line;
};

// The menus around a match that hints ask, for scripts in Lua and in Fledge
struct Menus {
    std::set<std::string> seen;
    std::string log;
    bool on = true, there = true;
    std::string text(const std::string& key) const { return key == "no.text" ? key : "T:" + key; }
    Json act(const std::string& action, const Json& args) {
        if (action == "wizard.hints_on") return Json::fromBool(on);
        const std::string id = args.items().empty() || !args.items()[0].isString() ? "" : args.items()[0].str();
        if (action == "wizard.hint_seen") return Json::fromBool(seen.count(id) != 0);
        if (action == "wizard.hint_shown") { seen.insert(id); log += "shown " + id + "\n"; }
        if (action == "wizard.hints_set") { on = args.items()[0].boolean(); log += on ? "hints on\n" : "hints off\n"; }
        return Json();
    }
    int lua(lua_State* L) {
        const std::string name = lua_tostring(L, 1);
        if (!there) { lua_pushboolean(L, 0); lua_pushstring(L, "no UI"); return 2; }
        lua_pushboolean(L, 1);
        if (name == "game.tr") { lua_pushstring(L, text(lua_tostring(L, 2)).c_str()); return 2; }
        Json args = Json::array();
        if (lua_isboolean(L, 2)) args.push(Json::fromBool(lua_toboolean(L, 2)));
        else if (lua_isstring(L, 2)) args.push(Json::string(lua_tostring(L, 2)));
        const Json answer = act(name == "WizMeta.hintsOn" ? "wizard.hints_on" : name == "WizMeta.hintSeen" ? "wizard.hint_seen" : name == "WizMeta.hintShown" ? "wizard.hint_shown" : "wizard.hints_set", args);
        if (answer.isNull()) return 1;
        lua_pushboolean(L, answer.boolean());
        return 2;
    }
};

// What the game wizard writes for its two view scripts, and a match for them
const char* const kSimulation = R"lua(
local lesson = LESSON
local n = 0
on("start", function() state.other = {1, 2, {deep = "text"}} state[3] = true state.wave = -7 end)
every(1, function()
  n = n + 1
  if not lesson or n < 3 then return end
  local t = {i = 1 + n // 9 % 6, n = n % 4}
  if n % 3 > 0 then t.need = 4 end
  if n % 5 > 0 then t.x, t.z = fx(n % 8) + fx(1) / 3, fx(3) - fx(n) / 7 end
  if n > 60 and n < 70 then t.over = true end
  state.wiz_tut = t
end)
)lua";
const char* const kSteps = R"lua(return {player = 1, mode = MODE, steps = {{text = "one", done = {next = true}}, {title = "two.title", text = "no.text", sound = "ping"},
  {text = "three", done = {event = "trained", count = 4}}, {id = "four"}, {text = "five", done = {next = false}}}})lua";
const char* const kHints = R"({"duration":2,"hints":[{"id":"camera","text":"c","when":"start","delay":2},{"id":"known","text":"k","when":"start","delay":1},
    {"id":"workers","text":"no.text","title":"w","when":"idle","type":["tower","scout"],"after":4,"duration":1.5},{"id":"one","text":"o","when":"idle","type":"scout"},
    {"id":"order","text":"o","when":"event","event":"order"},{"id":"enemy","text":"e","when":"event","event":"order","owner":"enemy"},
    {"id":"death","text":"d","when":"event","event":"unit_died","owner":"enemy","type":["scout","tower"]},{"id":"mine","text":"m","when":"event","event":"unit_died","type":"scout"},
    {"id":"supply","text":"s","when":"supply"},{"id":"gold","text":"g","when":"resource","resource":"gold","below":600},{"id":"poor","text":"p","when":"resource","resource":"gold"}]})";
// The fields of an object of Lua have no order
Json sorted(const Json& j) {
    if (!j.isObject()) return j;
    auto members = j.members();
    std::sort(members.begin(), members.end(), [](auto& a, auto& b) { return a.first < b.first; });
    Json out = Json::object();
    for (auto& [k, v] : members) out.set(k, sorted(v));
    return out;
}
std::string luaOf(const Json& j) {
    if (j.isArray()) { std::string out = "{"; for (const Json& v : j.items()) out += luaOf(v) + ","; return out + "}"; }
    if (j.isObject()) { std::string out = "{"; for (const auto& [k, v] : j.members()) out += k + "=" + luaOf(v) + ","; return out + "}"; }
    return j.dump(-1);
}
struct Kit { std::string mode; bool lesson = false; };
const Kit* kit = nullptr;   // of the next match, which has the files of the wizard then

struct Match {
    Menus menus;
    Json rules, map;
    Simulation sim{SimConfig{}, std::make_unique<game::GameCore>()};
    game::ViewScripts view;
    Speech speech;

    Match(const std::string& file, const std::string& text, uint8_t player = 1, std::vector<SimEvent>* events = nullptr, bool levels = false) {
        rules = Json::parse(R"({"types":{"scout":{"health":{"max":10}},"tower":{"health":{"max":10}}},
            "resources":{"gold":{"name":"Gold","kind":"stock","start":500}},"nativeModules":[{"id":"ai_gather_lab"}],
            "commands":{"rally":{"args":[{"name":"at","type":"point"},{"name":"how","type":"enum","values":["walk","run"]}]}}})");
        Json files = Json::array(), sources = Json::object();
        files.push(Json::string(file));
        sources.set(file, Json::string(text));
        if (kit) {
            std::string steps = kSteps, simulation = kSimulation;
            steps.replace(steps.find("MODE"), 4, kit->mode);
            simulation.replace(simulation.find("LESSON"), 6, kit->lesson ? "true" : "false");
            sources.set("scripts/lesson.lua", Json::string(simulation));
            sources.set("scripts/wizard/tutorial_steps.lua", Json::string(steps));
            sources.set("scripts/wizard/hints_config.lua", Json::string("return " + luaOf(Json::parse(kHints))));
            rules.set("scripts", Json::parse(R"(["scripts/lesson.lua"])"));
            menus.seen.insert("known");
        }
        rules.set("viewScripts", files);
        rules.set("$scriptSources", sources);
        map = Json::parse(R"({"size":[8,8],"players":[{"name":"A","team":1},{"name":"B","team":2}],
            "terrain":{"rows":["........","........","........","........","........","........","........","........"]},"entities":[
            {"type":"tower","owner":1,"pos":[3,3]},{"type":"scout","owner":1,"pos":[5,3]},
            {"type":"tower","owner":2,"pos":[3,6]},{"type":"tower","owner":1,"pos":[6,6]}]})");
        if (levels) {
            // Keep both seats alive for the actual command delivery after the input delay.
            rules.set("victory", Json::string("noStructures"));
            rules.member("types").member("tower").set("structure", Json::parse(R"({"footprint":[1,1]})"));
            rules.member("types").set("gunbot", Json::parse(R"({"health":{"max":60},"move":{"speed":3,"radius":0.4}})"));
            rules.set("progression", Json::parse(R"({
                "players":[1],"units":[{"id":1,"type":"scout","hero":true},{"id":2,"type":"gunbot","cost":1}],
                "perks":[{"id":1,"key":"swift"},{"id":2,"key":"armor"},{"id":3,"key":"rapid"},{"id":4,"key":"pierce"}],
                "xp":{"toNext":[4,4,4]},"offers":{"default":["recruit","anyPerk","anyPerk"]},"offerRerolls":1,
                "pickups":{"radius":1,"magnetRadius":1,"landing":0.3,"lifetime":30},
                "summonPoints":[{"id":1,"position":[2000,0,5000],"radiusMilli":1250,"progressTicks":20,
                                 "action":"restoreOrRecruit","singleUse":false}]})"));
        }
        sim.setup(rules, map);
        view.setSound(&speech);
        view.setVisualPositionReader([](uint64_t unit, render::float3& at) {
            at = {float(unit % 7) * 3.1f - 6, .25f, float(unit % 5) * 2.3f - 4};
            return unit != 6;
        });
        view.setContentReader([](const std::string& path, std::string& out) { out = kHints; return path == "scripts/wizard/hints.json"; });
        view.setUiCall([this](lua_State* L) { return menus.lua(L); });
        view.setMenus([this](const std::string& key) { return menus.there ? menus.text(key) : std::string(); },
                      [this](const std::string& action, const Json& args) { return menus.there ? menus.act(action, args) : Json(); });
        CHECK(view.load(sim, rules, map, player));
        if (events) sim.addSystem(SystemAccess::named("test.notices").stage("presentation.collect").hasOrderedEffects(),
            [events](Simulation& s) {
                for (const auto& event : *events) s.emit(event);
                events->clear();
            });
        view.attach(sim);
    }

    // What the scripts asked for since the last call, as text
    std::string asked() {
        std::ostringstream out;
        auto ui = view.takeUiRequests();   // the order of values between two documents does not matter
        const auto value = [](const game::UiRequest& r) { return r.kind == game::UiRequest::Set; };
        for (auto from = ui.begin(); from != ui.end();) {
            const auto to = std::find_if_not(from, ui.end(), value);
            std::stable_sort(from, to, [](auto& a, auto& b) { return a.key < b.key; });
            from = to == ui.end() ? to : to + 1;
        }
        for (auto& r : ui) out << "ui " << int(r.kind) << ' ' << r.key << ' ' << sorted(r.value).dump(0) << '\n';
        for (auto& r : view.takeRequests()) out << "view " << int(r.kind) << ' ' << r.text << ' ' << r.duration << ' ' << r.style << '\n';
        game::ViewCameraRequest c;
        if (view.takeCameraRequest(c)) out << "camera " << c.x << ' ' << c.z << ' ' << c.zoom << ' ' << c.pitch << ' ' << c.yaw << '\n';
        std::vector<Entity> units;
        if (view.takeSelectionRequest(units)) { out << "select"; for (Entity e : units) out << ' ' << e.index; out << '\n'; }
        for (auto& c2 : view.takeCommands()) {
            out << "command " << c2.param;
            for (int64_t v : c2.args) out << ' ' << v;
            for (Entity e : c2.units) out << " unit " << e.index;
            out << '\n';
        }
        for (auto& batch : view.takeDraws()) {
            out << "draw " << batch.layer << std::hexfloat;
            for (auto& v : batch.verts) out << ' ' << v.x << ',' << v.y << ',' << v.rgba;
            out << std::defaultfloat << '\n';
        }
        for (auto& e : view.log()) out << (e.error ? "error " : "log ") << e.text << '\n';
        out << menus.log << speech.log;
        menus.log.clear();
        speech.log.clear();
        return out.str();
    }
    void order(uint16_t kind) {
        view.queueLocalOrder({game::kViewEventOrder, 1, kNullEntity, kNullEntity, kind, {Real{}, Real::fromInt(2), Real{}}, 0});
    }
};

using Step = void (*)(Match&, std::string&);
void press(Match& m, std::string& out, const char* name, const char* args) {
    const bool taken = m.view.uiEvent(m.sim, name, Json::parse(args));
    out += std::string(name) + "=" + (taken ? "1" : "0") + "\n" + m.asked();
}
void frame(Match& m, std::string& out, float zoom = 20.4f) {
    game::ViewCamera camera;
    camera.zoom = zoom;
    camera.width = 800; camera.height = 600;
    camera.screenW = 800; camera.screenH = 600;
    m.view.setCamera(camera);
    m.view.update(m.sim, .016f);
    out += "frame\n" + m.asked();
}

void playOrders(Match& m, std::string& out) {
    out += m.asked();
    m.order(game::kCmdAttack); frame(m, out);
    press(m, out, "toggle_labels", "[]");
    m.order(game::kCmdMove); frame(m, out);
    press(m, out, "toggle_labels", "[]");
    m.order(game::kCmdMove); frame(m, out);
}
void playControls(Match& m, std::string& out) {
    CHECK(m.view.hasUiHandler("keydown") && !m.view.hasUiHandler("back"));
    press(m, out, "keydown", R"({"key":"F6"})");
    press(m, out, "keydown", R"({"key":"F7"})");
}
void playDistance(Match& m, std::string& out) {
    out += m.asked();
    frame(m, out); frame(m, out, 9.5f); frame(m, out, 9.5f);
    for (const char* b : {"near", "far", "reset"}) press(m, out, b, "[]");
}
void playGallery(Match& m, std::string& out) {
    out += m.asked();
    frame(m, out); frame(m, out);
    for (const char* b : {"front", "side", "wide"}) press(m, out, b, "[]");
}
void playSpeech(Match& m, std::string& out) {
    out += m.asked();
    frame(m, out);
    press(m, out, "say", "[]"); frame(m, out);
    for (const char* line : {"[1]", "[3]", "[4]", "[7]"}) { press(m, out, "line", line); frame(m, out); }
    press(m, out, "queue", "[]");
    for (const char* voice : {R"(["neural_male"])", R"(["robot"])"}) press(m, out, "voice", voice);
    press(m, out, "line", "[3]");
    press(m, out, "voice", R"(["neural_male"])");
    for (const char* step : {"[1]", "[-1]", "[-1]", "[-1]"}) press(m, out, "seed", step);
    for (int i = 0; i < 7; ++i) press(m, out, "speed", "[1]");
    for (int i = 0; i < 10; ++i) press(m, out, "speed", "[-1]");
    press(m, out, "say", "[]");
    press(m, out, "stop", "[]"); frame(m, out);
}

// What the module of the example can show: all of it, and with parts missing
Json someCommunity(uint32_t seed) {
    const auto next = [&](uint32_t n) { seed = seed * 1664525 + 1013904223; return int64_t((seed >> 8) % n); };
    const auto number = [](int64_t v) { return Json::number(v); };
    Json out = Json::object(), workers = Json::array(), contacts = Json::array(), genomes = Json::array(), journal = Json::array();
    out.set("tick", number(next(100000)));
    out.set("delivered", number(next(40)));
    if (next(3)) out.set("deliveryTarget", number(1 + next(20)));
    for (int i = 0; i < 3; ++i) {
        Json w = Json::object();
        w.set("entity", Json::string(std::to_string(1 + next(40))));
        w.set("definition", number(next(6)));
        w.set("delivered", number(next(13)));
        w.set("action", Json::string(next(2) ? "Gather order" : "Idle"));
        if (next(2)) w.set("node", number(next(3)));
        if (next(4)) w.set("role", Json::string("Foreman"));
        if (next(2)) w.set("genome", number(next(9)));
        if (next(3)) {
            Json affect = Json::array();
            for (int k = 0; k < 4; ++k) affect.push(number(next(3) ? next(1001) : 0));
            w.set("affect", std::move(affect));
        }
        if (!next(3)) w.set("speech", Json::string("How should we review the deliveries?"));
        workers.push(std::move(w));
        Json g = Json::object();
        g.set("id", number(next(90))); g.set("samples", number(next(4))); g.set("target", number(4));
        if (next(2)) g.set("fitness", number(next(5000) - 1000));
        genomes.push(std::move(g));
        for (int j = 0; j < 3; ++j) if (i != j && next(3)) {
            Json edge = Json::object();
            edge.set("from", number(i + 1)); edge.set("to", number(j + 1)); edge.set("trust", number(next(1001)));
            contacts.push(std::move(edge));
        }
    }
    for (int64_t i = next(9); i > 0; --i) {
        Json row = Json::object();
        row.set("tick", number(next(5000))); row.set("kind", number(next(11))); row.set("value", number(next(100)));
        journal.push(std::move(row));
    }
    out.set("workers", std::move(workers)); out.set("contacts", std::move(contacts)); out.set("journal", std::move(journal));
    if (next(3)) { out.set("generation", number(next(30))); out.set("genomes", std::move(genomes)); }
    if (next(3)) {
        Json quest = Json::object();
        quest.set("status", number(next(5))); quest.set("count", number(next(4))); quest.set("target", number(3));
        out.set("quest", std::move(quest));
    }
    out.set("sceneActive", Json::fromBool(next(2) == 0));
    out.set("scenesStarted", number(next(3)));
    return out;
}
void playCommunity(Match& m, std::string& out) {
    community = Json();
    frame(m, out);
    for (uint32_t i = 0; i < 200; ++i) {
        community = i % 50 == 49 ? Json() : someCommunity(i);
        frame(m, out, 12.0f + float(i % 9));
        if (i % 30 == 20) press(m, out, "cw_toggle_links", "[]");
    }
    community = someCommunity(5);   // for frameTime
}

void playHints(Match& m, std::string& out) {
    out += m.asked();
    const auto second = [&](int n) { for (int i = 0; i < n * 60; ++i) { frame(m, out); } };
    second(3);
    press(m, out, "wiz_hint_close", "[]");
    m.order(game::kCmdMove);
    second(8);
    m.view.setScreen("paused");
    second(2);
    m.view.setScreen("playing");
    int number = 0;
    std::vector<Entity> gone;
    m.sim.world().eachExistingConst<game::Unit>([&](Entity e, const game::Unit&) { gone.push_back(e); });
    for (Entity e : gone) if (++number > 1) m.sim.world().tryGet<game::Unit>(e)->hp = Real{};
    for (int i = 0; i < 40; ++i) { m.sim.step(); frame(m, out); }
    second(60);
    press(m, out, "wiz_hint_close", "[]");
    m.order(game::kCmdAttack);
    frame(m, out);
    press(m, out, "wiz_hints_off", "[]");
    second(12);
}
void playLesson(Match& m, std::string& out) {
    out += m.asked();
    for (int i = 0; i < 1800; ++i) { m.sim.step(); frame(m, out, 14.0f + float(i % 5)); }
}
const Kit kHard{"\"hard\", color = 0x40FF20C0", true}, kSoft{"\"soft\"", true}, kNoDim{"\"hard\", dim = false, skippable = false", true}, kMatch{"\"soft\"", false};

struct Script { const char* path; Step play; const char* some; const Kit* kit = nullptr; };
const Script kScripts[] = {
    {"demos/order-upgrade/scripts/view/orders", playOrders, "view 0 Order: attack 2.5"},
    {"demos/client-command-controls/scripts/view/controls", playControls, "keydown=1\nselect "},
    {"demos/material-techniques/scripts/view/distance", playDistance, "ui 0 distance 10"},
    {"demos/model-triplanar/scripts/view/gallery", playGallery, "camera 10 10 22 49 25"},
    {"demos/voce-speech/scripts/view/speech", playSpeech, "neural_en_m"},
    {"examples/native/universal_ai_gather/scripts/view/community", playCommunity, "draw 10 0x"},
    {"tools/wizard/kit/scripts/view/wizard/hints", playHints, "shown death", &kMatch},
    {"tools/wizard/kit/scripts/view/wizard/hints", playHints, "hint {", &kSoft},
    {"tools/wizard/kit/scripts/view/wizard/tutorial_view", playLesson, "draw 50 -0x", &kHard},
    {"tools/wizard/kit/scripts/view/wizard/tutorial_view", playLesson, "T:two.title", &kSoft},
    {"tools/wizard/kit/scripts/view/wizard/tutorial_view", playLesson, "draw 50 0x", &kNoDim},
};

std::string run(const Script& script, const std::string& name, const std::string& text) {
    kit = script.kit;
    Match m(name, text);
    kit = nullptr;
    const auto before = m.sim.checksum();
    std::string out;
    script.play(m, out);
    CHECK(script.kit || m.sim.checksum() == before);
    return out;
}

double frameTime(Match& m, int count) {
    double best = 1e9;
    for (int round = 0; round < 5; ++round) {
        const auto begin = std::chrono::steady_clock::now();
        for (int i = 0; i < count; ++i) m.view.update(m.sim, .016f);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - begin).count() / count);
        m.asked();
    }
    return best;
}
double frameTime(const Script& script, const std::string& name, const std::string& text) {
    kit = script.kit;
    Match m(name, text);
    kit = nullptr;
    for (int i = 0; script.kit && i < 5; ++i) m.sim.step();
    m.speech.line = "Hello, traveller";
    return frameTime(m, 20000);
}

// Canonical ScriptStore table. Slot 2 alone is a sparse table, not a one-element array.
void setTrained(Simulation& sim, bool sparse) {
    auto* store = sim.world().resource<game::ScriptStore>();
    CHECK(store);
    if (!store) return;
    std::string bytes;
    const auto put = [&](char tag, uint64_t n) {
        bytes += tag;
        for (int i = 0; i < 8; ++i) bytes += char(uint8_t(n >> (8 * i)));
    };
    put('{', 1); put('s', 7); bytes += "trained";
    put('{', sparse ? 1 : 2);
    if (!sparse) { put('i', 1); put('i', 13); }
    put('i', 2); put('i', sparse ? 7 : 21);
    store->state = std::move(bytes);
    store->userScripts = true;
    ++store->serial;
}

std::string notices(const char* file, const std::string& text, uint8_t me) {
    std::vector<SimEvent> events;
    Match m(file, text, me, &events);
    std::string all;
    const auto check = [&](const std::string& got, const std::string& expected) {
        if (got != expected) {
            ++failures;
            std::printf("notices player %u tick %u: expected [%s] got [%s]\n", unsigned(me), unsigned(m.sim.tick()),
                        expected.c_str(), got.c_str());
        }
        all += got;
    };
    const auto show = [&](const char* panel, std::string messages = {}) {
        std::string got;
        const auto before = m.sim.checksum();
        frame(m, got);
        CHECK(m.sim.checksum() == before);
        check(got, std::string("frame\n") + (me ? panel : "") + messages);
    };
    check(m.asked(), me ? "ui 1 war {}\n" : "");
    show("ui 0 chest 30\nui 0 lost 0\nui 0 trained 0\n");
    const auto message = [&](uint8_t to, const char* words) {
        SimEvent e{game::kEvMessage, to};
        e.value = -1;
        if (words) e.message = std::make_shared<MatchMessage>(MatchMessage{words, "", 2.5f});
        events.push_back(e);
    };
    message(0, "all");
    message(1, "first");
    message(2, "second");
    message(0, nullptr);  // no text field
    message(0, "");       // a present, empty string is truthy
    for (uint8_t owner : {0, 1, 2}) events.insert(events.end(), 9, SimEvent{game::kEvDied, owner});
    m.sim.step();
    setTrained(m.sim, true);
    std::string sent = "view 0 all 2.5 \n";
    if (me) sent += me == 1 ? "view 0 first 2.5 \n" : "view 0 second 2.5 \n";
    show(me == 2 ? "ui 0 lost 9\nui 0 trained 7\n" : "ui 0 lost 9\n", sent + "view 0  2.5 \n");
    for (uint8_t owner : {0, 1, 2}) events.insert(events.end(), 11, SimEvent{game::kEvDied, owner});
    m.sim.step();
    setTrained(m.sim, false);
    show(me == 2 ? "ui 0 lost 20\nui 0 trained 21\n" : "ui 0 lost 20\nui 0 trained 13\n",
         me ? "view 0 10 units lost 2.5 \nview 0 20 units lost 2.5 \n" : "");
    const auto advance = [&](uint32_t seconds) {
        while (m.sim.tick() < seconds * m.sim.tickRate()) m.sim.step();
    };
    advance(1); show("ui 0 chest 29\n");
    advance(29); show("ui 0 chest 1\n");
    advance(30); show("ui 0 chest 30\n");
    std::string hide;
    press(m, hide, "hide", "[]");
    check(hide, "hide=0\nui 2 war null\n");
    return all;
}

void checkNotices(const std::filesystem::path& root, const char* legacy) {
    const Script script{"tools/fledge/views/notices", nullptr, nullptr};
    const std::string text = read(root / "tools/fledge/views/notices.fdg");
    const std::string old = legacy ? read(legacy) : "";
    for (uint8_t me : {1, 2, 0}) {
        const auto got = notices("scripts/view/notices.fdg", text, me);
        if (legacy) CHECK(got == notices("scripts/view/notices.lua", old, me));
    }
    if (legacy) std::printf("notices frame %.0f ns, Lua %.0f ns\n",
                            frameTime(script, "notices.fdg", text), frameTime(script, "notices.lua", old));
}
// Compare both menu transports at the boundary, before commands enter the simulation.
Json levelArg(lua_State* L, int i) {
    if (lua_isinteger(L, i)) return Json::number(int64_t(lua_tointeger(L, i)));
    if (lua_isstring(L, i) && !lua_isnumber(L, i)) return Json::string(lua_tostring(L, i));
    if (lua_istable(L, i)) {
        const int at = lua_absindex(L, i);
        const size_t n = lua_rawlen(L, at);
        Json result = n ? Json::array() : Json::object();
        if (n) {
            for (size_t j = 1; j <= n; ++j) {
                lua_rawgeti(L, at, lua_Integer(j));
                result.push(levelArg(L, -1));
                lua_pop(L, 1);
            }
        } else {
            lua_pushnil(L);
            while (lua_next(L, at)) {
                if (lua_type(L, -2) == LUA_TSTRING) result.set(lua_tostring(L, -2), levelArg(L, -1));
                else CHECK(false);
                lua_pop(L, 1);
            }
        }
        return result;
    }
    return Json::number(game::script::toDouble(L, i), 8);
}

struct CardPanel {
    std::ostringstream trace;
    int shows = 0, hides = 0, take = 0, bars = 0;
    Json choice;
    Json answer(const std::string& action, const Json& args) {
        CHECK(args.isArray());
        trace << action;
        for (auto& arg : args.items()) {
            if (arg.isArray()) for (auto& card : arg.items()) trace << sorted(card).dump(-1);
            else trace << ' ' << arg.toDouble();
        }
        trace << '\n';
        if (action == "LevelUp.show") {
            ++shows;
            CHECK(args.size() == 3 && args[0].size() == 3 && args[1].integer() > 0);
            CHECK(args[2].integer() == (shows == 1 ? 1 : 0));
            CHECK(args[0][0]["unit"].str() == "gunbot" && args[0][0]["letter"].str() == "R");
            CHECK(args[0][1]["kind"].str() == "perk" && !args[0][1]["perk"].str().empty());
        } else if (action == "LevelUp.hide") { ++hides; CHECK(args.size() == 0); }
        else if (action == "LevelUp.xp") {
            ++bars;
            CHECK(args.size() == 2 && args[0].toDouble(-1) >= 0 && args[0].toDouble() <= 1);
        } else if (action == "LevelUp.take") {
            ++take;
            CHECK(args.size() == 0);
            return choice;
        } else CHECK(false);
        return Json::fromBool(true);
    }
    void bind(Match& m) {
        m.view.setMenus({}, [this](const std::string& name, const Json& args) {
            return answer(name.starts_with('?') ? name.substr(1) : name, args);
        });
        m.view.setUiCall([this](lua_State* L) {
            Json args = Json::array();
            for (int i = 2; i <= lua_gettop(L); ++i) args.push(levelArg(L, i));
            auto result = answer(lua_tostring(L, 1), args);
            lua_pushboolean(L, 1);
            if (result.isString()) lua_pushstring(L, result.str().c_str());
            else if (result.isNumber()) lua_pushinteger(L, result.integer());
            else return 1;
            return 2;
        });
    }
};

void levelStart(Match& m) {
    auto& sim = m.sim;
    auto* core = sim.module().getIf<game::GameCore>();
    CHECK(core && game::progressionStore(sim));
    if (!core || !game::progressionStore(sim)) return;
    game::progressionStore(sim)->orbQueue.push_back({1, 2, {Real::fromRatio(3, 2), Real{}, Real::fromRatio(13, 2)}});
    CHECK(game::progressionGrantXp(sim, *core, 1, 5, false));
    sim.step();
}

std::string levelRun(const char* file, const std::string& text, uint8_t player, bool panel) {
    CardPanel menus;
    std::vector<SimEvent> events;
    Match m(file, text, player, &events, true);
    if (panel) menus.bind(m);
    else { m.view.setMenus({}, {}); m.view.setUiCall({}); }
    auto& sim = m.sim;
    levelStart(m);
    const auto* p = game::progressionProgress(sim, 1);
    CHECK(p && p->offer.open);
    if (!p || !p->offer.open) return {};
    const auto first = p->offer.revision;
    auto& out = menus.trace;
    auto frameAt = [&](int64_t expected = 0, bool half = false) {
        const auto before = sim.checksum();
        m.view.update(sim, .016f);
        CHECK(sim.checksum() == before);
        auto commands = m.view.takeCommands();
        CHECK(commands.size() == (expected ? 1 : 0));
        for (auto& cmd : commands) {
            CHECK(cmd.type == game::kCmdProgression && cmd.param == expected && cmd.units.empty());
            out << "cmd " << cmd.type << ' ' << cmd.param << '\n';
            cmd.player = player;
            CHECK(sim.player(player) && sim.player(player)->alive);
            CHECK(sim.submit(cmd) > sim.tick());
        }
        const auto batches = m.view.takeGroundDraws();
        CHECK(batches.size() == 1);
        for (auto& b : batches) {
            CHECK(b.layer == 1 && b.image.empty() && b.verts.size() == 6 + 32 * 6);
            if (b.verts.size() != 198) continue;
            CHECK(b.verts[0].rgba == 0x55d8ffddu && b.verts[0].y == .06f);
            CHECK(b.verts[6].y == .05f && (b.verts[6].rgba == 0x7dff9accu || b.verts[6].rgba == 0x88888888u));
            CHECK(b.verts[0].z == 6.5f && b.verts[1].x == 1.5f);
            CHECK(b.verts[7].x == 3.25f && b.verts[7].z == 5.f);
            if (sim.tick() == 1) CHECK(b.verts[0].x == 1.36f);
            if (half) {
                CHECK(b.verts[0].x == 1.28f);
                for (int i = 0; i < 32; ++i) {
                    const auto& inner = b.verts[6 + i * 6];
                    CHECK((inner.x == 2 && inner.z == 5) == (i < 16));
                }
            }
            out << "ground " << b.layer << std::hexfloat;
            for (auto& v : b.verts) out << ' ' << v.x << ',' << v.y << ',' << v.z << ',' << v.u << ',' << v.v << ',' << v.rgba;
            out << std::defaultfloat << '\n';
        }
        auto requests = m.asked();
        CHECK(requests.find("error ") == std::string::npos);
        out << requests;
        return requests;
    };
    const auto firstNotice = frameAt();
    if (player == 1 && !panel) CHECK(firstNotice.find("Level 1 - 1: recruit gunbot  2: ") != std::string::npos);
    else CHECK(firstNotice.empty());
    // Duplicate and foreign events must not show or announce the same offer again.
    events.push_back({game::kEvProgOffer, 2});
    events.push_back({game::kEvProgOffer, 1});
    sim.step();
    CHECK(frameAt().empty());
    if (!panel || player != 1) {
        CHECK(!menus.shows && !menus.take && !menus.bars);
        return out.str();
    }
    CHECK(menus.shows == 1 && menus.take == 2 && menus.bars == 2);
    menus.choice = Json::string("reroll");
    frameAt(game::progressionParam(game::kProgReroll, 0, first));
    menus.choice = Json();
    for (int i = 0; i < 5; ++i) sim.step();
    frameAt();
    p = game::progressionProgress(sim, 1);
    CHECK(p && p->offer.open);
    CHECK(p && p->offer.revision != first);
    CHECK(menus.shows == 2);
    if (!p) return out.str();
    menus.choice = Json::number(int64_t(2));
    frameAt(game::progressionParam(game::kProgChoose, 1, p->offer.revision));
    menus.choice = Json();
    for (int i = 0; i < 5; ++i) sim.step();
    p = game::progressionProgress(sim, 1);
    CHECK(p && !p->offer.open && p->level == 1);
    // Closed offers are announced by progression_close; also exercise this notification after selection.
    events.push_back({game::kEvProgOffer, 1});
    sim.step();
    frameAt();
    CHECK(menus.hides == 1 && menus.bars == 6 && menus.take == 5);
    // Inspect an exact half-charge at the same tick, with a landed orb.
    auto* store = game::progressionStore(sim);
    auto& point = store->summons.points[1];
    point.occupant = 1;
    point.progress = 10;
    if (!store->pickups.orbs.empty()) store->pickups.orbs.front().readyAt = sim.tick();
    frameAt(0, true);
    return out.str();
}

double levelTime(const char* file, const std::string& text) {
    Match m(file, text, 1, nullptr, true);
    m.view.setMenus({}, {});
    m.view.setUiCall({});
    levelStart(m);
    m.view.update(m.sim, .016f);
    CHECK(!m.view.takeGroundDraws().empty());
    return frameTime(m, 2000);
}

void checkLevel(const std::filesystem::path& root, const char* legacy) {
    const auto text = read(root / "tools/fledge/views/levelup.fdg");
    const auto old = legacy ? read(legacy) : "";
    for (auto [player, panel] : {std::pair{1, true}, {1, false}, {0, true}, {2, true}}) {
        const auto got = levelRun("scripts/view/levelup.fdg", text, player, panel);
        if (!legacy) continue;
        const auto want = levelRun("scripts/view/levelup.lua", old, player, panel);
        if (got != want) {
            ++failures;
            const size_t at = std::mismatch(got.begin(), got.end(), want.begin(), want.end()).first - got.begin();
            std::printf("levelup player %d panel %d differs at %zu: Fledge %.120s, Lua %.120s\n",
                        player, int(panel), at, got.c_str() + at, want.c_str() + at);
        }
    }
    if (legacy) std::printf("levelup frame %.0f ns, Lua %.0f ns\n",
                            levelTime("levelup.fdg", text), levelTime("levelup.lua", old));
}
} // namespace

int main(int count, char** given) {
    if (count == 3 && std::string(given[1]) == "--levelup") {
        checkLevel(".", given[2]);
        return failures != 0;
    }
    if (count == 3 && std::string(given[1]) == "--notices") {
        checkNotices(".", given[2]);
        return failures != 0;
    }
    const std::filesystem::path root = count > 1 ? given[1] : ".";
    const std::filesystem::path lua = count > 2 ? given[2] : "";
    checkNotices(root, nullptr);
    checkLevel(root, nullptr);
    for (const Script& script : kScripts) {
        const std::string text = read(root / (std::string(script.path) + ".fdg"));
        const std::string got = run(script, "scripts/view/a.fdg", text);
        CHECK(got.find(script.some) != std::string::npos && got.find("error") == std::string::npos);
        // a second match in the same program starts anew
        CHECK(run(script, "scripts/view/a.fdg", text) == got);
        if (lua.empty()) continue;
        const std::string old = read(lua / (std::filesystem::path(script.path).filename().string() + ".lua"));
        const std::string want = run(script, "scripts/view/a.lua", old);
        std::printf("%s: %s, frame %.0f ns, Lua %.0f ns\n", script.path, got == want ? "same as Lua" : "DIFFERS",
                    frameTime(script, "a.fdg", text), frameTime(script, "a.lua", old));
        if (got != want) {
            ++failures;
            std::istringstream a(got), b(want);
            for (std::string x, y; std::getline(a, x) && std::getline(b, y);)
                if (x != y) { std::printf("  Fledge %s\n  Lua    %s\n", x.c_str(), y.c_str()); break; }
        }
    }
    {
        Match m("a.fdg", read(root / "tests/fledge/view_queries/scripts/view/queries.fdg"));
        std::string out;
        frame(m, out);
        for (const char* some : {"scout \"scout of 1\"", "x 5\n", "z 3\n", "health 1\n", "nobody true", "gold 500", "tick 0", "sent true",
                                 "command 0 163840 196608 1 unit ", "short false", "needs 3 values, got 1", "unknown false", "no such command"})
            if (out.find(some) == std::string::npos) { ++failures; std::printf("no '%s' in\n%s", some, out.c_str()); }
    }
    // a script that is not in this build is named, and the match goes on
    Match unknown("scripts/view/a.fdg", "fn nothing() {}");
    CHECK(unknown.asked().find("tools/fledge/scripts.py") != std::string::npos);
    std::string out;
    frame(unknown, out);
    {   // no menus: the tutorial lets the player go
        kit = &kHard;
        Match alone("a.fdg", read(root / "tools/wizard/kit/scripts/view/wizard/tutorial_view.fdg"));
        kit = nullptr;
        alone.menus.there = false;
        std::string said;
        for (int i = 0; i < 90; ++i) { alone.sim.step(); frame(alone, said); }
        CHECK(said.find("no such command") != std::string::npos);
    }
    // two hosts on one thread: the end of one leaves the memory of the other
    {
        const std::string text = read(root / "demos/order-upgrade/scripts/view/orders.fdg");
        Match first("a.fdg", text);
        { Match second("a.fdg", text); }
        std::string after;
        first.asked();
        press(first, after, "toggle_labels", "[]");
        CHECK(after.find("Show order labels") != std::string::npos);
    }
    std::printf("%s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
