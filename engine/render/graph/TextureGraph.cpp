// Texture graphs: engine/fledge/texture_graphs.fdg reads and checks them, texture_draw.fdg draws them, texture_shaders.fdg writes their
// shaders. This file only hands over what they need.
#include "TextureGraphGpu.h"
#include "engine/fledge/Call.h"
#include <cmath>
#include <stdexcept>
#include <type_traits>

namespace nemi::render::texture_graph {
using namespace nemi::fledge::detail;
namespace {

[[noreturn]] void refuse() { throw std::invalid_argument(nemi_fdg_error()); }

std::string textOf(const Json& j) { return j.dump(-1); }

// What drawing and shaders read of a place. The points of a picture that stands in the graph are in its source by then.
std::string propertiesOf(const Node& node) {
    const std::string_view id = node.info->id;
    return id == "image" || isBufferSource(id) ? "{}" : textOf(node.parameters);
}

std::vector<int32_t> levelsOf(const ImageSource& s) {
    if (s.mips.empty()) return {s.width, s.height, 0};
    std::vector<int32_t> out;
    for (const ImageMip& m : s.mips) out.insert(out.end(), {m.width, m.height, int32_t(m.offset)});
    return out;
}

ImageSource readSource(const Node& node, size_t budget, const ImageResolver& resolver) {
    const std::string_view id = node.info->id;
    ImageSource s;
    if (id == "image") {
        const std::string given = textOf(node.parameters);
        int32_t size[2];
        fl_arr_u32 points{};
        if (nemi_fdg_texture_written(fledge::detail::given(given), {size, 2}, &points)) refuse();
        s.width = size[0], s.height = size[1];
        s.rgb.assign(points.ptr, points.ptr + points.len);
    } else if (isBufferSource(id)) {
        const std::string given = textOf(node.parameters);
        fl_arr_f32 points{};
        if (nemi_fdg_texture_row(fledge::detail::given(given), id == "bufferColor", int32_t(budget), &points)) refuse();
        s.width = int(points.len / 4), s.height = 1, s.hasAlpha = true;
        s.rgba32f.assign(points.ptr, points.ptr + points.len);
    } else {
        require(bool(resolver), "external imageAsset requires an explicit host resolver");
        s = resolver(node.parameters.getStr("asset"), node.parameters.getStr("revision"), budget);
        const std::vector<int32_t> levels = s.mips.empty() ? std::vector<int32_t>() : levelsOf(s);
        if (nemi_fdg_texture_check(s.width, s.height, int32_t(budget), s.authoredMips, id == "hdrAsset", items(std::span(s.rgb)), view(s.rgba32f),
                                   items(std::span(levels)), s.hasAlpha))
            refuse();
    }
    if (s.bytes() > budget) throw std::invalid_argument("image source byte budget exceeded");
    if (node.parameters.getStr("mipMode", "base") != "base" && !s.authoredMips) buildImageMips(s, budget);
    return s;
}

Program read(const std::string& graph, const std::string& overrides, const ImageResolver& resolver) {
    const ThreadMemory memory;
    fl_str out{};
    if (nemi_fdg_texture_graph(given(graph), given(overrides), &out)) refuse();
    Json doc = Json::parse(text(out));
    Program p;
    p.size = int(doc.getInt("size"));
    const auto numbers = [&](const char* name) {
        std::vector<size_t> list;
        for (const Json& v : doc[name].items()) list.push_back(size_t(v.integer()));
        return list;
    };
    const auto ops = numbers("ops"), reads = numbers("reads"), starts = numbers("starts"), links = numbers("links");
    p.order = numbers("order");
    auto& parameters = doc.member("properties").itemsMut();
    size_t bytes = 0;
    for (size_t i = 0; i < ops.size(); ++i) {
        Node& n = p.nodes.emplace_back();
        n.id = doc["ids"][i].str(), n.info = &catalog()[ops[i]];
        n.inputs.assign(links.begin() + long(starts[i]), links.begin() + long(starts[i + 1]));
        n.parameters = std::move(parameters[i]), n.readsInputs = reads[i] != 0;
        if (!isImageSource(n.info->id)) continue;
        n.image = std::make_shared<const ImageSource>(readSource(n, maxImageSourceBytes - bytes, resolver));
        bytes += n.image->bytes();
    }
    for (const auto& [name, place] : doc["outputs"].members()) p.outputs.emplace(name, size_t(place.integer()));
    return p;
}

size_t lanesOf(const Program& p, size_t node) { return p.nodes[node].info->output == Kind::Scalar ? 1 : 4; }

// The fields of the targets: one float for each point where the place gives a number, else four.
std::vector<std::vector<float>> evaluateFields(const Program& p, const std::vector<size_t>& targets, int resolution) {
    const int n = resolution ? resolution : p.size;
    require(!targets.empty() && targets.size() <= 9 && n >= 8 && n <= p.size, "invalid texture evaluation target or resolution");
    for (const size_t target : targets) require(target < p.nodes.size(), "invalid target");
    std::vector<std::vector<size_t>> links;
    for (const Node& node : p.nodes) links.push_back(node.inputs);
    std::vector<std::vector<float>> fields(p.nodes.size());
    for (const DagLifetimeStep& step : planDagLifetime(links, p.order, targets).steps) {
        const Node& node = p.nodes[step.node];
        const std::string given = propertiesOf(node);
        const ImageSource none, &image = node.image ? *node.image : none;
        const std::vector<int32_t> levels = levelsOf(image);
        auto& out = fields[step.node];
        out.resize(size_t(n) * n * lanesOf(p, step.node));
        const auto input = [&](size_t i) { return i < node.inputs.size() ? view(fields[node.inputs[i]]) : fl_arr_f32{}; };
        {
            const ThreadMemory memory;
            if (nemi_fdg_texture_draw(fledge::detail::given(node.info->id), fledge::detail::given(given), n, input(0), input(1), input(2), items(std::span(image.rgb)),
                                      view(image.rgba32f), items(std::span(levels)), image.hasAlpha, view(out)))
                refuse();
        }
        for (const size_t gone : step.releaseAfter) std::vector<float>().swap(fields[gone]);
    }
    std::vector<std::vector<float>> result;
    for (size_t i = 0; i < targets.size(); ++i) {
        // the last use of a field takes it
        const bool again = std::find(targets.begin() + long(i) + 1, targets.end(), targets[i]) != targets.end();
        result.push_back(again ? fields[targets[i]] : std::move(fields[targets[i]]));
    }
    return result;
}

} // namespace

const std::vector<Op>& catalog() {
    // Never destroyed: a cancelled bake worker (livepatch CpuTextureJob, detached) may still read it during static
    // destruction at exit.
    static const std::vector<Op>& ops = *[] {
        const ThreadMemory memory;
        const auto& rows = *new std::vector<std::string>(texts(nemi_fdg_texture_ops()));
        auto* all = new std::vector<Op>;
        for (size_t i = 0; i + 1 < rows.size(); i += 2) {
            Op& op = all->emplace_back();
            op.id = rows[i].c_str(), op.output = Kind(rows[i + 1][0] - '0');
            for (size_t k = 1; k < rows[i + 1].size(); ++k) op.inputs.push_back(Kind(rows[i + 1][k] - '0'));
        }
        return all;
    }();
    return ops;
}

const Op& op(const std::string& id) {
    for (const Op& o : catalog())
        if (id == o.id) return o;
    throw std::invalid_argument("unknown texture graph operation: " + id);
}

float scalar(const Json& j, float fallback, float lo, float hi) {
    if (j.isNull()) return fallback;
    const std::string s = textOf(j);
    const SmallMemory memory;
    float out = 0;
    if (nemi_fdg_texture_number(given(s), fallback, lo, hi, &out)) refuse();
    return out;
}

int integer(const Json& j, int fallback, int lo, int hi) {
    if (j.isNull()) return fallback;
    const std::string s = textOf(j);
    const SmallMemory memory;
    int32_t out = 0;
    if (nemi_fdg_texture_whole(given(s), fallback, lo, hi, &out)) refuse();
    return out;
}

bool safeId(const std::string& id) {
    const SmallMemory memory;
    return nemi_fdg_texture_name(given(id));
}

Kind outputKind(const std::string& name) {
    const SmallMemory memory;
    int32_t out = 0;
    if (nemi_fdg_texture_output(given(name), &out)) refuse();
    return Kind(out);
}

void buildImageMips(ImageSource& s, size_t budget) {
    const size_t points = size_t(s.width) * size_t(s.height);
    require(points <= (s.hdr() ? s.rgba32f.size() / 4 : s.rgb.size()), "invalid RGB snapshot layout");
    const ThreadMemory memory;
    fl_arr_int levels{};
    if (nemi_fdg_texture_levels(s.width, s.height, int32_t(std::min(budget, kMost)), s.hdr() ? 16 : 4, &levels)) refuse();
    s.mips.clear();
    for (int64_t i = 0; i < levels.len; i += 3) s.mips.push_back({levels.ptr[i], levels.ptr[i + 1], size_t(levels.ptr[i + 2])});
    const ImageMip& last = s.mips.back();
    const size_t all = last.offset + size_t(last.width) * size_t(last.height);
    if (s.hdr()) s.rgba32f.resize(all * 4);
    else s.rgb.resize(all);
    nemi_fdg_texture_shrink(items(std::span(s.rgb)), view(s.rgba32f), levels, s.hasAlpha);
}

float mapRadiance(float v, float gain, bool reinhard) { return nemi_fdg_texture_shown(v, gain, reinhard); }

std::string imageSourceIdentity(const Node& n) {
    if (!isExternalImageSource(n.info->id)) return {};
    require(n.image != nullptr, "unresolved external image");
    const ImageSource& s = *n.image;
    return std::string(s.hdr() ? "rgba32f-linear-nearest-v1:" : s.hasAlpha ? "rgba8-nearest-v2:" : "rgb8-opaque-nearest-v2:") + std::to_string(s.width) + "x" +
           std::to_string(s.height) + (s.authoredMips ? ":authored-floor-v1:" : ":box-ceil-v1:") + std::to_string(s.mips.size());
}

Json properties(const std::string& id) {
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_texture_properties(given(id))));
}

bool requiresMaterialized(const Program& p) {
    for (const Node& n : p.nodes) {
        const std::string_view id = n.info->id;
        if (id != "normal" && (id == "customScalar" || id == "customColor" || !gpu::fusionPointwise(n))) return true;
    }
    return false;
}

Program compile(const Json& g, const Json& overrides, const ImageResolver& resolver) {
    const std::string graph = textOf(g);
    if (overrides.isObject() && overrides.size() == 0) return read(graph, {}, resolver);
    (void)read(graph, {}, resolver);
    return read(graph, textOf(overrides), resolver);
}

std::vector<Image> evaluateMany(const Program& p, const std::vector<size_t>& targets, int resolution) {
    const int n = resolution ? resolution : p.size;
    auto fields = evaluateFields(p, targets, resolution);
    std::vector<Image> result;
    for (size_t t = 0; t < targets.size(); ++t) {
        Image& img = result.emplace_back();
        img.width = img.height = n, img.name = "generated:texture-graph";
        img.rgba.resize(size_t(n) * n * 4);
        const SmallMemory memory;
        nemi_fdg_texture_bytes(view(fields[t]), p.nodes[targets[t]].info->output == Kind::Radiance, items(std::span(img.rgba)));
    }
    return result;
}

std::vector<float> evaluateRadiance(const Program& p, size_t target, int resolution) {
    require(target < p.nodes.size() && p.nodes[target].info->output == Kind::Radiance, "raw export requires radiance target");
    return std::move(evaluateFields(p, {target}, resolution).front());
}

Image evaluate(const Program& p, size_t target, int resolution) { return std::move(evaluateMany(p, {target}, resolution).front()); }

Json describeCatalog() {
    const ThreadMemory memory;
    fl_str out{};
    if (nemi_fdg_texture_catalog(&out)) refuse();
    return Json::parse(text(out));
}

// ---- fine structure of surfaces

namespace {
const SurfaceMorph& flat(const MacroMorphSpec& s) {
    static_assert(sizeof(SurfaceMorph) == sizeof(MacroMorphSpec) && std::is_trivially_copyable_v<MacroMorphSpec>);
    static_assert(offsetof(SurfaceMorph, kind) == offsetof(MacroMorphSpec, kind) && offsetof(SurfaceMorph, along_u) == offsetof(MacroMorphSpec, alongU));
    static_assert(offsetof(SurfaceMorph, width) == offsetof(MacroMorphSpec, width) && offsetof(SurfaceMorph, seed) == offsetof(MacroMorphSpec, seed));
    return reinterpret_cast<const SurfaceMorph&>(s);
}
} // namespace

MacroMorphSpec macroMorphSpec(std::string_view op, const Json& q) {
    MacroMorphSpec out;
    const int kind = macroMorphId(op);
    if (kind < 0) return out;
    const std::string s = textOf(q);
    const SmallMemory memory;
    SurfaceMorph m;
    if (nemi_fdg_surface_morph(kind, given(s), &m)) refuse();
    return value(m);
}

float sampleMacroMorphFiltered(const MacroMorphSpec& s, float u, float v, float fade) noexcept { return nemi_fdg_surface_morph_at(flat(s), u, v, fade); }

float sampleMacroMorph(const MacroMorphSpec& s, float u, float v, int resolution) noexcept {
    return nemi_fdg_surface_morph_at(flat(s), u, v, nemi_fdg_surface_morph_fade(flat(s), resolution));
}

float macroMorphFootprintFade(const MacroMorphSpec& s, float footprint) noexcept { return nemi_fdg_surface_morph_far(flat(s), footprint); }

MacroHeightSpec macroHeightSpec(const Json& q) {
    const std::string s = textOf(q);
    const SmallMemory memory;
    SurfaceHeight h;
    if (nemi_fdg_surface_height(given(s), &h)) refuse();
    return {h.amplitude, h.bound};
}

MetricNormalSpec metricNormalSpec(const Json& q) {
    const std::string s = textOf(q);
    const SmallMemory memory;
    SurfaceNormal n;
    if (nemi_fdg_surface_normal(given(s), &n)) refuse();
    return {n.tile_u, n.tile_v, n.bound, n.metres};
}

// ---- shaders

namespace gpu {
namespace {

// The graph as the calls take it.
struct Flat {
    std::vector<std::string> ids, properties;
    std::vector<int32_t> starts{0}, links, order, flags, levelStarts{0}, levels;
    std::vector<fl_str> names, given;

    explicit Flat(const Program& p) {
        for (const Node& node : p.nodes) {
            require(node.info != nullptr, "invalid materialized node");
            require(node.inputs.size() == node.info->inputs.size(), "invalid materialized node arity");
            names.push_back(fledge::detail::given(node.info->id));
            properties.push_back(propertiesOf(node));
            for (size_t k = 0; k < node.inputs.size(); ++k) {
                require(node.inputs[k] < p.nodes.size() && p.nodes[node.inputs[k]].info && p.nodes[node.inputs[k]].info->output == node.info->inputs[k],
                        "invalid materialized input kind");
                links.push_back(int32_t(node.inputs[k]));
            }
            starts.push_back(int32_t(links.size()));
            if (node.image) {
                const auto own = levelsOf(*node.image);
                levels.insert(levels.end(), own.begin(), own.end());
            }
            flags.push_back(node.image ? (node.image->hdr() ? 1 : 0) | (node.image->hasAlpha ? 2 : 0) : 0);
            levelStarts.push_back(int32_t(levels.size()));
        }
        for (const std::string& s : properties) given.push_back(fledge::detail::given(s));
        for (const size_t i : p.order) order.push_back(int32_t(i));
    }

    template <class Call, class... Rest> int32_t operator()(Call call, Rest... rest) const {
        return call(items(std::span(names)), items(std::span(given)), items(std::span(starts)), items(std::span(links)), items(std::span(order)),
                    items(std::span(flags)), items(std::span(levelStarts)), items(std::span(levels)), rest...);
    }
};

// `all` holds the texts for Metal and for GLSL of one shader after another.
Source sourceAt(const fl_arr_str& all, size_t i) { return {metalSource(text(all.ptr[2 * i])), {}, glslSource(text(all.ptr[2 * i + 1]))}; }

} // namespace

std::string literal(float v) {
    const ThreadMemory memory;
    return text(nemi_fdg_texture_shader_literal(v));
}

Source compile(const Program& p, size_t target, int n, bool floatHeight) {
    require(target < p.nodes.size() && n >= 8 && n <= p.size && n <= maxBakeSize, "GPU texture resolution must be 8..1024");
    const Flat graph(p);
    const ThreadMemory memory;
    fl_arr_str out{};
    if (graph(nemi_fdg_texture_shader_whole, int32_t(target), n, floatHeight, &out)) refuse();
    return sourceAt(out, 0);
}

bool sharesNormalInput(const Program& p, size_t target) {
    const auto normal = p.outputs.find("normal");
    return target < p.nodes.size() && normal != p.outputs.end() && p.nodes[target].info->output == Kind::Scalar && p.nodes[normal->second].inputs[0] == target;
}

PassPlan plan(const Program& p, size_t target, int n, bool shareScalar) {
    require(target < p.nodes.size(), "invalid GPU target");
    require(n >= 8 && n <= p.size && n <= maxBakeSize, "GPU texture resolution must be 8..1024");
    const Flat graph(p);
    const ThreadMemory memory;
    fl_arr_str out{};
    if (graph(nemi_fdg_texture_shader_plan, int32_t(target), n, shareScalar && sharesNormalInput(p, target), &out)) refuse();
    if (out.len < 4) return {sourceAt(out, 0), {}, false, 0};
    return {sourceAt(out, 0), sourceAt(out, 1), true, size_t(n) * n * sizeof(float)};
}

namespace {
std::vector<size_t> bytesOf(const Program& p, int n) {
    std::vector<size_t> bytes;
    for (size_t i = 0; i < p.nodes.size(); ++i) {
        require(p.nodes[i].info != nullptr, "invalid materialized node");
        bytes.push_back(size_t(n) * n * lanesOf(p, i) * sizeof(float));
    }
    return bytes;
}
std::vector<std::vector<size_t>> linksOf(const Program& p) {
    std::vector<std::vector<size_t>> links;
    for (const Node& node : p.nodes) links.push_back(node.inputs);
    return links;
}
} // namespace

MaterializedDagPlan planMaterializedDag(const Program& p, const std::vector<size_t>& targets, int n, size_t budget, bool retainAll) {
    require(n >= 8 && n <= p.size && n <= maxBakeSize, "invalid materialized resolution");
    return lowerDagSlots(linksOf(p), p.order, targets, bytesOf(p, n), budget, 3, retainAll);
}

Source compileMaterializedNode(const Program& p, size_t target, int n) {
    require(target < p.nodes.size() && n >= 8 && n <= p.size && n <= maxBakeSize, "invalid materialized node target");
    const Flat graph(p);
    const int32_t region[] = {1, int32_t(target), 0};
    const ThreadMemory memory;
    fl_arr_str out{};
    if (graph(nemi_fdg_texture_shader_places, items(std::span(region)), n, &out)) refuse();
    return sourceAt(out, 0);
}

bool fusionPointwise(const Node& node) {
    const SmallMemory memory;
    return nemi_fdg_texture_simple(given(node.info->id), node.readsInputs);
}

MaterializedSources compileMaterializedDag(const Program& p, const std::vector<size_t>& targets, int n, size_t budget, bool fusePointwise, bool paddedResult,
                                           bool incremental, bool rawRadiance, size_t residentRadianceBpp) {
    require(n >= 8 && n <= p.size && n <= maxBakeSize && budget <= materializedBudgetBytes, "invalid materialized resolution or budget");
    MaterializedSources r;
    const bool oneLight = targets.size() == 1 && targets.front() < p.nodes.size() && p.nodes[targets.front()].info->output == Kind::Radiance;
    if (rawRadiance) require(!paddedResult && oneLight, "raw HDR readback requires one radiance target");
    if (residentRadianceBpp)
        require(!rawRadiance && paddedResult && (residentRadianceBpp == 8 || residentRadianceBpp == 16) && oneLight, "resident HDR requires one radiance target");
    const size_t bpp = residentRadianceBpp ? residentRadianceBpp : rawRadiance ? 16u : 4u;
    r.resultBytes = size_t(n) * size_t(n) * bpp;
    r.resultCapacityBytes = paddedResult ? gfx::rgbaCopyLayout(n, n, bpp).bytes : r.resultBytes;
    require(r.resultCapacityBytes >= r.resultBytes && r.resultCapacityBytes < budget, "materialized result exceeds budget");
    // Conservatively reserve every authored image source, including unused nodes.
    for (const Node& node : p.nodes) {
        require(node.info != nullptr, "invalid materialized node");
        if (!isImageSource(node.info->id)) continue;
        require(node.image != nullptr, "missing resolved image source");
        const size_t bytes = node.image->bytes();
        require(bytes <= budget - r.resultCapacityBytes - r.imageSourceBytes, "image source exceeds materialized budget");
        r.imageSourceBytes += bytes;
    }
    const size_t left = budget - r.resultCapacityBytes - r.imageSourceBytes;
    FusionPlan fusion;
    if (fusePointwise) {
        std::vector<bool> simple;
        for (const Node& node : p.nodes) simple.push_back(fusionPointwise(node));
        fusion = planPointwiseFusion(linksOf(p), p.order, targets, simple);
        r.plan = lowerDagSlots(fusion.edges, p.order, targets, bytesOf(p, n), left, 3, incremental);
        r.reachableNodes = fusion.reachable, r.fusedNodes = fusion.reachable - fusion.passes;
    } else {
        r.plan = planMaterializedDag(p, targets, n, left, incremental);
        r.reachableNodes = r.plan.schedule.passes.size();
    }
    r.nodes.resize(p.nodes.size()), r.regionMembers.resize(p.nodes.size());
    std::vector<int32_t> regions;
    const auto add = [&](const std::vector<size_t>& list) {
        regions.push_back(int32_t(list.size()));
        for (const size_t i : list) regions.push_back(int32_t(i));
    };
    for (const ScheduledPass& pass : r.plan.schedule.passes) {
        auto& members = r.regionMembers[pass.pipeline];
        members = fusePointwise ? fusion.regions.at(pass.pipeline).nodes : std::vector<size_t>{pass.pipeline};
        add(members), add(fusePointwise ? fusion.regions.at(pass.pipeline).inputs : std::vector<size_t>{});
    }
    {
        const Flat graph(p);
        const ThreadMemory memory;
        fl_arr_str out{};
        if (graph(nemi_fdg_texture_shader_places, items(std::span(regions)), n, &out)) refuse();
        for (size_t i = 0; i < r.plan.schedule.passes.size(); ++i) r.nodes[r.plan.schedule.passes[i].pipeline] = sourceAt(out, i);
    }
    r.totalBytes = r.plan.allocatedBytes + r.resultCapacityBytes + r.imageSourceBytes;
    for (const size_t target : targets) {
        const Kind kind = p.nodes[target].info->output;
        r.packs.push_back(residentRadianceBpp ? packRadianceTextureKernel(n, residentRadianceBpp).source
                          : rawRadiance       ? packRadianceFloatKernel(n)
                                              : packMaterializedKernelAt(materializedValue(kind), n, 0, kind == Kind::Radiance));
    }
    return r;
}

} // namespace gpu
} // namespace nemi::render::texture_graph
