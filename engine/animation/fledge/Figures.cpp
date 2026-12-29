#include "engine/animation/fledge/Figures.h"
#include "engine/render/PoseCalls.h"
#include <stdexcept>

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

static_assert(sizeof(FallOptions) == sizeof(::FallOptions) && offsetof(FallOptions, group) == offsetof(::FallOptions, group));
static_assert(sizeof(FallenBody) == sizeof(::FallenBody) && offsetof(FallenBody, solid) == offsetof(::FallenBody, solid));
static_assert(sizeof(RootStep) == sizeof(::TrackStep) && offsetof(RootStep, place) == offsetof(::TrackStep, place));
static_assert(sizeof(RootTrackHead) == sizeof(::TrackHead) && offsetof(RootTrackHead, steps) == offsetof(::TrackHead, steps) && offsetof(RootTrackHead, loop) == offsetof(::TrackHead, loop));

void good(int32_t failed) {
    if (failed) throw std::invalid_argument(nemi_fdg_error());
}
struct Names : GivenTexts {
    explicit Names(const render::Model& m) {
        list.reserve(m.nodes.size());
        for (const auto& n : m.nodes) list.push_back(detail::given(n.name));
    }
};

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

const std::vector<std::string>& figureRoleNames() {
    static const auto names = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_figure_role_names());
    }();
    return names;
}
std::string figurePath(const render::Model& model, int node) {
    const ThreadMemory memory;
    Bones a;
    fl_str out{};
    good(nemi_fdg_figure_path(Names(model), whole(a.up(model)), node, &out));
    return text(out);
}
int figureFind(const render::Model& model, const std::string& path) {
    const ThreadMemory memory;
    Bones a;
    int32_t out = -1;
    good(nemi_fdg_figure_find(Names(model), whole(a.up(model)), detail::given(path), &out));
    return out;
}
namespace {
struct Roles {
    GivenTexts names, paths;
    explicit Roles(const std::map<std::string, std::string>& from) {
        for (const auto& [name, path] : from) names.list.push_back(detail::given(name)), paths.list.push_back(detail::given(path));
    }
};
}
int figureMeant(const render::Model& model, const std::map<std::string, std::string>& paths, const std::string& name) {
    const ThreadMemory memory;
    Bones a;
    Roles roles(paths);
    return nemi_fdg_figure_meant(Names(model), whole(a.up(model)), roles.names, roles.paths, detail::given(name));
}
std::string figureRoleOf(const render::Model& model, const std::map<std::string, std::string>& paths, int node) {
    const ThreadMemory memory;
    Bones a;
    Roles roles(paths);
    return text(nemi_fdg_figure_role_of(Names(model), whole(a.up(model)), roles.names, roles.paths, node));
}
std::vector<int> figureSuggested(const render::Model& model) {
    const ThreadMemory memory;
    return copiedAs<int>(nemi_fdg_figure_suggested(Names(model)));
}
Json figureProfile(const std::string& model, const std::vector<std::string>& paths) {
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_figure_profile(detail::given(model), GivenTexts(paths))));
}
std::vector<std::string> figureProfilePaths(const Json& profile) {
    const ThreadMemory memory;
    JsonRows given;
    given.add(profile);
    fl_arr_str out{};
    good(nemi_fdg_figure_profile_paths(items(std::span(reinterpret_cast<const uint8_t*>(given.texts.data()), given.texts.size())), items(std::span(given.rows)), &out));
    return texts(out);
}
std::vector<int> figureAvatar(const render::Model& model, std::span<const int> roles, const std::vector<std::string>& paths) {
    const ThreadMemory memory;
    Bones a;
    fl_arr_int out{};
    good(nemi_fdg_figure_avatar(Names(model), whole(a.up(model)), whole(model.order), whole(roles), GivenTexts(paths), &out));
    return copiedAs<int>(out);
}
float figureGrowth(const render::Model& source, std::span<const int> sourceBones, const render::Model& target, std::span<const int> targetBones) {
    const ThreadMemory memory;
    Bones a, b;
    return nemi_fdg_figure_growth(nemi_fdg_figure_leg(rows(a.still(source)), whole(a.up(source)), whole(source.order), whole(sourceBones)),
                                  nemi_fdg_figure_leg(rows(b.still(target)), whole(b.up(target)), whole(target.order), whole(targetBones)));
}
std::vector<FigurePair> figurePairs(const render::Model& source, const render::Model& target, const std::map<std::string, std::string>& newPaths) {
    const ThreadMemory memory;
    Bones a, b;
    GivenTexts before, after;
    for (const auto& [from, to] : newPaths) before.list.push_back(detail::given(from)), after.list.push_back(detail::given(to));
    fl_arr_FigurePair out{};
    good(nemi_fdg_figure_pairs(Names(source), whole(a.up(source)), Names(target), whole(b.up(target)), before, after, rows(a.still(source)), rows(b.still(target)), &out));
    return copiedAs<FigurePair>(out);
}

FigureFall figureFall(const render::Model& model, std::span<const int> bones, const render::mat4& toWorld, const FallOptions& options) {
    const ThreadMemory memory;
    Bones a;
    FigureFall made;
    fl_arr_mat4 out{};
    good(nemi_fdg_figure_fall(rows(a.still(model)), whole(a.up(model)), whole(model.order), whole(bones), render::given(toWorld), value(options),
                              {[](void* to, int32_t role) { static_cast<FigureFall*>(to)->roles.push_back(role); }, &made},
                              {[](void* to, fl_str scene) { static_cast<FigureFall*>(to)->scene = Json::parse(text(scene)); }, &made}, &out));
    made.toBone = copiedAs<render::mat4>(out);
    return made;
}
void figureLie(const render::Model& model, render::Pose& pose, std::span<const int> nodes, std::span<const render::mat4> toBone, std::span<const FallenBody> bodies, const render::mat4& toWorld) {
    const ThreadMemory memory;
    static thread_local Bones a;
    nemi_fdg_figure_lie(rows(pose), whole(a.up(model)), whole(model.order), whole(nodes), items(toBone), items(bodies), render::given(toWorld));
}

std::vector<int64_t> rootTrackSteps(std::span<const RootStep> moved) {
    const ThreadMemory memory;
    fl_arr_long out{};
    good(nemi_fdg_root_track_steps(items(moved), &out));
    return copiedAs<int64_t>(out);
}
Json rootTrackDocument(std::span<const RootTrackHead> clips, std::span<const int64_t> numbers) {
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_root_track_document(items(clips), items(numbers))));
}
std::vector<int64_t> rootTrackRead(const Json& document) {
    const ThreadMemory memory;
    JsonRows given;
    given.add(document);
    fl_arr_long out{};
    good(nemi_fdg_root_track_read(items(std::span(reinterpret_cast<const uint8_t*>(given.texts.data()), given.texts.size())), items(std::span(given.rows)), &out));
    return copiedAs<int64_t>(out);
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
