// The C++ side of engine/fledge/fx_show.fdg: names, files and definitions of effects, the texts of shaders, what lies in the world, and the
// owner of the graphics device, all C++ for as long as their owners are.
#include "engine/fx/ParticleSystem.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/AskDoor.h"
#include "engine/fledge/Call.h"
#include "engine/fx/fledge/EffectFile.h"
#include "engine/gfx/GpuTier.h"
#include "engine/render/GpuResourceRetirement.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/render/shaders/generated/particle_display.h"
#include "engine/render/shaders/generated/particle_graph.h"
#include "engine/render/shaders/generated/particle_graph_display.h"
#include "engine/render/shaders/generated/particle_multiply.h"
#include "engine/render/shaders/generated/particle_quads.h"
#include "engine/render/shaders/generated/sprite_reactive.h"
#include <algorithm>
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <new>
#include <utility>

namespace nemi::fx {
using fledge::detail::given;
using fledge::detail::SmallMemory;
using fledge::detail::text;
using fledge::detail::ThreadMemory;

namespace {

// Places in the numbers of fx_show.fdg (`now`).
enum Now { Updates = 1, Dropped = 3, Culled, Living, Plays, DrawnOnes, Runs, Calls, TrailParts, MeshCorners, Filled, OutAt, ListAt, Kept = OutAt };
static_assert(Filled == 12);

std::vector<std::string> names(bool meshes) {
    const ThreadMemory memory;
    std::vector<std::string> out{{}};
    for (const char c : text(nemi_fdg_fx_names(meshes))) {
        if (c == '\n') out.emplace_back();
        else out.back() += c;
    }
    return out;
}

// A list of bytes in the form of `reflect`.
struct Bytes {
    std::vector<unsigned char> all;
    void count(size_t n) {
        const auto v = uint32_t(n);
        const auto* b = reinterpret_cast<const unsigned char*>(&v);
        all.insert(all.end(), b, b + 4);
    }
    void add(const std::string& s) {
        count(s.size());
        all.insert(all.end(), s.begin(), s.end());
    }
    void add(const std::vector<std::string>& list) {
        count(list.size());
        for (const auto& s : list) add(s);
    }
};

std::string textOf(const Json& json) { return json.isNull() ? std::string() : json.dump(-1); }

} // namespace

QualityLimits limitsFor(FxQuality q) {
    const SmallMemory memory;
    const auto v = nemi_fdg_fx_limits(int(q));
    return {int(v.ptr[0]), v.ptr[1], v.ptr[2], v.ptr[3], v.ptr[4] != 0};
}

FxQuality defaultQualityFor(const std::string& name, bool mobile) {
    if (const char* q = std::getenv("NEMI_PARTICLES")) {
        FxQuality v;
        if (qualityFromName(q, v)) return v;
    }
    const SmallMemory memory;
    return FxQuality(nemi_fdg_fx_usual_quality(given(name), mobile, gfx::isWeakMobileGpu(name)));
}
FxQuality defaultQualityFor(const gfx::Device& dev, bool mobile) { return defaultQualityFor(dev.info().name, mobile); }

const std::vector<std::string>& ParticleSystem::builtinTextures() {
    static const auto all = names(false);
    return all;
}
const std::vector<std::string>& ParticleSystem::builtinMeshes() {
    static const auto all = names(true);
    return all;
}

struct ParticleSystem::Impl {
    struct Effect {
        std::string name;
        bool valid = false;
        EffectDef def;
    };
    struct Inside {
        explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Inside() { nemi_fdg_memory_use(before); }
        fl_memory* before;
    };

    Impl(ParticleSystem& system, gfx::Device* device, std::vector<int64_t> kept) : owner(system), dev(device) {
        if (!memory) throw std::bad_alloc();
        const Inside inside(memory);
        std::optional<gfx::DeviceDoor> door;
        if (dev) door.emplace(*dev);
        show = nemi_fdg_fx_show(dev ? door->door() : nullptr, dev != nullptr, {kept.data(), int64_t(kept.size())},
            {[](void* self, FxAsk what, int64_t a, int64_t b, void* at) { return static_cast<Impl*>(self)->guarded([&](Impl& I) { return I.asked(what, a, b, at); }); }, this},
            {[](void* self, FxAsk what, fl_str name) { return static_cast<Impl*>(self)->guarded([&](Impl& I) { return I.named(what, text(name)); }); }, this},
            {[](void* self, FxAsk what, int64_t i) { return static_cast<Impl*>(self)->said(what, i); }, this}, &lies);
        now = reinterpret_cast<const int64_t*>(intptr_t(show.fn(show.ctx, FxDo_FACTS, nullptr, 0, 0, nullptr)));
    }
    ~Impl() { nemi_fdg_memory_free(memory); }

    int64_t query(int what, int64_t a = 0, int64_t b = 0, const void* at = nullptr) {
        // Only these touch the device.
        const bool draws = dev && (what == FxDo_INIT || what == FxDo_SHUT || what == FxDo_DEFINE || what == FxDo_FORGET || what == FxDo_DRAW ||
                                   what == FxDo_REACTIVE || what == FxDo_DISPLAY);
        int64_t r;
        {
            const Inside inside(memory);
            const auto call = [&](void* door) { return show.fn(show.ctx, FxDo(what), door, a, b, const_cast<void*>(at)); };
            if (draws) {
                gfx::DeviceDoor door(*dev);
                r = call(door.door());
            } else r = call(nullptr);
        }
        // An exception must not cross Fledge: the first one waits until the call is over, and the questions after it get no answer.
        if (fault) std::rethrow_exception(std::exchange(fault, nullptr));
        return r;
    }
    template <class F> int64_t guarded(F&& answer) noexcept {
        if (fault) return 0;
        try { return answer(*this); }
        catch (...) { fault = std::current_exception(); return 0; }
    }
    const float* out() const { return reinterpret_cast<const float*>(intptr_t(now[OutAt])); }
    const int64_t* list() const { return reinterpret_cast<const int64_t*>(intptr_t(now[ListAt])); }

    int64_t asked(int what, int64_t a, int64_t b, void* at) {
        switch (what) {
        case FxAsk_TAKE: {
            const auto give = [&](const auto& rows) {
                if (b) std::memcpy(at, std::data(rows), size_t(b));
                return int64_t(std::size(rows));
            };
            return a == 4 ? give(piece) : a == 0 ? give(mesh.pos) : a == 1 ? give(mesh.nrm) : a == 2 ? give(mesh.uv) : give(mesh.idx);
        }
        case FxAsk_SHADER: return shader(int(a));
        case FxAsk_GRAPH_SHADER: return graphShader(a == 1, size_t(b), static_cast<const float*>(at));
        case FxAsk_RETIRE: {
            gfx::PipelineHandle pipe{uint32_t(b)};
            gfx::ShaderHandle program{uint32_t(b)};
            gfx::BufferHandle buffer{uint32_t(b)};
            gfx::TextureHandle texture{uint32_t(b)};
            auto& to = *owner.gpuRetirement_;
            if (a == 0) to.retire(*dev, pipe);
            else if (a == 1) to.retire(*dev, program);
            else if (a == 2) to.retire(*dev, buffer);
            else to.retire(*dev, texture);
            return 0;
        }
        case FxAsk_EFFECT: {
            // It may have been called for before the effect was replaced.
            const auto& calls = effects[size_t(a)].def.emitters[size_t(b >> 32)].subEmitters;
            const auto which = size_t(b & 0xffffffff);
            if (which >= calls.size()) return -1;
            const std::string name = calls[which].effect;   // a copy: there may be more effects after it
            return owner.effect(name);
        }
        default: return 0;
        }
    }

    int64_t named(int what, const std::string& name) {
        switch (what) {
        case FxAsk_FAULT: owner.errors_.push_back(name); return 0;
        case FxAsk_ERROR: owner.error_ = name; failed = true; return 0;
        case FxAsk_WARN: std::fprintf(stderr, "%s\n", name.c_str()); return 0;
        case FxAsk_PICTURE: {
            FxTexture t;
            if (!loader) return -1;
            if (!loader(name, t) || !t.tex.valid()) return 0;
            float* to = piece;
            to[0] = t.u0; to[1] = t.v0; to[2] = t.u1; to[3] = t.v1;
            return t.tex.id;
        }
        case FxAsk_MESH:
            mesh = {};
            return !meshLoader ? -1 : meshLoader(name, mesh) ? 1 : 0;
        case FxAsk_GRAPH: {
            const auto at = std::find(graphs.begin(), graphs.end(), name);
            try { program = render::graph::compile(building->emitters.at(size_t(at - graphs.begin())).shaderGraph, "particle"); }
            catch (const std::exception& e) { graphFault = e.what(); return -1; }
            return int64_t(program.textures.size());
        }
        default: return 0;
        }
    }
    // What it gives stays until the next question.
    fl_str said(int what, int64_t i) const {
        static const std::string none;
        return given(what == FxAsk_GRAPH_FAULT ? graphFault : what == FxAsk_GRAPH_PICTURE && size_t(i) < program.textures.size() ? program.textures[size_t(i)] : none);
    }

    bool world(int question, float* v) {
        const float3 p{v[0], v[1], v[2]};
        switch (question) {
        case 0: v[0] = ground(p.x, p.y); return true;
        case 1: {
            const float3 u = up(p);
            v[0] = u.x; v[1] = u.y; v[2] = u.z;
            return true;
        }
        case 2: v[0] = altitude(p); return true;
        default: {
            if (hits.queries >= sceneBudget) { ++hits.budgetDenied; return false; }
            ++hits.queries;
            SceneCollisionHit hit;
            if (!scene->sweep({p, {v[3], v[4], v[5]}, v[6]}, hit, hits)) return false;
            v[0] = hit.normal.x; v[1] = hit.normal.y; v[2] = hit.normal.z; v[3] = hit.fraction; v[4] = hit.penetration;
            return true;
        }
        }
    }
    void tellWorld() { query(FxDo_CURVED, (up ? 1 : 0) | (altitude ? 2 : 0) | (ground ? 4 : 0) | (scene ? 8 : 0)); }

    int64_t shader(int which) {
        gfx::ShaderDesc d;
        d.uniformSlots = 1;
        const auto take = [&](const char* vertex, const char* fragment, const char* metal, int textures, const char* label) {
            d.glslVertex = vertex; d.glslFragment = fragment; d.msl = metal; d.textureSlots = textures; d.label = label;
        };
        namespace r = render;
        switch (which) {
        case 0: take(r::particle_quads::kVertex, r::particle_quads::kFragment, r::particle_quads::kMetal, 1, "particles"); break;
        case 1: take(r::particle_multiply::kVertex, r::particle_multiply::kFragment, r::particle_multiply::kMetal, 1, "particles-multiply"); break;
        case 2: take(r::sprite_reactive::kVertex, r::sprite_reactive::kFragment, r::sprite_reactive::kMetal, 2, "prisma particle reactive coverage"); break;
        default: take(r::particle_display::kVertex, r::particle_display::kFragment, r::particle_display::kMetal, 2, "display additive particles");
        }
        return dev->createShader(d).id;
    }
    int64_t graphShader(bool display, size_t count, const float* v) {
        std::vector<std::array<float, 4>> regions(count);
        for (size_t i = 0; i < count; ++i) std::copy_n(v + 4 * i, 4, regions[i].begin());
        namespace plain = render::particle_graph;
        namespace shown = render::particle_graph_display;
        const auto fragment = render::graph::fill(display ? shown::kFragment : plain::kFragment, program, false, regions);
        const auto metal = render::graph::fill(display ? shown::kMetal : plain::kMetal, program, true, regions);
        gfx::ShaderDesc d;
        d.glslVertex = display ? shown::kVertex : plain::kVertex;
        d.glslFragment = fragment.c_str();
        d.msl = metal.c_str();
        d.textureSlots = display ? 6 : 5;
        d.uniformSlots = 1;
        return dev->createShader(d).id;
    }

    // Tells Fledge the effect. `fresh`: not only because its pictures or meshes are loaded again.
    void define(int id, bool fresh) {
        const Effect& e = effects[size_t(id)];
        std::vector<std::string> programs, texts, lanes;
        for (const EmitterDef& d : e.def.emitters) {
            programs.push_back(textOf(d.particleProgram));
            texts.push_back(textOf(d.shaderGraph));
            static const std::string usual[] = {"age", "lifetime", "random", ""};
            for (size_t k = 0; k < 4; ++k) lanes.push_back(d.graphInputs.isArray() ? d.graphInputs[k].str() : usual[k]);
        }
        Bytes bytes;
        bytes.add(e.name);
        bytes.add(programs);
        bytes.add(texts);
        bytes.add(lanes);
        const auto effect = fledge::effectBytes(e.def);
        bytes.all.insert(bytes.all.end(), effect.begin(), effect.end());
        graphs = std::move(texts);
        building = &e.def;
        try { query(FxDo_DEFINE, int64_t(id) << 1 | (fresh ? 1 : 0), int64_t(bytes.all.size()), bytes.all.data()); }
        catch (...) {   // a loader gave up: the pictures that got no answer are asked for again
            building = nullptr;
            query(FxDo_CLEAR_PICTURES);
            throw;
        }
        building = nullptr;
    }
    void defineAgain() {
        for (size_t i = 0; i < effects.size(); ++i) if (effects[i].valid) define(int(i), false);
    }

    ParticleSystem& owner;
    gfx::Device* dev;
    fl_memory* memory = nemi_fdg_memory_new(0);
    // What lies in the world, asked during a step.
    fledge::AskDoor lies{[](fledge::AskDoor* d, int32_t question, int64_t, int64_t, const fledge::AskDoor::More* more) {
        return static_cast<Impl*>(d->self)->guarded([&](Impl& I) { return int64_t(I.world(question, static_cast<float*>(more->to()))); });
    }, nullptr, this};
    decltype(nemi_fdg_fx_show({}, {}, {}, {}, {}, {}, {})) show{};
    const int64_t* now = nullptr;
    float piece[4]{};
    std::exception_ptr fault;
    bool failed = false;
    std::vector<Effect> effects;
    std::unordered_map<std::string, int> byName;
    // Of the effect that is being defined.
    const EffectDef* building = nullptr;
    std::vector<std::string> graphs;
    render::graph::Program program;
    std::string graphFault;
    FxMesh mesh;
    // What the owner has given.
    TextureLoader loader;
    MeshLoader meshLoader;
    std::function<float(float, float)> ground;
    std::function<float3(float3)> up;
    std::function<float(float3)> altitude;
    std::optional<float3> wind, light;
    std::shared_ptr<const SceneCollisionRegistry> scene;
    uint32_t sceneBudget = 8192;
    SceneCollisionStats hits{};
};

// ---- life

ParticleSystem::ParticleSystem() : impl_(std::make_unique<Impl>(*this, nullptr, std::vector<int64_t>{})) {}
ParticleSystem::~ParticleSystem() { release(); }

// Gives back what the device has.
void ParticleSystem::release() {
    auto& I = *impl_;
    if (I.dev && !deviceLeaseValid(*I.dev)) {
        // No call of a device from another time: what is left there goes with it.
        error_ = "particles: GPU resource shutdown after device generation expired";
        I.dev = nullptr;
    }
    if (I.dev) I.query(FxDo_SHUT, gpuRetirement_ != nullptr);
    I.dev = nullptr;
}

void ParticleSystem::renew(gfx::Device* dev) {
    release();
    auto next = std::make_unique<Impl>(*this, dev, std::vector<int64_t>(impl_->now, impl_->now + Kept));
    next->loader = std::move(impl_->loader);
    next->meshLoader = std::move(impl_->meshLoader);
    next->ground = std::move(impl_->ground);
    next->up = std::move(impl_->up);
    next->altitude = std::move(impl_->altitude);
    next->wind = impl_->wind;
    next->light = impl_->light;
    impl_ = std::move(next);
    impl_->tellWorld();
    if (impl_->wind) impl_->query(FxDo_WIND, 0, 0, &*impl_->wind);
    if (impl_->light) impl_->query(FxDo_LIGHT, 0, 0, &*impl_->light);
    tellQuality();
}

bool ParticleSystem::init(gfx::Device* dev) {
    if (dev && !deviceLeaseValid(*dev)) {
        error_ = "particles: GPU device generation expired";
        return false;
    }
    renew(dev);
    if (!dev || impl_->query(FxDo_INIT)) return true;
    if (impl_->failed) renew(nullptr);   // there is an error, and nothing to draw with
    return false;
}

void ParticleSystem::shutdown() { renew(nullptr); }

render::GpuOwnedMemoryStats ParticleSystem::ownedGpuMemoryStats() const {
    if (!impl_->dev) return {};
    impl_->query(FxDo_MEMORY);
    // What the loaders gave belongs to them.
    render::GpuOwnedMemoryCounter counter(*impl_->dev);
    counter.buffer(gfx::BufferHandle{uint32_t(impl_->list()[0])});
    counter.buffer(gfx::BufferHandle{uint32_t(impl_->list()[1])});
    counter.texture(gfx::TextureHandle{uint32_t(impl_->list()[2])});
    return counter.stats();
}

void ParticleSystem::count() {
    const int64_t* n = impl_->now;
    stats_.particles = int(n[Living]);
    stats_.instances = int(n[Plays]);
    stats_.dropped = int(n[Dropped]);
    stats_.culled = int(n[Culled]);
    telemetryUpdateSerial_ = uint64_t(n[Updates]);
}
void ParticleSystem::resetStats() {
    impl_->query(FxDo_RECOUNT);
    count();
}

// ---- settings

void ParticleSystem::tellQuality() {
    const bool counted = quality_ >= FxQuality::Low && quality_ <= FxQuality::High;
    impl_->query(FxDo_QUALITY, int(quality_), counted ? particleBudgets_[size_t(quality_) - size_t(FxQuality::Low)] : -1);
}
void ParticleSystem::setParticleBudgets(std::array<int, 3> budgets) {
    for (int& budget : budgets) budget = std::clamp(budget, -1, maxConfiguredParticles);
    particleBudgets_ = budgets;
    tellQuality();
}
void ParticleSystem::setQuality(FxQuality q) {
    quality_ = q;
    tellQuality();
}

void ParticleSystem::setGroundHeight(std::function<float(float, float)> fn) { impl_->ground = std::move(fn); impl_->tellWorld(); }
void ParticleSystem::setUpFunction(std::function<float3(float3)> fn) { impl_->up = std::move(fn); impl_->tellWorld(); }
void ParticleSystem::setAltitudeFunction(std::function<float(float3)> fn) { impl_->altitude = std::move(fn); impl_->tellWorld(); }
void ParticleSystem::setSceneCollisionRegistry(std::shared_ptr<const SceneCollisionRegistry> registry, uint32_t maxQueries) {
    impl_->scene = std::move(registry);
    impl_->sceneBudget = std::min(maxQueries, 65536u);
    impl_->hits = {};
    impl_->tellWorld();
}
SceneCollisionStats ParticleSystem::sceneCollisionStats() const { return impl_->hits; }
void ParticleSystem::setWind(float3 wind) {
    impl_->wind = wind;
    impl_->query(FxDo_WIND, 0, 0, &wind);
}
void ParticleSystem::setLightDir(float3 dir) {
    if (!(render::length(dir) > 1e-5f)) return;
    impl_->light = dir;
    impl_->query(FxDo_LIGHT, 0, 0, &dir);
}
void ParticleSystem::setViewSpace(const render::mat4* toView) { impl_->query(FxDo_SPACE, toView != nullptr, 0, toView); }

void ParticleSystem::setTextureLoader(TextureLoader l) {
    impl_->loader = std::move(l);
    impl_->query(FxDo_CLEAR_PICTURES);
    impl_->defineAgain();
}
void ParticleSystem::setMeshLoader(MeshLoader l) {
    impl_->meshLoader = std::move(l);
    impl_->query(FxDo_CLEAR_MESHES);
    impl_->defineAgain();
}

// ---- effects

int ParticleSystem::define(const std::string& name, const EffectDef& def) {
    auto& I = *impl_;
    const auto [it, added] = I.byName.try_emplace(name, int(I.effects.size()));
    const int id = it->second;
    if (added) I.effects.emplace_back();
    auto& e = I.effects[size_t(id)];
    e.name = name;
    e.def = def;
    if (e.def.emitters.size() > size_t(kMaxEmitters)) e.def.emitters.resize(size_t(kMaxEmitters));
    e.valid = !e.def.emitters.empty() || !e.def.model.source.empty();
    const bool valid = e.valid;
    I.define(id, true);
    return valid ? id : -1;
}

bool ParticleSystem::undefine(int id) {
    auto& I = *impl_;
    if (!I.query(FxDo_UNDEFINE, id)) return false;
    auto& e = I.effects[size_t(id)];
    const auto it = I.byName.find(e.name);
    if (it != I.byName.end() && it->second == id) I.byName.erase(it);
    e = {};
    return true;
}

int ParticleSystem::effect(const std::string& name) {
    auto& I = *impl_;
    const auto it = I.byName.find(name);
    if (it != I.byName.end()) return I.effects[size_t(it->second)].valid ? it->second : -1;
    const std::string path = "fx/" + name + ".json";
    EffectDef def;
    std::string file;
    bool ok = false;
    if (!reader_) errors_.push_back(path + ": no file reader");
    else if (!reader_(path, file)) errors_.push_back(path + ": file not found");
    else {
        try { ok = parseEffectText(file, path, def, errors_, reader_); }
        catch (const std::exception& ex) { errors_.push_back(path + ": " + ex.what()); }
    }
    if (ok) return define(name, def);
    I.byName[name] = int(I.effects.size());   // remembered, so that not every event tries it again
    I.effects.emplace_back().name = name;
    return -1;
}

void ParticleSystem::reloadAll() {
    impl_->query(FxDo_FORGET, gpuRetirement_ != nullptr);
    impl_->effects.clear();
    impl_->byName.clear();
}

std::optional<LiveFxTarget> ParticleSystem::liveAppearanceTarget(int id) const {
    if (!impl_->query(FxDo_LOOK, id)) return {};
    const int64_t* n = impl_->list();
    const float* v = impl_->out();
    return LiveFxTarget{id, uint64_t(n[0]), uint64_t(n[1]), {{v[1], v[2], v[3], v[4]}, v[0]}, uint32_t(n[2]), impl_->effects[size_t(id)].name};
}
std::vector<LiveFxTarget> ParticleSystem::liveAppearanceTargets(std::size_t limit) const {
    const auto count = impl_->query(FxDo_LOOKS, int64_t(std::min<size_t>(limit, 24)));
    const std::vector<int64_t> ids(impl_->list(), impl_->list() + count);
    std::vector<LiveFxTarget> found;
    for (const int64_t id : ids) if (auto target = liveAppearanceTarget(int(id))) found.push_back(std::move(*target));
    return found;
}
bool ParticleSystem::publishLiveAppearance(int id, std::uint64_t publication, std::uint64_t version, const LiveFxAppearance& value) noexcept {
    if (!value.valid()) return false;
    struct { uint64_t version; float size, tint[4]; } v{version, value.size, {value.tint[0], value.tint[1], value.tint[2], value.tint[3]}};
    return impl_->query(FxDo_SET_LOOK, id, int64_t(publication), &v) != 0;
}

const EffectDef* ParticleSystem::def(int id) const {
    const auto& all = impl_->effects;
    return id >= 0 && size_t(id) < all.size() && all[size_t(id)].valid ? &all[size_t(id)].def : nullptr;
}
const std::string& ParticleSystem::effectName(int id) const {
    static const std::string none;
    return id >= 0 && size_t(id) < impl_->effects.size() ? impl_->effects[size_t(id)].name : none;
}

// ---- plays

FxHandle ParticleSystem::play(const std::string& name, float3 pos, float3 dir, float scale, float4 tint) {
    const int id = effect(name);
    return id < 0 ? FxHandle{} : play(id, pos, dir, scale, tint);
}
FxHandle ParticleSystem::play(int effect, float3 pos, float3 dir, float scale, float4 tint) {
    return playWithProgramParameters(effect, pos, dir, scale, tint, {});
}
FxHandle ParticleSystem::playWithProgramParameters(int effect, float3 pos, float3 dir, float scale, float4 tint, const std::array<float, 8>& p) {
    const float v[19] = {pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, scale, tint.x, tint.y, tint.z, tint.w, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7]};
    const FxHandle h{uint32_t(impl_->query(FxDo_PLAY, effect, 0, v))};
    stats_.dropped = int(impl_->now[Dropped]);
    stats_.culled = int(impl_->now[Culled]);
    return h;
}
bool ParticleSystem::setProgramParameter(FxHandle h, uint32_t slot, float value, bool affectExisting) {
    return slot < 8 && impl_->query(FxDo_PARAMETER, h.id, int64_t(slot) << 1 | (affectExisting ? 1 : 0), &value);
}
void ParticleSystem::modelInstances(std::vector<ModelInstance>& out) const {
    out.resize(size_t(impl_->query(FxDo_MODELS)));
    const float* v = impl_->out();
    const int64_t* n = impl_->list();
    for (auto& m : out) {
        m.handle = {uint32_t(n[0])};
        m.effect = int(n[1]);
        std::memcpy(m.world.m, v, sizeof m.world.m);
        m.time = v[16];
        m.tint = {v[17], v[18], v[19], v[20]};
        v += 21;
        n += 2;
    }
}
void ParticleSystem::move(FxHandle h, float3 pos) { impl_->query(FxDo_MOVE, h.id, 0, &pos); }
void ParticleSystem::move(FxHandle h, float3 pos, float3 dir) {
    const float3 v[2] = {pos, dir};
    impl_->query(FxDo_MOVE, h.id, 1, v);
}
void ParticleSystem::finish(FxHandle h, float3 position) { impl_->query(FxDo_FINISH, h.id, 0, &position); }
void ParticleSystem::stop(FxHandle h) { impl_->query(FxDo_STOP, h.id); }
void ParticleSystem::kill(FxHandle h) { impl_->query(FxDo_KILL, h.id); }
bool ParticleSystem::alive(FxHandle h) const { return impl_->query(FxDo_ALIVE, h.id); }
bool ParticleSystem::playing(FxHandle h) const { return impl_->query(FxDo_PLAYING, h.id); }
void ParticleSystem::emitManual(FxHandle h) { impl_->query(FxDo_MANUAL, h.id); }
ParticleSystem::InstanceTelemetry ParticleSystem::instanceTelemetry(FxHandle h) const {
    if (!impl_->query(FxDo_TELL, h.id)) return {};
    const int64_t* n = impl_->list();
    return {uint64_t(n[0]), int(n[1]), uint32_t(n[2]), n[3] != 0, impl_->out()[0]};
}

bool ParticleSystem::importLiveParticles(int effect, const std::vector<FxImportedParticle>& particles) {
    if (particles.size() > size_t(maxConfiguredParticles)) return false;
    static_assert(sizeof(FxImportedParticle) == 29 * 4);
    return impl_->query(FxDo_IMPORT, effect, int64_t(particles.size()), particles.data());
}
void ParticleSystem::snapshot(std::vector<FxParticleInfo>& out) const {
    out.resize(size_t(impl_->query(FxDo_SNAPSHOT)));
    const float* v = impl_->out();
    const int64_t* n = impl_->list();
    for (auto& p : out) {
        p = {{v[0], v[1], v[2]}, {v[3], v[4], v[5]}, v[6], v[7], v[8], v[9], {v[10], v[11], v[12], v[13]}, int(n[0]), int(n[1])};
        v += 14;
        n += 2;
    }
}
void ParticleSystem::clear() { impl_->query(FxDo_CLEAR); }
void ParticleSystem::resetDeterministicSeed(uint32_t seed) { impl_->query(FxDo_SEED, seed); }

// ---- a frame

void ParticleSystem::setView(const SpectraFxView& view) {
    if (!view.valid()) return;
    std::array<float, 26> v;
    std::copy_n(view.viewProj.m, 16, v.begin());
    const float rest[] = {view.eye.x, view.eye.y, view.eye.z, view.forward.x, view.forward.y, view.forward.z, view.up.x, view.up.y, view.up.z, view.projectionYScale};
    std::copy(std::begin(rest), std::end(rest), v.begin() + 16);
    impl_->query(FxDo_VIEW, view.width, view.height, v.data());
}

void ParticleSystem::update(float dt) {
    impl_->hits = {};
    const auto met = impl_->query(FxDo_UPDATE, 0, 0, &dt);
    impl_->hits.hits += uint32_t(met);
    count();
}

void ParticleSystem::renderScene(render::Renderer3D& renderer, const FxFog& fog) {
    const bool later = impl_->query(FxDo_HAS_DISPLAY) && renderer.addDisplayDraw([this](gfx::Device& device, gfx::TextureHandle depth, int w, int h) {
        renderDisplay(device, depth, w, h);
    });
    render(fog, later);
}
void ParticleSystem::render(const FxFog& fog, bool deferDisplay) {
    const bool lost = impl_->dev && !deviceLeaseValid(*impl_->dev);
    const float v[4] = {fog.color.x, fog.color.y, fog.color.z, fog.density};
    impl_->query(FxDo_DRAW, deferDisplay, lost, v);
    if (lost) return;
    const int64_t* n = impl_->now;
    stats_.drawn = int(n[DrawnOnes]);
    stats_.batches = int(n[Runs]);
    stats_.drawCalls = int(n[Calls]);
    stats_.trailQuads = int(n[TrailParts]);
    stats_.meshVerts = int(n[MeshCorners]);
    stats_.fill = std::bit_cast<float>(int32_t(n[Filled]));
}

bool ParticleSystem::hasReactiveGeometry() const { return impl_->query(FxDo_IS_REACTIVE); }
uint32_t ParticleSystem::renderReactive(gfx::Device& device, gfx::TextureHandle sceneDepth, int width, int height) {
    if (&device != impl_->dev || width <= 0 || height <= 0) return 0;
    return uint32_t(impl_->query(FxDo_REACTIVE, sceneDepth.id, int64_t(width) << 32 | height));
}
uint32_t ParticleSystem::renderDisplay(gfx::Device& device, gfx::TextureHandle sceneDepth, int width, int height) {
    if (!deviceLeaseValid(device) || &device != impl_->dev || width <= 0 || height <= 0) return 0;
    return uint32_t(impl_->query(FxDo_DISPLAY, sceneDepth.id, int64_t(width) << 32 | height));
}
void ParticleSystem::collectLights(std::vector<FxPointLight>& out, int maxLights) const {
    const auto count = impl_->query(FxDo_LIGHTS, maxLights);
    const float* v = impl_->out();
    for (int64_t i = 0; i < count; ++i, v += 8)
        out.push_back({{v[0], v[1], v[2]}, v[6], {v[3], v[4], v[5]}, v[7], uint32_t(impl_->list()[i])});
}

} // namespace nemi::fx
