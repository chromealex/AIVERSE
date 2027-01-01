#pragma once
// Scenes of rigid bodies as files (docs/physics.md), for World and Scene. The rules are engine/fledge/body_scene_file.fdg.
#include "engine/data/Json.h"
#include <box3d/box3d.h>
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::physics {
// A joint of a scene in the order of its file: kind, bodies and the frames it was made with.
struct JointInfo {
    std::string kind;
    size_t a = 0, b = 0;
    b3Transform frameA{}, frameB{};
};

// All calls throw JsonError with the reason if the file is wrong.
class SceneFile {
public:
    struct Rules {
        int tickRate, substeps, maxBodies;
        b3Vec3 gravity;
    };
    // The fields of `Body` in body_scene_file.fdg.
    struct Body {
        std::string id, form;
        int motion, shape;             // static, dynamic, kinematic; box, sphere, capsule, mesh
        b3Vec3 place, speed, spin, axis, size, color;
        float angle, slows, turnsSlower, density, friction, bounce, radius, half, mass, inertia;
        bool sleeps, bullet, sensor, hits, pairs, sweeps;
        int64_t user;
        int group, policy, limit;
        std::vector<b3Vec3> points;
        std::vector<int32_t> corners;
        b3Quat turn() const { return b3MakeQuatFromAxisAngle(axis, angle); }
    };
    using Joint = std::array<float, 28>;   // as body_scene_file.fdg has it
    struct Ends {
        b3BodyId a, b;
    };

    // `strict`: numbers of the simulation and the words of World.
    SceneFile(const Json& scene, bool strict);
    Rules rules() const;
    std::vector<Body> bodies(const std::vector<std::string>& known, size_t most, bool still) const;
    std::vector<std::pair<std::string, std::string>> held() const;       // the two bodies of each joint
    std::vector<Joint> joints(const std::vector<Ends>& ends) const;      // of the first joints, where their bodies are now

private:
    JsonRows file_;
    bool strict_;
};

b3JointId createJoint(b3WorldId world, const SceneFile::Joint& row, SceneFile::Ends ends, JointInfo& info);
// Hinge radians, slider metres, distance length; 0 for the others.
float jointValue(const JointInfo& joint, b3BodyId a, b3BodyId b);
} // namespace nemi::physics
