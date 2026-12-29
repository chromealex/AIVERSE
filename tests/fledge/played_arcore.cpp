#include "tests/fledge/played_arcore.h"

#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

#define API extern "C" __attribute__((visibility("default")))

namespace {
struct Thing {   // everything that ARCore hands out
    int refs = 0;
};
struct Pose : Thing { float raw[7] = {0, 0, 0, 1, 0, 0, 0}; };
struct Plane : Thing {
    int state = 0, type = 0;
    float pose[7], x, z;
    std::vector<float> outline;
    Plane* whole = nullptr;
};
struct Anchor : Thing {
    int state = 0;
    float pose[7];
};
struct Image : Thing {
    int format, planes, w, h, line, colorLine, step;
    std::vector<uint8_t> bytes[3];
};
struct List : Thing { std::vector<Plane*> items; };
struct Frame : Thing { int64_t time = 0; };
struct Session : Thing {};
struct Camera : Thing {};
struct Light : Thing {};
struct Config : Thing { int planes = 0, light = 0, focus = 0, depth = 0; };

played::Arcore g;
uint32_t g_random = 1;
std::vector<std::unique_ptr<Plane>> g_all;   // ever
std::vector<Plane*> g_seen;
int64_t g_time = 0;
int g_cameraState = 0, g_lightState = 1;
float g_camera[7], g_light[5];
Camera g_theCamera;
bool g_fails = false, g_noAnchorOnPlane = false, g_hasPicture = true, g_newDepth = true;
Image g_picture, g_depth;

uint32_t chance(uint32_t n) {
    g_random = g_random * 1664525u + 1013904223u;
    return (g_random >> 8) % n;
}
float any(float a, float b) { return a + (b - a) * float(chance(1 << 20)) / float(1 << 20); }
void place(float raw[7]) {
    raw[0] = 0, raw[1] = 0.6f, raw[2] = 0, raw[3] = 0.8f;
    for (int i = 4; i < 7; ++i) raw[i] = any(-4, 4);
}
template <class T> T* fresh() {
    T* t = new T;
    t->refs = 1, ++g.alive;
    return t;
}
template <class T> T* hold(T* t) { return ++t->refs, ++g.alive, t; }
void drop(Thing* t) { t && t->refs > 0 ? (--t->refs, --g.alive) : ++g.wrong; }
void use(const Thing* t) { if (!t || t->refs <= 0) ++g.wrong; }
void say(const std::string& s) { g.said += s + "\n"; }
std::string number(double v) {
    char t[32];
    std::snprintf(t, sizeof t, " %g", v);
    return t;
}

void paint(Image& i, int format, int w, int h) {
    i.format = format, i.w = w, i.h = h, i.planes = format == 0x30 ? 1 : 3;
    if (format == 0x30) {
        i.line = 2 * (w + int(chance(4)));
        i.bytes[0].resize(size_t(i.line * h));
    } else {
        i.line = w + int(chance(9)), i.step = 1 + int(chance(2)), i.colorLine = i.step * (w / 2) + int(chance(5));
        i.bytes[0].resize(size_t(i.line * h));
        for (int k = 1; k < 3; ++k) i.bytes[k].resize(size_t(i.colorLine * (h / 2)));
    }
    for (auto& b : i.bytes) for (auto& x : b) x = uint8_t(chance(256));
}
}

namespace played {
__attribute__((visibility("default"))) Arcore& arcore() { return g; }

__attribute__((visibility("default"))) void scene(uint32_t seed) {
    g_random = seed;
    g_seen.clear();
}

__attribute__((visibility("default"))) void next(bool newer, int planes) {
    g_fails = planes < 0 && chance(12) == 0;
    if (newer) g_time += 33000000;
    g_cameraState = int(chance(3)), g_lightState = int(chance(4) != 0);
    place(g_camera);
    for (float& l : g_light) l = any(0.1f, 1.5f);
    g_noAnchorOnPlane = chance(4) == 0, g_hasPicture = chance(6) != 0, g_newDepth = chance(5) != 0;
    paint(g_picture, chance(9) ? 0x23 : 0x24, 2 * int(4 + chance(30)), 2 * int(4 + chance(20)));
    paint(g_depth, chance(9) ? 0x30 : 0x31, int(3 + chance(20)), int(3 + chance(20)));
    if (g_depth.format == 0x30 && chance(9) == 0) g_depth.bytes[0].resize(3);   // broken
    if (planes < 0)
        for (size_t i = 0; i < g_seen.size();)   // ARCore forgets a plane after it said once that it is gone
            if (g_seen[i]->state == 2) g_seen.erase(g_seen.begin() + long(i));
            else ++i;
    const int more = planes < 0 ? int(chance(3)) : planes - int(g_seen.size());
    for (int i = 0; i < more; ++i) g_all.push_back(std::make_unique<Plane>()), g_seen.push_back(g_all.back().get());
    for (Plane* p : g_seen) {
        p->state = planes < 0 ? int(chance(8) == 0 ? 2 : chance(2)) : 0;
        p->type = int(chance(3)), p->x = any(0.1f, 3), p->z = any(0.1f, 3);
        place(p->pose);
        p->outline.resize(planes < 0 ? 2 * chance(chance(10) ? 20 : 120) : 24);
        for (float& v : p->outline) v = any(-2, 2);
        p->whole = planes < 0 && chance(6) == 0 ? g_seen[chance(uint32_t(g_seen.size()))] : nullptr;
    }
    if (planes < 0 && chance(5) == 0) {   // swallowed by one that the list does not have
        g_all.push_back(std::make_unique<Plane>());
        if (!g_seen.empty()) g_seen.front()->whole = g_all.back().get();
    }
}
}

API void* eglGetCurrentContext() { return g.gl ? &g : nullptr; }
API void glGenTextures(int, unsigned* t) { *t = 77; }
API void glDeleteTextures(int, const unsigned* t) { say("texture gone" + number(*t)); }
API void glBindTexture(unsigned kind, unsigned t) { say("bind" + number(kind) + number(t)); }
API void glTexParameteri(unsigned kind, unsigned what, int v) { say("texture" + number(kind) + number(what) + number(v)); }
API int __android_log_write(int, const char* tag, const char* text) { return say(std::string(tag) + ": " + text), 0; }

API void ArCoreApk_checkAvailability(void* env, void* game, int* out) { *out = env && game ? g.availability : -1; }
API int ArSession_create(void* env, void* game, Session** out) { return env && game ? (*out = fresh<Session>(), 0) : -1; }
API void ArSession_destroy(Session* s) { drop(s), say("session gone"); }
API int ArSession_configure(Session* s, const Config* c) {
    use(s), use(c), say("planes" + number(c->planes) + " light" + number(c->light) + " focus" + number(c->focus) + " depth" + number(c->depth));
    return g.configured;
}
API int ArSession_resume(Session* s) { return use(s), g.resumed; }
API int ArSession_pause(Session* s) { return use(s), say("pause"), 0; }
API void ArSession_setCameraTextureName(Session* s, uint32_t t) { use(s), say("camera texture" + number(t)); }
API void ArSession_setDisplayGeometry(Session* s, int turn, int w, int h) { use(s), say("display" + number(turn) + number(w) + number(h)); }
API void ArSession_isDepthModeSupported(const Session* s, int mode, int* out) { use(s), *out = g.depth && mode == 1; }
API void ArConfig_create(const Session* s, Config** out) { use(s), *out = fresh<Config>(); }
API void ArConfig_destroy(Config* c) { drop(c); }
API void ArConfig_setPlaneFindingMode(const Session*, Config* c, int v) { c->planes = v; }
API void ArConfig_setLightEstimationMode(const Session*, Config* c, int v) { c->light = v; }
API void ArConfig_setFocusMode(const Session*, Config* c, int v) { c->focus = v; }
API void ArConfig_setDepthMode(const Session*, Config* c, int v) { c->depth = v; }

API void ArFrame_create(const Session* s, Frame** out) { use(s), *out = fresh<Frame>(); }
API void ArFrame_destroy(Frame* f) { drop(f); }
API int ArSession_update(Session* s, Frame* f) {
    use(s), use(f);
    if (g_fails) return -9;
    return f->time = g_time, 0;
}
API void ArFrame_getTimestamp(const Session* s, const Frame* f, int64_t* out) { use(s), use(f), *out = f->time; }
API void ArFrame_acquireCamera(const Session* s, const Frame* f, Camera** out) { use(s), use(f), *out = hold(&g_theCamera); }
API void ArCamera_release(Camera* c) { drop(c); }
API void ArCamera_getTrackingState(const Session*, const Camera* c, int* out) { use(c), *out = g_cameraState; }
API void ArCamera_getDisplayOrientedPose(const Session*, const Camera* c, Pose* p) { use(c), use(p), std::memcpy(p->raw, g_camera, 28); }
API void ArCamera_getProjectionMatrix(const Session*, const Camera* c, float near, float far, float* m) {
    use(c), std::memset(m, 0, 64);
    m[0] = 1.5f + g_camera[4] * 0.01f, m[5] = 1.1f, m[8] = 0.03f, m[9] = -0.02f, m[10] = (far + near) / (near - far), m[11] = -1, m[14] = 2 * far * near / (near - far);
}

API void ArPose_create(const Session*, const float* raw, Pose** out) {
    *out = fresh<Pose>();
    if (raw) std::memcpy((*out)->raw, raw, 28);
}
API void ArPose_destroy(Pose* p) { drop(p); }
API void ArPose_getPoseRaw(const Session*, const Pose* p, float* raw) { use(p), std::memcpy(raw, p->raw, 28); }

API void ArTrackableList_create(const Session*, List** out) { *out = fresh<List>(); }
API void ArTrackableList_destroy(List* l) { drop(l); }
API void ArSession_getAllTrackables(const Session* s, int kind, List* l) {
    use(s), use(l), l->items.clear();
    if (kind == 0x41520101) l->items = g_seen;
}
API void ArTrackableList_getSize(const Session*, const List* l, int* out) { use(l), *out = int(l->items.size()); }
API void ArTrackableList_acquireItem(const Session*, const List* l, int i, Plane** out) { use(l), *out = hold(l->items.at(size_t(i))); }
API void ArTrackable_release(Plane* p) { drop(p); }
API void ArTrackable_getTrackingState(const Session*, const Plane* p, int* out) { use(p), *out = p->state; }
API void ArPlane_getType(const Session*, const Plane* p, int* out) { use(p), *out = p->type; }
API void ArPlane_getCenterPose(const Session*, const Plane* p, Pose* to) { use(p), std::memcpy(to->raw, p->pose, 28); }
API void ArPlane_getExtentX(const Session*, const Plane* p, float* out) { use(p), *out = p->x; }
API void ArPlane_getExtentZ(const Session*, const Plane* p, float* out) { use(p), *out = p->z; }
API void ArPlane_getPolygonSize(const Session*, const Plane* p, int* out) { use(p), *out = int(p->outline.size()); }
API void ArPlane_getPolygon(const Session*, const Plane* p, float* out) { use(p), std::memcpy(out, p->outline.data(), p->outline.size() * 4); }
API void ArPlane_acquireSubsumedBy(const Session*, const Plane* p, Plane** out) { use(p), *out = p->whole ? hold(p->whole) : nullptr; }

API int ArTrackable_acquireNewAnchor(Session* s, Plane* p, Pose* pose, Anchor** out) {
    use(s), use(p), use(pose);
    if (g_noAnchorOnPlane) return -7;
    say("anchor on a plane" + number(p->pose[4]));
    *out = fresh<Anchor>();
    std::memcpy((*out)->pose, pose->raw, 28);
    return 0;
}
API int ArSession_acquireNewAnchor(Session* s, const Pose* pose, Anchor** out) {
    use(s), use(pose);
    if (g_cameraState == 2) return -7;
    say("anchor in the room");
    *out = fresh<Anchor>();
    (*out)->state = 1;
    std::memcpy((*out)->pose, pose->raw, 28);
    return 0;
}
API void ArAnchor_getTrackingState(const Session*, const Anchor* a, int* out) { use(a), *out = a->state; }
API void ArAnchor_getPose(const Session*, const Anchor* a, Pose* p) { use(a), std::memcpy(p->raw, a->pose, 28); }
API void ArAnchor_detach(Session* s, Anchor* a) { use(s), use(a); }
API void ArAnchor_release(Anchor* a) { drop(a); }

API void ArLightEstimate_create(const Session*, Light** out) { *out = fresh<Light>(); }
API void ArLightEstimate_destroy(Light* l) { drop(l); }
API void ArFrame_getLightEstimate(const Session*, const Frame* f, Light* l) { use(f), use(l); }
API void ArLightEstimate_getState(const Session*, const Light* l, int* out) { use(l), *out = g_lightState; }
API void ArLightEstimate_getPixelIntensity(const Session*, const Light* l, float* out) { use(l), *out = g_light[0]; }
API void ArLightEstimate_getColorCorrection(const Session*, const Light* l, float* out) { use(l), std::memcpy(out, g_light + 1, 16); }

API int ArFrame_acquireCameraImage(Session* s, Frame* f, Image** out) { return use(s), use(f), g_hasPicture ? (*out = hold(&g_picture), 0) : -12; }
API int ArFrame_acquireDepthImage16Bits(const Session* s, const Frame* f, Image** out) { return use(s), use(f), g_newDepth ? (*out = hold(&g_depth), 0) : -12; }
API void ArImage_release(Image* i) { drop(i); }
API void ArImage_getFormat(const Session*, const Image* i, int* out) { use(i), *out = i->format; }
API void ArImage_getNumberOfPlanes(const Session*, const Image* i, int* out) { use(i), *out = i->planes; }
API void ArImage_getWidth(const Session*, const Image* i, int* out) { use(i), *out = i->w; }
API void ArImage_getHeight(const Session*, const Image* i, int* out) { use(i), *out = i->h; }
API void ArImage_getPlaneData(const Session*, const Image* i, int k, const uint8_t** out, int* n) { use(i), *out = i->bytes[k].data(), *n = int(i->bytes[k].size()); }
API void ArImage_getPlaneRowStride(const Session*, const Image* i, int k, int* out) { use(i), *out = k ? i->colorLine : i->line; }
API void ArImage_getPlanePixelStride(const Session*, const Image* i, int k, int* out) { use(i), *out = k ? i->step : 1; }
API void ArFrame_transformCoordinates2d(const Session*, const Frame* f, int from, int n, const float* in, int to, float* out) {
    use(f);
    for (int i = 0; i < n; ++i) {
        out[2 * i] = 0.1f * float(to) + in[2 * i + 1] * 0.8f + float(from) * 0.01f;
        out[2 * i + 1] = 0.9f - in[2 * i] * 0.7f;
    }
}
