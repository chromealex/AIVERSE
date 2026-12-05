// Planar mirrors (engine/render/PlanarMirror.h, Renderer3DMirror.cpp).
//   planar_mirror --unit            GPU-free math and JSON checks (CTest)
//   planar_mirror OUTPUT_PREFIX     real backend: a red box in front of a wall mirror must appear in
//                                   it, a green box behind the mirror must not (oblique clipping);
//                                   without the mirror the same pixel shows the backing panel.
#include "engine/render/Renderer3D.h"
#include "engine/render/PlanarMirror.h"
#include "engine/platform/Platform.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

namespace {
bool near(float a, float b, float eps = 1e-4f) { return std::fabs(a - b) <= eps * std::max(1.f, std::fabs(b)); }
float4 mul(const mat4& m, float3 p) { return m * float4{p.x, p.y, p.z, 1}; }

void unitReflection() {
    PlanarMirror m; m.center = {1, 2, 3}; m.normal = normalize(float3{1, 0.5f, -0.25f});
    const float4 p = planar_mirror::plane(m);
    const mat4 r = planar_mirror::reflection(p);
    const float3 x{4, -1, 7};
    const float3 y = r.transformPoint(x);
    AIVERSE_TEST_CHECK(near(planar_mirror::signedDistance(p, y), -planar_mirror::signedDistance(p, x)));
    const float3 back = r.transformPoint(y);
    AIVERSE_TEST_CHECK(near(back.x, x.x) && near(back.y, x.y) && near(back.z, x.z));
    const float3 c = r.transformPoint(m.center);                      // points on the plane stay
    AIVERSE_TEST_CHECK(near(c.x, m.center.x) && near(c.y, m.center.y) && near(c.z, m.center.z));
}

void unitOblique() {
    for (bool zeroToOne : {false, true}) {
        Camera cam; cam.target = {0, 1.5f, 0}; cam.distance = 6; cam.pitch = 0.1f; cam.yaw = 0.3f; cam.zNear = 0.05f; cam.zFar = 200;
        const mat4 vp = cam.proj(16.f / 9.f, zeroToOne) * cam.view();
        PlanarMirror m; m.center = {0, 1.5f, 0}; m.normal = {0, 0, 1}; m.halfWidth = 2; m.halfHeight = 1.5f;
        const float4 plane = planar_mirror::plane(m);
        const mat4 reflect = planar_mirror::reflection(plane);
        const mat4 mirrored = mat4::scale({-1, 1, 1}) * vp * reflect;
        const mat4 clip = planar_mirror::obliqueNearPlane(mirrored, plane, zeroToOne);
        for (int k = 0; k < 16; ++k) AIVERSE_TEST_CHECK(std::isfinite(clip.m[k]));
        // x, y, w rows unchanged: every point keeps its screen position
        for (int c = 0; c < 4; ++c)
            for (int rrow : {0, 1, 3}) AIVERSE_TEST_CHECK(clip.at(rrow, c) == mirrored.at(rrow, c));
        const auto nearDistance = [&](float4 v) { return zeroToOne ? v.z : v.z + v.w; };
        // on the mirror plane: exactly at the near plane
        for (float3 q : {float3{0.5f, 1.f, 0}, float3{-1.5f, 2.5f, 0}}) {
            const float4 v = mul(clip, q);
            AIVERSE_TEST_CHECK(std::fabs(nearDistance(v)) < 1e-3f * std::fabs(v.w) + 1e-4f);
        }
        // in front of the mirror (room side): kept; behind it: clipped by the near plane
        const float4 front = mul(clip, {0.3f, 1.2f, 2.5f});
        const float4 behind = mul(clip, {0.3f, 1.2f, -1.5f});
        AIVERSE_TEST_CHECK(front.w > 0 && nearDistance(front) > 0 && front.w - front.z > 0);
        AIVERSE_TEST_CHECK(behind.w > 0 && nearDistance(behind) < 0);
        // the image of a room point in the reflection target is the main view's image of its
        // mirror point, x flipped (the surface shader samples u = 1 - u)
        const float3 roomPoint{0.7f, 0.9f, 3.0f};
        const float4 a = mul(clip, roomPoint), b = mul(vp, reflect.transformPoint(roomPoint));
        AIVERSE_TEST_CHECK(near(a.x / a.w, -b.x / b.w, 1e-3f) && near(a.y / a.w, b.y / b.w, 1e-3f));
        // same derivation as Camera::proj(obliqueClip) for an ordinary camera
        Camera c2 = cam; c2.obliqueClip = true; c2.clipWorldPlane = {0, 0, -1, 2.f};
        const mat4 viaCamera = c2.proj(16.f / 9.f, zeroToOne) * cam.view();
        const mat4 viaMatrix = planar_mirror::obliqueNearPlane(vp, c2.clipWorldPlane, zeroToOne);
        for (int k = 0; k < 16; ++k) AIVERSE_TEST_CHECK(near(viaCamera.m[k], viaMatrix.m[k], 1e-3f));
    }
}

void unitFootprint() {
    Camera cam; cam.target = {0, 1.5f, 0}; cam.distance = 6; cam.pitch = 0; cam.yaw = 0; cam.zNear = 0.05f; cam.zFar = 200;
    const mat4 vp = cam.proj(1.f, true) * cam.view();
    PlanarMirror m; m.center = {0, 1.5f, 0}; m.normal = {0, 0, 1}; m.halfWidth = 1; m.halfHeight = 1;
    float3 q[4]; planar_mirror::corners(m, q);
    // counter-clockwise from the reflecting side, centred, right = +x for a +z normal
    AIVERSE_TEST_CHECK(near(q[0].x, -1) && near(q[0].y, 0.5f) && near(q[2].x, 1) && near(q[2].y, 2.5f));
    auto f = planar_mirror::footprint(vp, q, true);
    AIVERSE_TEST_CHECK(f.visible && f.x0 < 0 && f.x1 > 0 && f.y0 < 0 && f.y1 > 0 && f.fraction() > 0.01f && f.fraction() < 0.5f);
    // behind the camera: invisible
    PlanarMirror behind = m; behind.center = {0, 1.5f, 12};
    planar_mirror::corners(behind, q);
    AIVERSE_TEST_CHECK(!planar_mirror::footprint(vp, q, true).visible);
    // huge rectangle crossing the near plane: clipped, covers the screen
    PlanarMirror floor; floor.center = {0, 0, 0}; floor.normal = {0, 1, 0}; floor.up = {0, 0, -1}; floor.halfWidth = 500; floor.halfHeight = 500;
    planar_mirror::corners(floor, q);
    f = planar_mirror::footprint(vp, q, true);
    AIVERSE_TEST_CHECK(f.visible && near(f.x0, -1) && near(f.x1, 1) && near(f.y0, -1) && f.y1 < 0.1f);
    AIVERSE_TEST_CHECK(near(planar_mirror::distanceTo(m, {0, 1.5f, 3}), 3) && near(planar_mirror::distanceTo(m, {3, 1.5f, 0}), 2));
}

void unitParse() {
    auto mirrors = planar_mirror::parse(Json::parse(R"([{"id":"wall","center":[1,2,3],"normal":[0,0,2],"size":[4,3],
        "tint":[0.9,0.8,2],"resolutionScale":0.75,"maxDistance":15}])"));
    AIVERSE_TEST_CHECK(mirrors.size() == 1 && mirrors[0].id == "wall" && near(mirrors[0].normal.z, 1) && near(mirrors[0].halfWidth, 2) &&
                       near(mirrors[0].tint.z, 1) && near(mirrors[0].resolutionScale, 0.75f) && near(mirrors[0].maxDistance, 15));
    AIVERSE_TEST_CHECK(planar_mirror::parse(Json()).empty());
    for (const char* bad : {R"({"center":[0,0,0]})", R"([{"center":[0,0,0],"normal":[0,0,1]}])",
                            R"([{"center":[0,0,0],"normal":[0,0,0],"size":[1,1]}])",
                            R"([{"center":[0,0,0],"normal":[0,0,1],"size":[1,1],"resolutionScale":4}])",
                            R"([{"center":[0,0,0],"normal":[0,0,1],"size":[1,1],"mirrorr":true}])"}) {
        bool threw = false;
        try { planar_mirror::parse(Json::parse(bad)); } catch (const std::exception&) { threw = true; }
        AIVERSE_TEST_CHECK(threw);
    }
}
} // namespace

int aiverseMain(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--unit") {
        unitReflection(); unitOblique(); unitFootprint(); unitParse();
        std::printf("planar_mirror unit: ok\n");
        return 0;
    }
    if (argc != 2) { std::fprintf(stderr, "usage: planar_mirror --unit | OUTPUT_PREFIX\n"); return 2; }
    const std::string prefix = argv[1];
    constexpr int W = 960, H = 540;
    Renderer3D renderer; Mesh floor, panel, red, green; gfx::Device* device = nullptr;
    PlanarMirror mirror; mirror.id = "test"; mirror.center = {0, 1.5f, 0}; mirror.normal = {0, 0, 1};
    mirror.halfWidth = 2.5f; mirror.halfHeight = 1.4f; mirror.tint = {0.9f, 0.9f, 0.9f}; mirror.resolutionScale = 0.5f;
    const float3 redPos{1.0f, 0.6f, 2.0f}, greenPos{-0.8f, 1.6f, -1.2f};
    int frame = 0; bool failed = false, finished = false;
    int disableAt = -1;
    float2 redPixel{}, greenPixel{};
    platform::AppConfig cfg; cfg.title = "Planar mirror"; cfg.width = W; cfg.height = H; cfg.highDpi = false;
    platform::AppCallbacks cb;
    cb.init = [&](gfx::Device& d) {
        device = &d;
        if (!renderer.init(d)) { failed = true; return; }
        renderer.lighting.fogDensity = 0;
        floor = MeshBuilder().box({0, -0.1f, 0}, {20, 0.2f, 20}).upload(d);
        panel = MeshBuilder().box({0, 1.5f, -0.03f}, {5.4f, 3.2f, 0.04f}).upload(d);   // backing, front face 1 cm behind the mirror
        red = MeshBuilder().box(redPos, {0.6f, 0.6f, 0.6f}).upload(d);
        green = MeshBuilder().box(greenPos, {0.9f, 0.9f, 0.9f}).upload(d);
        renderer.setPlanarMirrors({mirror});
    };
    auto pixelOf = [&](float3 p) {
        const float4 c = renderer.viewProj() * float4{p.x, p.y, p.z, 1};
        return float2{(c.x / c.w * 0.5f + 0.5f) * W, (0.5f - c.y / c.w * 0.5f) * H};
    };
    auto rgb = [&](const std::vector<uint8_t>& px, float2 at) {
        const size_t i = (size_t(at.y) * W + size_t(at.x)) * 4;
        return float3{px[i] / 255.f, px[i + 1] / 255.f, px[i + 2] / 255.f};
    };
    cb.frame = [&](gfx::Device& d, double) {
        if (failed || finished || frame > 30) { platform::requestQuit(); return; }
        // Metal may acquire a readable drawable after the request. Keep the
        // recovered phase stable until the capture callback has consumed it.
        if (frame == disableAt) renderer.setPlanarMirrors({});
        Camera cam; cam.target = {0, 1.4f, 0}; cam.distance = 6; cam.pitch = 0.05f; cam.yaw = 0.15f; cam.zNear = 0.05f; cam.zFar = 100;
        renderer.beginScene(cam, W, H);
        const mat4 mainVP=renderer.viewProj();
        if(frame==6||frame==7){
            const auto plane=planar_mirror::plane(mirror);
            const auto expectedVP=planar_mirror::obliqueNearPlane(
                mat4::scale({-1,1,1})*mainVP*planar_mirror::reflection(plane),
                plane,d.info().clipDepthZeroToOne);
            renderer.drawCustomPlanarMirror([&,expectedVP](gfx::Device& active,gfx::PixelFormat format){
                failed|=&active!=&d||format!=gfx::PixelFormat::RGBA8;
                for(int i=0;i<16;++i)failed|=!near(renderer.viewProj().m[i],expectedVP.m[i]);
                return frame!=7; // failure must not publish the mirror target
            });
        }
        renderer.drawMesh(floor, {}, {0.55f, 0.55f, 0.55f, 1});
        renderer.drawMesh(panel, {}, {0.08f, 0.08f, 0.09f, 1}, kDrawUnlit);
        renderer.drawMesh(red, {}, {0.9f, 0.1f, 0.08f, 1}, kDrawUnlit);
        renderer.drawMesh(green, {}, {0.1f, 0.9f, 0.1f, 1}, kDrawUnlit);
        gfx::PassDesc pass; renderer.render(pass);
        const auto& st = renderer.planarMirrorStats();
        const auto& auxiliary=renderer.customAuxiliaryStats();
        for(int i=0;i<16;++i)failed|=!near(renderer.viewProj().m[i],mainVP.m[i]);
        if(frame==6)failed|=auxiliary.mirrorAttempted!=1||auxiliary.mirrorFailed!=0;
        if(frame==7)failed|=st.active!=-1||auxiliary.mirrorAttempted!=1||auxiliary.mirrorFailed!=1;
        if(frame==8)failed|=st.active!=0||auxiliary.mirrorAttempted!=0||auxiliary.mirrorFailed!=0;
        if (frame == 6) {
            std::printf("mirror active=%d candidates=%d target=%dx%d fraction=%.3f cpu=%.3f ms draws=%u\n",
                        st.active, st.candidates, st.width, st.height, st.screenFraction, st.ms, renderer.drawCalls());
            failed |= st.active != 0 || st.width != W / 2 || st.height != H / 2;
            redPixel = pixelOf(float3{redPos.x, redPos.y, -redPos.z});        // the red box's mirror image
            greenPixel = pixelOf(float3{greenPos.x, greenPos.y, -greenPos.z});   // where it would show if not clipped
        }
        // Frame 7 deliberately rejects publication. Sample only after recovery.
        if (frame == 8 || (disableAt >= 0 && frame == disableAt + 2)) {
            const bool on = frame == 8;
            d.captureNextFrame([&, on](int w, int h, std::vector<uint8_t> px) {
                if (w != W || h != H || px.size() != size_t(w * h * 4)) { failed = true; return; }
                std::ofstream f(prefix + (on ? "-mirror.ppm" : "-off.ppm"), std::ios::binary);
                f << "P6\n" << w << " " << h << "\n255\n";
                for (size_t i = 0; i < px.size(); i += 4) f.write(reinterpret_cast<const char*>(px.data() + i), 3);
                const float3 r = rgb(px, redPixel), g = rgb(px, greenPixel);
                std::printf("%s: reflected red (%.0f,%.0f) = %.2f %.2f %.2f, behind-mirror green (%.0f,%.0f) = %.2f %.2f %.2f\n",
                            on ? "mirror" : "off", redPixel.x, redPixel.y, r.x, r.y, r.z, greenPixel.x, greenPixel.y, g.x, g.y, g.z);
                if (on) {
                    failed |= !(r.x > 0.45f && r.x > r.y + 0.3f && r.x > r.z + 0.3f);   // red box seen in the mirror
                    failed |= g.y > g.x + 0.25f && g.y > g.z + 0.25f;                   // green box behind it is clipped
                    disableAt = frame + 1;
                } else {
                    failed |= r.x > r.y + 0.3f;                                         // backing panel, no reflection
                    finished = true;
                }
            });
        }
        d.endPass(); ++frame;
    };
    cb.shutdown = [&] {
        for (Mesh* m : {&floor, &panel, &red, &green}) { device->destroyBuffer(m->vb); device->destroyBuffer(m->ib); }
        renderer.shutdown();
        // Some native hosts terminate their run loop without returning to main.
        std::printf("planar_mirror gpu: %s\n", failed || !finished ? "FAILED" : "ok");
        AIVERSE_TEST_CHECK(!failed && finished);
    };
    platform::run(cfg, cb);
    return failed || !finished ? 1 : 0;
}
