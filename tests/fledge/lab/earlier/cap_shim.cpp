#include "engine/render/Animation.h"
#include <cstring>
namespace nemi::render {
void packClips(Model& m) { m.order.clear(); for (size_t i = 0; i < m.nodes.size(); ++i) m.order.push_back(int(i)); }
void bindPose(const Model& m, Pose& pose) {
    pose.resize(m.nodes.size());
    for (size_t i = 0; i < m.nodes.size(); ++i) { pose[i].t = m.nodes[i].t; pose[i].r = m.nodes[i].r; pose[i].s = m.nodes[i].s; for (int k = 0; k < kMaxMorphTargets; ++k) pose[i].w[k] = m.nodes[i].weights[k]; }
}
void worldMatrices(const Model& m, const Pose& pose, std::vector<mat4>& world) {
    world.resize(m.nodes.size());
    for (int n : m.order) { const mat4 l = mat4::trs(pose[n].t, pose[n].r, pose[n].s); world[n] = m.nodes[n].parent >= 0 ? world[m.nodes[n].parent] * l : l; }
}
quat rotationOf(const mat4& m) {
    float3 x = normalize({m.at(0, 0), m.at(1, 0), m.at(2, 0)}), y = normalize({m.at(0, 1), m.at(1, 1), m.at(2, 1)}), z = normalize({m.at(0, 2), m.at(1, 2), m.at(2, 2)});
    float t = x.x + y.y + z.z; quat q;
    if (t > 0) { float s = std::sqrt(t + 1) * 2; q = {(y.z - z.y) / s, (z.x - x.z) / s, (x.y - y.x) / s, s / 4}; }
    else if (x.x > y.y && x.x > z.z) { float s = std::sqrt(1 + x.x - y.y - z.z) * 2; q = {s / 4, (y.x + x.y) / s, (z.x + x.z) / s, (y.z - z.y) / s}; }
    else if (y.y > z.z) { float s = std::sqrt(1 + y.y - x.x - z.z) * 2; q = {(y.x + x.y) / s, s / 4, (z.y + y.z) / s, (z.x - x.z) / s}; }
    else { float s = std::sqrt(1 + z.z - x.x - y.y) * 2; q = {(z.x + x.z) / s, (z.y + y.z) / s, s / 4, (x.y - y.x) / s}; }
    return qnormalize(q);
}
}
