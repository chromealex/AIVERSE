// The room that a phone sees and the frames of WebXR (engine/xr): the same answers as from the old C++.
#include "engine/xr/ArNativeMapping.h"
#include "engine/xr/ArProbe.h"
#include "engine/xr/WebXrProtocol.h"
#include "engine/xr/XrTools.h"

#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

using namespace nemi;
using namespace nemi::xr;
namespace ei = lib::gameplay::enhanced;

namespace {

uint64_t seed = 7;
uint32_t R(uint32_t n) {
    seed = seed * 6364136223846793005ull + 1442695040888963407ull;
    return uint32_t(seed >> 33) % n;
}
float F(float size) { return (float(R(20001)) - 10000.0f) * 0.0001f * size; }

bool exact = false;  // prints the bits of all numbers, to compare two programs
bool good = true;

struct Sum {
    const char* name;
    double wanted;
    double value = 0;
    uint64_t bits = 1469598103934665603ull;
    int count = 0;
    void add(double v) {
        value += (std::abs(v) < 1e6 ? v : 1e6) * (1 + count++ % 7);
        uint64_t b;
        std::memcpy(&b, &v, sizeof b);
        bits = (bits ^ b) * 1099511628211ull;
    }
    void add(const ei::XrVec3& v) {
        add(v.x);
        add(v.y);
        add(v.z);
    }
    void add(const ei::XrQuat& q) {
        for (float f : {q.x, q.y, q.z, q.w}) add(f);
    }
    void add(const ei::XrPose& p) {
        add(p.position);
        add(p.orientation);
        add(p.valid);
    }
    void add(const std::string& s) {
        for (char c : s) add(double(c));
    }
    void add(const ArLightEstimate& l) {
        add(l.valid);
        add(l.intensity);
        for (float c : l.colour) add(c);
        add(l.mainDirection);
    }
    void add(const ArPlaneState& p) {
        for (double v : {double(p.id), double(p.kind), double(p.extentX), double(p.extentZ), double(p.tracking), double(p.subsumedBy)}) add(v);
        add(p.pose);
        add(double(p.polygon.size()));
        for (const ArVec2& v : p.polygon) {
            add(v.x);
            add(v.z);
        }
    }
    void add(const ArFrame& f) {
        add(f.time);
        add(double(f.tracking));
        add(f.camera);
        for (float v : {f.fov.left, f.fov.right, f.fov.down, f.fov.up, float(f.fov.valid)}) add(v);
        for (const auto& p : f.planes) add(p);
        add(f.light);
    }
    ~Sum() {
        const bool same = std::abs(value - wanted) <= std::abs(wanted) * 1e-4 + 0.05;
        if (exact) std::printf("%s %.6f of %d numbers, %016llx\n", name, value, count, static_cast<unsigned long long>(bits));
        else if (!same) std::printf("%s %.6f of %d numbers, wanted %.6f\n", name, value, count, wanted);
        good = good && same;
    }
};

ei::XrQuat turn() {
    ei::XrQuat q;
    q.x = F(1);
    q.y = F(1);
    q.z = F(1);
    q.w = F(1);
    const float n = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w) + 1e-6f;
    return {q.x / n, q.y / n, q.z / n, q.w / n};
}

ei::XrPose pose(float size) {
    ei::XrPose p;
    p.position.x = F(size);
    p.position.y = F(size);
    p.position.z = F(size);
    p.orientation = turn();
    p.valid = R(20) != 0;
    return p;
}

std::vector<ArVec2> outline(uint32_t n, float size) {
    std::vector<ArVec2> out;
    for (uint32_t i = 0; i < n; ++i) {
        const float a = -6.2831853f * float(i) / float(n);
        out.push_back({std::cos(a) * size, std::sin(a) * size});
    }
    if (R(4) == 0) std::reverse(out.begin(), out.end());
    return out;
}

ArPlaneState plane(uint64_t id) {
    ArPlaneState p;
    p.id = id;
    p.kind = ArPlaneKind(R(3));
    p.pose = pose(3);
    if (R(2)) p.pose.orientation = {0, 0, 0, 1};
    p.extentX = 1 + F(1);
    p.extentZ = 1 + F(1);
    const uint32_t corners = R(12);
    p.polygon = outline(corners > 2 ? corners : 0, p.extentX);
    p.tracking = ArTracking(R(8) ? 2 : R(3));
    p.subsumedBy = R(9) ? 0 : 1 + R(5);
    return p;
}

std::string film() {
    ArRecorder recorder;
    ArFrame f;
    for (int i = 0; i < 60; ++i) {
        f.time += 0.05 + 0.0001 * R(500);
        f.tracking = ArTracking(R(3));
        f.camera = pose(5);
        f.fov.left = -0.5f + F(0.4f);
        f.fov.valid = R(4) != 0;
        f.light.valid = R(3) != 0;
        f.light.intensity = 1 + F(0.9f);
        f.light.colour[1] = 1 + F(0.5f);
        for (auto& p : f.planes)
            if (R(6) == 0) p = plane(p.id);
        if (R(3) == 0) f.planes.push_back(plane(1 + f.planes.size() * 3 + R(3)));
        if (R(9) == 0 && !f.planes.empty()) f.planes.erase(f.planes.begin() + R(uint32_t(f.planes.size())));
        recorder.add(f);
    }
    return recorder.json();
}

void session() {
    Sum frames{"frames", 2369256.124}, changes{"changes", 4892658.403}, hits{"hits", 88329.051}, words{"words", 27389801.000}, scene{"scene", 22757.486};
    for (int round = 0; round < 40; ++round) {
        const std::string text = film();
        const ArRecording recording(text);
        for (const ArFrame& f : recording.frames()) frames.add(f);
        words.add(arRecordingInfo(text).dump(-1));
        ArSession s(recordedAr(text, round % 2));
        ArSessionConfig config;
        config.planesHorizontal = round % 5 != 0;
        config.planesVertical = round % 7 != 0;
        s.start(config);
        World world;
        ArSceneSync sync;
        std::vector<uint64_t> anchors;
        std::vector<Entity> things;
        for (double t = 0; t < 6; t += 0.041) {
            const ArChanges c = s.update(t);
            for (const auto* list : {&c.planesAdded, &c.planesUpdated, &c.planesRemoved, &c.anchorsUpdated, &c.anchorsRemoved})
                for (uint64_t id : *list) changes.add(double(id));
            changes.add(c.trackingChanged);
            for (const auto& [id, p] : s.planes()) changes.add(p);
            for (const auto& [id, a] : s.anchors()) changes.add(a.pose);
            for (int k = 0; k < 3; ++k) {
                ei::XrVec3 from, way;
                from.x = F(2);
                from.y = F(2);
                from.z = F(2);
                way.x = F(1);
                way.y = F(1);
                way.z = F(1);
                const auto list = s.hitTest(from, way, 9);
                for (const ArHit& h : list) {
                    hits.add(double(h.plane));
                    hits.add(double(h.kind));
                    hits.add(h.distance);
                    hits.add(h.pose);
                }
                if (!list.empty() && R(9) == 0) {
                    anchors.push_back(s.createAnchor(list[0]));
                    const Entity e = world.create();
                    ei::XrVec3 off;
                    off.x = F(1);
                    off.z = F(1);
                    world.add<ArAttached>(e) = {anchors.back(), off, F(1)};
                    things.push_back(e);
                }
            }
            if (!anchors.empty() && R(9) == 0) s.destroyAnchor(anchors[R(uint32_t(anchors.size()))]);
            sync.apply(world, s, c);
            for (const Entity e : things)
                if (world.has<Transform>(e)) {
                    const auto& at = world.get<Transform>(e);
                    for (const Real v : {at.pos.x, at.pos.y, at.pos.z, at.yaw}) scene.add(v.toDouble());
                }
            for (const auto& [id, p] : s.planes()) {
                const auto& at = world.get<Transform>(sync.planeEntity(id));
                for (const Real v : {at.pos.x, at.pos.y, at.pos.z, at.yaw}) scene.add(v.toDouble());
            }
        }
        for (int k = 0; k < 20; ++k) {
            ei::XrVec3 way;
            way.x = F(1);
            way.y = F(1);
            way.z = F(1);
            const double at = R(50) * 0.1;
            words.add(arRecordingHit(text, at, {0, 0, 0}, way).dump(-1));
        }
    }
}

void camera() {
    Sum poses{"poses", 418395.686}, lights{"lights", 89235.318}, maps{"maps", -305707.027}, pictures{"pictures", 36539666.494};
    for (int i = 0; i < 4000; ++i) {
        const ei::XrPose p = pose(4);
        float m[16], raw[7];
        arPoseToColumnMajor(p, m);
        for (float v : m) poses.add(v);
        poses.add(arPoseFromColumnMajor(m));
        arPoseToArCoreRaw(p, raw);
        poses.add(arPoseFromArCoreRaw(raw));
        poses.add(arDisplayOrientedCamera(p, int(R(11)) - 5));
        const uint32_t corners = R(9);
        const auto line = outline(corners, 1.5f);
        poses.add(arPolygonWindingArea(line));
        ei::XrVec3 off;
        off.x = F(1);
        off.y = F(1);
        off.z = F(1);
        const ArPlaneState s = arPlaneFromNative(5, ArPlaneKind::Vertical, p, reinterpret_cast<const float*>(line.data()), int(line.size()), 2, 3, off);
        poses.add(s);
        poses.add(arPlaneNormal(s));
        ArVec2 q;
        q.x = F(2);
        q.z = F(2);
        poses.add(arPlaneContains(s, q));

        float colour[4];
        for (float& c : colour) c = 1 + F(1.2f);
        lights.add(arLightFromArCore(0.5f + F(0.6f), colour));
        const float lumens = 1000 + F(1100);
        lights.add(arLightFromArKit(lumens, 20000 + F(21000)));

        ArUvTransform t;
        for (float* v : {&t.a, &t.b, &t.c, &t.d, &t.tx, &t.ty}) *v = F(1);
        const ArUvTransform b = arUvTransformInverse(t);
        for (float v : {b.a, b.b, b.c, b.d, b.tx, b.ty}) maps.add(v);
        for (float& v : m) v = F(2);
        const ArFov f = arFovFromProjection(m);
        for (float v : {f.left, f.right, f.down, f.up, float(f.valid)}) maps.add(f.valid ? v : 0);
        const float far = 5 + F(6);
        maps.add(arDepthToWindow(far, 0.1f, 50, i % 2));
    }
    for (int i = 0; i < 60; ++i) {
        const int w = 2 + 2 * int(R(35)), h = 2 + 2 * int(R(20)), gap = 1 + int(R(3)), row = w + int(R(9)), half = (w / 2) * gap + int(R(9));
        std::vector<uint8_t> y(size_t(row * h)), c(size_t(half * (h / 2) * 2 + 8));
        for (auto& v : y) v = uint8_t(R(256));
        for (auto& v : c) v = uint8_t(R(256));
        ArCameraImage image;
        const int how = int(R(3));
        const uint8_t *cb = c.data() + (how == 2), *cr = how == 0 ? c.data() + half * (h / 2) : c.data() + (how == 1);
        if (!arPackYuv420(image, w, h, y.data(), row, cb, cr, half, gap)) continue;
        for (uint8_t v : image.luma) pictures.add(v);
        for (uint8_t v : image.chroma) pictures.add(v);
        image.viewToImage.a = 1 + F(0.3f);
        image.viewToImage.c = F(0.3f);
        std::vector<uint16_t> mm(size_t(row * h));
        for (auto& v : mm) v = uint16_t(R(9000));
        ArDepthImage far;
        arDepthFromMillimetres(far, w, h, mm.data(), row * 2);
        far.confidence.resize(far.metres.size());
        for (auto& v : far.confidence) v = uint8_t(R(3));
        far.metres[3] = NAN;
        far.metres[1] = -2;
        arDepthFilter(far, uint8_t(R(3)));
        for (float v : far.metres) pictures.add(v);
        far.viewToDepth = image.viewToImage;
        for (int k = 0; k < 40; ++k) {
            const float u = 0.5f + F(0.6f), v = 0.5f + F(0.6f);
            float rgb[3];
            arCameraRgb(image, u, v, rgb);
            for (float p : rgb) pictures.add(p);
            pictures.add(arDepthAt(far, u, v));
            pictures.add(arOccludes(far, u, v, 4));
        }
    }
}

void put(std::vector<float>& d, const ei::XrPose& p, float size) {
    for (float v : {p.position.x, p.position.y, p.position.z, p.orientation.x * size, p.orientation.y * size, p.orientation.z * size, p.orientation.w * size}) d.push_back(v);
}

std::vector<float> page(bool broken) {
    std::vector<float> d{22610, 1, 0.1f + F(0.1f), float(R(3)), float(R(5) != 0)};
    put(d, pose(2), 1.01f);
    const uint32_t sources = R(5);
    d.push_back(float(sources));
    for (uint32_t s = 0; s < sources; ++s) {
        for (uint32_t most : {3u, 4u, 64u}) d.push_back(float(R(most)));
        put(d, pose(1), 0.99f);
        put(d, pose(1), 1);
        d.push_back(float(R(9)));
        for (int i = 0; i < 24; ++i) d.push_back(R(3) ? 0.5f + F(0.5f) : 0);
        d.push_back(float(R(5)));
        for (int i = 0; i < 4; ++i) d.push_back(F(1));
        for (int i = 0; i < 25; ++i) {
            const float size = R(50) ? 1.0f : 0.0f;
            put(d, pose(1), size);
            d.push_back(0.01f + F(0.01f));
        }
    }
    if (R(4)) {
        for (float v : {float(R(3)), float(R(2))}) d.push_back(v);
        for (int i = 0; i < 7; ++i) d.push_back(F(1));
        const uint32_t planes = R(6);
        d.push_back(float(planes));
        for (uint32_t p = 0; p < planes; ++p) {
            for (float v : {float(R(9)), float(R(2))}) d.push_back(v);
            put(d, pose(4), 1);
            const uint32_t corners = R(20) ? R(9) : 70;
            const auto line = outline(corners, 1 + F(0.5f));
            d.push_back(float(line.size()));
            for (const ArVec2& v : line) {
                d.push_back(v.x);
                d.push_back(v.z);
            }
        }
    }
    if (broken) {
        if (R(3) == 0) d.resize(R(uint32_t(d.size())));
        else {
            const size_t at = R(uint32_t(d.size()));
            d[at] = R(3) ? F(9) : NAN;
        }
    }
    return d;
}

void webxr() {
    Sum all{"webxr", 3335644.281}, eyes{"eyes", 35774875.105};
    for (int i = 0; i < 3000; ++i) {
        const auto d = page(i % 3 == 0);
        ei::XrFrame x;
        ArFrame room;
        WebXrDecoded info;
        const bool read = decodeWebXrFrame(d, x, &room, &info);
        all.add(read);
        if (!read) continue;
        all.add(x.time);
        all.add(x.head);
        for (const auto& c : x.controllers) {
            all.add(c.active);
            all.add(c.grip);
            all.add(c.aim);
            for (float v : c.buttons) all.add(v);
            for (float v : c.axes) all.add(v);
            all.add(c.profile);
        }
        for (const auto& h : x.hands) {
            all.add(h.tracked);
            for (const auto& j : h.joints) {
                all.add(j.pose);
                all.add(j.radius);
            }
        }
        all.add(double(info.mode));
        all.add(info.hasAr);
        for (const auto& s : info.screen) {
            all.add(s.ray);
            all.add(s.selecting);
        }
        all.add(room);

        std::vector<float> v;
        for (uint32_t n = R(5); n > 0; --n) {
            for (int k = 0; k < 4; ++k) v.push_back(float(R(900)));
            for (int k = 0; k < 16; ++k) v.push_back(k == 0 || k == 5 ? 1 + F(0.5f) : k == 11 && R(30) ? -1 : F(1));
            put(v, pose(1), 1);
        }
        for (const WebXrView& e : decodeWebXrViews(v)) {
            for (int n : {e.x, e.y, e.width, e.height}) eyes.add(n);
            eyes.add(e.pose);
            for (float t : {e.leftTan, e.rightTan, e.downTan, e.upTan}) eyes.add(t);
        }
    }
}

void tools() {
    Sum words{"tools", 55626005.000};
    for (const char* name : {"XrRig", "XrGrabbable", "XrHeld", "XrTeleporter", "XrWorldPanel", "ArAttached", "Other"})
        for (const XrInspectorField& f : xrInspectorFields(name))
            for (const char* w : {f.id, f.title, f.kind}) words.add(std::string(w));
    for (int i = 0; i < 300; ++i) {
        ArAttached a;
        a.anchor = ~uint64_t(R(1000));
        a.offset.x = F(3);
        a.offset.y = F(0.01f);
        a.yawOffsetTurns = F(1);
        XrRig r;
        r.moveSpeed = Real::fromRatio(R(9000), 1000);
        r.turnMode = XrTurnMode(R(3));
        r.localUser = uint16_t(R(4));
        XrGrabbable g;
        g.maxThrowSpin = Real::fromRatio(int64_t(R(9000)) - 4000, 64);
        g.twoHanded = R(2);
        XrHeld h;
        h.hands = uint8_t(R(4));
        h.targetPosition.x = Real::fromRatio(int64_t(R(9000)) - 4000, 2048);
        XrTeleporter t;
        t.cooldownLeft = Real::fromRatio(R(1000), 977);
        XrWorldPanel p;
        p.document = i % 2 ? "menu \"main\".rml" : "a\\b";
        p.width = Real::fromRatio(R(1000), 333);
        p.ray = R(2);
        for (const Json& j : {xrInspect(a), xrInspect(r), xrInspect(g), xrInspect(h), xrInspect(t), xrInspect(p)}) words.add(j.dump(-1));
    }
    ArProbe probe(recordedAr(film()), [&](const std::string& line) { words.add(line); });
    for (int i = 0; i < 300; ++i) probe.frame(0.01);
    words.add(probe.summary());
}

} // namespace

int main(int argc, char**) {
    exact = argc > 1;
    session();
    camera();
    webxr();
    tools();
    std::puts(good ? "xr_ar: all as before" : "xr_ar: FAILED");
    return good || exact ? 0 : 1;
}
