// Internal state of ParticleSystem (engine/fx only): shared by ParticleSystem.cpp (API) and FxRender.cpp (quads, trails, ribbons,
// meshes). The particles themselves live in engine/fledge/Particles.h.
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
#include "engine/fledge/Particles.h"

namespace nemi::fx {

using render::mat4;
using render::Camera;

namespace detail {

constexpr float kPi = 3.14159265358979f;
constexpr float kDeg = kPi / 180.0f;
constexpr int kLut = 32;                     // colour / size curve samples
constexpr uint32_t kQuadsPerDraw = 16384;    // 16-bit indices: 65536 vertices
constexpr int kTrailPts = fledge::kTrailPoints;   // stored trail points per particle (high tier draws all, medium every other)

struct Vertex { float3 pos; float uv[2]; uint32_t rgba; float4 graphData{}; };
static_assert(sizeof(Vertex) == 40, "particle graph attributes follow the original 24-byte vertex");

inline uint32_t packColor(float4 c) {
    auto q = [](float v) { return uint32_t(v <= 0 ? 0 : v >= 1 ? 255 : v * 255.0f + 0.5f); };
    return q(c.x) | (q(c.y) << 8) | (q(c.z) << 16) | (q(c.w) << 24);
}
inline float aces(float x) { return std::clamp((x * (2.51f * x + 0.03f)) / (x * (2.43f * x + 0.59f) + 0.14f), 0.0f, 1.0f); }

// Stable random per particle and purpose (over-lifetime curves: one random for the whole life).
inline float prand(uint32_t uid, uint32_t salt) {
    uint32_t h = uid * 2654435761u ^ (salt * 0x85ebca6bu + 0x9e3779b9u);
    h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x297a2d39u; h ^= h >> 15;
    return float(h >> 8) * (1.0f / 16777216.0f);
}

inline float4 operator+(float4 a, float4 b) { return {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w}; }
inline float4 operator-(float4 a, float4 b) { return {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w}; }
inline float4 operator*(float4 a, float s) { return {a.x * s, a.y * s, a.z * s, a.w * s}; }
inline float4 mul(float4 a, float4 b) { return {a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w}; }
inline float4 lerp4(float4 a, float4 b, float t) { return a + (b - a) * t; }
inline float3 mul3(float3 a, float3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }

template <class T, size_t N>
void sampleCurve(std::array<T, N>& lut, const std::vector<std::pair<float, T>>& keys, T def) {
    for (size_t i = 0; i < N; ++i) {
        float t = float(i) / float(N - 1);
        if (keys.empty()) { lut[i] = def; continue; }
        if (t <= keys.front().first) { lut[i] = keys.front().second; continue; }
        if (t >= keys.back().first) { lut[i] = keys.back().second; continue; }
        for (size_t k = 1; k < keys.size(); ++k)
            if (t <= keys[k].first) {
                float span = std::max(1e-6f, keys[k].first - keys[k - 1].first);
                float f = (t - keys[k - 1].first) / span;
                lut[i] = keys[k - 1].second + (keys[k].second - keys[k - 1].second) * f;
                break;
            }
    }
}
using ColorLut = std::array<float4, kLut>;
using ScalarLut = std::array<float, kLut>;
inline void lutColor(ColorLut& lut, const std::vector<FxColorKey>& keys) {
    std::vector<std::pair<float, float4>> k;
    for (auto& x : keys) k.push_back({x.t, x.rgba});
    sampleCurve(lut, k, float4{1, 1, 1, 1});
}
inline void lutScalar(ScalarLut& lut, const std::vector<FxSizeKey>& keys, float def = 1) {
    std::vector<std::pair<float, float>> k;
    for (auto& x : keys) k.push_back({x.t, x.k});
    sampleCurve(lut, k, def);
}
inline size_t lutIndex(float t) { return size_t(std::min(kLut - 1, std::max(0, int(t * float(kLut - 1) + 0.5f)))); }
inline float speedFrac(const FxRange& range, float speed) {
    return range.max > range.min ? std::clamp((speed - range.min) / (range.max - range.min), 0.0f, 1.0f) : 0.0f;
}
template <class T>
T speedLut(const std::array<T, kLut>& lut, const FxRange& range, float speed) { return lut[lutIndex(speedFrac(range, speed))]; }

// v given with +Y as up, turned by the shortest rotation that takes +Y onto `up` (curved worlds)
inline float3 upRotate(float3 up, float3 v) {
    const float c = up.y;
    if (c > 0.99999f) return v;
    if (c < -0.99999f) return {v.x, -v.y, -v.z};
    const float3 k = render::normalize(float3{up.z, 0, -up.x});   // axis = Y x up
    const float sn = std::sqrt(std::max(0.0f, 1 - c * c));
    return v * c + render::cross(k, v) * sn + k * (render::dot(k, v) * (1 - c));
}

// 3x3 rotation (columns), Euler degrees applied Z, then X, then Y (R = Ry * Rx * Rz, Unity's order).
struct Mat3 {
    float3 c0{1, 0, 0}, c1{0, 1, 0}, c2{0, 0, 1};
    float3 operator*(float3 v) const { return c0 * v.x + c1 * v.y + c2 * v.z; }
    bool identity = true;
    static Mat3 euler(float3 deg) {
        Mat3 m;
        if (deg.x == 0 && deg.y == 0 && deg.z == 0) return m;
        const float cx = std::cos(deg.x * kDeg), sx = std::sin(deg.x * kDeg), cy = std::cos(deg.y * kDeg), sy = std::sin(deg.y * kDeg),
                    cz = std::cos(deg.z * kDeg), sz = std::sin(deg.z * kDeg);
        auto rz = [&](float3 v) { return float3{v.x * cz - v.y * sz, v.x * sz + v.y * cz, v.z}; };
        auto rx = [&](float3 v) { return float3{v.x, v.y * cx - v.z * sx, v.y * sx + v.z * cx}; };
        auto ry = [&](float3 v) { return float3{v.x * cy + v.z * sy, v.y, -v.x * sy + v.z * cy}; };
        m.c0 = ry(rx(rz({1, 0, 0}))); m.c1 = ry(rx(rz({0, 1, 0}))); m.c2 = ry(rx(rz({0, 0, 1})));
        m.identity = false;
        return m;
    }
};
} // namespace detail

using namespace detail;

struct ParticleSystem::Impl {
    struct Batch { uint32_t texId; FxBlend blend; gfx::TextureHandle tex; std::string graphKey; std::string error; gfx::ShaderHandle shader; gfx::PipelineHandle graphPipe[2]; std::vector<FxTexture> graphTextures; FxBlendSpace blendSpace=FxBlendSpace::Linear; gfx::ShaderHandle displayShader; gfx::PipelineHandle displayPipe[2]; };
    struct MeshRT {
        std::vector<float3> pos, nrm;
        std::vector<float2> uv;
        std::vector<uint32_t> idx;
        std::vector<float> area;        // triangle areas, each with all before it (shape: emit from triangles)
        float radius = 0.5f;            // bounding radius (culling, extent)
        bool valid = false;
    };
    struct EmitterRT {
        FxTexture tex;
        uint16_t batch = 0;
        ColorLut color;
        ScalarLut size;
        int frames = 1;
        float du = 1, dv = 1;          // one flipbook cell in UV
        float insetU = 0, insetV = 0;  // signed half texel within subdivided axes
        // Four typed shader-graph vertex channels; defaults preserve
        // legacy (age, lifetime, deterministic random, zero).
        // Values: 0..3 builtins, 4..11 customAttributes, 12..19 instance params.
        std::array<uint8_t,4> graphInputSources{0,1,2,3};
        ColorLut colorSpeed, trailColor, trailLife, colorMinLut;
        ScalarLut sizeSpeed, trailWidth, sizeMinLut, sizeYLut, sizeZLut, lightRadius, lightIntensity;
        FxTexture trailTex;
        uint16_t trailBatch = 0;
        std::array<int, kMaxSubEmitters> subIds;   // -2: not looked up yet, -1: missing
        int shapeMesh = -1;
        std::vector<int> meshIds;                  // mesh particles (indices into Impl::meshes)
        std::vector<FxTexture> spriteTex;          // "sprites" flipbook
        std::vector<uint16_t> spriteBatch;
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
    using Trail = fledge::ParticleTrail;
    enum RecKind : uint8_t { Quad, TrailSeg, RibbonSeg, OrphanSeg, MeshPart };
    struct Rec {
        uint32_t idx; float w, size; uint16_t batch; int16_t seg = -1;
        uint8_t kind = Quad; uint8_t group = 1; int8_t order = 0; float key = 0;
        uint32_t idx2 = 0; float f0 = 0, f1 = 0;    // ribbon: second particle, positions along the ribbon
    };

    gfx::Device* dev = nullptr;
    gfx::ShaderHandle shader, mulShader;
    gfx::PipelineHandle pipe[6], meshPipe[6];
    gfx::BufferHandle vb, ib;
    gfx::TextureHandle atlas;
    TextureLoader loader;
    MeshLoader meshLoader;
    std::unordered_map<std::string, FxTexture> textures;
    std::vector<MeshRT> meshes;
    std::unordered_map<std::string, int> meshByName;
    std::vector<Batch> batches;
    std::vector<EffectRT> effects;
    std::unordered_map<std::string, int> byName;
    fledge::Particles particles;
    std::vector<uint64_t> serials;     // of the plays: never used twice (telemetry)
    std::vector<Rec> recs;
    std::vector<Vertex> verts, meshVerts;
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
    const EmitterDef& defOf(const Particle& p) const { return effects[size_t(wordsOf(p).effect)].def.emitters[size_t(wordsOf(p).emitter)]; }
    const EmitterRT& rtOf(const Particle& p) const { return effects[size_t(wordsOf(p).effect)].em[size_t(wordsOf(p).emitter)]; }
    float lifeT(const Particle& p) const { return std::min(p.age * p.invLife, 1.0f); }
    float4 colorNow(const Particle& p) const;
    float sizeNow(const Particle& p, float t) const;   // world size (life curves, by speed, noise; no screen caps)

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

    // ---- particles (ParticleSystem.cpp)
    static int trailIndices(const Trail& tr, int step, int* out) {
        int n = 0;
        for (int j = 0; j < tr.points(); j += step) out[n++] = j;
        if (n > 0 && out[n - 1] != tr.points() - 1) out[n++] = tr.points() - 1;
        return std::min(n, kTrailPts);
    }
};

} // namespace nemi::fx
