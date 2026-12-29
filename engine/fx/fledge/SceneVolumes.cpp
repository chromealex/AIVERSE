// Volumes and clouds of particles of a scene, over engine/fledge/volume_scene.fdg.
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraSceneVolumeWorld.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace nemi::spectra {
using namespace fledge::detail;

namespace {
// Functions for the length of a call.
template<class F, class To> To calls(F& f) {
    return {[]<class R, class... A>(R (*)(void*, A...)) {
        return +[](void* self, A... a) -> R { return (*static_cast<F*>(self))(a...); };
    }(decltype(To::fn){}), &f};
}
template<class F> struct Calls {
    F f;
    template<class To> operator To() { return calls<F, To>(f); }
};
template<class F> Calls(F) -> Calls<F>;

enum Mark { IsThere = 1, HasField = 2, HasParticles = 4, ByDepth = 8 };
// `Effects` of volume_scene.fdg.
struct Rows {
    GivenTexts ids, names;
    std::vector<int64_t> marks;
    std::vector<float> places;
    void add(const std::string& id, const std::string& name, uint32_t revision, int what, render::float3 at, float scale) {
        ids.list.push_back(given(id));
        names.list.push_back(given(name));
        marks.insert(marks.end(), {int64_t(revision), what});
        places.insert(places.end(), {at.x, at.y, at.z, scale});
    }
    fl_arr_long marked() { return {marks.data(), int64_t(marks.size())}; }
    fl_arr_f32 placed() { return {places.data(), int64_t(places.size())}; }
};

GraphRuntimeOptions onCard(const fx::SdfResourceReader& reader) {
    GraphRuntimeOptions options;
    options.preference = ComputePreference::RequireGpu;
    options.gpuProgram = true;
    options.proceduralBillboards = true;
    options.sdfReader = reader;
    return options;
}
bool begin(GraphRuntime& particles, const std::map<std::string, float>& parameters, render::float3 at, render::float3 direction) {
    for (const auto& [name, value] : parameters)
        if (!particles.setNamedProgramParameter(name, value, false)) return false;
    return particles.burstAt(at, direction);
}
const std::string& orElse(const std::string& reason, const std::string& other) { return reason.empty() ? other : reason; }
} // namespace

// ---- clouds of particles

void SceneVolumetricParticleWorld::clear() {
    entries_.clear();
    depthTarget_.clear();
    error_.clear();
    appearanceFrameReady_ = true;
}

bool SceneVolumetricParticleWorld::hasDepth() const {
    return std::ranges::any_of(entries_, [](const auto& e) { return e.second.depthAware; });
}

void SceneVolumetricParticleWorld::synchronize(gfx::Device& device, const std::vector<SceneVolumetricParticleSource>& sources, const fx::SdfResourceReader& reader) {
    error_.clear();
    if (sources.empty() && entries_.empty()) return;
    Rows now, wanted;
    std::vector<std::map<std::string, Entry>::iterator> there;
    for (auto e = entries_.begin(); e != entries_.end(); ++e) {
        there.push_back(e);
        now.add(e->first, e->second.effect, e->second.revision, IsThere, {}, 1);
    }
    for (const auto& s : sources) wanted.add(s.identity, s.effect, s.revision, s.graph ? IsThere : 0, s.position, s.scale);
    Calls drop{[&](int32_t i) { entries_.erase(there[size_t(i)]); }};
    Calls follow{[](int32_t, int32_t) { return true; }};
    Calls say{[&](fl_str why) { error_ = text(why); }};
    Calls admit{[&](int32_t i) {
        const auto& s = sources[size_t(i)];
        const auto fail = [&](const std::string& why) {
            error_ = why;
            return false;
        };
        if (s.scale != 1.f) return fail("Volumetric particles require unit source scale");
        auto runtime = std::make_unique<GraphRuntime>();
        if (!runtime->initGraph(&device, *s.graph, Json::object(), onCard(reader)) || !runtime->gpuActive() || !runtime->dataInterfaceBindings().empty())
            return fail(orElse(runtime->reason(), "Volumetric particle graph needs a compatible GPU program without live data interfaces"));
        if (!begin(*runtime, s.parameters, s.position, s.direction)) return fail(orElse(runtime->reason(), "Volumetric particle source rejected"));
        Entry entry{s.effect, s.revision, s.depthAware, std::move(runtime)};
        entry.appearance.activate();
        entries_.emplace(s.identity, std::move(entry));
        return true;
    }};
    const fl_str full = given("Volumetric particle scene capacity reached");
    const ThreadMemory memory;
    nemi_fdg_volumes_synchronize(now.ids, now.names, now.marked(), now.placed(), wanted.ids, wanted.names, wanted.marked(), wanted.placed(), false,
                                 int32_t(capacity), full, full, drop, follow, admit, say);
}

void SceneVolumetricParticleWorld::prepare(const fx::SpectraFxView& view, float dt) {
    if (!view.valid() || !std::isfinite(dt) || dt < 0) return;
    for (auto& [id, e] : entries_) {
        e.runtime->setView(view);
        if (!e.runtime->step(dt)) error_ = e.runtime->reason();
    }
}

std::optional<fx::LiveFxTarget> SceneVolumetricParticleWorld::target(const Entry& e) {
    if (!e.appearance.publication() || !e.runtime->liveVolumeAppearanceEligible()) return {};
    const auto count = e.runtime->gpuStats().alive;
    if (!count) return {};
    return fx::LiveFxTarget{-1, e.appearance.publication(), e.appearance.version(), e.appearance.value(), count, e.effect};
}

std::vector<fx::LiveFxTarget> SceneVolumetricParticleWorld::liveAppearanceTargets() const {
    std::vector<fx::LiveFxTarget> result;
    for (const auto& [id, e] : entries_)
        if (auto t = target(e)) result.push_back(std::move(*t));
    return result;
}

std::optional<fx::LiveFxTarget> SceneVolumetricParticleWorld::liveAppearanceTarget(uint64_t publication) const {
    if (publication)
        for (const auto& [id, e] : entries_)
            if (e.appearance.publication() == publication) return target(e);
    return {};
}

bool SceneVolumetricParticleWorld::publishLiveAppearance(uint64_t publication, uint64_t version, const fx::LiveFxAppearance& value) {
    if (!publication || !ComputeParticles::validLiveVolumeAppearance(value)) return false;
    for (auto& [id, e] : entries_)
        if (e.appearance.publication() == publication) {
            if (!target(e) || !e.appearance.publish(publication, version, value)) return false;
            return e.pending = true;
        }
    return false;
}

bool SceneVolumetricParticleWorld::liveAppearanceFrameReady() const noexcept {
    return appearanceFrameReady_ && std::ranges::none_of(entries_, [](const auto& e) { return e.second.pending; });
}

void SceneVolumetricParticleWorld::drawInline(const fx::FxFog& fog, render::Renderer3D* renderer) {
    appearanceFrameReady_ = true;
    for (auto& [id, e] : entries_) {
        if (e.depthAware) continue;
        if (!e.edited()) e.runtime->draw(fog, renderer);
        else if (e.runtime->drawLiveVolume(fog, e.appearance.value())) e.pending = false;
        else appearanceFrameReady_ = false;
    }
}

gfx::TextureHandle SceneVolumetricParticleWorld::composeDepth(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color,
                                                              gfx::TextureHandle depth) {
    if (!hasDepth()) return {};
    const auto out = depthTarget_.compose(device, frame, color, depth, [&](gfx::TextureHandle sampled) {
        bool ok = true;
        for (auto& [id, e] : entries_) {
            if (!e.depthAware || (e.edited() ? e.runtime->drawLiveVolumeDepth(sampled, e.appearance.value()) : e.runtime->drawWithVolumeDepth(sampled))) continue;
            error_ = e.runtime->reason();
            ok = false;
        }
        return ok;
    });
    if (!out.valid() && error_.empty()) error_ = depthTarget_.error();
    for (auto& [id, e] : entries_)
        if (e.depthAware && e.edited()) (out.valid() ? e.pending : appearanceFrameReady_) = false;
    return out;
}

namespace volume {

// ---- the renderers of the views

GpuVolumeRenderer* VolumeViewRenderers::acquire(uint64_t key) {
    if (!key) return &primary_;
    for (auto& v : others_)
        if (v.renderer && v.key == key) return v.renderer.get();
    for (auto& v : others_)
        if (!v.renderer) {
            v = {key, std::make_unique<GpuVolumeRenderer>()};
            return v.renderer.get();
        }
    return nullptr;
}

void VolumeViewRenderers::retain(const std::set<uint64_t>& live) {
    for (auto& v : others_)
        if (v.renderer && !live.contains(v.key)) v = {};
}

void VolumeViewRenderers::shutdown() {
    primary_.shutdown();
    others_ = {};
}

size_t VolumeViewRenderers::allocatedBytes() const {
    size_t n = primary_.allocatedBytes();
    for (const auto& v : others_)
        if (v.renderer) n += v.renderer->allocatedBytes();
    return n;
}

// ---- one volume

bool VolumeInstance::fail(const std::string& why) {
    error_ = why;
    return false;
}

bool VolumeInstance::init(gfx::Device& device, const Asset& asset, float3 anchor, const fx::SdfResourceReader& reader, float scale,
                          const functional::SceneFunctionalAsset* analytic) {
    if (!between(scale, .001f, 100.f) || !validAttachment(asset.attachment) || !supportsVolumeRender(device) || !bounded(anchor, 1e6f) ||
        !between(asset.physisWindResponse, 0, 20) || !between(asset.physisGravityBlend, 0, 1))
        return fail("Invalid volume anchor or GPU backend");
    std::optional<functional::SceneFunctionalAsset> shapes;
    if (analytic) {
        shapes = *analytic;
        auto& d = shapes->definition;
        d.origin = anchor + d.origin * scale;
        d.drift = d.drift * scale;
        d.scale *= scale;
        if (!shapes->valid()) return fail("Invalid placed functional field");
    }
    Asset placed = placedAsset(asset, anchor, scale, true);
    RenderSettings lighting;
    lighting.steps = std::max(64u, placed.simulation.dimension);
    for (const auto& light : placed.lights) lighting.pointLights.push_back({light.position, light.color, light.radius, light.intensity});
    if (asset.lights.size() != placed.lights.size() || !lighting.valid()) return fail("Invalid placed volume lighting");
    fx::StaticSdfVolume sdf;
    if (!placed.obstacle.empty()) {
        if (!reader) return fail("Volume obstacle requires a resource reader");
        if (!fx::loadSdfBinary(placed.obstacle, reader, sdf, error_)) return false;
        // Only the signs of the distances say where the walls are, so those keep their size.
        sdf.origin = sdf.origin * scale + anchor;
        sdf.spacing *= scale;
    }
    if (!placed.simulation.valid() || !placed.material.valid() || asset.sources.size() != placed.sources.size() ||
        (placed.impulse && (!placed.impulse->valid() || !between(placed.impulseSeconds, .001f, 1.f))))
        return fail("Invalid placed volume");
    for (const auto& s : placed.sources)
        if (!s.valid()) return fail("Invalid placed source");
    auto grid = std::make_unique<GpuGasGrid>();
    if (!grid->init(device, placed.simulation, sdf) || !grid->setSources(placed.sources)) return fail(grid->error());
    if (placed.impulse && !grid->queueImpulse(*placed.impulse, placed.impulseSeconds)) return fail("Volume impulse rejected");
    renderer_.shutdown();
    grid_ = std::move(grid);
    asset_ = std::move(placed);
    settings_ = std::move(lighting);
    anchor_ = anchor;
    analytic_ = std::move(shapes);
    analyticTicks_ = 0;
    deposits_.clear();
    liveAppearance_.activate();
    error_.clear();
    return true;
}

bool VolumeInstance::follow(float3 anchor) {
    if (asset_.attachment == "world") return true;
    if (!grid_ || !bounded(anchor, 1e6f)) return false;
    const auto by = anchor - anchor_;
    if (by.x == 0 && by.y == 0 && by.z == 0) return true;
    auto shapes = analytic_;
    if (shapes) {
        shapes->definition.origin = shapes->definition.origin + by;
        if (!shapes->valid()) return false;
    }
    const bool whole = asset_.attachment == "follow";
    Asset next = placedAsset(asset_, by, 1, whole);
    const auto sound = [](const auto& list) { return std::ranges::all_of(list, [](const auto& e) { return e.valid(); }); };
    if (!next.simulation.valid() || !sound(next.sources) || (next.impulse && !next.impulse->valid()) || !sound(next.lights)) return false;
    // Sources that were given for one tick are in the world, not in the asset.
    if (!(whole ? grid_->translate(by) : grid_->translateQueuedImpulse(by))) return false;
    asset_ = std::move(next);
    analytic_ = std::move(shapes);
    for (size_t i = 0; i < asset_.lights.size(); ++i) settings_.pointLights[i].position = asset_.lights[i].position;
    anchor_ = anchor;
    return true;
}

void VolumeInstance::shutdown() {
    liveAppearance_.reset();
    renderer_.shutdown();
    grid_.reset();
    analytic_.reset();
    analyticTicks_ = 0;
    asset_ = {};
    settings_ = {};
    deposits_.clear();
    error_.clear();
}

bool VolumeInstance::step() {
    if (!grid_) return fail("No volume");
    auto sources = asset_.sources;
    sources.insert(sources.end(), deposits_.begin(), deposits_.end());
    if (!grid_->setSources(sources) || !grid_->step()) return fail(grid_->error());
    deposits_.clear();
    if (analytic_ && analyticTicks_ < uint64_t(functional::kMaxTime * 60)) ++analyticTicks_;
    return true;
}

bool VolumeInstance::clear(bool retrigger) {
    if (!grid_ || !grid_->clear()) return fail(grid_ ? grid_->error() : "No volume");
    deposits_.clear();
    analyticTicks_ = 0;
    liveAppearance_.activate();
    return !retrigger || !asset_.impulse || trigger();
}

bool VolumeInstance::trigger() {
    return grid_ && asset_.impulse && (grid_->impulsePending() || grid_->queueImpulse(*asset_.impulse, asset_.impulseSeconds));
}

bool VolumeInstance::deposit(const Source& source) {
    if (!grid_ || !source.valid() || asset_.sources.size() + deposits_.size() >= kMaxSources) return false;
    deposits_.push_back(source);
    return true;
}

void VolumeInstance::applyEnvironment(const DataInterfaceRegistry* registry) {
    if (!grid_) return;
    const auto& own = asset_.simulation;
    const auto at = center();
    Calls ask{[&](int32_t which) -> float {
        static constexpr const char* names[] = {"wind_x", "wind_y", "wind_z", "gravity_x", "gravity_y", "gravity_z"};
        float v = 0;
        return registry && registry->sample("physis", names[which], at, v) ? v : std::numeric_limits<float>::quiet_NaN();
    }};
    const SmallMemory memory;
    const auto air = nemi_fdg_gas_air({{own.wind.x, own.wind.y, own.wind.z}, {own.gravity.x, own.gravity.y, own.gravity.z}}, asset_.physisWindResponse,
                                      asset_.physisGravityBlend, ask);
    grid_->setWind({air.wind.x, air.wind.y, air.wind.z});
    grid_->setGravity({air.gravity.x, air.gravity.y, air.gravity.z});
}

float3 VolumeInstance::center() const {
    const auto& c = asset_.simulation;
    const float half = c.cellSize * float(c.dimension) * .5f;
    return c.origin + float3{half, half, half};
}

GpuVolumeRenderer* VolumeInstance::rendererFor(uint64_t viewKey, Material& material) {
    if (!published() || !composeLiveVolumeMaterial(asset_.material, liveAppearance_.value(), material)) return nullptr;
    auto* renderer = renderer_.acquire(viewKey);
    if (!renderer) error_ = "Volume view capacity reached";
    return renderer;
}

gfx::TextureHandle VolumeInstance::draw(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth,
                                        uint64_t viewKey) {
    if (analytic_) return drawMixed(device, frame, color, depth, *analytic_, float(analyticTicks_) / 60.f, viewKey);
    Material material;
    auto* renderer = rendererFor(viewKey, material);
    if (!renderer) return {};
    const auto& tint = liveAppearance_.value().tint;
    const auto out = renderer->draw(device, *grid_, frame, color, depth, material, settings_, {tint[0], tint[1], tint[2]});
    if (!out.valid()) error_ = renderer->error();
    return out;
}

gfx::TextureHandle VolumeInstance::drawMixed(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth,
                                             const functional::SceneFunctionalAsset& source, float seconds, uint64_t viewKey) {
    Material material;
    auto* renderer = rendererFor(viewKey, material);
    if (!renderer) return {};
    auto settings = settings_;
    settings.filteredContinuousLod = settings.filteredFirstTransition = source.filtered;
    functional::HybridSettings mix;
    mix.gasDensity = mix.gasEmission = mix.functionDensity = mix.functionEmission = 1;
    mix.heatCoupling = mix.flowSeconds = mix.maxFlowOffset = 0;
    const auto out = renderer->drawHybridContinuous(device, *grid_, source.definition, seconds, source.level, frame, color, depth, material, settings, mix);
    if (!out.valid()) error_ = renderer->error();
    return out;
}

bool VolumeInstance::setRenderSettings(const RenderSettings& settings) {
    if (!settings.valid()) return false;
    settings_ = settings;
    return true;
}

std::optional<fx::LiveFxTarget> VolumeInstance::liveAppearanceTarget(const std::string& name) const {
    if (!published() || !liveAppearance_.publication()) return {};
    const auto n = asset_.simulation.dimension;
    return fx::LiveFxTarget{-1, liveAppearance_.publication(), liveAppearance_.version(), liveAppearance_.value(), 0, name, n * n * n};
}

bool VolumeInstance::publishLiveAppearance(uint64_t publication, uint64_t version, const fx::LiveFxAppearance& value) {
    Material tinted;
    return published() && composeLiveVolumeMaterial(asset_.material, value, tinted) && liveAppearance_.publish(publication, version, value);
}

// ---- the volumes of a scene

void SceneVolumeWorld::clear() {
    entries_.clear();
    depthTarget_.clear();
    functional_.clear();
    functionalRenderer_.shutdown();
    functionalStats_ = {};
    error_.clear();
    effectErrors_.clear();
}

bool SceneVolumeWorld::fail(const std::string& effect, const std::string& why) {
    error_ = why;
    effectErrors_[effect] = why;
    return false;
}

bool SceneVolumeWorld::renderable() const {
    return functional_.size() || std::ranges::any_of(entries_, [](const auto& e) { return e.second.instance->published(); });
}

bool SceneVolumeWorld::hasDepthParticles() const {
    return std::ranges::any_of(entries_, [](const auto& e) { return e.second.readsDepth(); });
}

size_t SceneVolumeWorld::bytes() const {
    size_t n = functionalRenderer_.allocatedBytes();
    for (const auto& [id, e] : entries_) n += e.instance->bytes();
    return n;
}

bool SceneVolumeWorld::synchronizeFunctional(const std::vector<functional::SceneFunctionalSource>& rows) {
    if (functional_.synchronize(rows)) return true;
    error_ = "Invalid functional scene snapshot";
    return false;
}

bool SceneVolumeWorld::setFunctionalSettings(const Material& material, const RenderSettings& settings) {
    if (!material.valid() || !settings.valid() || settings.screenQualityState || settings.spatialFunctionCulling || settings.filteredContinuousLod ||
        settings.filteredFirstTransition)
        return false;
    functionalMaterial_ = material;
    functionalSettings_ = settings;
    return true;
}

bool SceneVolumeWorld::admit(gfx::Device& device, const SceneVolumeSource& row, const fx::SdfResourceReader& reader) {
    if (row.hybrid && row.scale != 1.f) return fail(row.effect, "Coupled scene particles require unit scale");
    auto instance = std::make_unique<VolumeInstance>();
    if (!instance->init(device, *row.asset, row.anchor, reader, row.scale, row.analytic)) return fail(row.effect, instance->error());
    std::unique_ptr<GraphRuntime> particles;
    if (row.hybrid) {
        particles = std::make_unique<GraphRuntime>();
        if (!particles->initGraph(&device, row.hybrid->graph, Json::object(), onCard(reader)) || !particles->dataInterfaceBindings().empty())
            return fail(row.effect, "Scene hybrid requires a compatible dedicated GPU graph without live data interfaces");
        if (!begin(*particles, row.parameters, row.anchor, row.direction)) return fail(row.effect, "Scene hybrid initial burst rejected");
    }
    entries_.emplace(row.identity, Entry{row.effect, row.revision, 0, std::move(instance), std::move(particles),
                                         row.hybrid ? row.hybrid->coupling : ParticleVolumeCoupling{}, false, row.scale,
                                         row.hybrid && row.hybrid->particleDepthAware, bool(row.analytic)});
    return true;
}

void SceneVolumeWorld::synchronize(gfx::Device& device, const std::vector<SceneVolumeSource>& rows, const fx::SdfResourceReader& reader) {
    error_.clear();
    effectErrors_.clear();
    if (rows.empty() && entries_.empty()) return;
    const auto madeOf = [](bool field, bool particles, bool byDepth) {
        return IsThere | (field ? HasField : 0) | (particles ? HasParticles : 0) | (particles && byDepth ? ByDepth : 0);
    };
    Rows now, wanted;
    std::vector<std::map<std::string, Entry>::iterator> there;
    for (auto i = entries_.begin(); i != entries_.end(); ++i) {
        const auto& e = i->second;
        there.push_back(i);
        now.add(i->first, e.effect, e.revision, madeOf(e.hasAnalytic, bool(e.particles), e.particleDepthAware), {}, e.scale);
    }
    for (const auto& r : rows)
        wanted.add(r.identity, r.effect, r.revision, r.asset ? madeOf(r.analytic, r.hybrid, r.hybrid && r.hybrid->particleDepthAware) : 0, r.anchor, r.scale);
    Calls drop{[&](int32_t i) { entries_.erase(there[size_t(i)]); }};
    Calls follow{[&](int32_t i, int32_t k) { return there[size_t(i)]->second.instance->follow(rows[size_t(k)].anchor); }};
    Calls begin{[&](int32_t i) { return admit(device, rows[size_t(i)], reader); }};
    Calls say{[&](fl_str why) { error_ = text(why); }};
    const ThreadMemory memory;
    nemi_fdg_volumes_synchronize(now.ids, now.names, now.marked(), now.placed(), wanted.ids, wanted.names, wanted.marked(), wanted.placed(), true,
                                 int32_t(capacity), given("Scene volume admission work limit"), given("Scene volume capacity reached"), drop, follow, begin, say);
}

std::optional<fx::LiveFxTarget> SceneVolumeWorld::target(const Entry& e) {
    if (e.failed || (e.particles && !e.particles->liveCoupledAppearanceEligible(e.particleDepthAware))) return {};
    auto t = e.instance->liveAppearanceTarget(e.effect);
    if (t && e.particles) t->name += " (coupled gas + particles)";
    return t;
}

std::vector<fx::LiveFxTarget> SceneVolumeWorld::liveAppearanceTargets() const {
    std::vector<fx::LiveFxTarget> result;
    for (const auto& [id, e] : entries_)
        if (auto t = target(e)) result.push_back(std::move(*t));
    return result;
}

std::optional<fx::LiveFxTarget> SceneVolumeWorld::liveAppearanceTarget(uint64_t publication) const {
    if (publication)
        for (const auto& [id, e] : entries_)
            if (auto t = target(e); t && t->publication == publication) return t;
    return {};
}

bool SceneVolumeWorld::publishLiveAppearance(uint64_t publication, uint64_t version, const fx::LiveFxAppearance& value) {
    if (!publication || !ComputeParticles::validLiveVolumeAppearance(value)) return false;
    for (auto& [id, e] : entries_) {
        const auto t = target(e);
        if (!t || t->publication != publication || t->version != version) continue;
        if (!e.instance->publishLiveAppearance(publication, version, value)) return false;
        e.gate.begin(bool(e.particles));
        return true;
    }
    return false;
}

bool SceneVolumeWorld::liveAppearanceFrameReady() const noexcept {
    return std::ranges::all_of(entries_, [](const auto& e) { return e.second.gate.ready(); });
}

bool SceneVolumeWorld::deposit(const std::string& identity, const Source& source) {
    const auto e = entries_.find(identity);
    return e != entries_.end() && e->second.instance->deposit(source);
}

GpuVolumeView SceneVolumeWorld::view(const std::string& identity) {
    const auto e = entries_.find(identity);
    auto* grid = e == entries_.end() ? nullptr : e->second.instance->grid();
    return grid ? grid->view() : GpuVolumeView{};
}

void SceneVolumeWorld::applyEnvironment(const DataInterfaceRegistry* registry) {
    for (auto& [id, e] : entries_) e.instance->applyEnvironment(registry);
}

void SceneVolumeWorld::setView(const fx::SpectraFxView& view) {
    for (auto& [id, e] : entries_)
        if (e.particles) e.particles->setView(view);
}

void SceneVolumeWorld::drawParticles(const fx::FxFog& fog, render::Renderer3D* renderer) {
    for (auto& [id, e] : entries_) {
        if (!e.particles || e.failed || e.particleDepthAware) continue;
        if (!e.edited()) {
            e.particles->draw(fog, renderer);
            continue;
        }
        const bool ok = e.particles->drawLiveCoupled(fog, e.instance->liveAppearance());
        e.gate.particlesDrawn(ok);
        if (!ok && e.gate.particlesPending) error_ = "Coupled LivePatch particle draw refused";
    }
}

void SceneVolumeWorld::step(float dt) {
    if (!std::isfinite(dt) || dt < 0) return;
    functional_.advance(dt);
    std::vector<Entry*> all;
    std::vector<float> phases;
    std::vector<int32_t> states;
    for (auto& [id, e] : entries_) {
        all.push_back(&e);
        phases.push_back(e.phase);
        states.push_back((e.instance->published() ? 1 : 0) | (e.failed ? 2 : 0));
    }
    if (all.empty()) return;
    Calls tick{[&](int32_t i) -> int32_t {
        auto& e = *all[size_t(i)];
        if (!e.instance->step()) return fail(e.effect, e.instance->error()), 1;
        if (!e.particles || e.particles->stepWithVolume(kTick, *e.instance->grid(), e.coupling.drag, e.coupling.deposit)) return 0;
        return fail(e.effect, e.particles->reason()), 2;
    }};
    {
        const ThreadMemory memory;
        nemi_fdg_volumes_advance({phases.data(), int64_t(phases.size())}, {states.data(), int64_t(states.size())}, dt, tick);
    }
    for (size_t i = 0; i < all.size(); ++i) {
        all[i]->phase = phases[i];
        all[i]->failed = states[i] & 2;
    }
}

void SceneVolumeWorld::retainViews(const std::set<uint64_t>& live) {
    functionalRenderer_.retain(live);
    for (auto& [id, e] : entries_) e.instance->retainViews(live);
}

gfx::TextureHandle SceneVolumeWorld::compose(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth,
                                             uint64_t viewKey) {
    std::vector<Entry*> shown;
    std::vector<float> centers;
    for (auto& [id, e] : entries_)
        if (e.instance->published()) {
            const auto c = e.instance->center();
            shown.push_back(&e);
            centers.insert(centers.end(), {c.x, c.y, c.z});
        }
    auto result = color;
    if (!shown.empty()) {
        const ThreadMemory memory;
        const auto order = nemi_fdg_volumes_far_first({centers.data(), int64_t(centers.size())}, frame.cameraPos.x, frame.cameraPos.y, frame.cameraPos.z);
        const std::vector<int32_t> first(order.ptr, order.ptr + order.len);
        for (const int32_t i : first) {
            auto& e = *shown[size_t(i)];
            const auto next = e.instance->draw(device, frame, result, depth, viewKey);
            e.gate.gasDrawn(next.valid());
            if (next.valid()) {
                result = next;
                effectErrors_.erase(e.effect);
            } else fail(e.effect, orElse(e.instance->error(), "Volume draw produced no HDR output"));
        }
    }
    functionalStats_ = {};
    if (functional_.size() && frame.width > 0 && frame.height > 0) result = addFields(device, frame, result, depth, viewKey);
    // Their particles are sorted for the main view only.
    if (!viewKey && hasDepthParticles()) result = addParticles(device, frame, result, depth);
    return result == color ? gfx::TextureHandle{} : result;
}

gfx::TextureHandle SceneVolumeWorld::addFields(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth,
                                               uint64_t viewKey) {
    auto settings = functionalSettings_;
    functional::SceneFunctionalPlan plan;
    if (!functional_.plan(frame.viewProj, frame.cameraPos, uint32_t(frame.width), uint32_t(frame.height), settings.screenQuality, settings.steps,
                          settings.shadowSteps, plan)) {
        fail(kFunctionalBatchKey, "Functional scene plan rejected");
        return color;
    }
    functionalStats_ = plan.stats;
    if (!plan.count) return color;
    // The plan has chosen how fine each of them is.
    if (settings.screenQuality.enabled) settings.batchMinPrimarySteps = std::max(settings.batchMinPrimarySteps, settings.screenQuality.minSteps);
    settings.screenQuality.enabled = false;
    settings.steps = plan.primarySteps;
    settings.shadowSteps = plan.shadowSteps;
    auto* renderer = functionalRenderer_.acquire(viewKey);
    if (!renderer) {
        error_ = "Functional secondary view capacity reached";
        return color;
    }
    const auto sources = plan.sources();
    const auto next = renderer->drawFunctionalBatch(device, sources.data(), plan.count, frame, color, depth, functionalMaterial_, settings);
    if (!next.valid()) {
        fail(kFunctionalBatchKey, renderer->error());
        return color;
    }
    effectErrors_.erase(kFunctionalBatchKey);
    return next;
}

gfx::TextureHandle SceneVolumeWorld::addParticles(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth) {
    const auto picture = depthTarget_.compose(device, frame, color, depth, [&](gfx::TextureHandle sampled) {
        bool ok = true;
        for (auto& [id, e] : entries_) {
            if (!e.readsDepth()) continue;
            // Particles that are all gone draw nothing, which is fine, unless a change waits to be seen on them.
            const bool live = e.edited() && (e.particles->liveCoupledAppearanceEligible(true) || e.gate.particlesPending);
            if (live ? e.particles->drawLiveCoupledDepth(sampled, e.instance->liveAppearance()) : e.particles->drawWithVolumeDepth(sampled)) continue;
            error_ = e.particles->reason();
            ok = false;
        }
        return ok;
    });
    if (!picture.valid()) {
        if (error_.empty()) error_ = depthTarget_.error();
        return color;
    }
    for (auto& [id, e] : entries_)
        if (e.readsDepth()) e.gate.particlesDrawn(true);
    return picture;
}
} // namespace volume
} // namespace nemi::spectra
