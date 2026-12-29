// Nemi XR room (roadmap xr-ar X11): one small room played with the shared XR pieces — InputFlow XR bindings,
// XR rig, grab and throw, teleport, an in-world UI panel (X6b). In a browser with WebXR (built with NEMI_WEB_XR)
// "Enter VR" / "Enter AR" start a session and each eye is presented into the XR layer; without a headset the page
// plays scripted controllers (pick up a cube, lift it, press a panel button, aim a teleport) and shows the head's view.
#include "demos/shared/fledge/generated/nemi_demos_fdg.h"
#include "engine/gfx/gl/GlExternalBlit.h"
#include "engine/platform/InputFlow.h"
#include "engine/platform/Platform.h"
#include "engine/xr/WebXrHost.h"
#include "engine/render/ProceduralMesh.h"
#include "engine/render/Renderer3D.h"
#include "engine/xr/XrGrab.h"
#include "engine/xr/XrRig.h"
#include "engine/xr/XrTeleport.h"
#include "engine/xr/XrPanelView.h"
#include "engine/xr/ArCameraBackground.h"
#include "engine/xr/ArNativeMapping.h"
#include "engine/xr/XrWorldUi.h"

#include <RmlUi/Core.h>

#include <algorithm>
#include <array>
#include <fstream>
#include <iterator>
#include <string>
#include <cmath>
#include <memory>
#include <vector>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

using namespace nemi;
namespace ei = lib::gameplay::inputflow;
namespace wx = platform::webxr;

namespace {
constexpr int kEyeW = 640, kEyeH = 720;
gfx::Device* device = nullptr;
render::Renderer3D renderer;
std::unique_ptr<render::Model> floorModel, tableModel, cubeModel, handModel, arcModel, markerModel;
std::array<gfx::TextureHandle, 2> eyeColor{}, eyeDepth{};
int eyeW = kEyeW, eyeH = kEyeH;

World world;
Entity rig = kNullEntity;
std::vector<Entity> cubes;
ei::InputFlow input;
std::unique_ptr<ei::XrInput> xrInput;
std::unique_ptr<xr::XrRigDriver> rigDriver;
std::unique_ptr<xr::XrGrabDriver> grabDriver;
std::unique_ptr<xr::XrTeleportDriver> teleportDriver;
xr::ArBackend arBackend;
double clock = 0;
int scriptFrame = 0;

// In-world panel: the game's UiLayer drawn on a quad, driven by controller rays (X6, X6b).
ui::UiLayer uiLayer;
Entity panel = kNullEntity;
xr::XrPanelView panelView;
// A second live panel right of the table (X6c): its own UiLayer (own RmlUi context), view and document.
ui::UiLayer infoLayer;
Entity infoPanel = kNullEntity;
xr::XrPanelView infoView;
int pings = 0, shownHeld = -1;
Rml::Element* pingsText = nullptr;
Rml::Element* heldText = nullptr;
// AR preview (?ar-preview): a synthetic phone camera picture behind the room, drawn by the same ArCameraBackground
// a phone build uses with ARCore/ARKit images (warm upper half, cool lower half, a white stripe in the middle).
xr::ArCameraBackground cameraBackground;
bool arPreview = false;
xr::ArCameraImage syntheticCameraImage() {
    xr::ArCameraImage img;
    const int w = 320, h = 240;
    const fl_arr_u8 y = nemi_demos_xr_brightness(w, h), tones = nemi_demos_xr_tones(w, h);
    xr::arPackYuv420(img, w, h, y.ptr, w, tones.ptr, tones.ptr + 1, w, 2);
    return img;
}
// Depth occlusion preview (?ar-preview&ar-occlusion, X8f): the left half of the view is a "real" surface 0.3 m from
// the camera (nearer than the table and the cubes), the right half unknown. The room's left half is then hidden
// behind the camera picture; the right half stays as it is.
xr::ArDepthImage syntheticDepthImage() {
    xr::ArDepthImage d;
    d.width = 64; d.height = 48;
    const fl_arr_f32 metres = nemi_demos_xr_distances(d.width, d.height);
    d.metres.assign(metres.ptr, metres.ptr + metres.len);
    return d;
}
xr::XrWorldUiDriver worldUi;
std::array<xr::XrLaser, 2> lasers{};
int clicks = 0;
Rml::Element* clicksText = nullptr;
std::vector<render::float3> cubeHome;
struct PingListener final : Rml::EventListener {
    void ProcessEvent(Rml::Event&) override {
        ++pings;
        if (pingsText) pingsText->SetInnerRML("Pings: " + std::to_string(pings));
    }
} pingListener;

struct ResetListener final : Rml::EventListener {
    void ProcessEvent(Rml::Event&) override {
        ++clicks;
        world.each<xr::XrGrabbable>([](Entity e, xr::XrGrabbable&) {
            if (world.has<xr::XrHeld>(e)) return;  // a cube in a hand stays there
            for (std::size_t i = 0; i < cubes.size(); ++i)
                if (cubes[i] == e) world.get<Transform>(e).pos = {xr::xrReal(cubeHome[i].x), xr::xrReal(cubeHome[i].y), xr::xrReal(cubeHome[i].z)};
        });
        if (clicksText) clicksText->SetInnerRML("Presses: " + std::to_string(clicks));
    }
} resetListener;

render::float3 f3(const Vec3& v) { return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; }
render::float3 f3(const ei::XrVec3& v) { return {v.x, v.y, v.z}; }
ei::XrVec3 xv(const Vec3& v) { return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; }

std::unique_ptr<render::Model> boxModel(const char* name, render::ProceduralMaterial mat, render::float3 half) {
    auto m = std::make_unique<render::Model>();
    m->path = name;
    render::Node root; root.name = name; m->nodes.push_back(root);
    const int id = render::addProceduralMaterial(*m, mat);
    render::ProceduralMeshWriter w(*m, 0, name);
    w.setMaterial(id);
    w.box({0, 0, 0}, half);
    w.finish();
    m->finalize();
    return m;
}

void buildScene() {
    rig = world.create();
    world.add<Transform>(rig);
    world.add<xr::XrRig>(rig);
    world.add<xr::XrTeleporter>(rig);
    const float xs[3] = {-0.25f, 0.0f, 0.25f};
    for (float x : xs) {
        const Entity c = world.create();
        world.add<Transform>(c).pos = {xr::xrReal(x), xr::xrReal(0.86f), xr::xrReal(-0.9f)};
        world.add<xr::XrGrabbable>(c);
        cubes.push_back(c);
        cubeHome.push_back({x, 0.86f, -0.9f});
    }
    // A 0.5 × 0.4 m panel left of the table, turned 1/8 turn towards the player and tilted up a little.
    panel = world.create();
    auto& pt = world.add<Transform>(panel);
    pt.pos = {xr::xrReal(-0.62f), xr::xrReal(1.25f), xr::xrReal(-0.95f)};
    pt.yaw = Real::fromRatio(1, 8);
    auto& spec = world.add<xr::XrWorldPanel>(panel);
    spec.width = xr::xrReal(0.5f); spec.height = xr::xrReal(0.4f);
    spec.pitch = Real::fromRatio(1, 48);
    spec.pixelWidth = 500; spec.pixelHeight = 400; spec.density = Real::fromInt(1);
    spec.document = "ui/xr-menu.rml";
    // The second panel mirrors it on the right of the table (copy first: adding components may move the storage).
    const xr::XrWorldPanel specCopy = spec;
    infoPanel = world.create();
    auto& it = world.add<Transform>(infoPanel);
    it.pos = {xr::xrReal(0.62f), xr::xrReal(1.25f), xr::xrReal(-0.95f)};
    it.yaw = Real::fromRatio(-1, 8);
    auto& info = world.add<xr::XrWorldPanel>(infoPanel);
    info = specCopy;
    info.document = "ui/xr-info.rml";
}

// Ray against the floor (y = 0, inside the room) and the table top, for the teleport arc.
std::optional<xr::XrArcHit> roomRay(const ei::XrVec3& a, const ei::XrVec3& b) {
    const DemosXrHit hit = nemi_demos_xr_ray(a.x, a.y, a.z, b.x, b.y, b.z);
    if (!hit.kind) return std::nullopt;
    return xr::XrArcHit{{hit.x, hit.y, hit.z}, {0, 1, 0}, hit.kind == 2};  // nobody can stand on the table
}

// Desktop / capture: a scripted right controller reaches for the middle cube, grabs it, lifts it, then aims a
// teleport and releases. Returns the frame for XrInput.
ei::XrFrame scriptedFrame() {
    ei::XrFrame f;
    f.time = clock;
    f.head = {{0, 1.6f, 0}, {-0.17f, 0, 0, 0.985f}, true};  // looking slightly down at the table
    const auto button = [](Entity on) {  // u 0.5, v 0.36 of the face
        const auto pf = xr::panelFrame(on, world.get<Transform>(on), world.get<xr::XrWorldPanel>(on));
        const float up = (0.5f - 0.36f) * 2 * pf.halfHeight;
        return ei::XrVec3{pf.centre.x + pf.up.x * up, pf.centre.y + pf.up.y * up, pf.centre.z + pf.up.z * up};
    };
    const auto info = button(infoPanel), menu = button(panel);
    const vec4* row = nemi_demos_xr_hands(float(scriptFrame), info.x, info.y, info.z, menu.x, menu.y, menu.z).ptr;
    auto& right = f.controllers[1];
    right.active = true;
    right.grip = right.aim = {{row[0].x, row[0].y, row[0].z}, {0, 0, 0, 1}, true};
    right.aim.orientation = {row[1].x, row[1].y, row[1].z, row[1].w};
    right.button(ei::XrButton::Grip) = right.axis(ei::XrAxis::Grip) = row[0].w;
    right.axis(ei::XrAxis::ThumbstickY) = row[4].x;  // aim teleport
    auto& left = f.controllers[0];
    left.active = true;
    left.grip = left.aim = {{row[2].x, row[2].y, row[2].z}, {row[3].x, row[3].y, row[3].z, row[3].w}, true};
    left.button(ei::XrButton::Trigger) = left.axis(ei::XrAxis::Trigger) = row[2].w;
    return f;
}

void ensureTargets(gfx::Device& dev, int w, int h) {
    if (eyeColor[0].valid() && w == eyeW && h == eyeH) return;
    for (int i = 0; i < 2; ++i) {
        if (eyeColor[i].valid()) dev.destroyTexture(eyeColor[i]);
        if (eyeDepth[i].valid()) dev.destroyTexture(eyeDepth[i]);
        gfx::TextureDesc c; c.width = w; c.height = h; c.format = gfx::PixelFormat::RGBA8; c.renderTarget = true;
        eyeColor[i] = dev.createTexture(c);
        gfx::TextureDesc d = c; d.format = gfx::PixelFormat::Depth; d.filter = gfx::Filter::Nearest;
        eyeDepth[i] = dev.createTexture(d);
    }
    eyeW = w; eyeH = h;
}

// eye < 0 draws straight to the canvas (desktop preview).
void drawWorld(const render::Camera& cam, int eye) {
    const int w = eye < 0 ? platform::framebufferWidth() : eyeW, h = eye < 0 ? platform::framebufferHeight() : eyeH;
    renderer.beginScene(cam, w, h);
    auto draw = [&](const render::Model& m, render::float3 pos, render::quat q = {}) {
        render::ModelDraw cmd;
        cmd.model = &m;
        cmd.world = render::mat4::trs(pos, q, {1, 1, 1});
        renderer.drawModel(cmd);
    };
    if (arPreview && eye < 0) cameraBackground.draw(renderer);
    if (!(wx::active() && wx::mode() == wx::Mode::Ar) && !arPreview) draw(*floorModel, {0, -0.05f, 0});
    draw(*tableModel, {0, 0.4f, -0.9f});
    for (Entity c : cubes) draw(*cubeModel, f3(world.get<Transform>(c).pos));
    const auto& rt = world.get<Transform>(rig);
    const float yaw = float(rt.yaw.toDouble());
    for (auto node : {xr::XrNode::LeftGrip, xr::XrNode::RightGrip}) {
        const auto p = rigDriver->worldPose(node, xv(rt.pos), yaw);
        if (p.valid) draw(*handModel, f3(p.position), {p.orientation.x, p.orientation.y, p.orientation.z, p.orientation.w});
    }
    {
        const auto& pt = world.get<Transform>(panel);
        const auto frame = xr::panelFrame(panel, pt, world.get<xr::XrWorldPanel>(panel));
        panelView.draw(renderer, &frame, lasers);
        const auto infoFrame = xr::panelFrame(infoPanel, world.get<Transform>(infoPanel), world.get<xr::XrWorldPanel>(infoPanel));
        infoView.draw(renderer, &infoFrame);   // lasers are drawn once, above
    }
    if (teleportDriver->phase() == xr::XrTeleportPhase::Aiming) {
        const auto& arc = teleportDriver->arc();
        for (const auto& point : arc.points) draw(*arcModel, f3(point));
        if (arc.valid()) draw(*markerModel, f3(arc.target));
    }
    gfx::PassDesc pass;
    if (eye >= 0) {
        pass.colorTarget = eyeColor[std::size_t(eye)];
        pass.depthTarget = eyeDepth[std::size_t(eye)];
    }
    const bool ar = wx::active() && wx::mode() == wx::Mode::Ar;
    pass.clearColor[0] = ar ? 0 : 0.05f; pass.clearColor[1] = ar ? 0 : 0.06f; pass.clearColor[2] = ar ? 0 : 0.08f; pass.clearColor[3] = ar ? 0 : 1;
    renderer.render(pass);
    device->endPass();
}

void simulate(float dt) {
    if (!wx::active()) xrInput->submit(scriptedFrame());
    input.update(dt);
    const auto& rt = world.get<Transform>(rig);
    const float yaw = float(rt.yaw.toDouble());
    auto rigCmd = rigDriver->update(input, *xrInput, world.get<xr::XrRig>(rig), yaw, dt);
    xr::applyXrRigCommands(world, std::span(&rigCmd, 1), Real::fromRatio(1, 72));
    std::array<ei::XrPose, 2> hands{rigDriver->worldPose(xr::XrNode::LeftGrip, xv(rt.pos), yaw),
                                    rigDriver->worldPose(xr::XrNode::RightGrip, xv(rt.pos), yaw)};
    std::array<ei::XrPose, 2> aims{rigDriver->worldPose(xr::XrNode::LeftAim, xv(rt.pos), yaw),
                                   rigDriver->worldPose(xr::XrNode::RightAim, xv(rt.pos), yaw)};
    const auto grabs = grabDriver->update(input, hands, aims, clock);
    for (const auto& t : xr::applyXrGrabCommands(world, grabs)) {
        (void)t;  // no physics in this room: a released cube stays where it was let go
    }
    world.each<xr::XrHeld>([](Entity e, xr::XrHeld& h) { world.get<Transform>(e).pos = h.targetPosition; });
    // Panel: controller rays become pointer events for the UiLayer shown on it; lasers and cursors for drawing.
    const auto panels = xr::collectXrPanels(world);
    const std::array<ei::XrPose, 2> noTips{};
    const auto uiEvents = worldUi.update(input, aims, noTips, panels);
    panelView.deliver(uiEvents);
    infoView.deliver(uiEvents);
    int held = 0;
    world.each<xr::XrHeld>([&](Entity, xr::XrHeld&) { ++held; });
    if (held != shownHeld && heldText) { shownHeld = held; heldText->SetInnerRML("Held cubes: " + std::to_string(held)); }
    for (int h = 0; h < 2; ++h) lasers[std::size_t(h)] = xr::xrLaser(worldUi, ei::XrHand(h), aims[std::size_t(h)], panels);
    const auto head = rigDriver->worldPose(xr::XrNode::Head, xv(rt.pos), yaw);
    const ei::XrVec3 headOffset{head.position.x - float(rt.pos.x.toDouble()), 0, head.position.z - float(rt.pos.z.toDouble())};
    if (auto jump = teleportDriver->update(input, aims[1], headOffset, dt, roomRay)) {
        std::array<xr::XrTeleportCommand, 1> cmds{*jump};
        xr::applyXrTeleportCommands(world, cmds, Real::fromRatio(1, 72));
    }
    clock += dt;
    ++scriptFrame;
}

render::Camera eyeCamera(const ei::XrPose& pose, float l, float r, float d, float u) {
    render::Camera cam;
    cam.setPose(f3(pose.position), {pose.orientation.x, pose.orientation.y, pose.orientation.z, pose.orientation.w});
    cam.setFrustumTangents(l, r, d, u);
    cam.zNear = 0.05f;
    cam.zFar = 100;
    return cam;
}
} // namespace

#ifdef __EMSCRIPTEN__
extern "C" EMSCRIPTEN_KEEPALIVE int xr_room_enter(int ar) { return wx::start(ar ? wx::Mode::Ar : wx::Mode::Vr) ? 1 : 0; }
extern "C" EMSCRIPTEN_KEEPALIVE int xr_room_supported(int ar) { return wx::supported(ar ? wx::Mode::Ar : wx::Mode::Vr) ? 1 : 0; }
extern "C" EMSCRIPTEN_KEEPALIVE int xr_room_frame() { return scriptFrame; }
extern "C" EMSCRIPTEN_KEEPALIVE int xr_room_clicks() { return clicks; }
extern "C" EMSCRIPTEN_KEEPALIVE int xr_room_pings() { return pings; }
// 1: camera picture behind the room; 2: also depth occlusion with the synthetic depth map.
extern "C" EMSCRIPTEN_KEEPALIVE int xr_room_ar_preview(int on) {
    arPreview = on && device && cameraBackground.hasImage();
    if (arPreview && on == 2) {
        cameraBackground.uploadDepth(*device, syntheticDepthImage());
        cameraBackground.setOcclusion(true, 0.05f, 100.0f, device->info().clipDepthZeroToOne);  // eyeCamera's planes
    }
    if (arPreview && on == 2 && !cameraBackground.occluding()) return 0;
    return arPreview ? 1 : 0;
}
extern "C" EMSCRIPTEN_KEEPALIVE int xr_room_held() { int n = 0; world.each<xr::XrHeld>([&](Entity, xr::XrHeld&) { ++n; }); return n; }
#endif

int nemiMain(int, char**) {
    platform::AppConfig cfg;
    cfg.width = 1280; cfg.height = 720; cfg.highDpi = false; cfg.title = "Nemi · XR room";
    platform::AppCallbacks cb;
    cb.init = [](gfx::Device& dev) {
        device = &dev;
        if (!renderer.init(dev)) platform::requestQuit();
        floorModel = boxModel("XrFloor", {"Floor", {0.34f, 0.36f, 0.4f, 1}, 0, 0.8f}, {3, 0.05f, 3});
        tableModel = boxModel("XrTable", {"Table", {0.55f, 0.38f, 0.22f, 1}, 0, 0.5f}, {0.6f, 0.4f, 0.35f});
        cubeModel = boxModel("XrCube", {"Cube", {0.95f, 0.45f, 0.12f, 1}, 0, 0.35f}, {0.05f, 0.05f, 0.05f});
        handModel = boxModel("XrHand", {"Controller", {0.15f, 0.55f, 0.95f, 1}, 0.3f, 0.3f, {0.02f, 0.08f, 0.2f}}, {0.03f, 0.03f, 0.08f});
        arcModel = boxModel("XrArc", {"Arc", {0.3f, 0.9f, 0.5f, 1}, 0, 0.5f, {0.1f, 0.5f, 0.2f}}, {0.012f, 0.012f, 0.012f});
        markerModel = boxModel("XrMarker", {"Marker", {0.3f, 0.9f, 0.5f, 1}, 0, 0.5f, {0.1f, 0.6f, 0.25f}}, {0.22f, 0.006f, 0.22f});
        for (auto* m : {floorModel.get(), tableModel.get(), cubeModel.get(), handModel.get(), arcModel.get(), markerModel.get()}) render::uploadModel(dev, *m);
        std::string err;
        platform::inputflow_config::installAsset(input, platform::inputflow_presets::xrReference(), &err);
        xrInput = std::make_unique<ei::XrInput>(input);
        buildScene();
        rigDriver = std::make_unique<xr::XrRigDriver>(rig);
        grabDriver = std::make_unique<xr::XrGrabDriver>(rig,
            [](xr::XrVec3 p, float radius) {
                for (Entity c : cubes) {
                    const auto q = xv(world.get<Transform>(c).pos);
                    const float dx = p.x - q.x, dy = p.y - q.y, dz = p.z - q.z;
                    if (std::sqrt(dx * dx + dy * dy + dz * dz) <= radius + 0.05f) return c;
                }
                return kNullEntity;
            },
            nullptr,
            [](Entity e) { return ei::XrPose{xv(world.get<Transform>(e).pos), {}, true}; });
        teleportDriver = std::make_unique<xr::XrTeleportDriver>(rig);
        // The panel document is embedded; the font comes from the engine assets packed with the demo.
        uiLayer.init(dev, "fonts/ui.ttf", [](const std::string& path, std::string& out) {
            if (path == "ui/xr-menu.rml" || path == "ui/xr-info.rml") {   // the second layer reads through this one
                const fl_str text = nemi_demos_xr_panel(path == "ui/xr-info.rml");
                out.assign(text.ptr, std::size_t(text.len));
                return true;
            }
            // build.sh packs the engine font and the engine UI documents (the on-screen keyboard) under /xr.
            std::string file;
            if (path == "fonts/ui.ttf" || path == "engine/fonts/ui.ttf") file = "/xr/ui.ttf";
            else if (path.rfind("engine/ui/", 0) == 0) file = "/xr/ui/" + path.substr(10);
            if (file.empty()) return false;
            std::ifstream f(file, std::ios::binary);
            out.assign(std::istreambuf_iterator<char>(f), {});
            return !out.empty();
        });
        uiLayer.setOnScreenKeyboard(ui::UiLayer::OnScreenKeyboard::Never);  // no text fields on this panel
        panelView.init(dev);
        if (cameraBackground.init(dev)) cameraBackground.upload(dev, syntheticCameraImage());
        panelView.attach(uiLayer, panel, world.get<xr::XrWorldPanel>(panel));
        if (auto* doc = uiLayer.context() ? uiLayer.context()->LoadDocument("ui/xr-menu.rml") : nullptr) {
            doc->Show(Rml::ModalFlag::None, Rml::FocusFlag::None);
            if (auto* b = doc->GetElementById("reset")) b->AddEventListener(Rml::EventId::Click, &resetListener);
            clicksText = doc->GetElementById("clicks");
        }
        // Second panel: a further UiLayer (own context) on the same RmlUi; fonts and files come from the first.
        if (infoLayer.init(dev)) {
            infoView.init(dev);
            infoView.attach(infoLayer, infoPanel, world.get<xr::XrWorldPanel>(infoPanel));
            if (auto* doc = infoLayer.context()->LoadDocument("ui/xr-info.rml")) {
                doc->Show(Rml::ModalFlag::None, Rml::FocusFlag::None);
                if (auto* b = doc->GetElementById("ping")) b->AddEventListener(Rml::EventId::Click, &pingListener);
                pingsText = doc->GetElementById("pings");
                heldText = doc->GetElementById("held");
            }
        }
        wx::attachInput(xrInput.get());
        wx::attachAr(&arBackend);
        wx::available();
    };
    cb.frame = [](gfx::Device& dev, double dt) {
        simulate(float(std::clamp(dt, 0.001, 0.05)));
        panelView.renderPanel();
        infoView.renderPanel();
        if (wx::inXrFrame() && wx::views().size() == 2) {
            const auto& views = wx::views();
            ensureTargets(dev, views[0].width, views[0].height);
            for (int e = 0; e < 2; ++e) {
                const auto& v = views[std::size_t(e)];
                drawWorld(eyeCamera(v.pose, v.leftTan, v.rightTan, v.downTan, v.upTan), e);
            }
            wx::present(dev, eyeColor);
            return;
        }
        // Desktop: the simulated head's view straight on the canvas (a spectator of the scripted session).
        const auto& rt = world.get<Transform>(rig);
        const auto head = rigDriver->worldPose(xr::XrNode::Head, xv(rt.pos), float(rt.yaw.toDouble()));
        const float aspect = float(platform::framebufferWidth()) / float(std::max(1, platform::framebufferHeight()));
        drawWorld(eyeCamera(head, -0.62f * aspect, 0.62f * aspect, -0.62f, 0.62f), -1);
    };
    cb.shutdown = [] {
        device->waitForResourceIdle();
        infoView.shutdown();
        infoLayer.shutdown();   // further layers before the first, which shuts RmlUi down
        panelView.shutdown();
        cameraBackground.shutdown(*device);
        uiLayer.shutdown();
        renderer.shutdown();
        for (auto* m : {floorModel.get(), tableModel.get(), cubeModel.get(), handModel.get(), arcModel.get(), markerModel.get()}) render::releaseModel(*device, *m);
        for (int i = 0; i < 2; ++i) { if (eyeColor[i].valid()) device->destroyTexture(eyeColor[i]); if (eyeDepth[i].valid()) device->destroyTexture(eyeDepth[i]); }
    };
    return platform::run(cfg, cb);
}
