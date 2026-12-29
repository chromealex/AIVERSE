// The C++ side of engine/fledge/cue_graph.fdg, emitter_files.fdg and effect_routes.fdg: graphs of cues, their order, files of emitters
// and the routes of events.
#include "SpectraFxCuePriority.h"
#include "SpectraFxEmitterAsset.h"
#include "SpectraFxGpuEmitterAsset.h"
#include "SpectraFxGpuRoutes.h"
#include "SpectraFxGraphAsset.h"
#include "SpectraFxGraphAuthoring.h"
#include "engine/fledge/Call.h"
#include <cstddef>
#include <exception>
#include <memory>

namespace nemi::fx {
using namespace fledge::detail;

namespace {
using Row = SpectraFxGraph::Row;
static_assert(sizeof(Row) == sizeof(CueNode) && offsetof(Row, letters) == offsetof(CueNode, letters) && offsetof(Row, tint) == offsetof(CueNode, r) && offsetof(Row, offset) == offsetof(CueNode, x));

struct Part { // CuePart
    uint32_t id;
    int32_t ends;
    float3 position;
    float scale;
    float4 tint;
};
static_assert(sizeof(Part) == sizeof(CuePart) && offsetof(Part, tint) == offsetof(CuePart, r));

struct Stage { // EmitterStage
    int32_t stage, enabled, letters;
    float scale;
    float4 tint;
};
static_assert(sizeof(Stage) == sizeof(EmitterStage) && offsetof(Stage, tint) == offsetof(EmitterStage, r));

// Memory for what a call writes, without filling it before.
template<class T, size_t N> struct Room {
    alignas(T) std::byte bytes[N * sizeof(T)];
    T* data() { return reinterpret_cast<T*>(bytes); }
    T& operator[](size_t i) { return data()[i]; }
    Items first(size_t n) { return {bytes, n, sizeof(T)}; }
};

template<class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }

Items letters(const JsonRows& of) { return items(std::span(reinterpret_cast<const uint8_t*>(of.texts.data()), of.texts.size())); }

JsonRows rowsOf(const Json& json) {
    JsonRows out;
    out.rows.reserve(128);
    out.texts.reserve(1024);
    out.add(json);
    return out;
}

GivenTexts namesOf(const std::vector<SpectraFxNode>& nodes) {
    GivenTexts out;
    out.list.reserve(nodes.size());
    for (const auto& n : nodes) out.list.push_back(given(n.parameter));
    return out;
}

// The first text says what is wrong.
bool good(const fl_arr_str& texts, std::string* error) {
    const std::string wrong = texts.len ? text(texts.ptr[0]) : "out of memory";
    if (error) *error = wrong;
    return wrong.empty();
}

// The same for a number that says what is wrong.
bool good(int fault, fl_str (*words)(int32_t), std::string* error) {
    if (error) {
        const SmallMemory memory;
        *error = fault ? text(words(fault)) : std::string();
    }
    return fault == 0;
}

// A text that is no document gives no answer; then the reader of Json says what is wrong with it.
bool isDocument(const fl_arr_str& texts, const std::string& text, std::string* error) {
    if (texts.len) return true;
    try {
        Json::parse(text);
        if (error) *error = "unreadable file";
    } catch (const std::exception& e) {
        if (error) *error = e.what();
    }
    return false;
}

Items letters(const std::string& text) { return items(std::span(reinterpret_cast<const uint8_t*>(text.data()), text.size())); }
} // namespace

size_t rankCues(std::span<const uint64_t> keys, std::span<const uint8_t> actions, std::span<const double> scores,
                size_t limit, std::span<uint32_t> out) {
    const SmallMemory memory;
    return size_t(nemi_fdg_cue_rank(items(keys), items(actions), items(scores), int32_t(limit), items(out)));
}

void SpectraFxGraph::setNodes(std::vector<SpectraFxNode> nodes) {
    nodes_ = std::move(nodes);
    rows_.clear();
    rows_.reserve(nodes_.size());
    for (const auto& n : nodes_) rows_.push_back(row(n));
    const SmallMemory memory;
    fault_ = nemi_fdg_cue_graph_fault(all(rows_));
}

bool SpectraFxGraph::validate(std::string* error) const { return good(fault_, nemi_fdg_cue_graph_faults, error); }

SpectraFxGraph::Result SpectraFxGraph::execute(const SpectraFxCue& input, const SpectraFxGraphParameters& params,
                                               SpectraFxCueBridge& bridge, SpectraFxCommandQueue& queue) const {
    Result result;
    if (fault_) return result;
    Room<float4, kMaxNodes> values;
    Room<Part, 2 * kMaxNodes> cues;
    const size_t n = rows_.size();
    cues[0] = {input.id, 0, input.position, input.scale, input.tint};
    for (size_t i = 0; i < n; ++i) {
        const auto take = [&](const auto& from, auto&& put) {
            const auto it = from.find(nodes_[i].parameter);
            values[i] = it != from.end() ? put(it->second) : float4{-1, -1, -1, -1};
        };
        switch (nodes_[i].kind) {
        case SpectraFxNodeKind::ParameterScale: take(params.scalars, [](float v) { return float4{v, 0, 0, 0}; }); break;
        case SpectraFxNodeKind::ParameterTint: take(params.colors, [](float4 v) { return v; }); break;
        case SpectraFxNodeKind::Gate: take(params.flags, [](bool v) { return float4{v ? 1.0f : 0.0f, 0, 0, 0}; }); break;
        default: break;
        }
    }
    int count = 0;
    {
        const SmallMemory memory;
        count = nemi_fdg_cue_graph_run(all(rows_), input.key != 0, items(std::span(&values[0].x, n * 4)), cues.first(2 * n));
    }
    result.valid = count >= 0;
    for (int i = 0; i < count; ++i) {
        const Part& sent = cues[n + size_t(i)];
        SpectraFxCue out = input;
        out.id = sent.id;
        out.position = sent.position;
        out.scale = sent.scale;
        out.tint = sent.tint;
        if (bridge.dispatch(out, queue)) ++result.emitted;
        else ++result.rejected;
    }
    return result;
}

bool SpectraFxGraphAuthoring::edit(int what, size_t index, SpectraFxNode node, size_t source, std::string* error) {
    const auto place = [](size_t i) { return i > kMost ? -1 : int32_t(i); };
    const Row one = SpectraFxGraph::row(node);
    const size_t n = graph_.rows_.size();
    std::vector<Row> rows;
    rows.reserve(n + 1);
    rows = graph_.rows_;
    rows.resize(n + 1);
    int fault = 0;
    {
        const SmallMemory memory;
        fault = nemi_fdg_cue_graph_edit(all(rows), int32_t(n), what, place(index), place(source), items(std::span(&one, 1)));
    }
    if (!good(fault, nemi_fdg_cue_graph_faults, error)) return false;
    auto& nodes = graph_.nodes_;
    if (what == 0) nodes.push_back(std::move(node));
    else if (what == 1) nodes[index] = std::move(node);
    else if (what == 2) nodes.erase(nodes.begin() + std::ptrdiff_t(index));
    rows.resize(nodes.size());
    for (size_t i = 0; i < nodes.size(); ++i) nodes[i].source = rows[i].source;
    graph_.rows_ = std::move(rows);
    ++revision_;
    return true;
}

namespace {
// `call` gives a graph to the places it gets.
template<class Call> bool readGraph(size_t size, SpectraFxGraphAsset& out, std::string* error, const std::string* text_, Call call) {
    Room<Row, SpectraFxGraph::kMaxNodes> rows;
    const size_t most = size + 4;
    const std::unique_ptr<float[]> values(new float[most]);
    int32_t counts[4]{};
    const ThreadMemory memory;
    const fl_arr_str texts = call(rows.first(SpectraFxGraph::kMaxNodes), items(std::span(values.get(), most)), items(std::span(counts)));
    if ((text_ && !isDocument(texts, *text_, error)) || !good(texts, error)) return false;
    SpectraFxGraphAsset made;
    const fl_str* next = texts.ptr + 1;
    const float* value = values.get();
    made.name = text(*next++);
    std::vector<SpectraFxNode> nodes;
    nodes.reserve(size_t(counts[0]));
    for (int i = 0; i < counts[0]; ++i) nodes.push_back(SpectraFxGraph::node(rows[size_t(i)], text(*next++)));
    made.graph.setNodes(std::move(nodes));
    for (int i = 0; i < counts[1]; ++i) made.defaults.setScalar(text(*next++), *value++);
    for (int i = 0; i < counts[2]; ++i, value += 4) made.defaults.setColor(text(*next++), {value[0], value[1], value[2], value[3]});
    for (int i = 0; i < counts[3]; ++i) made.defaults.setFlag(text(*next++), *value++ != 0);
    out = std::move(made);
    return true;
}
} // namespace

bool SpectraFxGraphAssetCodec::read(const Json& json, SpectraFxGraphAsset& out, std::string* error) {
    const JsonRows doc = rowsOf(json);
    return readGraph(doc.texts.size(), out, error, nullptr,
                     [&](Items nodes, Items values, Items counts) { return nemi_fdg_cue_graph_read(letters(doc), all(doc.rows), nodes, values, counts); });
}

bool SpectraFxGraphAssetCodec::readText(const std::string& text, SpectraFxGraphAsset& out, std::string* error) {
    return readGraph(text.size(), out, error, &text,
                     [&](Items nodes, Items values, Items counts) { return nemi_fdg_cue_graph_read_text(letters(text), nodes, values, counts); });
}

Json SpectraFxGraphAssetCodec::write(const SpectraFxGraphAsset& asset) {
    GivenTexts names;
    std::vector<float> values;
    for (const auto& [name, v] : asset.defaults.scalars) names.list.push_back(given(name)), values.push_back(v);
    for (const auto& [name, v] : asset.defaults.colors) names.list.push_back(given(name)), values.insert(values.end(), {v.x, v.y, v.z, v.w});
    for (const auto& [name, v] : asset.defaults.flags) names.list.push_back(given(name)), values.push_back(v ? 1.0f : 0.0f);
    const int32_t counts[4]{int32_t(asset.graph.nodes().size()), int32_t(asset.defaults.scalars.size()), int32_t(asset.defaults.colors.size()),
                            int32_t(asset.defaults.flags.size())};
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_cue_graph_write(given(asset.name), all(asset.graph.rows()), namesOf(asset.graph.nodes()), all(values), names,
                                                     items(std::span(counts)))));
}

namespace {
Stage row(const SpectraFxStageDef& s) { return {int32_t(s.stage), s.enabled, int32_t(s.effect.size()), s.scale, s.tint}; }

struct Stages {
    std::vector<Stage> rows;
    GivenTexts effects;
    explicit Stages(const SpectraFxEmitterProgram& program) {
        for (const auto& s : program.stages) {
            rows.push_back(row(s));
            effects.list.push_back(given(s.effect));
        }
    }
};
} // namespace

bool SpectraFxEmitterProgram::validate(std::string* error) const {
    Stage few[5];
    const size_t n = std::min(stages.size(), std::size(few)); // five are as wrong as more
    for (size_t i = 0; i < n; ++i) few[i] = row(stages[i]);
    int fault = 0;
    {
        const SmallMemory memory;
        fault = nemi_fdg_emitter_stages_fault(items(std::span(few, n)));
    }
    return good(fault, nemi_fdg_emitter_stages_faults, error);
}

namespace {
bool takeStages(const fl_arr_str& texts, const Stage* rows, SpectraFxEmitterProgram& output, std::string* error) {
    if (!good(texts, error)) return false;
    output.stages.clear();
    for (int64_t i = 1; i < texts.len; ++i) {
        const Stage& s = rows[i - 1];
        output.stages.push_back({SpectraFxStage(s.stage), s.enabled != 0, text(texts.ptr[i]), s.scale, s.tint});
    }
    return true;
}
} // namespace

bool SpectraFxEmitterAssetCodec::read(const Json& root, SpectraFxEmitterProgram& output, std::string* error) {
    const JsonRows doc = rowsOf(root);
    Room<Stage, 4> rows;
    const ThreadMemory memory;
    return takeStages(nemi_fdg_emitter_stages_read(letters(doc), all(doc.rows), rows.first(4)), rows.data(), output, error);
}

bool SpectraFxEmitterAssetCodec::readText(const std::string& json, SpectraFxEmitterProgram& output, std::string* error) {
    Room<Stage, 4> rows;
    const ThreadMemory memory;
    const fl_arr_str texts = nemi_fdg_emitter_stages_read_text(letters(json), rows.first(4));
    return isDocument(texts, json, error) && takeStages(texts, rows.data(), output, error);
}

Json SpectraFxEmitterAssetCodec::write(const SpectraFxEmitterProgram& program) {
    Stages all(program);
    const ThreadMemory memory;
    return Json::parse(text(nemi_fdg_emitter_stages_write(items(std::span(all.rows)), all.effects)));
}

namespace {
template<class Call> bool readGpu(SpectraFxHybridEmitter::Config& output, std::string* error, const std::string* text_, Call call) {
    using Config = SpectraFxHybridEmitter::Config;
    using Shape = SpectraFxGpuBillboardRenderer::Shape;
    Config c;
    auto& [backend, cpuEffect, impactEffect, look, around, spawn, lod, quality, autoSpawn, compacts, unsorted, sorts, fallback] = c;
    GpuEmitter e{int32_t(backend.preference), int32_t(backend.required), int32_t(backend.particles), backend.allowCpuFallback,
                 int32_t(quality), int32_t(fallback), unsorted, sorts, compacts,
                 spawn.particlesPerSecond, spawn.particlesPerMeter, spawn.lifetime, spawn.speed, spawn.spread, spawn.radius,
                 int32_t(spawn.startupBurst), int32_t(spawn.seed), int32_t(spawn.maxSpawnsPerFrame), int32_t(spawn.shape),
                 look.color.x, look.color.y, look.color.z, look.radius, look.additive, int32_t(look.shape),
                 look.crystalThicknessRatio, look.crystalNormal.x, look.crystalNormal.y, look.crystalNormal.z, look.crystalVariation, look.crystalTumbleTurns,
                 look.crystalEdgeAA, int32_t(look.crystalSeed),
                 around.acceleration.x, around.acceleration.y, around.acceleration.z, around.damping, around.collideGround, around.reportImpacts,
                 around.groundHeight, around.restitution, around.tangentRetention,
                 lod.nearDistance, lod.farDistance, lod.farSpawnScale, lod.cullBeyondFar};
    const ThreadMemory memory;
    const fl_arr_str texts = call(fl_arr_GpuEmitter{&e, 1});
    if ((text_ && !isDocument(texts, *text_, error)) || !good(texts, error)) return false;
    cpuEffect = text(texts.ptr[1]);
    impactEffect = text(texts.ptr[2]);
    backend = {SpectraFxExecutionPreference(e.preference), SpectraFxFeature(e.required), uint32_t(e.particles), e.may_use_cpu != 0};
    look = {{e.r, e.g, e.b}, e.size, e.is_additive != 0, Shape(e.look), e.thickness, {e.nx, e.ny, e.nz}, e.variation, e.turns,
            e.smooths_edges != 0, uint32_t(e.crystal_seed)};
    around = {{e.ax, e.ay, e.az}, e.damping, e.has_ground != 0, e.tells_impacts != 0, e.ground, e.bounce, e.slide};
    spawn = {e.rate, e.per_metre, uint32_t(e.burst), e.life, e.speed, e.spread, uint32_t(e.seed), uint32_t(e.most), FxShape(e.spawn_shape), e.spawn_radius};
    lod = {e.near, e.far, e.far_share, e.is_cut_far != 0};
    quality = FxQuality(e.quality);
    fallback = Config::CpuFallback(e.runs_effect);
    compacts = e.compacts != 0;
    unsorted = e.is_unsorted_fine != 0;
    sorts = e.sorts != 0;
    output = std::move(c);
    return true;
}

} // namespace

bool SpectraFxGpuEmitterAsset::read(const Json& doc, SpectraFxHybridEmitter::Config& output, std::string* error) {
    const JsonRows rows = rowsOf(doc);
    return readGpu(output, error, nullptr, [&](fl_arr_GpuEmitter to) { return nemi_fdg_emitter_gpu_read(letters(rows), all(rows.rows), to); });
}

bool SpectraFxGpuEmitterAsset::readText(const std::string& text, SpectraFxHybridEmitter::Config& output, std::string* error) {
    return readGpu(output, error, &text, [&](fl_arr_GpuEmitter to) { return nemi_fdg_emitter_gpu_read_text(letters(text), to); });
}

namespace {
template<class Call> bool readRoutes(SpectraFxGpuRouteAsset::Routes& result, std::string* error, SpectraFxGpuBudgetGovernor::Config* gpuBudget,
                                     std::optional<FxQuality>* sceneQuality, SpectraFxSignificance::Config* cuePriority, const std::string* text_, Call call) {
    SpectraFxGpuBudgetGovernor::Config budget;
    SpectraFxSignificance::Config rank;
    EffectLimits l{-1, 0, budget.targetFrameMs, budget.minSpawnScale, rank.nearDistance, rank.farDistance, rank.targetRadiusPixels,
                   rank.peripheralMultiplier, rank.behindMultiplier};
    Room<EffectRoute, 64> rows;
    const ThreadMemory memory;
    const fl_arr_str texts = call(fl_arr_EffectLimits{&l, 1}, fl_arr_EffectRoute{rows.data(), 64});
    if ((text_ && !isDocument(texts, *text_, error)) || !good(texts, error)) return false;
    SpectraFxGpuRouteAsset::Routes next;
    for (int64_t i = 0; i < texts.len / 2; ++i) {
        const EffectRoute& r = rows[size_t(i)];
        auto& entry = next[uint16_t(r.event)];
        entry.eventType = uint16_t(r.event);
        entry.importance = r.weight;
        entry.playback = {text(texts.ptr[1 + 2 * i]), r.is_on != 0, r.seconds, text(texts.ptr[2 + 2 * i]), uint32_t(r.room)};
    }
    result = std::move(next);
    budget.targetFrameMs = l.frame;
    budget.minSpawnScale = l.least;
    if (gpuBudget) *gpuBudget = budget;
    if (sceneQuality) *sceneQuality = l.quality < 0 ? std::nullopt : std::optional(FxQuality(l.quality));
    if (cuePriority) *cuePriority = {l.ranks != 0, l.near, l.far, l.pixels, l.beside, l.behind};
    return true;
}
} // namespace

bool SpectraFxGpuRouteAsset::read(const Json& doc, Routes& result, std::string* error, SpectraFxGpuBudgetGovernor::Config* gpuBudget,
                                  std::optional<FxQuality>* sceneQuality, SpectraFxSignificance::Config* cuePriority) {
    const JsonRows rows = rowsOf(doc);
    return readRoutes(result, error, gpuBudget, sceneQuality, cuePriority, nullptr, [&](fl_arr_EffectLimits limits, fl_arr_EffectRoute to) {
        return nemi_fdg_effect_routes_read(letters(rows), all(rows.rows), limits, to);
    });
}

bool SpectraFxGpuRouteAsset::readText(const std::string& text, Routes& routes, std::string* error, SpectraFxGpuBudgetGovernor::Config* gpuBudget,
                                      std::optional<FxQuality>* sceneQuality, SpectraFxSignificance::Config* cuePriority) {
    return readRoutes(routes, error, gpuBudget, sceneQuality, cuePriority, &text, [&](fl_arr_EffectLimits limits, fl_arr_EffectRoute to) {
        return nemi_fdg_effect_routes_read_text(letters(text), limits, to);
    });
}

} // namespace nemi::fx
