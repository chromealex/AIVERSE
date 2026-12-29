#pragma once
// Motion Director: turn sampled poses into a clip and a clip into the authoring-document clip format
// (tools/modeling: {"id", "channels":[{"node","path","interpolation","times","values":[[...]]}]}).
// Shared by providers, the retarget operation and the editor bake path.
#include "../../data/Json.h"
#include "../../render/Animation.h"
#include "engine/animation/fledge/MotionDirector.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <string>
#include <vector>

namespace nemi::animation::director {

inline float bakeFrameTime(size_t frame, float duration, float fps) { return std::min(duration, float(double(frame) / fps)); }

// One Linear channel per node and path that moves away from `bind` in any frame. Rotation signs are kept continuous
// so linear interpolation takes the short arc.
inline render::AnimClip posesToClip(const std::string& name, float duration, float fps, const render::Model& m,
                                    const render::Pose& bind, const std::vector<render::Pose>& frames) {
    render::AnimClip clip;
    clip.name = name.empty() ? "motion" : name;
    clip.duration = duration;
    clip.sourceFps = fps;
    const size_t nodes = std::min(m.nodes.size(), bind.size()), count = frames.size();
    if (!nodes || !count) return clip;
    std::vector<float> numbers(nodes * count * 10), times(count);
    static_assert(offsetof(render::NodePose, r) == 3 * sizeof(float) && offsetof(render::NodePose, s) == 7 * sizeof(float));
    for (size_t f = 0; f < count; ++f) {
        times[f] = bakeFrameTime(f, duration, fps);
        for (size_t n = 0; n < nodes; ++n) std::memcpy(&numbers[(n * count + f) * 10], &frames[f][n], 10 * sizeof(float));
    }
    std::vector<uint8_t> which(nodes);
    const std::vector<float> values = fledge::motionBake(bind, numbers, int(count), which);
    auto from = values.begin();
    const auto channel = [&](size_t node, render::AnimChannel::Path path, uint8_t comps) {
        render::AnimChannel c;
        c.node = int(node); c.path = path; c.interp = render::AnimChannel::Linear; c.comps = comps;
        c.times = times;
        c.values.assign(from, from + ptrdiff_t(count * comps));
        from += ptrdiff_t(count * comps);
        clip.channels.push_back(std::move(c));
    };
    for (size_t n = 0; n < nodes; ++n) {
        if (which[n] & 1) channel(n, render::AnimChannel::Translation, 3);
        if (which[n] & 2) channel(n, render::AnimChannel::Rotation, 4);
        if (which[n] & 4) channel(n, render::AnimChannel::Scale, 3);
    }
    return clip;
}

inline size_t clipKeyCount(const render::AnimClip& clip) {
    size_t n = 0;
    for (const auto& c : clip.channels) n += c.times.size();
    return n;
}

// The next two are in engine/animation/fledge/MotionFiles.cpp, their rules in engine/fledge/motion_clip_file.fdg.
// Authoring-document clip (Linear and Step channels; cubic clips are not produced by Motion Director).
Json clipToAuthoringJson(const render::AnimClip& clip, const render::Model& m, const std::string& id);

// Inverse of clipToAuthoringJson for clips that come from outside (external providers): channels name nodes by
// name, "linear" or "step" interpolation, times strictly increasing within [0, duration]. Rejects unknown nodes and
// malformed values instead of skipping them.
bool clipFromAuthoringJson(const Json& j, const render::Model& m, float duration, render::AnimClip& out, std::string& error);

} // namespace nemi::animation::director
