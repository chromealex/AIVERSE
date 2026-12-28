#include "engine/render/shaders/generated/particle_graph.h"
#include "engine/render/shaders/generated/particle_graph_display.h"
#include "engine/render/shaders/generated/particle_multiply.h"
#include "engine/render/shaders/generated/particle_quads.h"
#include "ParticleSystem.h"
#include "../gfx/GpuTier.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <type_traits>
#include "FxInternal.h"
#include "engine/fledge/ParticleShapes.h"
#include "engine/render/graph/ShaderGraph.h"
#include "engine/render/GpuResourceRetirement.h"

namespace nemi::fx {

namespace {

const std::vector<std::string> kBuiltins = {"soft", "spark", "ring", "smoke"};
const std::vector<std::string> kBuiltinMeshes = {"cube", "sphere", "capsule", "cylinder", "plane", "quad"};

gfx::BlendMode gfxBlend(int i) {
    switch (FxBlend(i)) {
    case FxBlend::Alpha: return gfx::BlendMode::Alpha;
    case FxBlend::Additive: return gfx::BlendMode::Additive;
    case FxBlend::Premultiplied: return gfx::BlendMode::Premultiplied;
    case FxBlend::Multiply: return gfx::BlendMode::Multiply;
    case FxBlend::Subtract: return gfx::BlendMode::Subtract;
    case FxBlend::Opaque: break;
    }
    return gfx::BlendMode::Opaque;
}

} // namespace

QualityLimits limitsFor(FxQuality q) {
    switch (q) {
    case FxQuality::Off: return {0, 0, 0, 0, false};
    case FxQuality::Low: return {600, 0.4f, 0.12f, 60, false};
    case FxQuality::Medium: return {2500, 0.7f, 0.25f, 120, true};
    case FxQuality::High: break;
    }
    return {12000, 1.0f, 0.45f, 250, true};
}

FxQuality defaultQualityFor(const std::string& n, bool mobile) {
    if (const char* q = std::getenv("NEMI_PARTICLES")) {
        FxQuality v;
        if (qualityFromName(q, v)) return v;
    }
    if (n.find("llvmpipe") != std::string::npos || n.find("SwiftShader") != std::string::npos) return FxQuality::Low;
    if (mobile) {
        if (gfx::isWeakMobileGpu(n)) return FxQuality::Low;   // GpuTier.h
        return FxQuality::Medium;
    }
    return FxQuality::High;
}

FxQuality defaultQualityFor(const gfx::Device& dev, bool mobile) { return defaultQualityFor(dev.info().name, mobile); }

const std::vector<std::string>& ParticleSystem::builtinTextures() { return kBuiltins; }
const std::vector<std::string>& ParticleSystem::builtinMeshes() { return kBuiltinMeshes; }

// ------------------------------------------------------------------------------------------------ Impl

float4 ParticleSystem::Impl::colorNow(const Particle& p) const {
    const auto& er = rtOf(p);
    const EmitterDef& d = defOf(p);
    const size_t li = lutIndex(lifeT(p));
    float4 c = er.color[li];
    if (!d.colorMin.empty()) c = lerp4(er.colorMinLut[li], c, prand(wordsOf(p).uid, 51));
    return mul(c, p.tint);
}

float ParticleSystem::Impl::sizeNow(const Particle& p, float t) const {
    const auto& er = rtOf(p);
    const EmitterDef& d = defOf(p);
    const size_t li = lutIndex(t);
    float k = er.size[li];
    if (!d.sizeOverLifeMin.empty()) k = er.sizeMinLut[li] + (k - er.sizeMinLut[li]) * prand(wordsOf(p).uid, 52);
    float s = p.size * k * p.nsize;
    if (!d.sizeBySpeed.empty()) s *= speedLut(er.sizeSpeed, d.sizeSpeed, render::length(p.vtot) / p.scale);
    return s;
}

FxTexture ParticleSystem::Impl::builtin(size_t i) const {
    FxTexture t;
    constexpr int kAtlasCell = fledge::kParticlePicture;
    t.tex = atlas;
    const float W = float(kAtlasCell * 4);
    t.u0 = (float(i) * kAtlasCell + 0.5f) / W; t.u1 = (float(i + 1) * kAtlasCell - 0.5f) / W;
    t.v0 = 0.5f / kAtlasCell; t.v1 = 1 - 0.5f / kAtlasCell;
    return t;
}

FxTexture ParticleSystem::Impl::texture(const std::string& name, std::vector<std::string>& errors, const std::string& where) {
    if (name.rfind("builtin:", 0) == 0) {
        std::string b = name.substr(8);
        for (size_t i = 0; i < kBuiltins.size(); ++i) if (b == kBuiltins[i]) return builtin(i);
        errors.push_back(where + ": unknown builtin texture '" + b + "' (soft, spark, ring, smoke)");
        return builtin(0);
    }
    auto it = textures.find(name);
    if (it != textures.end()) return it->second;
    FxTexture t;
    if (!dev) t = builtin(0);   // headless: texture names only matter for batching
    else if (!loader || !loader(name, t) || !t.tex.valid()) {
        errors.push_back(where + ": texture '" + name + "' could not be loaded" + (loader ? "" : " (no sprite loader connected)"));
        t = builtin(0);
    }
    textures[name] = t;
    return t;
}

static bool builtinMesh(const std::string& name, FxMesh& m) {
    const auto shape = fledge::particleShape(name);
    m = {};
    for (size_t i = 0; i + 7 < shape.vertices.size(); i += 8) {
        const float* v = &shape.vertices[i];
        m.pos.push_back({v[0], v[1], v[2]});
        m.nrm.push_back({v[3], v[4], v[5]});
        m.uv.push_back({v[6], v[7]});
    }
    m.idx = shape.corners;
    return !m.pos.empty();
}

int ParticleSystem::Impl::mesh(const std::string& name, std::vector<std::string>& errors, const std::string& where) {
    auto it = meshByName.find(name);
    if (it != meshByName.end()) return it->second;
    FxMesh src;
    bool ok = false;
    if (name.rfind("builtin:", 0) == 0) {
        ok = builtinMesh(name.substr(8), src);
        if (!ok) errors.push_back(where + ": unknown builtin mesh '" + name.substr(8) + "' (cube, sphere, capsule, cylinder, plane, quad)");
    } else {
        ok = meshLoader && meshLoader(name, src);
        if (!ok) errors.push_back(where + ": mesh '" + name + "' could not be loaded" + (meshLoader ? "" : " (no mesh loader connected)"));
    }
    if (!ok) builtinMesh("sphere", src);   // something visible instead
    MeshRT m;
    m.pos = std::move(src.pos);
    m.uv = std::move(src.uv);
    m.idx = std::move(src.idx);
    if (m.idx.size() % 3) m.idx.resize(m.idx.size() / 3 * 3);
    for (auto i : m.idx) if (i >= m.pos.size()) { m.idx.clear(); break; }
    auto form = fledge::particleMesh(m.pos, src.nrm, m.idx);
    m.nrm = std::move(form.normals);
    m.area = std::move(form.areas);
    m.radius = form.radius;
    if (m.uv.size() != m.pos.size()) m.uv.assign(m.pos.size(), float2{0.5f, 0.5f});
    m.valid = !m.pos.empty();
    meshes.push_back(std::move(m));
    meshByName[name] = int(meshes.size() - 1);
    return int(meshes.size() - 1);
}

uint16_t ParticleSystem::Impl::batchFor(const FxTexture& t, FxBlend blend, const Json& graphData, FxBlendSpace space) {
    const std::string key = graphData.isNull() ? "" : graphData.dump(-1);
    for (size_t i = 0; i < batches.size(); ++i)
        if (batches[i].texId == t.tex.id && batches[i].blend == blend && batches[i].blendSpace == space && batches[i].graphKey == key) return uint16_t(i);
    Batch batch{};
    batch.texId=t.tex.id;batch.blend=blend;batch.tex=t.tex;batch.graphKey=key;
    batch.blendSpace=space;
    if (dev && !key.empty()) {
        try {
            const auto program = render::graph::compile(graphData, "particle");
            std::vector<std::array<float,4>> regions;
            for(const auto& path:program.textures) {
                std::vector<std::string> issues;auto tx=texture(path,issues,"shader graph");
                if(!issues.empty())throw std::runtime_error(issues.front());
                batch.graphTextures.push_back(tx);
                regions.push_back({tx.u0,tx.v0,tx.u1,tx.v1});
            }
            for(int pass=0;pass<(space==FxBlendSpace::Display?2:1);++pass) {
                const bool display=pass==1;
                gfx::ShaderDesc sd;
                namespace plain=render::particle_graph;
                namespace shown=render::particle_graph_display;
                const auto fragment=render::graph::fill(display?shown::kFragment:plain::kFragment,program,false,regions);
                const auto metal=render::graph::fill(display?shown::kMetal:plain::kMetal,program,true,regions);
                sd.glslVertex=display?shown::kVertex:plain::kVertex;
                sd.glslFragment=fragment.c_str();
                sd.msl=metal.c_str();
                sd.textureSlots=display?6:5;sd.uniformSlots=1;
                auto& shader=display?batch.displayShader:batch.shader;
                shader=dev->createShader(sd);
                if(!shader.valid())throw std::runtime_error(dev->lastError());
                for(int mesh=0;mesh<2;++mesh) {
                    gfx::PipelineDesc pd;pd.shader=shader;
                    pd.attrs[0]={0,gfx::VertexFormat::Float3,0};pd.attrs[1]={1,gfx::VertexFormat::Float2,12};
                    pd.attrs[2]={2,gfx::VertexFormat::UByte4N,20};pd.attrs[3]={3,gfx::VertexFormat::Float4,24};
                    pd.attrCount=4;pd.stride=sizeof(Vertex);pd.indexType=mesh?gfx::IndexType::None:gfx::IndexType::UInt16;
                    pd.cull=gfx::CullMode::None;pd.blend=gfxBlend(int(blend));pd.depthWrite=blend==FxBlend::Opaque;
                    if(display){pd.depthTest=false;pd.depthWrite=false;}
                    auto& pipe=display?batch.displayPipe[mesh]:batch.graphPipe[mesh];
                    pipe=dev->createPipeline(pd);
                    if(!pipe.valid())throw std::runtime_error(dev->lastError());
                }
            }
        } catch(const std::exception& ex) { batch.error=ex.what(); std::fprintf(stderr,"particle shader graph: %s\n",ex.what()); }
    }
    batches.push_back(std::move(batch));
    return uint16_t(batches.size() - 1);
}

void ParticleSystem::Impl::build(int effect, std::vector<std::string>& errors) {
    EffectRT& e = effects[size_t(effect)];
    std::vector<fledge::ParticleForm> forms;
    e.em.clear();
    for (size_t i = 0; i < e.def.emitters.size(); ++i) {
        const EmitterDef& d = e.def.emitters[i];
        const std::string where = "fx/" + e.name + ".json: emitters[" + std::to_string(i) + "]";
        EmitterRT r;
        fledge::ParticleForm form;
        if(!d.particleProgram.isNull()) {
            std::vector<float> steps;
            if(spectra::program::compile(d.particleProgram,steps,errors))form.program=d.particleProgram.dump(-1);
        }
        if(d.graphInputs.isArray()) {
            for(size_t lane=0;lane<4;++lane) {
                const std::string& name=d.graphInputs[lane].str();
                uint8_t source=3; // zero
                if(name=="age")source=0;
                else if(name=="lifetime")source=1;
                else if(name=="random")source=2;
                else {
                    for(uint8_t slot=0;slot<8;++slot) {
                        if(name=="attribute"+std::to_string(slot))source=uint8_t(4+slot);
                        else if(name=="param"+std::to_string(slot))source=uint8_t(12+slot);
                    }
                }
                r.graphInputSources[lane]=source;
            }
        }
        r.tex = texture(d.texture, errors, where);
        r.batch = batchFor(r.tex, d.blend, d.shaderGraph,d.blendSpace);
        if(!batches[r.batch].error.empty()) errors.push_back(where + ": " + batches[r.batch].error);
        lutColor(r.color, d.color);
        lutScalar(r.size, d.sizeOverLife);
        r.frames = d.frameCols * d.frameRows;
        r.du = (r.tex.u1 - r.tex.u0) / float(d.frameCols);
        r.dv = (r.tex.v1 - r.tex.v0) / float(d.frameRows);
        // Texture dimensions belong to the entire atlas, even when the
        // flipbook is a nested region. Resolve once, never per particle.
        gfx::TextureInfo info;
        if (r.frames > 1 && d.sprites.empty() && dev && r.tex.tex.valid() &&
            dev->textureInfo(r.tex.tex, info) && info.width > 0 && info.height > 0) {
            const auto inset = [](float step, int pixels) {
                return std::copysign(0.5f * std::min(std::abs(step), 1.f / float(pixels)), step);
            };
            if (d.frameCols > 1) r.insetU = inset(r.du, info.width);
            if (d.frameRows > 1) r.insetV = inset(r.dv, info.height);
        }
        lutColor(r.colorSpeed, d.colorBySpeed);
        lutColor(r.colorMinLut, d.colorMin);
        lutScalar(r.sizeSpeed, d.sizeBySpeed);
        lutScalar(r.sizeMinLut, d.sizeOverLifeMin);
        lutScalar(r.sizeYLut, d.sizeOverLifeY);
        lutScalar(r.sizeZLut, d.sizeOverLifeZ);
        lutScalar(r.lightRadius, d.light.radiusOverLife);
        lutScalar(r.lightIntensity, d.light.intensityOverLife);
        if (d.trail.enabled) {
            lutColor(r.trailColor, d.trail.color);
            lutColor(r.trailLife, d.trail.lifeColor);
            lutScalar(r.trailWidth, d.trail.width);
            r.trailTex = texture(d.trail.texture, errors, where + ".trail");
            r.trailBatch = batchFor(r.trailTex, d.trail.blend,{},d.trail.blendSpace);
        }
        if (d.shape == FxShape::Mesh && !d.mesh.empty()) r.shapeMesh = mesh(d.mesh, errors, where + ".mesh");
        for (auto& m : d.meshes) {
            int id = mesh(m, errors, where + ".meshes");
            r.meshIds.push_back(id);
            form.meshRadius = std::max(form.meshRadius, meshes[size_t(id)].radius);
        }
        for (auto& sp : d.sprites) {
            FxTexture t = texture(sp, errors, where + ".sprites");
            r.spriteTex.push_back(t);
            r.spriteBatch.push_back(batchFor(t, d.blend, d.shaderGraph,d.blendSpace));
        }
        form.batch = r.batch;
        forms.push_back(std::move(form));
        e.em.push_back(r);
    }
    for (size_t i = 0; i < forms.size(); ++i) {   // after every mesh() call: the list of meshes can have moved
        const int id = e.em[i].shapeMesh;
        if (id < 0 || !meshes[size_t(id)].valid) continue;
        const MeshRT& m = meshes[size_t(id)];
        forms[i].places = &m.pos; forms[i].normals = &m.nrm; forms[i].corners = &m.idx; forms[i].areas = &m.area;
    }
    particles.define(effect, e.def, forms);
}

// ------------------------------------------------------------------------------------------------ API

ParticleSystem::ParticleSystem() : impl_(std::make_unique<Impl>()) { impl_->particles.reserve(impl_->limits.maxParticles); }
ParticleSystem::~ParticleSystem() { shutdown(); }

render::GpuOwnedMemoryStats ParticleSystem::ownedGpuMemoryStats() const {
    if (!impl_ || !impl_->dev) return {};
    render::GpuOwnedMemoryCounter counter(*impl_->dev);
    // Only buffers/atlas created in init(). Batch textures, custom mesh
    // VBOs, graph images and loader sprites are owned by their providers.
    counter.buffer(impl_->vb);
    counter.buffer(impl_->ib);
    counter.texture(impl_->atlas);
    return counter.stats();
}

bool ParticleSystem::init(gfx::Device* dev) {
    if(dev && !deviceLeaseValid(*dev)) {
        error_="particles: GPU device generation expired";
        return false;
    }
    shutdown();
    auto& I = *impl_;
    I.dev = dev;
    I.limits = effectiveLimits(quality_);
    I.quality = quality_;
    I.particles.reserve(I.limits.maxParticles);
    I.particles.setQuality(int(quality_));
    if (!dev) return true;

    gfx::ShaderDesc sd;
    sd.glslVertex = render::particle_quads::kVertex; sd.glslFragment = render::particle_quads::kFragment; sd.msl = render::particle_quads::kMetal;
    sd.textureSlots = 1; sd.uniformSlots = 1; sd.label = "particles";
    I.shader = dev->createShader(sd);
    if (!I.shader.valid()) { error_ = "particles: shader: " + dev->lastError(); I.dev = nullptr; return false; }
    sd.glslVertex = render::particle_multiply::kVertex; sd.glslFragment = render::particle_multiply::kFragment; sd.msl = render::particle_multiply::kMetal; sd.label = "particles-multiply";
    I.mulShader = dev->createShader(sd);
    if (!I.mulShader.valid()) { error_ = "particles: shader: " + dev->lastError(); I.dev = nullptr; return false; }
    static const char* kLabels[] = {"particles-alpha", "particles-add", "particles-premul", "particles-mul", "particles-sub", "particles-opaque"};
    for (int mesh = 0; mesh < 2; ++mesh)
        for (int i = 0; i < 6; ++i) {
            gfx::PipelineDesc pd;
            pd.shader = FxBlend(i) == FxBlend::Multiply ? I.mulShader : I.shader;
            pd.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
            pd.attrs[1] = {1, gfx::VertexFormat::Float2, 12};
            pd.attrs[2] = {2, gfx::VertexFormat::UByte4N, 20};
            pd.attrCount = 3;
            pd.stride = sizeof(Vertex);
            pd.indexType = mesh ? gfx::IndexType::None : gfx::IndexType::UInt16;
            pd.cull = gfx::CullMode::None;
            pd.blend = gfxBlend(i);
            pd.depthTest = true;
            pd.depthWrite = FxBlend(i) == FxBlend::Opaque;
            pd.label = kLabels[i];
            gfx::PipelineHandle h = dev->createPipeline(pd);
            if (!h.valid()) { error_ = "particles: pipeline: " + dev->lastError(); I.dev = nullptr; return false; }
            (mesh ? I.meshPipe : I.pipe)[i] = h;
        }
    std::vector<uint16_t> idx(size_t(kQuadsPerDraw) * 6);
    for (uint32_t q = 0; q < kQuadsPerDraw; ++q) {
        uint16_t b = uint16_t(q * 4);
        uint16_t* o = &idx[size_t(q) * 6];
        o[0] = b; o[1] = uint16_t(b + 1); o[2] = uint16_t(b + 2); o[3] = b; o[4] = uint16_t(b + 2); o[5] = uint16_t(b + 3);
    }
    gfx::BufferDesc ibd;
    ibd.type = gfx::BufferType::Index; ibd.size = idx.size() * 2; ibd.data = idx.data(); ibd.label = "particles-ib";
    I.ib = dev->createBuffer(ibd);
    gfx::BufferDesc vbd;
    vbd.type = gfx::BufferType::Vertex; vbd.usage = gfx::Usage::Dynamic;
    vbd.size = size_t(std::min(I.limits.maxParticles, 4096) + 64) * 4 * sizeof(Vertex); vbd.label = "particles-vb";
    I.vb = dev->createBuffer(vbd);
    const auto px = fledge::particlePictures();
    gfx::TextureDesc td;
    td.width = fledge::kParticlePicture * 4; td.height = fledge::kParticlePicture; td.data = px.data(); td.label = "particles-builtin";
    I.atlas = dev->createTexture(td);
    return I.ib.valid() && I.vb.valid() && I.atlas.valid();
}

void ParticleSystem::shutdown() {
    if (!impl_) return;
    auto& I = *impl_;
    if(I.dev && !deviceLeaseValid(*I.dev)) {
        // Destructor-safe fail closed: no Device call with an expired epoch.
        // Any orphaned GPU handles remain for device teardown, not early free.
        error_="particles: GPU resource shutdown after device generation expired";
        I.dev=nullptr;
    }
    if (I.dev) {
        auto releasePipeline = [&](gfx::PipelineHandle& p) {
            if (!p.valid()) return;
            if (gpuRetirement_) gpuRetirement_->retire(*I.dev,p);
            else { I.dev->destroyPipeline(p); p={}; }
        };
        auto releaseShader = [&](gfx::ShaderHandle& p) {
            if (!p.valid()) return;
            if (gpuRetirement_) gpuRetirement_->retire(*I.dev,p);
            else { I.dev->destroyShader(p); p={}; }
        };
        auto releaseBuffer = [&](gfx::BufferHandle& p) {
            if (!p.valid()) return;
            if (gpuRetirement_) gpuRetirement_->retire(*I.dev,p);
            else { I.dev->destroyBuffer(p); p={}; }
        };
        auto releaseTexture = [&](gfx::TextureHandle& p) {
            if (!p.valid()) return;
            if (gpuRetirement_) gpuRetirement_->retire(*I.dev,p);
            else { I.dev->destroyTexture(p); p={}; }
        };
        for (auto& batch : I.batches) {
            for (auto& p : batch.graphPipe) releasePipeline(p);
            releaseShader(batch.shader);
            for(auto& p:batch.displayPipe)releasePipeline(p);
            releaseShader(batch.displayShader);
        }
        for (auto& p : I.pipe) releasePipeline(p);
        for (auto& p : I.meshPipe) releasePipeline(p);
        releasePipeline(I.reactiveQuadPipe);
        releasePipeline(I.reactiveMeshPipe);
        releasePipeline(I.displayQuadPipe);
        releasePipeline(I.displayMeshPipe);
        releaseShader(I.shader);
        releaseShader(I.mulShader);
        releaseShader(I.reactiveShader);
        releaseShader(I.displayShader);
        releaseBuffer(I.vb);
        releaseBuffer(I.ib);
        releaseTexture(I.atlas);
    }
    TextureLoader keep = std::move(I.loader);
    MeshLoader keepMesh = std::move(I.meshLoader);
    auto ground = std::move(I.particles.ground);
    auto upFn = std::move(I.particles.up);
    auto altFn = std::move(I.particles.altitude);
    const float3 wind = I.particles.wind, light = I.lightDir;
    impl_ = std::make_unique<Impl>();
    impl_->loader = std::move(keep);
    impl_->meshLoader = std::move(keepMesh);
    impl_->particles.ground = std::move(ground);
    impl_->particles.up = std::move(upFn);
    impl_->particles.altitude = std::move(altFn);
    impl_->particles.wind = wind;
    impl_->lightDir = light;
    impl_->quality = quality_;
    impl_->limits = effectiveLimits(quality_);
    impl_->particles.reserve(impl_->limits.maxParticles);
    impl_->particles.setQuality(int(quality_));
}

QualityLimits ParticleSystem::effectiveLimits(FxQuality q) const {
    QualityLimits limits = limitsFor(q);
    if (q >= FxQuality::Low && q <= FxQuality::High) {
        const int budget = particleBudgets_[size_t(q) - size_t(FxQuality::Low)];
        if (budget >= 0) limits.maxParticles = budget;
    }
    return limits;
}

void ParticleSystem::setParticleBudgets(std::array<int,3> budgets) {
    for (int& budget : budgets) budget = std::clamp(budget, -1, maxConfiguredParticles);
    particleBudgets_ = budgets;
    setQuality(quality_);
}

void ParticleSystem::setQuality(FxQuality q) {
    quality_ = q;
    auto& I = *impl_;
    I.quality = q;
    I.limits = effectiveLimits(q);
    I.particles.reserve(I.limits.maxParticles);
    I.particles.setQuality(int(q));
    I.particles.endDownTo(I.limits.maxParticles);
    if (q == FxQuality::Off) clear();
}

void ParticleSystem::setGroundHeight(std::function<float(float, float)> fn) { impl_->particles.ground = std::move(fn); }
void ParticleSystem::setSceneCollisionRegistry(std::shared_ptr<const SceneCollisionRegistry> registry,uint32_t maxQueries) {
    auto& I=*impl_;
    I.sceneCollision=std::move(registry);
    I.particles.scene=nullptr;
    if(I.sceneCollision)I.particles.scene=[&I](float3 from,float3 to,float radius,fledge::Particles::Contact& contact) {
        auto& stats=I.sceneCollisionStats;
        if(stats.queries>=I.sceneCollisionBudget){++stats.budgetDenied;return false;}
        ++stats.queries;
        SceneCollisionHit hit;
        if(!I.sceneCollision->sweep({from,to,radius},hit,stats))return false;
        contact={hit.normal,hit.fraction,hit.penetration};
        return true;
    };
    impl_->sceneCollisionBudget=std::min(maxQueries,65536u);
    impl_->sceneCollisionStats={};
}
SceneCollisionStats ParticleSystem::sceneCollisionStats() const {return impl_->sceneCollisionStats;}
void ParticleSystem::setWind(float3 wind) { impl_->particles.wind = wind; }
void ParticleSystem::setLightDir(float3 dir) { if (render::length(dir) > 1e-5f) impl_->lightDir = render::normalize(dir); }
void ParticleSystem::setUpFunction(std::function<float3(float3)> fn) { impl_->particles.up = std::move(fn); }
void ParticleSystem::setAltitudeFunction(std::function<float(float3)> fn) { impl_->particles.altitude = std::move(fn); }
void ParticleSystem::setViewSpace(const mat4* toView) {
    impl_->haveSpace = toView != nullptr;
    if (toView) impl_->space = *toView;
}

void ParticleSystem::setTextureLoader(TextureLoader l) {
    impl_->loader = std::move(l);
    impl_->textures.clear();
    for (size_t i = 0; i < impl_->effects.size(); ++i) if (impl_->effects[i].valid) impl_->build(int(i), errors_);
}

void ParticleSystem::setMeshLoader(MeshLoader l) {
    impl_->meshLoader = std::move(l);
    impl_->meshes.clear();
    impl_->meshByName.clear();
    for (size_t i = 0; i < impl_->effects.size(); ++i) if (impl_->effects[i].valid) impl_->build(int(i), errors_);
}

int ParticleSystem::define(const std::string& name, const EffectDef& def) {
    auto& I = *impl_;
    int id;
    auto it = I.byName.find(name);
    if (it != I.byName.end()) {
        id = it->second;
        if (I.effects[size_t(id)].valid) I.particles.endEffect(id);
    } else {
        id = int(I.effects.size());
        I.effects.emplace_back();
        I.byName[name] = id;
    }
    auto& e = I.effects[size_t(id)];
    e.name = name;
    e.liveAppearance={};e.appearancePublication=nextLiveAppearancePublication();e.appearanceVersion=1;
    e.def = def;
    if (e.def.emitters.size() > size_t(kMaxEmitters)) e.def.emitters.resize(size_t(kMaxEmitters));
    e.valid = !def.emitters.empty() || !def.model.source.empty();
    I.build(id, errors_);
    return e.valid ? id : -1;
}

bool ParticleSystem::undefine(int id) {
    auto& I = *impl_;
    if (id < 0 || size_t(id) >= I.effects.size() || !I.effects[size_t(id)].valid) return false;
    I.particles.endEffect(id);
    auto& e = I.effects[size_t(id)];
    auto it = I.byName.find(e.name);
    if (it != I.byName.end() && it->second == id) I.byName.erase(it);
    e.name.clear();
    e.valid = false;
    e.liveAppearance={};e.appearancePublication=0;e.appearanceVersion=1;
    e.def = EffectDef{};
    e.em.clear();
    e.em.shrink_to_fit();
    return true;
}

int ParticleSystem::effect(const std::string& name) {
    auto& I = *impl_;
    auto it = I.byName.find(name);
    if (it != I.byName.end()) return I.effects[size_t(it->second)].valid ? it->second : -1;
    const std::string path = "fx/" + name + ".json";
    EffectDef def;
    std::string text;
    bool ok = false;
    if (!reader_) errors_.push_back(path + ": no file reader");
    else if (!reader_(path, text)) errors_.push_back(path + ": file not found");
    else {
        try { ok = parseEffectText(text, path, def, errors_,reader_); }
        catch (const std::exception& ex) { errors_.push_back(path + ": " + ex.what()); }
    }
    if (!ok) {   // remembered as invalid: not retried every event
        I.byName[name] = int(I.effects.size());
        I.effects.emplace_back();
        I.effects.back().name = name;
        return -1;
    }
    return define(name, def);
}

void ParticleSystem::reloadAll() {
    auto& I = *impl_;
    clear();
    I.particles.forget();
    I.effects.clear();
    I.byName.clear();
    I.textures.clear();
    if (I.dev) for (auto& batch : I.batches) {
        // Old shader graph variants can still be referenced by an in-flight
        // particle draw. The editor opt-in moves them to the GPU fence
        // lifetime service; gameplay clients keep their existing owner path.
        for (auto& p : batch.graphPipe) {
            if (!p.valid()) continue;
            if (gpuRetirement_) gpuRetirement_->retire(*I.dev,p);
            else { I.dev->destroyPipeline(p); p={}; }
        }
        if (batch.shader.valid()) {
            if (gpuRetirement_) gpuRetirement_->retire(*I.dev,batch.shader);
            else { I.dev->destroyShader(batch.shader); batch.shader={}; }
        }
    }
    I.batches.clear();
    I.meshes.clear();
    I.meshByName.clear();
}

namespace {
bool supportsLiveAppearance(const EffectDef& def) noexcept {
    if(!def.model.source.empty()||def.emitters.empty())return false;
    for(const auto& e:def.emitters)
        if(e.trail.enabled||e.light.enabled||!e.meshes.empty()||!e.shaderGraph.isNull()||
           e.hidden||(e.blend!=FxBlend::Alpha&&e.blend!=FxBlend::Additive&&
                       e.blend!=FxBlend::Premultiplied))return false;
    return true;
}
}
uint64_t ParticleSystem::nextLiveAppearancePublication() noexcept {
    if(liveAppearanceSerial_==std::numeric_limits<uint64_t>::max())return 0;
    return ++liveAppearanceSerial_;
}
std::optional<LiveFxTarget> ParticleSystem::liveAppearanceTarget(int id) const {
    const auto& I=*impl_;
    if(id<0||id>65535||size_t(id)>=I.effects.size())return {};
    const auto& e=I.effects[size_t(id)];
    if(!e.valid||!e.appearancePublication||!supportsLiveAppearance(e.def))return {};
    uint32_t count=0;
    for(int i=0;i<I.particles.size();++i)if(I.particles.words(i).effect==id)++count;
    return LiveFxTarget{id,e.appearancePublication,e.appearanceVersion,e.liveAppearance,count,e.name};
}
std::vector<LiveFxTarget> ParticleSystem::liveAppearanceTargets(std::size_t limit) const {
    std::vector<LiveFxTarget> out;
    limit=std::min<std::size_t>(limit,24);
    const auto& I=*impl_;
    // Discover actual active CPU effect IDs; never load effects by name.
    for(int i=0;i<I.particles.size();++i) {
        const auto& p=I.particles.words(i);
        auto it=std::find_if(out.begin(),out.end(),[&](const auto& t){return t.effect==p.effect;});
        if(it!=out.end()){++it->particles;continue;}
        if(out.size()>=limit||size_t(p.effect)>=I.effects.size())continue;
        const auto& e=I.effects[size_t(p.effect)];
        if(!e.valid||!e.appearancePublication||!supportsLiveAppearance(e.def))continue;
        out.push_back({int(p.effect),e.appearancePublication,e.appearanceVersion,e.liveAppearance,1,e.name});
    }
    return out;
}
bool ParticleSystem::publishLiveAppearance(int id,uint64_t publication,uint64_t version,
        const LiveFxAppearance& value) noexcept {
    auto& I=*impl_;
    if(!value.valid()||id<0||id>65535||size_t(id)>=I.effects.size())return false;
    auto& e=I.effects[size_t(id)];
    if(!e.valid||!publication||publication!=e.appearancePublication||
       version!=e.appearanceVersion||version==std::numeric_limits<uint64_t>::max()||
       !supportsLiveAppearance(e.def))return false;
    e.liveAppearance=value;++e.appearanceVersion;return true;
}

const EffectDef* ParticleSystem::def(int id) const {
    auto& I = *impl_;
    return id >= 0 && size_t(id) < I.effects.size() && I.effects[size_t(id)].valid ? &I.effects[size_t(id)].def : nullptr;
}

const std::string& ParticleSystem::effectName(int id) const {
    static const std::string none;
    auto& I = *impl_;
    return id >= 0 && size_t(id) < I.effects.size() ? I.effects[size_t(id)].name : none;
}

FxHandle ParticleSystem::play(const std::string& name, float3 pos, float3 dir, float scale, float4 tint) {
    int id = effect(name);
    return id < 0 ? FxHandle{} : play(id, pos, dir, scale, tint);
}

FxHandle ParticleSystem::play(int effect, float3 pos, float3 dir, float scale, float4 tint) {
    return playWithProgramParameters(effect,pos,dir,scale,tint,{});
}
FxHandle ParticleSystem::playWithProgramParameters(
    int effect,float3 pos,float3 dir,float scale,float4 tint,
    const std::array<float,8>& params) {
    for(float value:params)if(!spectra::program::number(value))return {};
    auto& I = *impl_;
    if (quality_ == FxQuality::Off || effect < 0 || size_t(effect) >= I.effects.size() || !I.effects[size_t(effect)].valid) return {};
    auto& e = I.effects[size_t(effect)];
    if (!I.particles.endless(effect) && I.haveView) {   // one-shots out of sight are not worth a single particle
        float r = I.particles.reach(effect) * scale;
        float4 c = I.viewProj * float4{pos.x, pos.y, pos.z, 1};
        float m = r * I.p11 * 1.2f;
        bool off = c.w < -r || c.x - m > c.w || c.x + m < -c.w || c.y - m > c.w || c.y + m < -c.w;
        if (off || render::length(pos - I.eye) > I.limits.cullDistance + r) { ++stats_.culled; return {}; }
    }
    const int slot = I.particles.newPlay();
    if (slot < 0) { ++stats_.dropped; return {}; }
    if(telemetryInstanceSerial_!=std::numeric_limits<uint64_t>::max())++telemetryInstanceSerial_;
    if (I.serials.size() <= size_t(slot)) I.serials.resize(size_t(slot) + 1);
    I.serials[size_t(slot)] = telemetryInstanceSerial_;
    I.particles.playWords(slot).effect = effect;
    auto& in = I.particles.play(slot);
    in.pos = in.prev = pos;
    in.dir = render::length(dir) > 1e-5f ? render::normalize(dir) : float3{0, 1, 0};
    basisFrom(in.dir, in.bt, in.bb);
    in.scale = std::max(0.01f, scale);
    in.tint = tint;
    in.programParams = params; // before prewarm emits any particles
    bool prewarm = false;
    float warm = 0;
    auto& delay = I.particles.playCounts(slot).delay;
    for (size_t k = 0; k < e.def.emitters.size(); ++k) {
        const EmitterDef& d = e.def.emitters[k];
        delay[k] = d.delay.constant() ? d.delay.min : d.delay.at(0, I.particles.chance());
        if (d.prewarm && d.loop && d.duration > 0) { prewarm = true; warm = std::max(warm, d.duration); }
    }
    if (prewarm)   // one loop up front (coarser steps on weak devices)
        I.particles.warm(slot, warm, quality_ <= FxQuality::Low ? 0.125f : 1.0f / 15.0f, I.limits.spawnScale);
    return {I.particles.handle(slot)};
}

bool ParticleSystem::setProgramParameter(FxHandle h, uint32_t slot, float value,
                                         bool affectExisting) {
    if(slot>=8 || !spectra::program::number(value))return false;
    auto& I=*impl_;
    const int play=I.particles.find(h.id);
    // A one-shot may finish emitting while its particles continue living.
    // In that case update surviving owned particles, but never reuse an
    // obsolete handle as a future-birth instance.
    if(play<0 && !affectExisting)return false;
    bool changed=false;
    if(play>=0) {
        I.particles.play(play).programParams[slot]=value;
        changed=true;
    }
    if(affectExisting)
        for(int i=0;i<I.particles.size();++i)
            if(I.particles.words(i).owner==h.id) {
                I.particles.particle(i).programParams[slot]=value;
                changed=true;
            }
    return changed;
}
void ParticleSystem::modelInstances(std::vector<ModelInstance>& out) const {
    out.clear();
    for (int slot=0; slot<impl_->particles.plays(); ++slot) {
        const auto& instance = impl_->particles.play(slot);
        const auto& state = impl_->particles.playWords(slot);
        if (!state.used || state.stopped || !state.emitting) continue;
        const auto& model = impl_->effects[size_t(state.effect)].def.model;
        if (model.source.empty() || (!model.loop && instance.time >= model.duration)) continue;
        auto world = render::mat4::translate(instance.pos);
        const float3 axes[] = {{1,0,0},{0,1,0},{0,0,1}};
        for (int col=0; col<3; ++col) {
            const auto axis = upRotate(instance.dir,axes[col]) * instance.scale;
            world.at(0,col) = axis.x; world.at(1,col) = axis.y; world.at(2,col) = axis.z;
        }
        if (impl_->haveSpace) world = impl_->space * world;
        out.push_back({{impl_->particles.handle(slot)},state.effect,
            world,instance.time,instance.tint});
    }
}

void ParticleSystem::move(FxHandle h, float3 pos) {
    auto& particles = impl_->particles;
    if (const int slot = particles.find(h.id); slot >= 0 && !particles.playWords(slot).finishing) particles.play(slot).pos = pos;
}
void ParticleSystem::move(FxHandle h, float3 pos, float3 dir) {
    auto& particles = impl_->particles;
    const int slot = particles.find(h.id);
    if (slot < 0 || particles.playWords(slot).finishing) return;
    auto& in = particles.play(slot);
    in.pos = pos;
    if (render::length(dir) > 1e-5f) { in.dir = render::normalize(dir); basisFrom(in.dir, in.bt, in.bb); }
}
void ParticleSystem::finish(FxHandle h, float3 position) {
    auto& particles = impl_->particles;
    const int slot = particles.find(h.id);
    if (slot < 0) return;
    auto& in = particles.playWords(slot);
    if (in.emitting && !in.stopped && !in.finishing) { particles.play(slot).pos = position; in.finishing = true; }
}
void ParticleSystem::stop(FxHandle h) { if (const int slot = impl_->particles.find(h.id); slot >= 0) impl_->particles.playWords(slot).stopped = true; }
void ParticleSystem::kill(FxHandle h) { impl_->particles.endPlay(h.id); }
ParticleSystem::InstanceTelemetry ParticleSystem::instanceTelemetry(FxHandle h) const {
    if(!impl_)return {};
    const int slot=impl_->particles.find(h.id);
    if(slot<0)return {};
    const uint64_t serial=impl_->serials[size_t(slot)];
    if(!serial||serial==std::numeric_limits<uint64_t>::max())return {};
    const auto& in=impl_->particles.playWords(slot);
    return {serial,in.effect,uint32_t(in.live),in.emitting&&!in.stopped,impl_->particles.play(slot).time};
}
bool ParticleSystem::alive(FxHandle h) const { return impl_->particles.find(h.id) >= 0; }
bool ParticleSystem::playing(FxHandle h) const {
    const int slot = impl_->particles.find(h.id);
    return slot >= 0 && impl_->particles.playWords(slot).emitting && !impl_->particles.playWords(slot).stopped;
}
void ParticleSystem::emitManual(FxHandle h) { impl_->particles.callManual(h.id); }

bool ParticleSystem::importLiveParticles(
    int effect,const std::vector<FxImportedParticle>& input) {
    auto& I=*impl_;
    if(effect<0 || size_t(effect)>=I.effects.size() ||
       !I.effects[size_t(effect)].valid ||
       I.effects[size_t(effect)].def.emitters.size()!=1 ||
       I.effects[size_t(effect)].em.empty())return false;
    if(input.size()>size_t(I.limits.maxParticles) ||
       size_t(I.particles.size())>size_t(I.limits.maxParticles)-input.size())
        return false;
    // Strictly restrict imported checkpoint particles to the simple GPU
    // emitter subset. No trailing instance, sub-emitter, ribbons or geometry
    // ownership may be created implicitly.
    const auto& emitter=I.effects[size_t(effect)].def.emitters[0];
    if(emitter.trail.enabled || emitter.collision.enabled ||
       emitter.trigger.enabled || !emitter.subEmitters.empty() ||
       !emitter.meshes.empty() || !emitter.sprites.empty() ||
       emitter.localSpace || emitter.ringBuffer)return false;
    const auto valid=[](float v) {
        return std::isfinite(v) && std::abs(v)<=1.0e7f;
    };
    const auto valid3=[&](float3 v) {
        return valid(v.x)&&valid(v.y)&&valid(v.z);
    };
    const auto valid4=[&](float4 v) {
        return valid(v.x)&&valid(v.y)&&valid(v.z)&&valid(v.w);
    };
    std::vector<Impl::Particle> staged;
    staged.reserve(input.size());
    for(const auto& src:input) {
        if(!valid3(src.pos) || !valid3(src.vel) ||
           !valid4(src.tint) || src.age<0 || !valid(src.age) ||
           !valid(src.lifetime) || src.lifetime<=0.0f ||
           src.age>=src.lifetime || !valid(src.size) || src.size<0)
            return false;
        for(float v:src.programParams)if(!valid(v))return false;
        for(float v:src.customAttributes)if(!valid(v))return false;
        Impl::Particle p{};
        p.pos=src.pos;
        p.vel=p.vtot=src.vel;
        p.age=src.age;
        p.invLife=1.0f/src.lifetime;
        p.size=src.size;
        p.tint=src.tint;
        p.programParams=src.programParams;
        p.customAttributes=src.customAttributes;
        p.scale=p.nsize=p.aspect=p.depthK=p.grav=1.0f;
        p.dir0={0,1,0};
        staged.push_back(p);
    }
    // No changes to the CPU pool occur before all input has validated.
    fledge::ParticleWords words{};
    words.effect=effect;
    words.batch=I.effects[size_t(effect)].em[0].batch;
    words.trail=-1; // and no owner: no emitter instance is revived or allowed to emit
    for(const auto& particle:staged)I.particles.add(particle,words);
    return true;
}

void ParticleSystem::snapshot(std::vector<FxParticleInfo>& out) const {
    const auto& I = *impl_;
    out.clear();
    for (int i = 0; i < I.particles.size(); ++i) {
        const auto& p = I.particles.particle(i);
        out.push_back({p.pos, p.vtot, I.sizeNow(p, I.lifeT(p)), p.age, 1.0f / p.invLife, p.rot, I.colorNow(p), I.particles.words(i).effect, I.particles.words(i).emitter});
    }
}

void ParticleSystem::clear() {
    auto& I = *impl_;
    // New match / replay reset must invalidate outstanding appearance IDs.
    for(auto& e:I.effects){e.liveAppearance={};e.appearancePublication=e.valid?nextLiveAppearancePublication():0;e.appearanceVersion=1;}
    I.particles.clear();
}

void ParticleSystem::resetDeterministicSeed(uint32_t seed) {
    clear();
    impl_->particles.seed(seed);
}

void ParticleSystem::setView(const SpectraFxView& view) {
    if(!view.valid()) return;
    auto& I = *impl_;
    I.haveView = true;
    I.viewProj = view.viewProj;
    I.eye = view.eye;
    float3 f = render::normalize(view.forward);
    // Take camera up from the supplied view. A world-Y assumption breaks
    // rolled/cinematic cameras and degenerates at a straight-down view.
    float3 worldUp = view.up;
    if (I.haveSpace) { // particles live in their own space: the camera into it, the projection from it
        const mat4 inv = I.space.inverse();
        I.viewProj = view.viewProj * I.space;
        I.eye = inv.transformPoint(I.eye);
        f = render::normalize(inv.transformDir(f));
        worldUp = render::normalize(inv.transformDir(worldUp));
    }
    I.right = render::normalize(render::cross(f, worldUp));
    I.up = render::cross(I.right, f);
    // Screen-size budgets and culling use clip-space scale, including ortho zoom.
    I.p11 = view.projectionYScale;
    I.fbW = std::max(1, view.width);
    I.fbH = std::max(1, view.height);
    I.aspect = float(I.fbW) / float(I.fbH);
}

void ParticleSystem::update(float dt) {
    auto& I = *impl_;
    I.sceneCollisionStats={};
    dt = std::clamp(dt, 0.0f, 0.1f);
    if (I.haveView) {   // camera velocity ("cameraStretch")
        if (I.haveLastEye && dt > 0) I.camVel = (I.eye - I.lastEye) * (1.0f / dt);
        I.lastEye = I.eye;
        I.haveLastEye = true;
    }
    I.particles.update(dt, I.limits.spawnScale);
    I.sceneCollisionStats.hits += uint32_t(I.particles.takeHits());
    // sub-emitters queued this frame (birth / death / collision / trigger / manual): played as effects of their own
    for (const auto& [sp, from] : I.particles.takeStarts()) {
        const auto subId = [&]() -> int& { return I.effects[size_t(from.effect)].em[size_t(from.emitter)].subIds[size_t(from.sub)]; };
        if (subId() == -2) {
            const std::string name = I.effects[size_t(from.effect)].def.emitters[size_t(from.emitter)].subEmitters[size_t(from.sub)].effect;
            const int found = effect(name);   // may grow the effect list: no references kept across this call
            subId() = found;
        }
        const int id = subId();
        if (id < 0) continue;
        // its own orientation, not the particle's velocity (like Unity)
        const int slot = I.particles.find(play(id, sp.pos, {0, 1, 0}, sp.scale, sp.tint).id);
        if (slot < 0) continue;
        I.particles.playWords(slot).depth = from.depth;
        auto& in = I.particles.play(slot);
        in.sizeMul = sp.sizeMul;
        in.rotAdd = sp.rotAdd;
        in.lifeMul = sp.lifeMul;
        const float end = I.particles.emitEnd(id);
        if (sp.seconds > 0 && end > 0 && std::isfinite(end)) in.timeScale = std::clamp(end / sp.seconds, 0.1f, 20.0f);
    }
    stats_.dropped += I.particles.takeDropped();
    stats_.particles = I.particles.size();
    stats_.instances = 0;
    for (int slot = 0; slot < I.particles.plays(); ++slot) stats_.instances += I.particles.playWords(slot).used;
    if(telemetryUpdateSerial_!=std::numeric_limits<uint64_t>::max())++telemetryUpdateSerial_;
}

} // namespace nemi::fx
