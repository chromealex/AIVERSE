#include "HumanIdleFace.h"

#include "engine/render/PoseCalls.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
using render::AnimChannel;

render::AnimClip humanBustIdleClip(const render::Model& model, int headNode, std::uint32_t seed) {
    if (headNode < 0 || std::size_t(headNode) >= model.nodes.size()) throw std::invalid_argument("VIVID bust idle: invalid head node");
    constexpr std::size_t keys = 241; // KEYS of engine/fledge/face_routes.fdg
    render::AnimClip clip;
    clip.name = "vivid_bust_idle", clip.duration = nemi_fdg_bust_time(int(keys) - 1);
    const auto channel = [&](int node, AnimChannel::Path path, int width) -> std::vector<float>& {
        AnimChannel c;
        c.node = node, c.path = path, c.comps = std::uint8_t(width);
        for (std::size_t i = 0; i < keys; ++i) c.times.push_back(nemi_fdg_bust_time(int(i)));
        c.values.resize(keys * std::size_t(width));
        return clip.channels.emplace_back(std::move(c)).values;
    };
    const auto& head = model.nodes[std::size_t(headNode)];
    nemi_fdg_bust_look_around({head.r.x, head.r.y, head.r.z, head.r.w}, seed, items(std::span(channel(headNode, AnimChannel::Rotation, 4))));
    const auto breathe = [&](const char* name, bool grows, float amount) {
        const int n = model.findNode(name);
        if (n < 0) return;
        const auto& node = model.nodes[std::size_t(n)];
        nemi_fdg_bust_breathe(render::given(grows ? node.s : node.t), grows, amount,
                              items(std::span(channel(n, grows ? AnimChannel::Scale : AnimChannel::Translation, 3))));
    };
    breathe("torso", true, .018f);
    const float size = std::max(.1f, head.s.y / .9f);
    breathe("shoulder.L", false, .018f * size), breathe("shoulder.R", false, .018f * size);
    return clip;
}
} // namespace nemi::vivid
