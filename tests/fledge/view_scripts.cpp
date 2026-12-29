// View scripts of games in Fledge (docs/fledge/clients.md): events, documents, the camera, the selection, speech and errors.
// With a second argument, a folder with the old Lua of these scripts, it runs both, compares what they ask of the host and
// measures a frame: that is how each script was checked before its Lua went.
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include "engine/data/Json.h"
#include "engine/game/GameCore.h"
#include "engine/game/Native.h"
#include "engine/sim/Simulation.h"
#include "engine/view/game/GameOverlayData.h"
#include "engine/view/game/GameViewScript.h"
#include "engine/view/game/ScriptSound.h"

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

struct Match {
    Json rules, map;
    Simulation sim{SimConfig{}, std::make_unique<game::GameCore>()};
    game::ViewScripts view;
    Speech speech;

    Match(const std::string& file, const std::string& text) {
        rules = Json::parse(R"({"types":{"scout":{"health":{"max":10}},"tower":{"health":{"max":10}}},
            "resources":{"gold":{"name":"Gold","kind":"stock","start":500}},"nativeModules":[{"id":"ai_gather_lab"}],
            "commands":{"rally":{"args":[{"name":"at","type":"point"},{"name":"how","type":"enum","values":["walk","run"]}]}}})");
        Json files = Json::array(), sources = Json::object();
        files.push(Json::string(file));
        sources.set(file, Json::string(text));
        rules.set("viewScripts", files);
        rules.set("$scriptSources", sources);
        map = Json::parse(R"({"size":[8,8],"players":[{"name":"A","team":1},{"name":"B","team":2}],
            "terrain":{"rows":["........","........","........","........","........","........","........","........"]},"entities":[
            {"type":"tower","owner":1,"pos":[3,3]},{"type":"scout","owner":1,"pos":[5,3]},
            {"type":"tower","owner":2,"pos":[3,6]},{"type":"tower","owner":1,"pos":[6,6]}]})");
        sim.setup(rules, map);
        view.setSound(&speech);
        view.setVisualPositionReader([](uint64_t unit, render::float3& at) {
            at = {float(unit % 7) * 3.1f - 6, .25f, float(unit % 5) * 2.3f - 4};
            return unit != 6;
        });
        CHECK(view.load(sim, rules, map, 1));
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
        for (auto& r : ui) out << "ui " << int(r.kind) << ' ' << r.key << ' ' << r.value.dump(0) << '\n';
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
        out << speech.log;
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

struct Script { const char* path; Step play; const char* some; };
const Script kScripts[] = {
    {"demos/order-upgrade/scripts/view/orders", playOrders, "view 0 Order: attack 2.5"},
    {"demos/client-command-controls/scripts/view/controls", playControls, "keydown=1\nselect "},
    {"demos/material-techniques/scripts/view/distance", playDistance, "ui 0 distance 10"},
    {"demos/model-triplanar/scripts/view/gallery", playGallery, "camera 10 10 22 49 25"},
    {"demos/voce-speech/scripts/view/speech", playSpeech, "neural_en_m"},
    {"examples/native/universal_ai_gather/scripts/view/community", playCommunity, "draw 10 0x"},
};

std::string run(const Script& script, const std::string& name, const std::string& text) {
    Match m(name, text);
    const auto before = m.sim.checksum();
    std::string out;
    script.play(m, out);
    CHECK(m.sim.checksum() == before);
    return out;
}

double frameTime(const std::string& name, const std::string& text) {
    Match m(name, text);
    m.speech.line = "Hello, traveller";
    double best = 1e9;
    for (int round = 0; round < 5; ++round) {
        const auto begin = std::chrono::steady_clock::now();
        for (int i = 0; i < 20000; ++i) m.view.update(m.sim, .016f);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - begin).count() / 20000);
        m.asked();
    }
    return best;
}
} // namespace

int main(int count, char** given) {
    const std::filesystem::path root = count > 1 ? given[1] : ".";
    const std::filesystem::path lua = count > 2 ? given[2] : "";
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
                    frameTime("a.fdg", text), frameTime("a.lua", old));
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
