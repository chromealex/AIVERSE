// The C++ side of engine/fledge/cue_graph.fdg, emitter_files.fdg and effect_routes.fdg: the order of cues, files of emitters
// and the routes of events.
#include "SpectraFxCuePriority.h"
#include "SpectraFxGpuEmitterAsset.h"
#include "SpectraFxGpuRoutes.h"
#include "engine/fledge/Call.h"
#include <cstddef>
#include <exception>
#include <memory>

namespace nemi::fx {
using namespace fledge::detail;

namespace {
// Memory for what a call writes, without filling it before.
template<class T, size_t N> struct Room {
    alignas(T) std::byte bytes[N * sizeof(T)];
    T* data() { return reinterpret_cast<T*>(bytes); }
    T& operator[](size_t i) { return data()[i]; }
    Items first(size_t n) { return {bytes, n, sizeof(T)}; }
};

template<class T> Items all(const T& list) { return items(std::span(list)); }

Items letters(const JsonRows& of) { return items(std::span(reinterpret_cast<const uint8_t*>(of.texts.data()), of.texts.size())); }

JsonRows rowsOf(const Json& json) {
    JsonRows out;
    out.rows.reserve(128);
    out.texts.reserve(1024);
    out.add(json);
    return out;
}

// The first text says what is wrong.
bool good(const fl_arr_str& texts, std::string* error) {
    const std::string wrong = texts.len ? text(texts.ptr[0]) : "out of memory";
    if (error) *error = wrong;
    return wrong.empty();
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
