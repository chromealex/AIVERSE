// Calls the camera_*.fdg of this folder for the headers engine/render/Camera*.h and engine/gameplay/Camera.h, ThirdPersonCamera.h.
#include "engine/render/CameraDirector.h"
#include "engine/render/CameraEdgeScroll.h"
#include "engine/render/CameraLensPhysics.h"
#include "engine/render/CameraSphereOrbit.h"
#include "engine/gameplay/Camera.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::lib::gameplay::camera {
using namespace fledge::detail;
namespace {

static_assert(offsetof(BoomProfile, returnWhileMoving) == offsetof(::BoomProfile, rests_moving) &&
              offsetof(BoomProfile, headingResponse) == offsetof(::BoomProfile, heading));
static_assert(offsetof(BoomState, from) == offsetof(::BoomState, from) && offsetof(BoomState, orbit) == offsetof(::BoomState, orbit));
static_assert(offsetof(BoomInput, moving) == offsetof(::BoomInput, moving) && offsetof(BoomPose, occluded) == offsetof(::BoomPose, hidden));

using Profile = ::BoomProfile;
using State = ::BoomState;

Profile flat(const BoomProfile& p) { return std::bit_cast<Profile>(p); }

fl_arr_BoomEntry flat(const ProfileStack& stack) {
    static_assert(sizeof(ProfileStack::Entry) == sizeof(BoomEntry));
    return {reinterpret_cast<BoomEntry*>(const_cast<ProfileStack::Entry*>(stack.entries.data())), int64_t(stack.entries.size())};
}

} // namespace

bool constrain(Pose& p, const Limits& l) {
    const GroundMove m = nemi_fdg_camera_within(std::bit_cast<GroundPose>(p), std::bit_cast<GroundLimits>(l));
    if (m.good) p = std::bit_cast<Pose>(m.pose);
    return m.good;
}

bool advance(Pose& current, Pose target, const Limits& limits, float delta, float response) {
    const GroundMove m = nemi_fdg_camera_nearer(std::bit_cast<GroundPose>(current), std::bit_cast<GroundPose>(target), std::bit_cast<GroundLimits>(limits), delta, response);
    if (m.good) current = std::bit_cast<Pose>(m.pose);
    return m.good;
}

bool valid(const BoomProfile& p) { return nemi_fdg_camera_boom_fits(flat(p)); }

V3 forwardFrom(float yaw, float pitch) { return std::bit_cast<V3>(nemi_fdg_camera_boom_ahead(yaw, pitch)); }

BoomProfile effective(const BoomState& s, const ProfileStack& stack, const BoomProfile& base) {
    return std::bit_cast<BoomProfile>(nemi_fdg_camera_boom_profile(std::bit_cast<State>(s), flat(stack), flat(base)));
}

bool pushProfile(ProfileStack& stack, BoomState& s, const BoomProfile& base, uint32_t id, const BoomProfile& p) {
    if (!nemi_fdg_camera_boom_takes(flat(stack), id, flat(p))) return false;
    s.from = effective(s, stack, base);
    s.blend = 0;
    stack.entries.push_back({id, p});
    return true;
}

bool popProfile(ProfileStack& stack, BoomState& s, const BoomProfile& base, uint32_t id) {
    const auto it = std::find_if(stack.entries.begin(), stack.entries.end(), [id](const auto& e) { return e.id == id; });
    if (it == stack.entries.end()) return false;
    s.from = effective(s, stack, base);
    s.blend = 0;
    stack.entries.erase(it);
    return true;
}

bool updateBoom(BoomState& state, const BoomProfile& base, const ProfileStack& stack, const BoomInput& in, const SweepQuery& sweep, BoomPose& out) {
    const auto asked = [](void* env, vec3 from, vec3 along, float most, float radius) {
        return (*static_cast<const SweepQuery*>(env))({from.x, from.y, from.z}, {along.x, along.y, along.z}, most, radius);
    };
    const BoomStep step = nemi_fdg_camera_boom_step(std::bit_cast<State>(state), flat(base), flat(stack), stack.blendSeconds, std::bit_cast<::BoomInput>(in),
                                                    !sweep, {asked, const_cast<SweepQuery*>(&sweep)});
    if (!step.good) return false;
    state = std::bit_cast<BoomState>(step.state);
    out = std::bit_cast<BoomPose>(step.pose);
    return true;
}

} // namespace nemi::lib::gameplay::camera

namespace nemi::render {
using namespace fledge::detail;
namespace {

static_assert(offsetof(CameraFollowSettings, fov) == offsetof(FollowSettings, fov) && offsetof(CameraFollowSettings, projection) == offsetof(FollowSettings, projection) &&
              offsetof(CameraFollowSettings, maxLookAhead) == offsetof(FollowSettings, most_ahead) && offsetof(CameraFollowSettings, fogFollow) == offsetof(FollowSettings, fog));
static_assert(offsetof(CameraFollowInput, dt) == offsetof(FollowSeen, dt) && offsetof(CameraFollowInput, focusHeight) == offsetof(FollowSeen, own_height));
static_assert(offsetof(CameraFollow::State, appliedZoom) == offsetof(FollowState, zoom_given) && offsetof(CameraFollow::State, haveLast) == offsetof(FollowState, moved));
static_assert(offsetof(SphereOrbitState, dir_) == offsetof(PlanetOrbit, to) && offsetof(SphereOrbitState, frame_) == offsetof(PlanetOrbit, origin) &&
              offsetof(SphereOrbitState, systemW_) == offsetof(PlanetOrbit, system) && offsetof(SphereOrbitState, transition_) == offsetof(PlanetOrbit, moving));
static_assert(offsetof(SphereOrbitInput, systemExtent) == offsetof(PlanetSeen, system_size) && offsetof(CameraEdgeScroll, speed) == 8);
static_assert(offsetof(CameraLensValues, focusMetres) == offsetof(RealLens, focus) && offsetof(CameraLensValues, cocMm) == offsetof(RealLens, circle));
static_assert(offsetof(CameraDepthOfFieldPlan, blurRadiusAtInfinityPx) == offsetof(SharpDepth, blur) && offsetof(CameraDepthOfFieldPlan, farInfinite) == offsetof(SharpDepth, endless));
static_assert(offsetof(CameraRigAsk, offset) == offsetof(RigAsk, offset) && offsetof(CameraRigAsk, trackTarget) == offsetof(RigAsk, looks) &&
              offsetof(CameraRigPose, position) == offsetof(RigPose, place));
static_assert(offsetof(CameraShakeOffset, active) == offsetof(ShakeAt, active) && offsetof(CameraRailSample, valid) == offsetof(RailSpot, good));

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
vec4 flat(quat q) { return {q.x, q.y, q.z, q.w}; }
float3 value(vec3 v) { return {v.x, v.y, v.z}; }
FollowSettings flat(const CameraFollowSettings& c) { return std::bit_cast<FollowSettings>(c); }

// The points of a rail as Fledge reads them, on the stack.
struct Rail {
    std::array<vec3, 8> points{};
    RailWay way;

    explicit Rail(const CameraRailComponent& r) {
        const int count = cameraRailCount(r);
        for (int i = 0; i < count; ++i) points[size_t(i)] = flat(cameraRailPoint(r, i));
        way = {r.duration.toDouble(), count, r.loop, r.constantSpeed, uint8_t(r.interpolation), uint8_t(r.ease)};
    }
    fl_arr_vec3 list() { return {points.data(), 8}; }
};

RigShot shot(const Camera& c) { return {flat(c.rotation), flat(c.position), c.fovY, c.orthoHalfHeight(), c.zNear, c.zFar}; }

void take(SphereOrbitState& s, const PlanetOrbit& o) { s = std::bit_cast<SphereOrbitState>(o); }

} // namespace

// From above

float overheadDistanceFor(const CameraOverhead& c, float zoom) { return nemi_fdg_camera_overhead_distance(c.ortho, c.fovY, zoom); }

bool applyOverheadCamera(const CameraOverhead& c, Camera& cam, float viewHeightPx) {
    if (!c.present) return false;
    cam.designAspect = c.designAspect;
    cam.ortho = c.ortho;
    cam.pitch = c.pitch;
    cam.yaw = c.yaw;
    cam.fovY = c.fovY;
    const OverheadZoom z = nemi_fdg_camera_overhead(c.ortho, c.fovY, c.zoom, c.zoomMin, c.zoomMax, c.pixelsPerCell, viewHeightPx,
                                                    {cam.distance, cam.minDistance, cam.maxDistance, false});
    cam.distance = z.distance;
    cam.minDistance = z.nearest;
    cam.maxDistance = z.farthest;
    return z.given;
}

float2 EdgeScrollPointer::sample(const CameraEdgeScroll& settings, float x, float y, float w, float h, float dt, bool enabled) {
    if (!enabled || w <= 0 || h <= 0 || x < 0 || y < 0 || x > w || y > h) {
        reset();
        return {};
    }
    const auto push = [&](float at, float size, Axis& axis) {
        const EdgePush p = nemi_fdg_camera_edge(at, size, settings.zonePx, settings.delaySeconds, settings.speed, dt, {axis.elapsed, axis.direction});
        axis = {p.wait.elapsed, p.wait.side};
        return p.push;
    };
    const float right = push(x, w, x_);
    return {right, -push(y, h, y_)};
}

// Following

void finishCameraFollow(CameraFollowSettings& cam) { cam = std::bit_cast<CameraFollowSettings>(nemi_fdg_camera_settings(flat(cam))); }

void cameraClipPlanes(Camera& cam) {
    const ClipPlanes p = nemi_fdg_camera_clip(cam.distance);
    cam.zNear = p.near_end;
    cam.zFar = p.far_end;
}

float cameraFogScale(const CameraFollowSettings& c) { return nemi_fdg_camera_fog(flat(c)); }

void CameraFollow::update(const CameraFollowSettings& c, const CameraFollowInput& in, Camera& cam) {
    const CameraStep step = nemi_fdg_camera_follow(flat(c), std::bit_cast<FollowSeen>(in), std::bit_cast<FollowState>(state_),
        {flat(cam.target), cam.distance, cam.pitch, cam.yaw, cam.fovY, cam.minDistance, cam.maxDistance, cam.zNear, cam.zFar, cam.ortho});
    state_ = std::bit_cast<State>(step.state);
    const FollowCamera& to = step.camera;
    cam.target = value(to.to);
    cam.distance = to.distance;
    cam.pitch = to.pitch;
    cam.yaw = to.yaw;
    cam.fovY = to.fov;
    cam.minDistance = to.nearest;
    cam.maxDistance = to.farthest;
    cam.zNear = to.near_end;
    cam.zFar = to.far_end;
    cam.ortho = to.flat;
}

Camera chaseCamera(float3 pos, float yawTurns, const CameraChaseSettings& s) {
    const ChaseLook look = nemi_fdg_camera_chase(flat(pos), yawTurns, s.lead, s.height);
    Camera c;
    c.target = value(look.to);
    c.distance = s.distance; c.pitch = s.pitch; c.yaw = look.yaw;
    c.fovY = s.fovY; c.zNear = s.zNear; c.zFar = s.zFar;
    return c;
}

float lerpTurns(float a, float b, float t) { return nemi_fdg_camera_between_turns(a, b, t); }

void CameraLook::motion(float dx, float dy, bool aiming) {
    const vec2 to = nemi_fdg_camera_look({yaw, pitch}, dx, dy, aiming ? settings.aimSensitivity : settings.sensitivity, settings.pitchLimit, settings.invertY);
    yaw = to.x;
    pitch = to.y;
}

Camera CameraLook::camera(float3 eye) const {
    constexpr float tau = 6.28318530718f;
    Camera c;
    c.distance = 1; c.pitch = -pitch * tau; c.yaw = yaw * tau + tau * 0.5f;
    c.target = eye + value(nemi_fdg_camera_ahead(yaw, pitch));
    c.fovY = settings.fovY; c.zNear = settings.zNear; c.zFar = settings.zFar;
    return c;
}

// Rigs

quat cameraLookRotation(float3 from, float3 to) { return std::bit_cast<quat>(nemi_fdg_camera_look_from(flat(from), flat(to))); }

CameraRigPose cameraRigPose(const CameraRigAsk& ask) { return std::bit_cast<CameraRigPose>(nemi_fdg_camera_pose(std::bit_cast<RigAsk>(ask))); }

CameraRigSettled cameraRigSettle(const CameraRigPose& was, const CameraRigPose& to, float smoothing, float dt, bool known, const CameraShakeOffset& shake) {
    return std::bit_cast<CameraRigSettled>(nemi_fdg_camera_settle(std::bit_cast<RigPose>(was), std::bit_cast<RigPose>(to), smoothing, dt, known, shake.active,
                                                                  flat(shake.position), flat(shake.rotation)));
}

Camera cameraBlend(const Camera& from, const Camera& to, float share) {
    const RigShot s = nemi_fdg_camera_blend(shot(from), shot(to), share);
    Camera c = to;
    c.setPose(value(s.eye), {s.turn.x, s.turn.y, s.turn.z, s.turn.w});
    c.fovY = s.fov;
    c.orthoHalfHeightOverride = s.half_height;
    c.zNear = s.near_end;
    c.zFar = s.far_end;
    return c;
}

int cameraRailSegments(const CameraRailComponent& rail) { return nemi_fdg_camera_rail_parts(cameraRailCount(rail), rail.loop); }

CameraRailSample cameraRailSample(const CameraRailComponent& rail, double seconds) {
    const SmallMemory memory;
    Rail r(rail);
    return std::bit_cast<CameraRailSample>(nemi_fdg_camera_rail(r.list(), r.way, seconds));
}

float3 cameraRailPosition(const CameraRailComponent& rail, double seconds) {
    if (!cameraRailIsLegacy(rail)) return cameraRailSample(rail, seconds).position;
    Rail r(rail);
    return value(nemi_fdg_camera_rail_plain(r.list(), r.way, seconds));
}

CameraShakeOffset cameraShakeOffset(const CameraShakeComponent& s, double seconds) {
    return std::bit_cast<CameraShakeOffset>(nemi_fdg_camera_shake({s.positionAmplitude.toDouble(), s.rotationAmplitude.toDouble(), s.frequency.toDouble(), s.startTime.toDouble(),
        s.duration.toDouble(), s.fadeExponent.toDouble(), int64_t(s.seed), uint8_t(s.style)}, seconds));
}

// Over a planet

void CameraSphereOrbit::place(float3 dir, float3 forwardHint) { take(*this, nemi_fdg_camera_planet_place(std::bit_cast<PlanetOrbit>(static_cast<SphereOrbitState&>(*this)), flat(dir), flat(forwardHint))); }
void CameraSphereOrbit::setDir(float3 d) { take(*this, nemi_fdg_camera_planet_carry(std::bit_cast<PlanetOrbit>(static_cast<SphereOrbitState&>(*this)), flat(normalize(d)))); }
void CameraSphereOrbit::pan(float dx, float dy, float h) { take(*this, nemi_fdg_camera_planet_pan(std::bit_cast<PlanetOrbit>(static_cast<SphereOrbitState&>(*this)), dx, dy, h)); }
void CameraSphereOrbit::move(float right, float forward) { take(*this, nemi_fdg_camera_planet_move(std::bit_cast<PlanetOrbit>(static_cast<SphereOrbitState&>(*this)), right, forward)); }
void CameraSphereOrbit::zoom(float factor) { distance = std::clamp(distance * factor, minDistance, maxDistance_); }
void CameraSphereOrbit::rotate(float dHeading) { take(*this, nemi_fdg_camera_planet_rotate(std::bit_cast<PlanetOrbit>(static_cast<SphereOrbitState&>(*this)), dHeading)); }

void CameraSphereOrbit::update(const SphereOrbitInput& in, float dt) {
    const PlanetStep step = nemi_fdg_camera_planet(std::bit_cast<PlanetOrbit>(static_cast<SphereOrbitState&>(*this)), std::bit_cast<PlanetSeen>(in), dt);
    take(*this, step.orbit);
    cam_.target = {0, 0, 0};
    cam_.distance = distance;
    cam_.pitch = step.camera.pitch;
    cam_.yaw = 0;
    cam_.fovY = fovY;
    cam_.ortho = false;
    cam_.minDistance = minDistance; cam_.maxDistance = maxDistance_;
    cam_.zNear = step.camera.near_end;
    cam_.zFar = step.camera.far_end;
}

// The lens

bool cameraLensValuesValid(const CameraLensValues& v) { return nemi_fdg_camera_lens_fits(std::bit_cast<RealLens>(v)); }
double cameraLensEV100(const CameraLensValues& v) { return nemi_fdg_camera_exposure(v.fNumber, v.shutterSeconds, v.iso); }

CameraDepthOfFieldPlan cameraLensDepthOfField(const CameraLensValues& v, int imageHeightPx) {
    return std::bit_cast<CameraDepthOfFieldPlan>(nemi_fdg_camera_sharp(std::bit_cast<RealLens>(v), imageHeightPx));
}

CameraDofPassValues cameraLensDofPass(const CameraDepthOfFieldPlan& p, float maxRangeMetres, float maxBlurLimitPx) {
    return std::bit_cast<CameraDofPassValues>(nemi_fdg_camera_focus_pass(std::bit_cast<SharpDepth>(p), maxRangeMetres, maxBlurLimitPx));
}

} // namespace nemi::render
