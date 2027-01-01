// The end of Scene::step() for meshes with meshCCD: engine/fledge/mesh_sweep.fdg goes through their ways, this answers what it asks Box3D.
#include "MeshSweep.h"
#include "Scene.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <array>
#include <cstring>

namespace nemi::physics {
namespace {

using namespace nemi::fledge::detail;

[[maybe_unused]] constexpr size_t kBodyNumbers = 23, kBodyCounts = 7, kImpactNumbers = 14, kTalk = 48;   // in mesh_sweep.fdg

struct Mesh {
    b3BodyId id;
    b3ShapeId shape;
    MeshSweepState* state;
};
struct Obstacle {   // a simple body that moved in this step
    b3BodyId id;
    b3ShapeId shape;
    b3Transform start;
    const b3WorldTransform* samples;
    const b3CurveSample* curve;
};
// What the step of the solver told of the ways of the bodies, by their number in Box3D.
struct Traces {
    const std::vector<b3WorldTransform*>& poses;
    const std::vector<b3CurveSample*>& curves;
    const std::vector<b3WorldTransform>& starts;
    int intervals;
};

}   // namespace

struct SceneSweep {   // answers `Questions` of mesh_sweep.fdg
    Scene& scene;
    const Traces& traces;
    std::vector<Mesh> meshes;
    std::vector<Obstacle> obstacles;
    std::vector<b3ShapeId> still;
    std::vector<int> firsts;        // corner of each mesh in `from`
    std::vector<b3Vec3> from, to;
    b3ShapeProxy proxy{};
    std::array<float, kTalk> talk{};

    b3Vec3 vec(size_t at) const { return {talk[at], talk[at + 1], talk[at + 2]}; }
    b3Quat quat(size_t at) const { return {vec(at), talk[at + 3]}; }
    void put(size_t at, b3Vec3 v) { talk[at] = v.x, talk[at + 1] = v.y, talk[at + 2] = v.z; }
    void put(size_t at, b3Quat q) { put(at, q.v), talk[at + 3] = q.s; }
    void put(size_t at, const b3Transform& t) { put(at, t.p), put(at + 3, t.q); }

    void collect() {
        for (auto& cell : scene.slots_) {
            const auto* body = scene.ecs_.tryGetConst<SceneBody>(cell.entity);
            if (!body || cell.mesh || body->motion == Motion::Static || !b3Body_IsEnabled(body->id)) continue;
            b3ShapeId shape = b3_nullShapeId;
            if (b3Body_GetShapes(body->id, &shape, 1) != 1 || b3Shape_IsSensor(shape)) continue;
            const size_t k = size_t(body->id.index1) - 1;
            obstacles.push_back({body->id, shape, k < traces.starts.size() ? traces.starts[k] : b3Body_GetTransform(body->id),
                                 traces.poses.empty() ? nullptr : traces.poses[k], traces.curves.empty() ? nullptr : traces.curves[k]});
        }
    }
    void tell(const Obstacle& o) {
        const auto box = b3Shape_GetAABB(o.shape);
        put(0, b3Body_GetLocalCenter(o.id));
        put(3, o.start);
        put(10, b3Body_GetTransform(o.id));
        put(17, box.lowerBound);
        put(20, box.upperBound);
        talk[23] = o.samples ? float(traces.intervals) : 0;
        talk[24] = o.curve && o.samples ? o.curve->stopFraction : 0;
        talk[25] = o.curve != nullptr;
    }
    void closest(int points) {
        const b3Vec3 a[3] = {vec(0), vec(3), vec(6)}, b[3] = {vec(9), vec(12), vec(15)};
        b3DistanceInput input{};
        input.proxyA = {a, 3, 0};
        input.proxyB = {b, points, 0};
        input.transform = b3Transform_identity;
        b3SimplexCache cache{};
        const auto found = b3ShapeDistance(&input, &cache, nullptr, 0);
        talk[0] = found.distance;
        put(1, found.pointA);
        put(4, found.pointB);
    }
    int32_t meet() {
        const b3Vec3 corners[3] = {vec(31), vec(34), vec(37)};
        b3TOIInput input{};
        input.proxyA = proxy;
        input.proxyB = {corners, 3, talk[40]};
        input.sweepA = {vec(0), vec(3), vec(6), quat(9), quat(13)};
        input.sweepB = {{}, vec(17), vec(20), quat(23), quat(27)};
        input.maxFraction = talk[41];
        const auto hit = b3TimeOfImpact(&input);
        talk[42] = hit.fraction;
        return hit.state == b3_toiStateSeparated ? 0 : hit.state == b3_toiStateHit ? 1 : 2;
    }
    void publish(b3BodyId body, b3Transform pose) {
        b3Body_SetTransform(body, pose.p, pose.q);
        b3Body_SetAwake(body, true);
        const auto id = Scene::handleOf(body);
        const auto moved = std::find_if(scene.moved_.begin(), scene.moved_.end(), [id](const MoveEvent& e) { return e.body == id; });
        if (moved == scene.moved_.end()) scene.moved_.push_back({id, false});
        else *moved = {id, false};
    }
    // The shape goes only as far as `from` has it now; the next tick tries the rest.
    void shorten(size_t k) {
        auto& s = *meshes[k].state;
        const std::vector<b3Vec3> clipped(from.begin() + firsts[k], from.begin() + firsts[k] + std::ptrdiff_t(s.vertices.size()));
        const auto before = s.previous;
        auto target = s.vertices;
        const auto h = Scene::handleOf(meshes[k].id);
        if (scene.replaceMesh(h, clipped, s.indices) || scene.replaceMesh(h, before, s.indices)) s.deferred = std::move(target);
    }

    static int32_t ask(void* self, int32_t what, int32_t a, int32_t b) {
        auto& w = *static_cast<SceneSweep*>(self);
        switch (what) {
        case 0:
            w.put(0, b3Body_GetLinearVelocity(w.meshes[size_t(a)].id));
            w.put(3, b3Body_GetAngularVelocity(w.meshes[size_t(a)].id));
            w.talk[6] = b3Body_GetWorldInverseRotationalInertia(w.meshes[size_t(a)].id).cx.x;
            return 0;
        case 1: b3Body_SetTransform(w.meshes[size_t(a)].id, w.vec(0), w.quat(3)); return 0;
        case 2: b3Body_ApplyLinearImpulse(w.meshes[size_t(a)].id, w.vec(0), w.vec(3), true); return 0;
        case 3:
            b3Body_SetLinearVelocity(w.meshes[size_t(a)].id, b3Vec3_zero);
            b3Body_SetAngularVelocity(w.meshes[size_t(a)].id, b3Vec3_zero);
            return 0;
        case 4: return b3Shape_CanSweepMeshPair(w.meshes[size_t(a)].shape, w.meshes[size_t(b)].shape);
        case 5: w.closest(b); return 0;
        case 6: w.collect(); return int32_t(w.obstacles.size());
        case 7: w.tell(w.obstacles[size_t(a)]); return 0;
        case 8: {
            const auto& o = w.obstacles[size_t(a)];
            w.put(0, o.samples[b]);
            w.put(7, o.curve ? o.curve[b].bend : b3Vec3{});
            return 0;
        }
        case 9: return b3Shape_GetMeshGuardProxy(w.meshes[size_t(a)].shape, w.obstacles[size_t(b)].shape, &w.proxy);
        case 10: {
            const auto filter = b3Shape_GetFilter(w.meshes[size_t(a)].shape);
            w.still.clear();
            b3World_OverlapAABB_Static(w.scene.world(), {w.vec(0), w.vec(3)}, {filter.categoryBits, filter.maskBits, 0, nullptr},
                                       [](b3ShapeId shape, void* list) { static_cast<std::vector<b3ShapeId>*>(list)->push_back(shape); return true; }, &w.still);
            return int32_t(w.still.size());
        }
        case 11:
            w.put(0, b3Body_GetTransform(b3Shape_GetBody(w.still[size_t(b)])));
            return b3Shape_GetMeshGuardProxy(w.meshes[size_t(a)].shape, w.still[size_t(b)], &w.proxy);
        case 12: return w.meet();
        case 13: {
            const b3Sweep sweep{w.vec(0), w.vec(3), w.vec(6), w.quat(9), w.quat(13)};
            w.publish(w.obstacles[size_t(a)].id, b3GetSweepTransform(&sweep, 0));
            return 0;
        }
        case 14: w.publish(w.meshes[size_t(a)].id, {w.vec(0), w.quat(3)}); return 0;
        case 15: w.shorten(size_t(a)); return 0;
        default: {
            const auto turn = b3ComputeCosSin(w.talk[0]);
            w.talk[0] = turn.sine;
            w.talk[1] = turn.cosine;
            return 0;
        }
        }
    }
};

void Scene::finishMeshSweeps(const std::vector<b3WorldTransform*>& traces, const std::vector<b3CurveSample*>& curves,
                             const std::vector<b3WorldTransform>& starts, int intervals) {
    const Traces told{traces, curves, starts, intervals};
    SceneSweep w{*this, told, {}, {}, {}, {}, {}, {}, {}, {}};
    std::vector<float> numbers;
    std::vector<int32_t> counts, indices;
    meshImpacts_.clear();
    for (auto& cell : slots_) {
        const auto* body = ecs_.tryGetConst<SceneBody>(cell.entity);
        if (!body || !ecs_.tryGetConst<MeshSweepState>(cell.entity)) continue;
        auto* s = ecs_.tryGet<MeshSweepState>(cell.entity);
        if (s->indices.empty() || !b3Body_IsEnabled(body->id)) continue;
        b3ShapeId shape = b3_nullShapeId;
        if (b3Body_GetShapes(body->id, &shape, 1) != 1) continue;
        const auto end = b3Body_GetTransform(body->id);
        const auto v = b3Body_GetLinearVelocity(body->id), spin = b3Body_GetAngularVelocity(body->id);
        const auto& a = s->start;
        numbers.insert(numbers.end(), {a.p.x, a.p.y, a.p.z, a.q.v.x, a.q.v.y, a.q.v.z, a.q.s, end.p.x, end.p.y, end.p.z, end.q.v.x, end.q.v.y, end.q.v.z, end.q.s,
                                       body->motion == Motion::Dynamic ? 1.f / b3Body_GetMass(body->id) : 0.f, b3Shape_GetRestitution(shape), b3Shape_GetFriction(shape),
                                       v.x, v.y, v.z, spin.x, spin.y, spin.z});
        const bool edited = !s->previous.empty();
        const auto& before = edited ? s->previous : s->vertices;
        counts.insert(counts.end(), {int32_t(w.to.size()), int32_t(s->vertices.size()), int32_t(indices.size()), int32_t(s->indices.size()), edited,
                                     s->meshImpactLimit, int32_t(s->meshImpactPolicy)});
        w.firsts.push_back(int(w.to.size()));
        w.from.insert(w.from.end(), before.begin(), before.end());
        w.to.insert(w.to.end(), s->vertices.begin(), s->vertices.end());
        indices.insert(indices.end(), s->indices.begin(), s->indices.end());
        w.meshes.push_back({body->id, shape, s});
    }
    if (w.meshes.size() > 1) {
        const ThreadMemory memory;
        const auto found = nemi_fdg_mesh_sweep({SceneSweep::ask, &w}, items(std::span(w.talk)), items(std::span(numbers)), items(std::span(counts)), items(std::span(w.from)), items(std::span(w.to)),
                                               items(std::span(indices)), b3World_GetRestitutionThreshold(world()), dt(), B3_LINEAR_SLOP);
        const auto vec = [](const float* x) { return b3Vec3{x[0], x[1], x[2]}; };
        for (size_t k = 0; k < size_t(found.len); k += kImpactNumbers) {
            const float* x = found.ptr + k;
            meshImpacts_.push_back({handleOf(w.meshes[size_t(x[0])].id), handleOf(w.meshes[size_t(x[1])].id), vec(x + 2), vec(x + 5), vec(x + 8), x[11],
                                    MeshImpactPolicy(int(x[12])), MeshImpactPolicy(int(x[13]))});
        }
    }
    ecs_.eachExisting<MeshSweepState>([](Entity, MeshSweepState& s) { s.previous.clear(); });
}

float meshSweep(const b3Vec3* p, const b3Vec3* q, float skin, b3Vec3& axis) {
    const SmallMemory memory;
    float found[4];
    nemi_fdg_mesh_meet(items(std::span(p, 6)), items(std::span(q, 6)), skin, items(std::span(found)));
    axis = {found[0], found[1], found[2]};
    return found[3];
}

b3Vec3 meshImpactImpulse(b3Vec3 relative, b3Vec3 normal, b3Vec3 ra, b3Vec3 rb, float invMass, float invA, float invB, float bounce, float friction) {
    const b3Vec3 rows[4] = {relative, normal, ra, rb};
    b3Vec3 impulse;
    const SmallMemory memory;
    nemi_fdg_mesh_bounce(items(std::span(rows)), invMass, invA, invB, bounce, friction, items(std::span(&impulse.x, 3)));
    return impulse;
}

}   // namespace nemi::physics
