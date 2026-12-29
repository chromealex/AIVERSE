// The documents of a match (engine/ui/MatchDocuments.h) in RmlUi: values, lists, what shows on which screen, clicks, reloads.
// With an argument, the Lua that did this before (engine/assets/ui/lib/scriptui.lua), it plays the same with both and compares.
#include <RmlUi/Core.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <sstream>
#include <vector>
#include "engine/ui/MatchDocuments.h"
#include "engine/ui/UiLayer.h"
#include "engine/ui/UiLua.h"
extern "C" {
#include <lauxlib.h>
#include <lua.h>
}

struct NoDevice final : nemi::gfx::Device {
    nemi::gfx::DeviceInfo info_;
    std::string err_;
    const nemi::gfx::DeviceInfo& info() const override { return info_; }
    nemi::gfx::BufferHandle createBuffer(const nemi::gfx::BufferDesc&) override { return {}; }
    void updateBuffer(nemi::gfx::BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(nemi::gfx::BufferHandle) override {}
    nemi::gfx::TextureHandle createTexture(const nemi::gfx::TextureDesc&) override { return {1}; }
    void updateTexture(nemi::gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(nemi::gfx::TextureHandle) override {}
    nemi::gfx::ShaderHandle createShader(const nemi::gfx::ShaderDesc&) override { return {1}; }
    void destroyShader(nemi::gfx::ShaderHandle) override {}
    nemi::gfx::PipelineHandle createPipeline(const nemi::gfx::PipelineDesc&) override { return {1}; }
    void destroyPipeline(nemi::gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return err_; }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const nemi::gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const nemi::gfx::Rect&) override {}
    void setScissor(const nemi::gfx::Rect&) override {}
    void setPipeline(nemi::gfx::PipelineHandle) override {}
    void setVertexBuffer(nemi::gfx::BufferHandle, size_t) override {}
    void setIndexBuffer(nemi::gfx::BufferHandle, size_t) override {}
    void setTexture(int, nemi::gfx::TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
};
namespace nemi::platform {
int framebufferWidth() { return 1920; }
int framebufferHeight() { return 1080; }
float dpiScale() { return 1; }
bool isTouchDevice() { return false; }
bool readContentFile(const std::string&, std::string&) { return false; }
std::string clipboardText() { return {}; }
void setClipboardText(const std::string&) {}
void startTextInput(const TextInputArea&) {}
void stopTextInput() {}
bool textInputActive() { return false; }
}

using namespace nemi;

namespace {
std::map<std::string, std::string> files{
    {"engine/ui/keyboard.rml", "<rml><body/></rml>"},
    {"ui/hud/war.rml", R"rml(<rml><head><title>x</title></head><body><div data-model="script"><p id="title">{{params.title}} {{trained}} {{ratio}} {{row.name}} {{missing.name}}</p>
        <p id="flag" data-if="flag">on</p><p data-for="r, i : rows">{{i}} {{r.name}}={{r.n}} <span data-if="r.n > 2">many</span></p>
        <p data-for="n : plain" data-class-big="n > 4">{{n}}</p>
        <input id="edit" type="text" data-value="edited"/>
        <button id="hide" data-event-click="event('hide', 1, trained, 'x', flag, ratio)"/><button id="ask" data-event-click="send('rally')"/>
        </div></body></rml>)rml"},
    {"ui/hud/pause.rml", R"rml(<rml><head><title>x</title></head><body screens="paused  over"><div data-model="script">{{trained}} {{params.title}}</div></body></rml>)rml"}};

struct Host {
    virtual ~Host() = default;
    virtual void set(const std::string&, const Json&) = 0;
    virtual void open(const std::string&, const Json&) = 0;
    virtual void close(const std::string&) = 0;
    virtual void screen(const std::string&) = 0;
    virtual void reload() = 0;
    virtual void reset() = 0;
    std::string asked;
};

struct Fledge final : Host {
    ui::MatchDocuments documents;
    explicit Fledge(ui::UiLayer& ui) {
        documents.init(ui.context(), {[this](const std::string& name, const Json& args) { asked += "event " + name + " " + args.dump(-1) + "\n"; },
                                      [this](const std::string& command) { asked += "send " + command + "\n"; }});
    }
    void set(const std::string& key, const Json& value) override { documents.set(key, value); }
    void open(const std::string& name, const Json& params) override { documents.open(name, params); }
    void close(const std::string& name) override { documents.close(name); }
    void screen(const std::string& name) override { documents.setScreen(name); }
    void reload() override { documents.reload(); }
    void reset() override { documents.reset(); }
};

struct Lua final : Host {
    lua_State* L = luaL_newstate();
    Lua(ui::UiLayer& ui, const std::string& text) {
        ui::luaSandbox(L, [](const std::string&, std::string&) { return false; });
        ui.attachLua(L);
        for (const char* name : {"event", "send"}) {
            lua_pushlightuserdata(L, this);
            lua_pushcclosure(L, [](lua_State* s) {
                Json args = ui::luaToJson(s, 2);
                if (args.isArray()) for (Json& a : args.itemsMut())   // the view scripts take 1.0 as 1
                    if (a.type() == Json::Type::Number && a.fx().toDouble() == std::floor(a.fx().toDouble())) a = Json::number(int64_t(a.fx().toDouble()));
                static_cast<Lua*>(lua_touserdata(s, lua_upvalueindex(1)))->asked += (args.isArray() ? "event " : "send ") +
                    std::string(lua_tostring(s, 1)) + (args.isArray() ? " " + args.dump(-1) : "") + "\n";
                return 0;
            }, 1);
            lua_setglobal(L, name);
        }
        run("scripthost = {event = event, send = send} event, send = nil, nil game = {on = function(_, fn) game.screen = fn end}");
        run(text);
    }
    ~Lua() override = default;   // RmlUi still has references into the state
    void run(const std::string& code) {
        std::string error;
        if (!ui::luaRunString(L, code, "=test", &error)) asked += error + "\n";
    }
    void call(const char* table, const char* fn, const std::string* name, const Json* value) {
        lua_getglobal(L, table);
        lua_getfield(L, -1, fn);
        if (name) lua_pushstring(L, name->c_str());
        if (value) ui::luaPushJson(L, *value);
        if (lua_pcall(L, int(name != nullptr) + int(value != nullptr), 0, 0) != LUA_OK) asked += lua_tostring(L, -1);
        lua_settop(L, 0);
    }
    void set(const std::string& key, const Json& value) override { call("scriptui", "_set", &key, &value); }
    void open(const std::string& name, const Json& params) override { call("scriptui", "_open", &name, &params); }
    void close(const std::string& name) override { call("scriptui", "_close", &name, nullptr); }
    void screen(const std::string& name) override { call("game", "screen", &name, nullptr); }
    void reload() override { call("scriptui", "_reload", nullptr, nullptr); }
    void reset() override { call("scriptui", "_reset", nullptr, nullptr); }
};

void describe(Rml::Element* e, std::string& out) {
    out += "<" + e->GetTagName() + (e->IsVisible() ? "" : " hidden") + (e->IsClassSet("big") ? " big" : "") + ">";
    if (auto* text = rmlui_dynamic_cast<Rml::ElementText*>(e)) out += text->GetText();
    if (e->GetId() == "edit") out += e->GetAttribute<Rml::String>("value", "?");
    for (int i = 0; i < e->GetNumChildren(); ++i) describe(e->GetChild(i), out);
}

// What the player sees after each step
std::string play(ui::UiLayer& ui, Host& host) {
    std::string out;
    const auto step = [&](const char* name) {
        ui.update();
        ui.update();
        out += std::string("--- ") + name + "\n" + host.asked;
        std::vector<std::string> shown;   // their order after a reload is by chance in Lua
        host.asked.clear();
        for (int i = 0; i < ui.context()->GetNumDocuments(); ++i) {
            auto* d = ui.context()->GetDocument(i);
            if (d->GetNumChildren() == 0) continue;   // the keyboard
            std::string line = d->IsVisible() ? "shows " : "hidden ";
            describe(d, line);
            shown.push_back(line);
        }
        std::sort(shown.begin(), shown.end());
        for (const std::string& line : shown) out += line + "\n";
    };
    const auto click = [&](const char* id) {
        for (int i = 0; i < ui.context()->GetNumDocuments(); ++i)
            if (auto* e = ui.context()->GetDocument(i)->GetElementById(id)) e->Click();
    };
    const auto json = [](const char* text) { return Json::parse(text); };
    host.set("trained", json("3")); host.set("ratio", json("0.125")); host.set("flag", json("true")); host.set("edited", json("\"abc\""));
    host.set("row", json(R"({"name":"Ann"})")); host.set("missing", json("{}")); host.set("plain", json("[1,5,9]"));
    host.set("rows", json(R"([{"name":"a","n":1},{"name":"b","n":3}])"));
    host.open("war", json(R"({"title":"War"})"));
    step("before a screen");
    host.screen("playing"); step("playing");
    host.open("pause", json(R"({"title":"Pause"})")); step("pause opened");
    host.screen("paused"); step("paused");
    host.screen("over"); step("over");
    host.screen("playing"); step("playing again");
    click("hide"); click("ask"); step("clicks");
    host.set("rows", json(R"([{"name":"c","n":7},{"name":"d","n":0},{"name":"e","n":2.5}])")); host.set("flag", json("false"));
    host.set("trained", json("-1250000")); host.set("ratio", json("1234.5678")); host.set("plain", json("[]"));
    host.set("row", json("{}")); host.set("missing", json(R"({"name":"found"})"));
    step("new values");
    click("hide"); step("clicked again");
    host.open("nothing", json("{}")); step("no such document");
    host.close("war"); host.close("nobody"); step("closed");
    host.screen("paused"); host.screen("playing"); step("stays closed");
    host.open("war", json(R"({"title":"Second"})")); step("opened again");
    files["ui/hud/pause.rml"].replace(files["ui/hud/pause.rml"].find("paused  over"), 12, "playing");
    ui.clearDocumentCaches();
    host.reload(); step("reloaded");
    host.reset(); step("reset");
    host.open("war", json("{}")); step("the next match");
    host.reset(); ui.update();
    files["ui/hud/pause.rml"].replace(files["ui/hud/pause.rml"].find("playing"), 7, "paused  over");
    return out;
}

double frameTime(ui::UiLayer& ui, Host& host) {
    host.screen("playing");
    host.set("rows", Json::parse(R"([{"name":"a","n":1},{"name":"b","n":3}])"));
    host.open("war", Json::object());
    double best = 1e9;
    for (int round = 0; round < 15; ++round) {
        const auto begin = std::chrono::steady_clock::now();
        for (int i = 0; i < 2000; ++i) {
            host.set("trained", Json::number(int64_t(i)));
            if (i % 8 == 0) host.set("rows", Json::parse(i % 16 ? R"([{"name":"a","n":1},{"name":"b","n":3}])" : R"([{"name":"a","n":2},{"name":"b","n":5}])"));
            ui.context()->Update();
        }
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - begin).count() / 2000);
    }
    host.reset();
    ui.update();
    return best;
}
} // namespace

int main(int count, char** given) {
    const auto reader = [](const std::string& path, std::string& out) {
        const auto at = files.find(path);
        if (at == files.end()) return false;
        out = at->second;
        return true;
    };
    int failures = 0;
    NoDevice device;
    std::string got;
    double time = 0;
    {
        ui::UiLayer ui;
        if (!ui.init(device, nullptr, reader)) { std::puts("no UI"); return 1; }
        ui.setViewport(1280, 720, 1);
        Fledge host(ui);
        got = play(ui, host);
        time = frameTime(ui, host);
        ui.shutdown();
    }
    for (const char* some : {"event hide [1,3,\"x\",true,0.125]\n", "send rally\n", "War 3 0.125 Ann", "b=3", "no such document"})
        if (got.find(some) == std::string::npos) { ++failures; std::printf("no '%s' in\n%s", some, got.c_str()); break; }
    if (count > 1) {
        std::ifstream in(given[1], std::ios::binary);
        const std::string text{std::istreambuf_iterator<char>(in), {}};
        ui::UiLayer ui;
        if (!ui.init(device, nullptr, reader)) { std::puts("no UI"); return 1; }
        ui.setViewport(1280, 720, 1);
        Lua host(ui, text);
        const std::string want = play(ui, host);
        std::printf("%s, a frame %.1f us, Lua %.1f us\n", got == want ? "same as Lua" : "DIFFERS", time, frameTime(ui, host));
        if (got != want) {
            ++failures;
            std::istringstream a(got), b(want);
            std::string at;
            for (std::string x, y; std::getline(a, x) && std::getline(b, y);)
                if (x.starts_with("---")) at = x;
                else if (x != y) std::printf("%s\n  Fledge %s\n  Lua    %s\n", at.c_str(), x.c_str(), y.c_str());
        }
        ui.shutdown();
    }
    std::printf("%s\n", failures ? "FAILED" : "ok");
    return failures != 0;
}
