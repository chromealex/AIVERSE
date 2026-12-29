#include "engine/audio/contact/PhysicsSound.h"
#include <bit>
#include <cstdio>
using namespace nemi; using namespace nemi::audio; using namespace nemi::audio::contact; using namespace nemi::physics;
extern "C" {
int b3Body_GetShapes(b3BodyId b, b3ShapeId* s, int) { s->index1 = b.index1; return b.index1 == 8 ? 2 : 1; }
b3ShapeType b3Shape_GetType(b3ShapeId s) { return s.index1 == 3 ? b3_sphereShape : s.index1 == 4 ? b3_capsuleShape : b3_hullShape; }
b3Sphere b3Shape_GetSphere(b3ShapeId) { b3Sphere s{}; s.radius = .15f; return s; }
b3Capsule b3Shape_GetCapsule(b3ShapeId) { b3Capsule c{}; c.center1 = {0, -.25f, 0}; c.center2 = {0, .25f, 0}; c.radius = .1f; return c; }
static b3HullData hull;
const b3HullData* b3Shape_GetHull(b3ShapeId) { hull.aabb.lowerBound = {-.25f, -.125f, -.25f}; hull.aabb.upperBound = {.25f, .125f, .25f}; return &hull; }
b3Mesh b3Shape_GetMesh(b3ShapeId) { return {}; }
}
static uint32_t seed = 7;
static int rnd(int n) { seed = seed * 1103515245u + 12345u; return int((seed >> 8) % uint32_t(n)); }
static float part(int n) { return float(rnd(2 * n + 1) - n) * .001f; }
static b3Vec3 dir() { switch (rnd(4)) { case 0: return {0, 1, 0}; case 1: return {1, 0, 0}; case 2: return {0, 0, -1}; default: return {.6f, .8f, 0}; } }
static b3Vec3 three(int n) { b3Vec3 v; v.x = part(n); v.y = part(n); v.z = part(n); return v; }
int main() {
  AudioEngine e; AudioConfig c; c.openDevice = false; c.sampleRate = 48000; c.maxVoices = 12; e.init(c); e.loadBank(Json::parse("{}"), {});
  e.setListener(ListenerPose{{0, 1.6f, 6}, {0, 0, -1}, {0, 1, 0}, 1});
  Scene s; s.all.resize(9); s.all[0].valid = false; s.all[1].m = Motion::Static; s.all[8].m = Motion::Kinematic;
  PhysicsSoundConfig pc; pc.impactsPerTick = 3; pc.streams = 2; pc.rate = 16000; pc.cache = 12;
  PhysicsSound p(e, pc);
  const char* file = R"({"bodies":[{"id":"b1","sound":"stone"},{"id":"b2","sound":{"material":"wood","wall":0.02}},{"id":"b3","sound":"aluminium"},{"id":"b4","sound":"glass"},{"id":"b5","sound":{"material":"steel","shape":{"cylinder":[0.1,0.4]}}},{"id":"b6"},{"id":"b7","sound":{"material":"wood","wall":0.02}},{"id":"b8","sound":"ice"},{"id":"x","sound":"ice"}]})";
  std::printf("bind %d\n", p.bind(s, Json::parse(file)));
  try { p.bind(s, Json::parse(R"({"bodies":[{"id":"b6","sound":"jelly"}]})")); } catch (const std::exception& x) { std::printf("%s\n", x.what()); }
  try { p.bind(s, Json::parse(R"({"bodies":[{"id":"b6","sound":{"material":"ice","shape":{"cone":1}}}]})")); } catch (const std::exception& x) { std::printf("%s\n", x.what()); }
  std::vector<float> out(1600);
  for (int t = 1; t <= 300; ++t) {
    s.now = uint64_t(t); s.h.clear();
    if (t % 40 == 1) for (int i = 1; i <= 8; ++i) { auto& b = s.all[size_t(i)]; b.p = three(4000); b.v = rnd(3) ? three(3000) : b3Vec3{0, 0, 0}; b.awake = rnd(5) != 0; const int q = rnd(3); b.q = q == 0 ? b3Quat{{0, 0, 0}, 1} : q == 1 ? b3Quat{{.5f, .5f, .5f}, .5f} : b3Quat{{0, .6f, 0}, .8f}; }
    for (int i = 1; i <= 8; ++i) { auto& b = s.all[size_t(i)]; if (rnd(4) == 0) { b.t.clear(); for (int k = rnd(4); k > 0; --k) { TouchPoint q; q.other = uint32_t(1 + rnd(8)); q.point = three(4000); q.normal = dir(); q.slip = rnd(2) ? three(2000) : b3Vec3{0, 0, 0}; q.force = float(rnd(200)); b.t.push_back(q); } } }
    if (rnd(3) == 0) for (int k = rnd(6); k > 0; --k) { HitEvent h; h.a = uint32_t(1 + rnd(8)); h.b = uint32_t(1 + rnd(8)); if (h.a == h.b) continue; h.point = three(4000); h.normal = dir(); h.speed = float(1 + rnd(8000)) * .001f; s.h.push_back(h); }
    if (t == 150) s.all[4].valid = false;
    if (t == 180) p.unbind(3);
    if (t == 200) p.ground(*findMaterial("wood"));
    if (t == 280) p.stop();
    p.update(s);
    e.update(1 / 60.); e.render(out.data(), 800);
    uint32_t h = 2166136261u; for (float x : out) { uint32_t b = std::bit_cast<uint32_t>(x); for (int i = 0; i < 4; ++i) { h ^= b >> (i * 8) & 255; h *= 16777619u; } }
    const auto& z = p.stats();
    std::printf("%d %u %zu %zu %zu %zu %zu %zu", t, h, z.bodies, z.impacts, z.skipped, z.computed, z.cached, z.streams);
    for (const auto& x : p.played()) std::printf(" %u:%u:%u:%u:%zu", x.body, x.other, std::bit_cast<uint32_t>(x.speed), std::bit_cast<uint32_t>(x.decibels), x.clip->pcm.size());
    std::puts("");
  }
}
