// Random models with random movements, for the tests of animation.
#pragma once
#include "engine/render/Animation.h"
#include "model_digest.h"

namespace modeldigest {
inline void add(const Pose& pose, uint32_t& to) {
    for (const NodePose& p : pose) {
        add(p.t, to); add(p.s, to);
        for (float v : {p.r.x, p.r.y, p.r.z, p.r.w}) add(v, to);
        for (float v : p.w) add(v, to);
    }
}

inline void add(const mat4& m, uint32_t& to) {
    for (float v : m.m) add(v, to);
}

inline quat turn() { return qnormalize(quat{unit(), unit(), unit(), unit()}); }

inline AnimChannel channel(int nodes, bool faults) {
    AnimChannel c;
    c.node = faults && !below(20) ? below(3) * nodes - 1 : below(nodes);
    c.path = AnimChannel::Path(below(4));
    c.interp = AnimChannel::Interp(below(3));
    c.comps = uint8_t(c.path == AnimChannel::Rotation ? 4 : c.path == AnimChannel::Weights ? 1 + below(faults ? 80 : 8) : 3);
    const int keys = faults && !below(20) ? 0 : 1 + below(12);
    float t = float(below(3)) * .1f;
    for (int k = 0; k < keys; ++k) {
        c.times.push_back(t);
        t += float(below(6)) * .05f;
        for (int part = 0; part < (c.interp == AnimChannel::CubicSpline ? 3 : 1); ++part) {
            if (c.path == AnimChannel::Rotation) {
                const quat q = turn();
                c.values.insert(c.values.end(), {q.x, q.y, q.z, q.w});
            } else {
                for (int i = 0; i < c.comps; ++i) c.values.push_back(faults && !below(30) ? 0 : unit());
            }
        }
    }
    return c;
}

inline Model random(int nodes, int clips, int channels, bool faults) {
    Model m;
    for (int i = 0; i < nodes; ++i) {
        Node n;
        n.parent = i ? below(4) ? i - 1 - below(std::min(i, 3)) : below(i) : -1;
        n.t = {unit(), unit(), unit()};
        n.r = turn();
        n.s = below(3) ? float3{1, 1, 1} : float3{1 + unit() * .5f, 1 + unit() * .5f, 1};
        for (float& w : n.weights) w = unit();
        m.nodes.push_back(n);
    }
    for (int i = 0; i < clips; ++i) {
        AnimClip c;
        for (int k = 0; k < channels; ++k) c.channels.push_back(channel(nodes, faults));
        for (const auto& k : c.channels) if (!k.times.empty()) c.duration = std::max(c.duration, k.times.back());
        if (faults && !below(8)) c.duration = 0;
        m.clips.push_back(c);
    }
    Skin skin;
    for (int i = 0; i < std::min(nodes, 20); ++i) {
        skin.joints.push_back(faults && !below(30) ? -1 : below(nodes));
        const float3 place{unit(), unit(), unit()};
        skin.inverseBind.push_back(mat4::trs(place, turn(), {1, 1, 1}));
    }
    m.skins.push_back(skin);
    m.meshes.emplace_back();
    m.nodes[0].skin = m.nodes[0].mesh = 0;
    m.finalize();
    return m;
}
} // namespace modeldigest
