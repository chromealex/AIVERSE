#include "engine/animation/fledge/Figures.h"
#include "engine/render/PoseCalls.h"

namespace nemi::fledge {
using namespace detail;
using render::rows;
using render::whole;

namespace {
template <class T> T back(const auto& from) {
    static_assert(sizeof(T) == sizeof(from));
    T out;
    std::memcpy(static_cast<void*>(&out), &from, sizeof out);
    return out;
}
static_assert(sizeof(FigurePair) == sizeof(::FigurePair) && sizeof(FigureChoice) == sizeof(::FigureChoice) && sizeof(FigureLeg) == sizeof(::FigureLeg));
static_assert(sizeof(LipKey) == sizeof(::MouthKey) && offsetof(LipKey, mouth) == offsetof(::MouthKey, mouth) && sizeof(LipRules) == sizeof(::MouthSettings) && sizeof(TraversalShow) == sizeof(::TraversalShow));

// Kept from call to call of a thread: a model has them only one by one in its nodes.
struct Bones {
    std::vector<int> parents;
    render::Pose rest;
    const std::vector<int>& up(const render::Model& m) {
        parents.resize(m.nodes.size());
        for (size_t i = 0; i < parents.size(); ++i) parents[i] = m.nodes[i].parent;
        return parents;
    }
    const render::Pose& still(const render::Model& m) {
        rest.resize(m.nodes.size());
        for (size_t i = 0; i < rest.size(); ++i) rest[i].t = m.nodes[i].t, rest[i].r = m.nodes[i].r, rest[i].s = m.nodes[i].s;
        return rest;
    }
};
}

float figureRatio(render::float3 source, render::float3 target) {
    const SmallMemory memory;
    return nemi_fdg_figure_ratio(render::given(source), render::given(target));
}
int mapFigure(const render::Model& source, const render::Model& target, std::span<const FigurePair> pairs, FigureChoice choice, const render::Pose& from, render::Pose& to) {
    const SmallMemory memory;
    static thread_local Bones a, b;
    return nemi_fdg_figure_map(items(pairs), value(choice), rows(a.still(source)), rows(b.still(target)), rows(from), rows(to));
}
std::vector<render::quat> figureTurns(const render::Model& model, const render::Pose& pose) {
    const SmallMemory memory;
    static thread_local Bones a;
    std::vector<render::quat> out(pose.size());
    nemi_fdg_figure_turns(rows(pose), whole(a.up(model)), whole(model.order), items(std::span(out)));
    return out;
}
void actFigure(const FigureRest& source, const FigureRest& target, std::span<const int> sourceOf, const render::Pose& from, render::Pose& to) {
    const ThreadMemory memory;
    nemi_fdg_figure_act(items(source.turns), whole(source.parents), whole(source.order), items(target.turns), whole(target.parents), whole(target.order), whole(sourceOf),
                        rows(from), rows(to));
}
float standFigure(const render::Model& model, render::Pose& pose, std::vector<render::mat4>& world, int hips, std::span<const FigureLeg> legs, std::span<float> heights,
                  float raise, float drop) {
    const SmallMemory memory;
    static thread_local Bones a;
    const float s[2] = {raise, drop};
    return nemi_fdg_figure_stand(rows(pose), items(std::span(world)), whole(a.up(model)), whole(model.order), hips, items(legs), items(heights), value(s));
}

std::vector<LipKey> lipsFromSound(std::span<const float> sound, int rate, const LipRules& rules) {
    const ThreadMemory memory;
    return copiedAs<LipKey>(nemi_fdg_lipsync_hear(view(sound), rate, value(rules)));
}
std::vector<LipKey> lipsFromText(std::string_view line, double seconds) {
    const ThreadMemory memory;
    return copiedAs<LipKey>(nemi_fdg_lipsync_read(detail::given(line), seconds));
}
std::array<float, 6> lipsAt(std::span<const LipKey> keys, double time) {
    const SmallMemory memory;
    const auto weights = nemi_fdg_lipsync_at(items(keys), time);
    std::array<float, 6> out{};
    for (size_t i = 0; i < out.size() && int64_t(i) < weights.len; ++i) out[i] = float(weights.ptr[i]);
    return out;
}

TraversalShow traversalNext(const TraversalShow& show, int move, render::float3 velocity, float seconds) {
    const SmallMemory memory;
    return back<TraversalShow>(nemi_fdg_traversal_next(value(show), move, render::given(velocity), seconds));
}
render::float3 traversalBody(const TraversalShow& show) {
    const SmallMemory memory;
    return back<render::float3>(nemi_fdg_traversal_body(value(show)));
}

} // namespace nemi::fledge
