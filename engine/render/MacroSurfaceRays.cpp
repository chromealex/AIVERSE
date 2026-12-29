// Rays through the relief of a graph: engine/fledge/relief_graph.fdg. This file hands over the graph and the numbers.
#include "MacroSurfaceRayReintersection.h"
#include "engine/fledge/Call.h"
#include <cstddef>
#include <cstring>

namespace nemi::render::macro {
using namespace nemi::fledge::detail;
namespace {

static_assert(sizeof(SurfaceRayInstruction) == sizeof(ReliefStep) && offsetof(SurfaceRayInstruction, a) == offsetof(ReliefStep, low) &&
              offsetof(SurfaceRayInstruction, inputs) == offsetof(ReliefStep, a) && offsetof(SurfaceRayInstruction, op) == offsetof(ReliefStep, op));
static_assert(sizeof(SurfaceRayQuery) == sizeof(GraphRay) && sizeof(SurfaceRayResult) == sizeof(GraphHit));

template <class To, class From> To same(const From& x) {
    static_assert(sizeof(To) == sizeof(From));
    To out;
    std::memcpy(static_cast<void*>(&out), &x, sizeof out);
    return out;
}

fl_arr_ReliefStep steps(std::span<const SurfaceRayInstruction> code) {
    return {reinterpret_cast<ReliefStep*>(const_cast<SurfaceRayInstruction*>(code.data())), int64_t(code.size())};
}

// The graph as the calls take it.
struct Places {
    std::vector<std::string> texts;
    std::vector<fl_str> names, properties;
    std::vector<int32_t> kinds, starts{0}, links, order;
    int32_t height = -1, normal = -1, size = 0;

    explicit Places(const texture_graph::Program& p) : size(p.size) {
        const size_t n = p.nodes.size();
        texts.reserve(n);
        for (const texture_graph::Node& node : p.nodes) {
            const std::string_view name = node.info ? node.info->id : "";
            const bool read = name == "normal" || name == "constant" || name == "macroHeight" || name == "remap" || texture_graph::macroMorphId(name) >= 0;
            texts.push_back(read ? node.parameters.dump(-1) : "{}");
            names.push_back(given(name)), properties.push_back(given(texts.back()));
            kinds.push_back(node.info ? int32_t(node.info->output) + 8 * int32_t(node.info->inputs.size()) : 0);
            for (const size_t from : node.inputs) links.push_back(from < n ? int32_t(from) : -1);
            starts.push_back(int32_t(links.size()));
        }
        for (const size_t i : p.order) order.push_back(i < n ? int32_t(i) : -1);
        const auto place = [&](const char* name) {
            const auto it = p.outputs.find(name);
            return it == p.outputs.end() || it->second >= n ? -1 : int32_t(it->second);
        };
        height = place("height"), normal = place("normal");
    }
    template <class Call, class... Rest> int32_t operator()(Call call, Rest... rest) const {
        return call(items(std::span(names)), items(std::span(properties)), items(std::span(kinds)), items(std::span(starts)), items(std::span(links)), items(std::span(order)), height, normal,
                    size, rest...);
    }
};

bool told(bool ok, std::string* error) {
    if (error) *error = ok ? "" : nemi_fdg_error();
    return ok;
}

} // namespace

struct SurfaceRayCalls {
    static ReliefGraph graph(const SurfaceRayProgram& p) {
        ReliefGraph g{};
        g.tile_u = p.metric_.tileU, g.tile_v = p.metric_.tileV, g.bound = p.metric_.bound;
        g.finest = p.minFeature_, g.coarsest = p.maxMorphFeature_;
        g.period_u = p.periodU_, g.period_v = p.periodV_;
        g.output = p.output_, g.steps = int32_t(p.code_.size()), g.stays = p.farPositive_;
        return g;
    }
    static void set(SurfaceRayProgram& p, const ReliefGraph& g) {
        p.metric_ = {g.tile_u, g.tile_v, g.bound, true};
        p.minFeature_ = g.finest, p.maxMorphFeature_ = g.coarsest;
        p.periodU_ = g.period_u, p.periodV_ = g.period_v;
        p.output_ = g.output, p.farPositive_ = g.stays;
        p.code_.resize(size_t(g.steps));
    }
};

bool surfaceGraphMetric(const texture_graph::Program& program, texture_graph::MetricNormalSpec& out, std::string* error) {
    const Places places(program);
    const ThreadMemory memory;
    SurfaceNormal n;
    if (places(nemi_fdg_relief_graph_metric, &n)) return told(false, error);
    out = {n.tile_u, n.tile_v, n.bound, n.metres};
    return told(true, error);
}

std::optional<SurfaceRayProgram> SurfaceRayProgram::compile(const texture_graph::Program& source, std::string* error) {
    const Places places(source);
    const ThreadMemory memory;
    SurfaceRayProgram p;
    p.code_.resize(maxSurfaceRayInstructions);
    ReliefGraph g;
    if (!told(!places(nemi_fdg_relief_graph_compile, steps(p.code_), &g), error)) return {};
    SurfaceRayCalls::set(p, g);
    return p;
}

std::string SurfaceRayProgram::specializationKey() const {
    const ThreadMemory memory;
    return text(nemi_fdg_relief_graph_key(SurfaceRayCalls::graph(*this), steps(code_)));
}

SurfaceRayText surfaceRayText(const SurfaceRayProgram& p, bool metal) {
    const ThreadMemory memory;
    const fl_arr_str out = nemi_fdg_relief_graph_text(SurfaceRayCalls::graph(p), steps(p.instructions()), metal);
    return {text(out.ptr[0]), text(out.ptr[1]), text(out.ptr[2])};
}

float SurfaceRayProgram::morphError(const texture_graph::MacroMorphSpec& s, float2 radius, float fade, float value) noexcept {
    return nemi_fdg_relief_graph_unsure(same<SurfaceMorph>(s), radius.x, radius.y, fade, value);
}

SurfaceRayRange SurfaceRayProgram::field(float2 uv, float2 radius, float footprint) const noexcept {
    const SmallMemory memory;
    const auto v = nemi_fdg_relief_graph_field(SurfaceRayCalls::graph(*this), steps(code_), uv.x, uv.y, radius.x, radius.y, footprint);
    return {v.x, v.y};
}

SurfaceRayResult SurfaceRayProgram::trace(const SurfaceRayQuery& ray) const noexcept {
    const SmallMemory memory;
    return same<SurfaceRayResult>(nemi_fdg_relief_graph_trace(SurfaceRayCalls::graph(*this), steps(code_), same<GraphRay>(ray)));
}

float surfaceRayBlendWeight(float footprint, float feature, bool positiveBaseline, float cosine) noexcept {
    return nemi_fdg_relief_graph_shows(footprint, feature, positiveBaseline, cosine);
}

float surfaceRayBlendDistance(float baked, float direct, float weight) noexcept { return nemi_fdg_relief_graph_blended(baked, direct, weight); }

bool validSurfaceRayPairInput(const SurfaceRayProgram& p, const SurfaceRayQuery& ray) noexcept {
    return nemi_fdg_relief_graph_good_ray(SurfaceRayCalls::graph(p), same<GraphRay>(ray));
}

bool surfaceRayPairFullyResolved(const SurfaceRayProgram& p, const SurfaceRayQuery& ray) noexcept {
    return nemi_fdg_relief_graph_fine(SurfaceRayCalls::graph(p), same<GraphRay>(ray));
}

bool certifiedSurfaceRayPairRoot(const SurfaceRayProgram& p, const SurfaceRayResult& r) noexcept {
    return nemi_fdg_relief_graph_sure(SurfaceRayCalls::graph(p), same<GraphHit>(r));
}

SurfaceRayPairResult reintersectSurfaceRayPair(const SurfaceRayProgram& p, const SurfaceRayPairQuery& pair) noexcept {
    const SmallMemory memory;
    const GraphPair g =
        nemi_fdg_relief_graph_trace_both(SurfaceRayCalls::graph(p), steps(p.instructions()), same<GraphRay>(pair.current), same<GraphRay>(pair.previous));
    return {same<SurfaceRayResult>(g.now), same<SurfaceRayResult>(g.before), {g.status, g.apart, g.reserve, g.limit}};
}

} // namespace nemi::render::macro
