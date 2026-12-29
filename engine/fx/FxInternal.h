// Internal state of ParticleSystem (engine/fx only): shared by ParticleSystem.cpp (API) and FxRender.cpp (quads, trails, ribbons,
// meshes). The particles themselves live in engine/fx/fledge/Particles.h.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
#include "ParticleSystem.h"
#include "FxSpawnBasis.h"
#include "SpectraParticleProgram.h"
#include "engine/fx/fledge/Particles.h"

namespace nemi::fx {

using render::mat4;
using render::Camera;

namespace detail {

constexpr float kPi = 3.14159265358979f;
constexpr uint32_t kQuadsPerDraw = 16384;    // 16-bit indices: 65536 vertices

using Vertex = fledge::ParticleCorner;
static_assert(sizeof(Vertex) == 40, "particle graph attributes follow the original 24-byte vertex");

inline float aces(float x) { return std::clamp((x * (2.51f * x + 0.03f)) / (x * (2.43f * x + 0.59f) + 0.14f), 0.0f, 1.0f); }

} // namespace detail

using namespace detail;

struct ParticleSystem::Impl {
    struct Batch { uint32_t texId; FxBlend blend; gfx::TextureHandle tex; std::string graphKey; std::string error; gfx::ShaderHandle shader; gfx::PipelineHandle graphPipe[2]; std::vector<FxTexture> graphTextures; FxBlendSpace blendSpace=FxBlendSpace::Linear; gfx::ShaderHandle displayShader; gfx::PipelineHandle displayPipe[2]; };
    struct MeshRT {
        std::vector<float3> pos, nrm;
        std::vector<uint32_t> idx;
        std::vector<float> area;        // triangle areas, each with all before it (shape: emit from triangles)
        float radius = 0.5f;            // bounding radius (culling, extent)
        bool valid = false;
    };
    struct EmitterRT {
        std::array<int, kMaxSubEmitters> subIds;   // -2: not looked up yet, -1: missing
        int shapeMesh = -1;
        int batch = 0;
        EmitterRT() { subIds.fill(-2); }
    };
    struct EffectRT {
        std::string name;
        bool valid = false;
        LiveFxAppearance liveAppearance;
        uint64_t appearancePublication=0,appearanceVersion=1;
        EffectDef def;
        std::vector<EmitterRT> em;
    };
    using Particle = fledge::Particle;
    gfx::Device* dev = nullptr;
    gfx::ShaderHandle shader, mulShader;
    gfx::PipelineHandle pipe[6], meshPipe[6];
    gfx::BufferHandle vb, ib;
    gfx::TextureHandle atlas;
    TextureLoader loader;
    MeshLoader meshLoader;
    std::unordered_map<std::string, FxTexture> textures;
    std::vector<MeshRT> meshes;
    fledge::ParticleMeshes shapes;     // the same, for drawing
    std::unordered_map<std::string, int> meshByName;
    std::vector<Batch> batches;
    std::vector<EffectRT> effects;
    std::unordered_map<std::string, int> byName;
    fledge::Particles particles;
    std::vector<uint64_t> serials;     // of the plays: never used twice (telemetry)
    fledge::ParticleDrawing drawing;
    std::vector<fledge::ParticleLive> live;
    // Runs from the MOST RECENT render() only; reuse that exact vertex buffer
    // for a one-pass reactive mask after the scene pass ends.
    struct ReactiveRun {
        gfx::TextureHandle texture; // borrowed from particle batch/atlas
        uint32_t first = 0, count = 0;
        bool mesh = false;  // true: nonindexed triangles; false: indexed quads
    };
    std::vector<ReactiveRun> reactiveRuns;
    struct DisplayRun { uint16_t batch; uint32_t first,count; bool mesh; };
    std::vector<DisplayRun> displayRuns;
    FxFog displayFog;
    gfx::ShaderHandle displayShader;
    gfx::PipelineHandle displayQuadPipe,displayMeshPipe;
    gfx::ShaderHandle reactiveShader;
    gfx::PipelineHandle reactiveQuadPipe, reactiveMeshPipe;
    QualityLimits limits = limitsFor(FxQuality::Medium);
    FxQuality quality = FxQuality::Medium;
    std::shared_ptr<const SceneCollisionRegistry> sceneCollision;
    uint32_t sceneCollisionBudget=8192;
    SceneCollisionStats sceneCollisionStats{};
    bool haveSpace = false;                    // setViewSpace
    mat4 space;
    float3 lightDir = render::normalize(float3{0.55f, 1.0f, 0.35f});

    // view
    bool haveView = false;
    mat4 viewProj;
    float3 eye, right{1, 0, 0}, up{0, 1, 0};
    float3 lastEye{0, 0, 0}, camVel{0, 0, 0};
    bool haveLastEye = false;
    float p11 = 1, aspect = 1;
    int fbW = 1, fbH = 1;

    // ---- lookups
    const fledge::ParticleWords& wordsOf(const Particle& p) const { return particles.words(int(&p - &particles.particle(0))); }

    // ---- effects (ParticleSystem.cpp)
    FxTexture builtin(size_t i) const;
    FxTexture texture(const std::string& name, std::vector<std::string>& errors, const std::string& where);
    int mesh(const std::string& name, std::vector<std::string>& errors, const std::string& where);
    // The textures of a graph follow the picture of the particle. Its shader has four places for them.
    void bindGraphTextures(gfx::Device& device,const Batch& batch)const {
        for(size_t t=0;t<4;++t)device.setTexture(int(t)+1,t<batch.graphTextures.size()?batch.graphTextures[t].tex:atlas);
    }
    uint16_t batchFor(const FxTexture& t, FxBlend blend, const Json& graph = {}, FxBlendSpace space=FxBlendSpace::Linear);
    void build(int effect, std::vector<std::string>& errors);

};

} // namespace nemi::fx
