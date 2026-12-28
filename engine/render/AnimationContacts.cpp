#include "RigParts.h"

// Contacts are in Fledge: engine/fledge/touch.fdg.
namespace nemi::render {
namespace {
TouchHit answer(const IKHit& hit, bool found) { return {hit.surface, given(hit.point), given(hit.normal), hit.depth, found}; }

bool taken(const TouchHit& from, IKHit& to) {
    if (from.found) to = {engineVector(from.point), engineVector(from.normal), from.depth, from.surface};
    return from.found;
}

const AnimationEnvironment& around(void* x) { return *static_cast<const AnimationEnvironment*>(x); }
} // namespace

bool ikRayBox(float3 start, float3 end, float3 lo, float3 hi, const mat4& transform, IKHit& hit) {
    return taken(nemi_fdg_touch_ray_box(given(start), given(end), given(lo), given(hi), given(transform)), hit);
}

bool ikSphereOBB(float3 center, float radius, float3 lo, float3 hi, const mat4& transform, IKHit& hit) {
    return taken(nemi_fdg_touch_ball_turned_box(given(center), radius, given(lo), given(hi), given(transform)), hit);
}

bool ikSpherePlane(float3 center, float radius, float3 point, float3 normal, IKHit& hit) {
    return taken(nemi_fdg_touch_ball_plane(given(center), radius, given(point), given(normal)), hit);
}

bool ikSphereBox(float3 center, float radius, float3 lo, float3 hi, IKHit& hit) {
    return taken(nemi_fdg_touch_ball_box(given(center), radius, given(lo), given(hi)), hit);
}

bool ikSphereSphere(float3 center, float radius, float3 obstacle, float obstacleRadius, IKHit& hit) {
    return taken(nemi_fdg_touch_ball_ball(given(center), radius, given(obstacle), obstacleRadius), hit);
}

TouchHost TouchCalls::host() const {
    TouchHost h{};
    h.host = given(environment ? environment->modelToWorld : mat4{});
    if (!environment) return h;
    h.known = true;
    h.sees = bool(environment->raycast);
    h.feels = bool(environment->sphereContact);
    h.moves = bool(environment->surfaceTransform);
    return h;
}

fl_fn_vec3_vec3__TouchHit TouchCalls::ray() const {
    return {[](void* x, vec3 start, vec3 end) {
                IKHit hit;
                const bool found = around(x).raycast(engineVector(start), engineVector(end), hit);
                return answer(hit, found);
            }, const_cast<AnimationEnvironment*>(environment)};
}

fl_fn_vec3_f32__TouchHit TouchCalls::ball() const {
    return {[](void* x, vec3 center, float radius) {
                IKHit hit;
                const bool found = around(x).sphereContact(engineVector(center), radius, hit);
                return answer(hit, found);
            }, const_cast<AnimationEnvironment*>(environment)};
}

fl_fn_u64__TouchFrame TouchCalls::surface() const {
    return {[](void* x, uint64_t id) {
                mat4 frame;
                const bool found = around(x).surfaceTransform(id, frame);
                return TouchFrame{given(frame), found};
            }, const_cast<AnimationEnvironment*>(environment)};
}

std::vector<TouchThing> thingsOf(const TouchParts& parts, const AnimationParameters& p) {
    std::vector<TouchThing> out = parts.things;
    for (size_t i = 0; i < out.size(); ++i) out[i].place = vectorOf(p, parts.places[i], out[i].place);
    return out;
}

AnimationContactReport AnimationContacts::report(const Model&, const AnimationParameters& p, const Pose& pose, const std::vector<mat4>& world,
                                                 const AnimationContactState& state) const {
    if (!state.active) return {};
    const SmallMemory memory;
    const TouchCalls calls(p);
    const std::vector<TouchThing> things = thingsOf(*parts_, p);
    return value(nemi_fdg_touch_report(parts_->rules, items(std::span(parts_->feet)), items(std::span(parts_->rods)), items(std::span(things)),
                                       items(std::span(parts_->masses)), calls.host(), calls.ray(), calls.ball(), calls.surface(), rows(pose),
                                       items(std::span(world)), items(std::span(state.feet))));
}
} // namespace nemi::render
