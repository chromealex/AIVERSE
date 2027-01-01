#include "SceneFile.h"
#include "engine/data/fledge/FileBytes.h"

namespace nemi::physics {
namespace {
using namespace fledge::detail;

constexpr bool kFixed = std::is_same_v<Real, Fixed>;
constexpr size_t kPose = 7;
static_assert(sizeof(b3Transform) == kPose * sizeof(float));

b3Vec3 three(Reading& r) {
    b3Vec3 v{};
    r.floats(&v, 3);
    return v;
}

SceneFile::Body body(Reading& r) {
    SceneFile::Body b{};
    b.id = r.word();
    b.form = r.word();
    r.number(b.motion);
    r.number(b.shape);
    for (b3Vec3* v : {&b.place, &b.speed, &b.spin, &b.axis, &b.size, &b.color}) *v = three(r);
    for (float* x : {&b.angle, &b.slows, &b.turnsSlower, &b.density, &b.friction, &b.bounce, &b.radius, &b.half, &b.mass, &b.inertia}) r.number(*x);
    for (bool* x : {&b.sleeps, &b.bullet, &b.sensor, &b.hits, &b.pairs, &b.sweeps}) *x = r.flag();
    r.number(b.user);
    for (int* x : {&b.group, &b.policy, &b.limit}) r.number(*x);
    r.list(b.points, 3);
    r.list(b.corners);
    return b;
}

template <class Def> void drive(Def& d, const SceneFile::Joint& j, float& force, float& target) {
    d.enableLimit = j[16] != 0;
    d.enableMotor = j[19] != 0;
    if (d.enableMotor) { d.motorSpeed = j[20]; force = j[21]; }
    d.enableSpring = j[22] != 0;
    if (d.enableSpring) { d.hertz = j[23]; d.dampingRatio = j[24]; target = j[25]; }
}
} // namespace

SceneFile::SceneFile(const Json& scene, bool strict) : strict_(strict) { file_.add(scene); }

SceneFile::Rules SceneFile::rules() const {
    const ThreadMemory memory;
    Reading r(need<fl_arr_u8>([&](auto* to) { return nemi_fdg_body_scene_rules(PAPER(file_), strict_, kFixed, to); }));
    Rules out{};
    for (int* x : {&out.tickRate, &out.substeps, &out.maxBodies}) r.number(*x);
    out.gravity = three(r);
    return out;
}

std::vector<SceneFile::Body> SceneFile::bodies(const std::vector<std::string>& known, size_t most, bool still) const {
    const ThreadMemory memory;
    GivenTexts names(known);
    Reading r(need<fl_arr_u8>([&](auto* to) { return nemi_fdg_body_scene_bodies(PAPER(file_), strict_, kFixed, names, int(most), still, to); }));
    std::vector<Body> out(r.count());
    for (Body& b : out) b = body(r);
    return out;
}

std::vector<std::pair<std::string, std::string>> SceneFile::held() const {
    const ThreadMemory memory;
    Reading r(need<fl_arr_u8>([&](auto* to) { return nemi_fdg_body_scene_held(PAPER(file_), strict_, to); }));
    std::vector<std::pair<std::string, std::string>> out(r.count() / 2);
    for (auto& p : out) {
        p.first = r.word();
        p.second = r.word();
    }
    return out;
}

std::vector<SceneFile::Joint> SceneFile::joints(const std::vector<Ends>& ends) const {
    std::vector<b3Transform> poses;
    for (const Ends& e : ends) {
        poses.push_back(b3Body_GetTransform(e.a));
        poses.push_back(b3Body_GetTransform(e.b));
    }
    const ThreadMemory memory;
    const Items numbers{poses.data(), poses.size() * kPose, sizeof(float)};
    const auto rows = need<fl_arr_f32>([&](auto* to) { return nemi_fdg_body_scene_joints(PAPER(file_), strict_, kFixed, numbers, to); });
    std::vector<Joint> out(size_t(rows.len) / std::tuple_size_v<Joint>);
    if (!out.empty()) std::memcpy(out.data(), rows.ptr, out.size() * sizeof(Joint));
    return out;
}

b3JointId createJoint(b3WorldId world, const SceneFile::Joint& j, SceneFile::Ends ends, JointInfo& info) {
    static constexpr const char* kKinds[] = {"distance", "hinge", "slider", "ball", "fixed"};
    const int kind = int(j[0]);
    info.kind = kKinds[kind];
    std::memcpy(&info.frameA, &j[1], sizeof(b3Transform));
    std::memcpy(&info.frameB, &j[1 + kPose], sizeof(b3Transform));
    const auto placed = [&](b3JointDef& d) {
        d.bodyIdA = ends.a;
        d.bodyIdB = ends.b;
        d.localFrameA = info.frameA;
        d.localFrameB = info.frameB;
        d.collideConnected = j[15] != 0;
    };
    b3JointId id{};
    switch (kind) {
    case 0: {
        auto d = b3DefaultDistanceJointDef();
        d.base.bodyIdA = ends.a;
        d.base.bodyIdB = ends.b;
        d.base.localFrameA.p = info.frameA.p;
        d.base.localFrameB.p = info.frameB.p;
        d.length = j[27];
        id = b3CreateDistanceJoint(world, &d);
        break;
    }
    case 1: {
        auto d = b3DefaultRevoluteJointDef();
        placed(d.base);
        drive(d, j, d.maxMotorTorque, d.targetAngle);
        if (d.enableLimit) { d.lowerAngle = j[17]; d.upperAngle = j[18]; }
        id = b3CreateRevoluteJoint(world, &d);
        break;
    }
    case 2: {
        auto d = b3DefaultPrismaticJointDef();
        placed(d.base);
        drive(d, j, d.maxMotorForce, d.targetTranslation);
        if (d.enableLimit) { d.lowerTranslation = j[17]; d.upperTranslation = j[18]; }
        id = b3CreatePrismaticJoint(world, &d);
        break;
    }
    case 3: {
        auto d = b3DefaultSphericalJointDef();
        placed(d.base);
        if (j[26] != 0) { d.enableConeLimit = true; d.coneAngle = j[27]; }
        if (j[16] != 0) { d.enableTwistLimit = true; d.lowerTwistAngle = j[17]; d.upperTwistAngle = j[18]; }
        if (j[22] != 0) { d.enableSpring = true; d.hertz = j[23]; d.dampingRatio = j[24]; }
        id = b3CreateSphericalJoint(world, &d);
        break;
    }
    default: {
        auto d = b3DefaultWeldJointDef();
        placed(d.base);
        id = b3CreateWeldJoint(world, &d);
    }
    }
    return id;
}

float jointValue(const JointInfo& joint, b3BodyId a, b3BodyId b) {
    const b3Transform poses[] = {b3Body_GetTransform(a), b3Body_GetTransform(b), joint.frameA, joint.frameB};
    const ThreadMemory memory;
    return nemi_fdg_body_joint_shown(joint.kind == "hinge" ? 1 : joint.kind == "slider" ? 2 : joint.kind == "distance" ? 0 : 3,
                                     Items{const_cast<b3Transform*>(poses), 4 * kPose, sizeof(float)});
}
} // namespace nemi::physics
