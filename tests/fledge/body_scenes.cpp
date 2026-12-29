// Scenes of rigid bodies over body_scene_file.fdg: World and Scene from random and spoiled files, moved for some ticks; and meshes that fly into each
// other and change their shape over mesh_sweep.fdg. The digests come from the C++ that these took the place of.
#include "engine/core/Hash.h"
#include "engine/physics/Scene.h"
#include "engine/physics/World.h"

#include <bit>
#include <cmath>
#include <cstdio>

using namespace nemi;

namespace {

uint64_t state;
uint64_t sum;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
Json num(int64_t low, int64_t high) { return Json::number(double(pick(low, high)) / 1000, 3); }   // thousandths
float part_num(int64_t low, int64_t high) { return float(pick(low, high)) / 1000; }
void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(float v) { add(uint64_t(std::bit_cast<uint32_t>(v))); }
void add(const std::string& s) {
    for (char c : s) add(uint64_t(uint8_t(c)));
    add(uint64_t(s.size()) << 32);
}

Json three(int64_t low, int64_t high) {
    Json a = Json::array();
    for (int i = 0; i < 3; ++i) a.push(num(low, high));
    return a;
}
Json two(int64_t low, int64_t high) {
    Json a = Json::array();
    a.push(num(low, 0));
    a.push(num(1, high));
    return a;
}
Json strange() {
    switch (pick(0, 9)) {
    case 0: return Json();
    case 1: return Json::fromBool(once(2));
    case 2: return Json::string("odd");
    case 3: return Json::array();
    case 4: return Json::object();
    case 5: return Json::number(-2.0, 3);
    case 6: return Json::number(1e9, 3);
    case 7: return Json::number(2.5, 3);
    case 8: return three(-1000, 1000);
    default: return num(-3000, 3000);
    }
}
Json broken(const Json& j, int64_t seldom) {
    if (once(seldom)) return strange();
    if (j.isArray()) {
        Json a = Json::array();
        for (const Json& v : j.items()) if (!once(seldom)) a.push(broken(v, seldom));
        return a;
    }
    if (j.isObject()) {
        Json o = Json::object();
        for (const auto& [k, v] : j.members()) if (!once(seldom)) o.set(k, broken(v, seldom));
        return o;
    }
    return j;
}

template <class F> void maybe(Json& to, const char* key, int64_t in, F&& value) {
    if (once(in)) to.set(key, value());
}
Json truth() { return Json::fromBool(once(2)); }
Json word(const char* s) { return Json::string(s); }

Json body(int i, bool meshes) {
    Json b = Json::object();
    b.set("id", Json::string("b" + std::to_string(i)));
    const int64_t shape = pick(0, meshes ? 4 : 3);
    static const char* const shapes[] = {"box", "box", "sphere", "capsule", "mesh"};
    const bool mesh = shape == 4;
    if (shape > 0) b.set("shape", word(shapes[shape]));
    static const char* const motions[] = {"static", "dynamic", "kinematic"};
    if (mesh) b.set("motion", word(motions[pick(0, 1)]));
    else maybe(b, "motion", 2, [] { return word(motions[pick(0, 2)]); });
    Json at = Json::array();
    at.push(num(-9000, 9000));
    at.push(num(0, 9000));
    at.push(num(-9000, 9000));
    b.set("position", at);
    maybe(b, "velocity", 3, [] { return three(-5000, 5000); });
    maybe(b, "angularVelocity", 3, [] { return three(-5000, 5000); });
    maybe(b, "linearDamping", 4, [] { return num(0, 2000); });
    maybe(b, "angularDamping", 4, [] { return num(0, 2000); });
    maybe(b, "sleep", 4, truth);
    maybe(b, "bullet", mesh ? 9 : 4, truth);
    maybe(b, "sensor", 8, truth);
    maybe(b, "axis", 3, [] { return three(-1000, 1000); });
    maybe(b, "angle", 2, [] { return num(-3000, 3000); });
    maybe(b, "color", 4, [] { return three(0, 1000); });
    maybe(b, "density", 4, [] { return num(10, 5000000); });
    maybe(b, "friction", 4, [] { return num(0, 2000); });
    maybe(b, "restitution", 4, [] { return num(0, 1000); });
    maybe(b, "collisionGroup", 6, [] { return Json::number(pick(-3, 3)); });
    maybe(b, "userData", 6, [] { return Json::number(pick(0, 90000)); });
    maybe(b, "hitEvents", 6, truth);
    maybe(b, "sound", 6, [] { return word("clang"); });
    maybe(b, "size", 2, [] { return three(20, 3000); });
    maybe(b, "radius", 2, [] { return num(10, 2000); });
    maybe(b, "halfHeight", 2, [] { return num(10, 2000); });
    if (!mesh) return b;
    Json points = Json::array(), corners = Json::array();
    for (int k = 0; k < 4; ++k) {
        Json p = Json::array();
        for (int c = 0; c < 3; ++c) p.push(Json::number(k == c + 1 ? 1.5 : 0.0, 3));
        points.push(p);
    }
    for (int c : {0, 2, 1, 0, 1, 3, 0, 3, 2, 1, 2, 3}) corners.push(Json::number(int64_t(c)));
    b.set("vertices", points);
    b.set("indices", corners);
    if (!once(6)) b.set("meshMass", num(500, 5000));
    if (!once(6)) b.set("meshInertia", num(100, 2000));
    maybe(b, "meshPairs", 2, truth);
    maybe(b, "meshCCD", 2, truth);
    static const char* const ends[] = {"hold", "stop", "continue", "none"};
    maybe(b, "meshImpactPolicy", 3, [] { return word(ends[pick(0, 20) == 0 ? 3 : pick(0, 2)]); });
    maybe(b, "meshImpactLimit", 3, [] { return Json::number(once(20) ? int64_t(300) : pick(1, 256)); });
    return b;
}

Json joint(int bodies) {
    static const char* const kinds[] = {"distance", "hinge", "slider", "ball", "fixed"};
    Json j = Json::object();
    const int64_t a = pick(0, bodies - 1), b = once(12) ? a : (a + 1) % bodies;
    j.set("a", Json::string("b" + std::to_string(a)));
    j.set("b", Json::string("b" + std::to_string(b)));
    const int64_t kind = pick(0, 4);
    if (kind > 0 || once(2)) j.set("kind", word(kinds[kind]));
    maybe(j, "anchorA", 2, [] { return three(-1000, 1000); });
    maybe(j, "anchorB", 2, [] { return three(-1000, 1000); });
    maybe(j, "pivot", 2, [] { return three(-3000, 3000); });
    maybe(j, "axis", 2, [] {
        if (!once(4)) return three(-1000, 1000);
        Json way = Json::array();   // against the axis of a joint of its own
        const bool x = once(2);
        way.push(Json::number(x ? -1.0 : 0.0, 1));
        way.push(Json::number(0.0, 1));
        way.push(Json::number(x ? 0.0 : -1.0, 1));
        return way;
    });
    maybe(j, "value", 2, [] { return num(-1500, 1500); });
    maybe(j, "length", 2, [] { return num(10, 4000); });
    maybe(j, "collide", 3, truth);
    maybe(j, "limits", 2, [] { return two(-3000, 3000); });
    maybe(j, "cone", 2, [] { return num(0, 3000); });
    maybe(j, "twist", 2, [] { return two(-3000, 3000); });
    maybe(j, "motor", 3, [] {
        Json m = Json::object();
        maybe(m, "speed", 2, [] { return num(-5000, 5000); });
        maybe(m, "maxTorque", 2, [] { return num(0, 90000); });
        maybe(m, "maxForce", 2, [] { return num(0, 90000); });
        return m;
    });
    maybe(j, "spring", 3, [] {
        Json s = Json::object();
        maybe(s, "hertz", 2, [] { return num(0, 9000); });
        maybe(s, "damping", 2, [] { return num(0, 2000); });
        maybe(s, "target", 2, [] { return num(-3000, 3000); });
        return s;
    });
    return j;
}

Json scene(bool meshes) {
    Json s = Json::object();
    maybe(s, "tickRate", 4, [] { return Json::number(pick(10, 240)); });
    maybe(s, "substeps", 4, [] { return Json::number(pick(1, 8)); });
    maybe(s, "gravity", 4, [] { return three(-10000, 10000); });
    maybe(s, "maxBodies", 20, [] { return Json::number(pick(1, 9)); });
    Json bodies = Json::array(), joints = Json::array();
    const int n = int(pick(2, 7));
    for (int i = 0; i < n; ++i) bodies.push(body(once(60) ? 0 : i, meshes));
    for (int64_t k = pick(0, 4); k > 0; --k) joints.push(joint(n));
    s.set("bodies", bodies);
    if (!once(9)) s.set("joints", joints);
    if (once(2)) return s;
    return broken(s, once(3) ? 60 : 400);
}

void place(b3BodyId body) {
    const auto t = b3Body_GetTransform(body);
    const auto v = b3Body_GetLinearVelocity(body), w = b3Body_GetAngularVelocity(body);
    for (float x : {t.p.x, t.p.y, t.p.z, t.q.v.x, t.q.v.y, t.q.v.z, t.q.s, v.x, v.y, v.z, w.x, w.y, w.z, b3Body_GetMass(body)}) add(x);
}

int made, refused;
void worlds() {
    for (int i = 0; i < 1500; ++i) {
        const Json file = scene(false);
        try {
            physics::World w(file);
            for (size_t k = 0; k < w.joints().size(); ++k) add(w.jointValue(k));
            for (int t = 0; t < 8; ++t) w.step();
            for (const auto& o : w.objects()) {
                add(o.shape);
                for (float x : {o.size.x, o.size.y, o.size.z, o.color.x, o.color.y, o.color.z}) add(x);
                place(o.body);
            }
            for (size_t k = 0; k < w.joints().size(); ++k) {
                add(w.joints()[k].kind);
                add(uint64_t(w.joints()[k].a << 8 | w.joints()[k].b));
                add(w.jointValue(k));
            }
            add(w.trajectoryHash());
            ++made;
        } catch (const JsonError& e) {
            add(std::string(e.what()));
            ++refused;
        }
    }
}

void scenes() {
    for (int i = 0; i < 1500; ++i) {
        const Json file = scene(true);
        const auto load = once(5) ? physics::Scene::Load::StaticOnly : physics::Scene::Load::All;
        try {
            const auto s = physics::Scene::fromJson(file, load);
            for (int t = 0; t < 8; ++t) s->step();
            add(uint64_t(s->bodyCount()));
            for (int k = 0; k < 7; ++k) {
                const auto h = s->find("b" + std::to_string(k));
                add(uint64_t(h));
                if (h) place(s->native(h));
            }
            ++made;
        } catch (const JsonError& e) {
            add(std::string(e.what()));
            ++refused;
        }
    }
}

// A lumpy ball of triangles, a plate or a single triangle.
void mesh(physics::BodyDesc& d, int64_t what) {
    if (what == 0) {
        d.vertices = {{-0.9f, 0, -0.9f}, {0.9f, 0, -0.9f}, {0, part_num(-300, 300), 0.9f}};
        d.indices = {0, 2, 1};
        return;
    }
    const int side = what == 1 ? 2 : int(pick(3, 5));
    if (what == 1) {
        for (int k = 0; k < 9; ++k) d.vertices.push_back({float(k % 3) - 1, part_num(-100, 100), float(k / 3) - 1});
        for (int y = 0; y < side; ++y)
            for (int x = 0; x < side; ++x)
                for (int c : {0, 3, 1, 1, 3, 4}) d.indices.push_back(y * 3 + x + c);
        return;
    }
    d.vertices = {{0, 0.5f, 0}, {0, -0.5f, 0}};
    for (int k = 0; k < side; ++k) {
        const float a = 6.2831853f * float(k) / float(side), r = part_num(300, 800);
        d.vertices.push_back({r * std::cos(a), part_num(-150, 150), r * std::sin(a)});
    }
    for (int k = 0; k < side; ++k) {
        const int a = 2 + k, b = 2 + (k + 1) % side;
        for (int i : {0, b, a, 1, a, b}) d.indices.push_back(i);
    }
}

void sweeps() {
    using namespace physics;
    for (int i = 0; i < 400; ++i) {
        SceneConfig c;
        c.gravity = {0, once(2) ? 0 : -9.81f, 0};
        c.substeps = int(pick(1, 4));
        c.tickRate = int(pick(10, 60));
        Scene s(c);
        std::vector<BodyHandle> all;
        std::vector<BodyDesc> made_of;
        for (int64_t k = pick(2, 6); k > 0; --k) {
            BodyDesc d;
            d.position = {part_num(-3000, 3000), part_num(-3000, 3000), part_num(-3000, 3000)};
            const auto axis = b3Normalize({part_num(1, 900), part_num(-900, 900), part_num(-900, 900)});
            d.rotation = b3MakeQuatFromAxisAngle(axis, part_num(0, 3000));
            const float fast = once(3) ? 60.f : 12.f;
            d.linearVelocity = {-d.position.x * fast, -d.position.y * fast, -d.position.z * fast};   // to the middle
            d.angularVelocity = {part_num(-9000, 9000), part_num(-9000, 9000), part_num(-9000, 9000)};
            d.friction = part_num(0, 900);
            d.restitution = once(2) ? 0 : part_num(0, 1000);
            d.meshPairs = d.meshCCD = true;
            if (once(3)) {
                d.shape = ShapeKind(pick(0, 2));
                d.meshPairs = d.meshCCD = false;
                d.radius = part_num(100, 500);
                d.halfHeight = part_num(100, 500);
                d.size = {part_num(100, 1500), part_num(100, 1500), part_num(100, 1500)};
                d.motion = Motion(pick(0, 2));
                d.bullet = once(3);
                d.density = part_num(1000, 100000);
            } else {
                d.shape = ShapeKind::Mesh;
                mesh(d, pick(0, 2));
                d.motion = once(4) ? Motion::Static : Motion::Dynamic;
                d.meshMass = part_num(500, 9000);
                d.meshInertia = part_num(100, 4000);
                d.meshImpactLimit = int(pick(1, once(2) ? 2 : 16));
                d.meshImpactPolicy = MeshImpactPolicy(pick(1, 3));
            }
            if (d.motion == Motion::Static) d.linearVelocity = d.angularVelocity = {0, 0, 0};
            all.push_back(s.create(d));
            made_of.push_back(d);
        }
        for (int t = 0; t < 8; ++t) {
            for (size_t k = 0; k < all.size(); ++k) {
                if (!all[k] || made_of[k].shape != ShapeKind::Mesh || !once(4)) continue;
                for (auto& v : made_of[k].vertices) v = {v.x * part_num(700, 1500), v.y + part_num(-200, 200), v.z * part_num(700, 1500)};
                add(uint64_t(s.replaceMesh(all[k], made_of[k].vertices, made_of[k].indices)));
            }
            s.step();
            for (const auto& e : s.meshImpacts()) {
                ++made;
                add(uint64_t(e.a) << 32 | e.b);
                add(uint64_t(e.exhaustedA) << 8 | uint64_t(e.exhaustedB));
                for (float x : {e.point.x, e.point.y, e.point.z, e.normal.x, e.normal.y, e.normal.z, e.impulse.x, e.impulse.y, e.impulse.z, e.fraction}) add(x);
            }
            for (const auto& e : s.moved()) add(uint64_t(e.body) << 1 | uint64_t(e.fellAsleep));
            for (const auto h : all) if (h) place(s.native(h));
        }
    }
}

int wrong;
void part_of(const char* what, void (*run)(), uint64_t want) {
    state = 5;
    sum = 0;
    made = refused = 0;
    run();
    if (sum == want) return;
    std::printf("%s: %016llx instead of %016llx, %d made and %d refused\n", what, (unsigned long long)sum, (unsigned long long)want, made, refused);
    ++wrong;
}

} // namespace

int main() {
    part_of("worlds", worlds, 0x5e29d06c7af3528c);
    // Of ten files with two faults the old code told the one that only Box3D finds, as it made each body before it read the next; the others are the same.
    part_of("scenes", scenes, 0x372d87419602bbd8);
    // Where several triangles meet at once and equally near to the middle, the old code took the one that the tree of Box3D gave first; the digest is that of
    // the old code with the first by number instead, as it is now.
    part_of("sweeps", sweeps, 0x223bbf4ed62de0cb);
    return wrong;
}
