// AIVERSE in one web page: the engine draws, simulates, listens and plays; the page brings the rules of the arena.
// The page talks to the functions below through player.js. See README.md.
#include "World.h"
#include "demos/shared/ShapeView.h"
#include "engine/audio/Audio.h"
#include "engine/fx/ParticleSystem.h"
#include "engine/render/TerraWeaveGrownTreeModel.h"
#include "engine/render/TerraWeaveRockModel.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include <emscripten.h>
#include <emscripten/html5.h>

using namespace aiverse;
using namespace aiverse::artifact;
namespace flow = lib::gameplay::inputflow;
namespace {
demo::Stage stage;
demo::ShapeView shapes;
std::unique_ptr<demo::Meadow> meadow;
artifact::Game arena;
audio::AudioEngine sound;
fx::ParticleSystem effects;
gfx::Device* device = nullptr;

struct Ground { std::string kind = "grass"; float4 soil{1, 1, 1, 1}, blades{1, 1, 1, 1}; bool stone = false; float wind = .3f; } ground;
struct Shown { std::unique_ptr<render::Model> model; std::vector<render::Material> materials; float height = 1; };
std::map<std::tuple<bool, int, int>, Shown> plants;
bool light = false; // a phone: fewer kinds of plants, smaller pictures, thinner grass
bool spare = false; // the last start on this device broke off: no grass and few plants
int waiting = 0; bool grew = false, fresh = true; // plants still to grow: one kind for each frame, so the page stays alive

struct View { // the camera of the game, moved by the page
    uint32_t target = kNothing; float3 at{0, 1, 0};
    float distance = 12, yaw = 0, pitch = 35 * kDegree, height = 1, lag = .12f, fov = 45 * kDegree, nearest = 2, farthest = 60, shake = 0, behindTurn = 0;
    bool turn = true, behind = false, first = false, top = false;
    float3 centre{}; bool fresh = true;
} view;

flow::InputFlow input;
struct Action { std::string name; float value = 0; bool held = false, pressed = false, released = false; };
std::vector<Action> actions;
float moveX = 0, moveZ = 0, pointerX = 0, pointerY = 0, dragX = 0, dragY = 0, zoom = 0;
int turning = -1; bool paused = true, begun = false;
double accumulator = 0;
std::array<float, 16> frameInfo{};
std::array<float, 8> rayResult{};

// ---- input: InputFlow owns every control, the page names actions and reads them
constexpr int kStickX = 100, kStickY = 101, kButton = 200; // touch controls that the page draws
void readActions() {
    for (auto& a : actions) {
        const auto* s = input.state(a.name);
        const bool now = s && std::abs(s->value.x) > .5f;
        a.pressed |= now && !a.held; a.released |= !now && a.held; a.held = now; a.value = s ? s->value.x : 0;
    }
}
void control(flow::Control c, float v) { input.setControl(c, v); input.update(0); readActions(); }
bool caught() { // the first move of a caught mouse still tells the way from its old place: skip it
    static bool before = false;
    EmscriptenPointerlockChangeEvent s; const bool now = emscripten_get_pointerlock_status(&s) == EMSCRIPTEN_RESULT_SUCCESS && s.isActive, first = now && !before;
    before = now; return now && !first;
}
void event(const platform::Event& e) {
    using platform::EventType;
    static struct { int64_t id; float x, y; } finger{-1, 0, 0}, second{-1, 0, 0};
    const auto drag = [&](float dx, float dy) { dragX += dx; dragY += dy; };
    switch (e.type) {
    case EventType::KeyDown: if (!e.repeat) control({flow::Device::Keyboard, int(e.key)}, 1); break;
    case EventType::KeyUp: control({flow::Device::Keyboard, int(e.key)}, 0); break;
    case EventType::MouseDown: pointerX = e.x; pointerY = e.y; turning = e.button; control({flow::Device::MouseButton, e.button}, 1); break;
    case EventType::MouseUp: turning = -1; control({flow::Device::MouseButton, e.button}, 0); break;
    case EventType::MouseMove:
        if (view.first && caught()) { if (!paused) drag(e.deltaX, e.deltaY); } else if (turning >= 0) drag(e.x - pointerX, e.y - pointerY); // no catch allowed: dragging turns the head
        pointerX = e.x; pointerY = e.y; break;
    case EventType::MouseWheel: zoom += e.wheelY; break;
    case EventType::TouchBegin:
        if (finger.id < 0) { finger = {e.touchId, e.x, e.y}; pointerX = e.x; pointerY = e.y; control({flow::Device::MouseButton, 0}, 1); }
        else if (second.id < 0) second = {e.touchId, e.x, e.y};
        break;
    case EventType::TouchMove: {
        const float apart = second.id >= 0 ? std::hypot(finger.x - second.x, finger.y - second.y) : 0;
        if (e.touchId == finger.id) { if (second.id < 0) drag(e.x - finger.x, e.y - finger.y); finger.x = pointerX = e.x; finger.y = pointerY = e.y; }
        else if (e.touchId == second.id) { second.x = e.x; second.y = e.y; }
        if (apart > 1) zoom += (std::hypot(finger.x - second.x, finger.y - second.y) - apart) * .02f;
        break;
    }
    case EventType::TouchEnd: case EventType::TouchCancel:
        if (e.touchId == second.id) second.id = -1;
        else if (e.touchId == finger.id) { finger = second; second.id = -1; control({flow::Device::MouseButton, 0}, 0); }
        break;
    case EventType::FocusLost: input.cancelAll(); turning = -1; readActions(); break;
    default: break;
    }
}
flow::Control controlOf(const std::string& name) { // KeyA, Space, Mouse0, Touch3 (a button of the page)
    using platform::Key;
    if (name.starts_with("Mouse")) return {flow::Device::MouseButton, std::atoi(name.c_str() + 5)};
    if (name.starts_with("Touch")) return {flow::Device::Touch, kButton + std::atoi(name.c_str() + 5)};
    if (name.size() == 4 && name.starts_with("Key")) return {flow::Device::Keyboard, int(Key::A) + name[3] - 'A'};
    if (name.size() == 6 && name.starts_with("Digit")) return {flow::Device::Keyboard, int(Key::Num0) + name[5] - '0'};
    static const std::map<std::string, Key> keys{{"Space", Key::Space}, {"Enter", Key::Enter}, {"Escape", Key::Escape}, {"Tab", Key::Tab}, {"Backspace", Key::Backspace},
        {"ArrowLeft", Key::Left}, {"ArrowRight", Key::Right}, {"ArrowUp", Key::Up}, {"ArrowDown", Key::Down}, {"ShiftLeft", Key::LeftShift}, {"ShiftRight", Key::RightShift},
        {"ControlLeft", Key::LeftCtrl}, {"ControlRight", Key::RightCtrl}, {"AltLeft", Key::LeftAlt}, {"AltRight", Key::RightAlt}};
    const auto k = keys.find(name);
    return {flow::Device::Keyboard, int(k == keys.end() ? Key::Unknown : k->second)};
}
void bind(const Json& all) {
    input = {}; actions.clear();
    flow::InputContext keys{"Artifact.Game"};
    (void)input.defineAction({"Artifact.X", flow::ValueType::Axis1D}); (void)input.defineAction({"Artifact.Y", flow::ValueType::Axis1D});
    const auto axis = [&](const char* action, std::initializer_list<const char*> plus, std::initializer_list<const char*> minus, int stick) {
        for (auto* k : plus) keys.bind(action, controlOf(k));
        for (auto* k : minus) keys.bind(action, controlOf(k), {flow::Modifier::negate()});
        keys.bind(action, {flow::Device::Touch, stick});
    };
    axis("Artifact.X", {"KeyD", "ArrowRight"}, {"KeyA", "ArrowLeft"}, kStickX); axis("Artifact.Y", {"KeyW", "ArrowUp"}, {"KeyS", "ArrowDown"}, kStickY);
    for (const auto& [name, bound] : all.members()) {
        if (!input.defineAction({name, flow::ValueType::Axis1D})) continue;
        for (const auto& k : bound.items()) keys.bind(name, controlOf(k.str()));
        actions.push_back({name});
    }
    demo::require(input.registerContext(keys) && input.activateContext(keys.name), "Input");
}

// ---- scene
float4 light4(uint32_t c) { const auto f = [&](int s) { return std::pow(float(c >> s & 255) / 255, 2.2f); }; return {f(16), f(8), f(0), 1}; }
float3 screen(uint32_t c) { return {float(c >> 16 & 255) / 255, float(c >> 8 & 255) / 255, float(c & 255) / 255}; }
void setSky(const Json& s) {
    auto& l = stage.renderer.lighting;
    stage.setSun(number(s, "sun", 40));
    if (s.has("side")) { const float a = number(s, "side", 0) * kDegree, up = l.sunDir.y, flat = std::sqrt(std::max(0.f, 1 - up * up)); l.sunDir = {std::sin(a) * flat, up, std::cos(a) * flat}; }
    if (s.getBool("night")) {
        l.sunColor = {.55f, .68f, 1.f}; l.sunIntensity = .8f; l.skyColor = {.22f, .28f, .44f}; l.groundColor = {.12f, .14f, .19f};
        l.fogColor = {.07f, .10f, .17f}; l.zenithColor = {.015f, .025f, .06f}; l.sunGlow = .15f; l.fogDensity = .004f;
    }
    if (s.has("horizon")) l.fogColor = screen(colour(s["horizon"], 0));
    if (s.has("top")) l.zenithColor = screen(colour(s["top"], 0));
    if (s.has("sunColor")) l.sunColor = screen(colour(s["sunColor"], 0));
    if (s.has("horizon") || s.has("top")) l.skyColor = (l.fogColor + l.zenithColor) * .5f + float3{.08f, .08f, .08f};
    l.sunIntensity = number(s, "power", l.sunIntensity);
    l.skyColor = l.skyColor * number(s, "ambient", 1);
    if (s.has("fog")) l.fogDensity = number(s, "fog", 0) * .03f;
}
void setGround(const Json& g) {
    ground = {}; meadow.reset();
    ground.kind = g.getStr("type", "grass"); ground.wind = number(g, "wind", .3f);
    if (ground.kind == "none") return;
    const float size = std::clamp(number(g, "size", 40), 8.f, 120.f);
    const bool grass = ground.kind == "grass" && !spare;
    ground.stone = ground.kind == "stone";
    meadow = std::make_unique<demo::Meadow>();
    meadow->hills = number(g, "hills", 1);
    meadow->plain = ground.kind != "grass";
    if (ground.stone) meadow->sink = .14f;
    const std::string preset = g.getStr("preset", "lawn");
    meadow->init(*device, size, grass && terraweave::grassMeadowPreset(preset) ? preset : grass ? "lawn" : "", grass ? .15f : 1.f, int(number(g, "tall", 0) * 100));
    static const std::map<std::string, uint32_t> colours{{"sand", 0xd9bf8c}, {"snow", 0xf0f4fa}, {"dirt", 0x7d6a4c}, {"floor", 0x8f949c}, {"stone", 0x7a7466}};
    const auto known = colours.find(ground.kind);
    if (known != colours.end() || g.has("color")) {
        const auto c = light4(colour(g["color"], known == colours.end() ? 0x6f8f45 : known->second));
        if (grass) ground.blades = {c.x / .16f, c.y / .25f, c.z / .06f, 1};
        ground.soil = grass ? float4{c.x / .22f, c.y / .3f, c.z / .11f, 1} : c;
    }
}
const Shown* plant(const Plant& p) {
    // A few grown shapes are drawn many times: growing one takes a while.
    std::tuple key{p.rock, p.kind, p.seed % (p.rock ? light ? 2 : 6 : light ? 1 : 2)};
    auto found = plants.find(key);
    if (found != plants.end()) return &found->second;
    if (!p.rock && std::get<2>(key)) { // a second shape of a kind waits for the first screen or a pause: the player waits for one only
        const auto one = plants.find({false, p.kind, 0});
        if (one == plants.end()) std::get<2>(key) = 0;
        else if (grew || !paused || !stage.settled) return &one->second;
    }
    if (grew) { ++waiting; return nullptr; }
    grew = !p.rock;
    Shown s;
    const uint64_t seed = terraweave::detail::mix64(uint64_t(std::get<2>(key)) * 1000003 + 17);
    if (p.rock) {
        terraweave::RockProfile r; r.shape = terraweave::RockShape(std::clamp(p.kind, 0, 3)); r.widthCm = 110; r.heightCm = 90; r.depthCm = 105;
        s.model = terraweave::makeRockModel(r, seed); s.height = .8f;
    } else {
        const auto& all = terraweave::arborSpecies(); const auto kind = size_t(std::clamp(p.kind, 0, int(all.size()) - 1)); const auto& f = all[kind].form;
        terraweave::TreeProfile t; t.speciesId = t.grownForm = uint32_t(kind + 1); t.minHeightCm = t.maxHeightCm = f.heightCm; t.crownRadiusCm = f.crownRadiusCm; t.trunkRadiusCm = f.trunkRadiusCm;
        terraweave::GrownTreeModelSettings quality; quality.sprigPixels = 128; quality.smallBark = true; if (light) quality.finest = terraweave::TreeLOD::Medium;
        s.model = terraweave::makeGrownTreeModel(t, seed, quality); s.height = float(f.heightCm) * .01f;
        s.materials = s.model->materials;
        static const std::map<std::string_view, float4> leaves{{"oak", {.24f, .46f, .085f, 1}}, {"birch", {.36f, .61f, .11f, 1}}, {"shrub", {.28f, .50f, .10f, 1}}, {"spruce", {.11f, .27f, .10f, 1}},
            {"pine", {.18f, .36f, .13f, 1}}, {"acacia", {.32f, .50f, .125f, 1}}};
        const auto c = leaves.find(all[kind].leaf);
        s.materials[1].baseColor = c == leaves.end() ? float4{.28f, .50f, .10f, 1} : c->second;
        s.materials[1].shaderGraph = terraweave::canopyWindGraph();
    }
    demo::require(render::uploadModel(*device, *s.model), "Plant upload failed");
    return &(plants[key] = std::move(s));
}

// ---- drawing: reads components, writes nothing
mat4 placed(Entity e, const Pose& p, float t, float scale) {
    const float3 at = p.jumped ? p.at : p.was + (p.at - p.was) * t;
    mat4 m = mat4::translate(at) * mat4::rotate(p.jumped ? p.turn : render::nlerp(p.before, p.turn, t));
    if (const auto* s = arena.world.tryGetConst<Spin>(e)) {
        const float time = float(stage.time);
        m = m * mat4::translate({0, s->bob * std::sin(time * 3 + s->phase), 0}) * mat4::rotate(euler(std::fmod(s->rate.x * time, 360.f), std::fmod(s->rate.y * time, 360.f), std::fmod(s->rate.z * time, 360.f)));
    }
    return m * mat4::scale({scale, scale, scale});
}
void draw(float t) {
    if (meadow) meadow->draw(stage, ground.soil, ground.kind == "grass" ? ground.blades : float4{}, stage.wind(ground.wind, .12f));
    static demo::Shapes list; list.pieces.clear();
    arena.world.each<Look, Pose>([&](Entity e, Look& look, Pose& pose) {
        if (!look.visible || arena.world.has<Gone>(e)) return;
        const mat4 at = placed(e, pose, t, look.scale);
        const auto* walker = arena.world.tryGetConst<Walker>(e);
        const float stride = walker ? walker->stride : 0;
        const size_t first = list.pieces.size();
        if (look.robot) { const demo::Shapes::Place here(list, at); list.robot({}, 0, look.paint, stride); }
        for (const auto& p : look.parts) {
            const mat4 move = p.swing != 0 ? mat4::translate(p.hinge) * mat4::rotateX(stride != 0 || p.phase != 0 ? p.swing * std::sin(stride + p.phase) * (stride != 0) : 0) * mat4::translate(p.hinge * -1.f) : mat4{};
            list.pieces.push_back({p.solid, at * move * p.local, p.size, p.detail, p.paint});
        }
        if (look.flash != 0) for (size_t i = first; i < list.pieces.size(); ++i) list.pieces[i].paint.glow = std::min(4.f, list.pieces[i].paint.glow + look.flash);
    });
    shapes.draw(stage.renderer, list, ground.stone);
    uint64_t n = 0; waiting = 0; grew = std::exchange(fresh, false); // the first frame only orders its shaders: they are built while plants grow
    arena.world.each<Plant, Pose>([&](Entity e, Plant& p, Pose& pose) {
        if (!p.visible || arena.world.has<Gone>(e) || (spare && !p.rock && n > 14)) return;
        const auto* grown = plant(p); if (!grown) return;
        const auto& s = *grown;
        render::ModelDraw d; d.model = s.model.get(); d.persistentId = ++n + (uint64_t(e.gen) << 32);
        const float k = p.scale * (p.height > 0 ? p.height / s.height : p.rock ? 1.6f / s.height : 1);
        d.world = placed(e, pose, t, k) * mat4::translate({0, p.rock ? .28f : 0, 0});
        if (p.rock) d.tint = {.42f, .41f, .38f, 1};
        else { d.materials = &s.materials; d.useVertexParameters = true; d.vertexParameters = stage.wind(ground.wind, .5f); d.maxVertexOffsetMetres = 1; }
        stage.renderer.drawModel(d);
    });
    arena.world.each<Lamp, Pose>([&](Entity e, Lamp& l, Pose& pose) {
        if (arena.world.has<Gone>(e) || l.intensity <= 0) return;
        render::PointLight p; p.pos = placed(e, pose, t, 1).transformPoint(l.offset); p.radius = l.radius; p.color = l.colour; p.intensity = l.intensity; p.key = Game::id(e); p.groundY = 0;
        stage.renderer.lights.add(p);
    });
    static std::vector<fx::FxPointLight> glows; glows.clear(); effects.collectLights(glows, 12);
    for (const auto& g : glows) stage.renderer.lights.add(g.pos, g.radius, g.color, g.intensity);
}
// What the page reads about the view and the pointer. Before the ticks too: a click acts where it was made.
void aim() {
    const auto& c = stage.camera;
    const float w = float(std::max(1, platform::framebufferWidth())), h = float(std::max(1, platform::framebufferHeight()));
    const mat4 m = c.view(), p = c.proj(w / h, false); const float3 eye = c.eye();
    const float ww = std::max(1.f, float(platform::windowWidth())), wh = std::max(1.f, float(platform::windowHeight()));
    const float vx = (2 * pointerX / ww - 1) / p.at(0, 0), vy = (1 - 2 * pointerY / wh) / p.at(1, 1);
    float3 d; for (int i = 0; i < 3; ++i) (&d.x)[i] = m.at(0, i) * vx + m.at(1, i) * vy - m.at(2, i);
    d = render::normalize(d);
    const auto* x = input.state("Artifact.X"); const auto* y = input.state("Artifact.Y");
    const float right = std::clamp(x ? x->value.x : 0, -1.f, 1.f), ahead = std::clamp(y ? y->value.x : 0, -1.f, 1.f);
    float3 f{-m.at(2, 0), 0, -m.at(2, 2)}; if (norm(f) < .05f) f = {m.at(1, 0), 0, m.at(1, 2)}; f = render::normalize(f);
    const float n = std::max(1.f, std::hypot(right, ahead));
    frameInfo = {(m.at(0, 0) * right + f.x * ahead) / n, (m.at(0, 2) * right + f.z * ahead) / n, right, ahead, eye.x, eye.y, eye.z, d.x, d.y, d.z, view.yaw / kDegree, view.pitch / kDegree, float(stage.time), f.x, f.z, float(stage.economy)};
}
void look(double dt, float t) {
    float3 at = view.at;
    if (const Entity e = arena.find(view.target); e.valid()) {
        const auto& p = arena.world.get<Pose>(e);
        at = p.jumped ? p.at : p.was + (p.at - p.was) * t;
        if (view.behind) { const float3 f = p.turn.rotate({0, 0, 1}); const float want = std::atan2(f.x, f.z) + demo::kPi + view.behindTurn;
            view.yaw += std::remainder(want - view.yaw, 2 * demo::kPi) * std::min(1.f, float(dt) * 5); }
    }
    const float turn = view.first ? .0025f : .006f;
    if (view.turn) {
        if (view.behind) view.behindTurn -= dragX * turn; else view.yaw -= dragX * turn;
        view.pitch = std::clamp(view.pitch + dragY * turn, view.first ? -1.4f : .03f, 1.45f);
        if (!view.first) view.distance = std::clamp(view.distance * std::exp(-zoom * .11f), view.nearest, view.farthest);
    }
    dragX = dragY = zoom = 0;
    at.y += view.height;
    if (view.fresh || view.first || view.lag <= 0) view.centre = at; else view.centre = view.centre + (at - view.centre) * (1 - std::exp(-float(dt) / view.lag));
    view.fresh = false;
    auto& c = stage.camera;
    const float w = float(std::max(1, platform::framebufferWidth())), h = float(std::max(1, platform::framebufferHeight()));
    c.fovY = view.fov; c.yaw = view.yaw; c.pitch = view.pitch; c.lensShift = {}; c.zNear = view.first ? .06f : .1f; c.zFar = 600; c.minDistance = .01f; c.maxDistance = 500;
    c.distance = view.first ? .05f : view.distance * std::clamp(1.15f * h / w, 1.f, 1.6f); // a tall phone screen sees less to the sides
    view.shake = std::max(0.f, view.shake - float(dt) * 1.8f);
    const float s = view.shake * view.shake * .35f, time = float(stage.time);
    c.target = view.centre + float3{std::sin(time * 71) * s, std::sin(time * 83 + 1) * s, std::sin(time * 67 + 2) * s};
    if (view.first) { const mat4 m = c.view(); c.target = view.centre + float3{-m.at(2, 0), -m.at(2, 1), -m.at(2, 2)} * .05f; }
    aim();
    const mat4 m = c.view(); const float3 eye = c.eye();
    audio::ListenerPose ear; const float3 forward = render::normalize(view.centre - eye);
    // The ear stands between the eye and the subject, so a far camera still hears the arena.
    const float3 at3 = view.centre + (eye - view.centre) * .3f;
    for (int i = 0; i < 3; ++i) { ear.pos[i] = (&at3.x)[i]; ear.forward[i] = view.first ? -m.at(2, i) : (&forward.x)[i]; }
    ear.hearing = 1.5f;
    sound.setListener(ear);
}
float between = 1; // where the picture is between the last two ticks
void prepare(double dt) {
    between = 1;
    if (!paused) {
        aim();
        accumulator = std::min(accumulator + dt, .1);
        while (accumulator >= kTick && !paused) {
            accumulator -= kTick;
            arena.sweep();
            EM_ASM({ Module.tick(); });
            for (auto& a : actions) a.pressed = a.released = false;
            arena.step();
            EM_ASM({ Module.after($0, $1); }, arena.events.data(), int(arena.events.size()));
        }
        if (!paused) between = float(accumulator / kTick);
    }
    look(dt, between);
    EM_ASM({ Module.frame($0); }, dt);
}
void frame(gfx::Device&, double dt) {
    draw(between);
    effects.setView(stage.camera, stage.renderer.viewProj(), platform::framebufferWidth(), platform::framebufferHeight());
    effects.update(paused ? 0 : float(dt));
    sound.update(dt);
}
void init(gfx::Device& dev) {
    device = &dev; light = platform::isTouchDevice(); stage.settled = false;
    if (light) stage.economy = 2;
    shapes.init(dev, 22);
    demo::require(effects.init(&dev), "Particles unavailable");
    effects.setQuality(platform::isTouchDevice() ? fx::FxQuality::Medium : fx::FxQuality::High);
    effects.setGroundHeight([](float, float) { return 0.f; });
    stage.effects = [] { effects.render({stage.renderer.lighting.fogColor, stage.renderer.lighting.fogDensity}); };
    sound.init({});
    arena.begin(20);
    EM_ASM({ Module.engineReady(); });
}
} // namespace

#define API extern "C" EMSCRIPTEN_KEEPALIVE
API void aiv_begin(const char* text) { // a new game: everything of the last one goes away
    const Json j = Json::parse(text);
    arena.begin(number(j, "gravity", 20));
    effects.clear(); view = {}; accumulator = 0; paused = false; sound.stopAll();
    const std::string signature = j["ground"].dump(-1);
    static std::string last;
    if (!begun || signature != last) { setGround(j["ground"]); last = signature; }
    begun = true;
    if (ground.kind != "none") arena.floor(0);
    setSky(j["sky"]);
    const float reach = number(j, "shadows", 26);
    stage.renderer.setShadowBounds({-reach, -1, -reach}, {reach, reach * .7f, reach});
    bind(j["actions"]);
}
API void aiv_sky(const char* text) { setSky(Json::parse(text)); }
API uint32_t aiv_spawn(const char* text) { return arena.spawn(Json::parse(text)); }
API void aiv_remove(uint32_t id) { arena.remove(id); }
API void aiv_set(uint32_t id, int what, float x, float y, float z, float w) { arena.set(id, Set(what), {x, y, z}, w); }
API const char* aiv_plants() { // the species by their number
    static std::string all;
    if (all.empty()) for (const auto& s : terraweave::arborSpecies()) all += (all.empty() ? "" : ",") + std::string(s.name);
    return all.c_str();
}
API void aiv_spare() { spare = light = true; stage.economy = 3; }
API int aiv_waiting() { return waiting; }
API void aiv_ready() { stage.settled = true; }
API void aiv_software() { stage.economy = 3; stage.cheapen(); } // no graphics chip: do not start with a picture that is given up at once
API float* aiv_state() { return arena.state.data(); }
API float* aiv_frame() { return frameInfo.data(); }
API float* aiv_ray(float x, float y, float z, float dx, float dy, float dz, uint32_t ignore) { rayResult = arena.ray({x, y, z}, {dx, dy, dz}, ignore); return rayResult.data(); }
API int aiv_action(int i) { if (i < 0 || i >= int(actions.size())) return 0; const auto& a = actions[size_t(i)]; return a.held | a.pressed << 1 | a.released << 2; }
API void aiv_touch(int code, float value) { control({flow::Device::Touch, code}, value); } // a stick or a button that the page draws
API void aiv_pause(int on) { paused = on; accumulator = 0; if (on) { input.cancelAll(); readActions(); } for (auto& a : actions) a.pressed = a.released = false; }
API void aiv_view(uint32_t target, float x, float y, float z, float distance, float yaw, float pitch, float height, float lag, float fov, float nearest, float farthest, int flags) {
    const bool behind = flags & 2, first = flags & 4;
    if (first != view.first || (target && view.target != target)) view.fresh = true;
    view.target = target; view.at = {x, y, z}; view.height = height; view.lag = lag; view.fov = fov * kDegree; view.nearest = nearest; view.farthest = farthest;
    if (distance >= 0) view.distance = distance;
    if (yaw > -1e5f) view.yaw = yaw * kDegree;
    if (pitch > -1e5f) view.pitch = pitch * kDegree;
    view.turn = flags & 1; view.behind = behind; view.first = first; view.behindTurn = 0; if (flags & 8) view.fresh = true;
}
API void aiv_shake(float amount) { view.shake = std::min(1.5f, view.shake + amount); }
API int aiv_effect(const char* name, const char* text) {
    fx::EffectDef def; std::vector<std::string> errors;
    if (!fx::parseEffect(Json::parse(text), name, def, errors)) { for (const auto& e : errors) std::fprintf(stderr, "effect %s: %s\n", name, e.c_str()); return -1; }
    return effects.define(name, def);
}
API uint32_t aiv_play_effect(int effect, float x, float y, float z, float scale, uint32_t rgb) {
    return effects.play(effect, {x, y, z}, {0, 1, 0}, scale, {float(rgb >> 16 & 255) / 255, float(rgb >> 8 & 255) / 255, float(rgb & 255) / 255, 1}).id;
}
API void aiv_move_effect(uint32_t id, float x, float y, float z) { effects.move({id}, {x, y, z}); }
API void aiv_stop_effect(uint32_t id) { effects.stop({id}); }
API int aiv_sounds(const char* text) {
    std::string error;
    const bool ok = sound.loadBank(Json::parse(text), [](const std::string&, std::string&) { return false; }, &error);
    if (!ok) std::fprintf(stderr, "sounds: %s\n", error.c_str());
    for (const auto& w : sound.warnings()) std::fprintf(stderr, "sounds: %s\n", w.c_str());
    return ok;
}
API uint32_t aiv_sound(const char* name, float volume, float pitch, int placed, float x, float y, float z, int loop) {
    audio::PlayParams p; p.volume = volume; p.pitch = pitch; p.positional = placed; p.x = x; p.y = y; p.z = z; p.loop = loop;
    return uint32_t(sound.play(name, p));
}
API void aiv_sound_set(uint32_t id, float volume, float pitch) { audio::VoiceParams p; p.volume = volume; p.pitch = pitch; sound.setVoice(id, p); }
API void aiv_sound_stop(uint32_t id) { sound.stop(id, .1f); }
API void aiv_music(const char* name, float volume) { if (*name) { sound.setMusicGain(volume); sound.playMusic(name); } else sound.stopMusic(); }
API void aiv_mute(int on) { sound.setMuted(on); }

int aiverseMain(int argc, char** argv) {
    stage.ownView = true; stage.prepare = prepare;
    return demo::run(stage, "AIVERSE", {init, frame, {}, event}, argc, argv);
}
