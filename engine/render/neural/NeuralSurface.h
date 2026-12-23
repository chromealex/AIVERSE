// Neural compression of surface maps. The colour, normal, roughness, metalness and occlusion of one surface repeat the same
// structure, so they are stored together: two small RGBA8 textures of learned features and a tiny network (616 numbers) that
// turns them back into all eight values inside the material shader. Mips, filtering and streaming are those of ordinary textures.
//
// Compressing is offline work of the editor (tens of seconds on a CPU). At runtime it is a material graph (neuralProgram) and
// works on every backend. docs/neural-materials.md.
// GPU-TWIN: exempt — training is an offline tool; the decoder's GPU twin is the material shader itself.
#pragma once
#include "engine/core/simd/Simd.h"
#include "engine/data/Json.h"
#include "engine/render/Math3D.h"
#include "engine/render/graph/ShaderGraph.h"
#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
namespace aiverse { class WorkerPool; }
namespace aiverse::render { struct Material; }

namespace aiverse::render::neural {
constexpr int kInputs = 12, kHidden = 16, kOutputs = 8;
constexpr size_t kWeights = (kInputs + 1) * kHidden + (kHidden + 1) * kHidden + (kHidden + 1) * kOutputs;

// RGBA8 pixels, level 0; a map may be missing. `orm` is packed as in glTF: occlusion, roughness, metalness.
struct SurfaceMaps {
    int width = 0, height = 0;
    std::vector<uint8_t> color, normal, orm;
};
enum class Tier : uint8_t { Detail, Small };          // features at 1/2 and 1/4 of the side, or at 1/4 and 1/8
struct NeuralSurface {
    int width = 0, height = 0;                        // of the source
    Tier tier = Tier::Detail;
    bool color = false, normal = false, orm = false;  // which maps there were
    uint64_t source = 0;                              // hash of the maps it was made from
    std::array<float, 3> average{1, 1, 1};            // linear colour, for light bounces and distant stand-ins
    std::array<std::vector<uint8_t>, 2> features;     // RGBA8
    std::array<int16_t, kWeights> weights{};          // 1/2048
    int featureWidth(int i) const { return width >> (int(tier) + 1 + i); }
    int featureHeight(int i) const { return height >> (int(tier) + 1 + i); }
    size_t bytes() const;                             // on the GPU, with mips
};
struct CompressOptions {
    Tier tier = Tier::Detail;
    int steps = 6000;                                 // 2048 texels each
    uint32_t seed = 1;
    simd::SimdBackend backend = simd::SimdBackend::Auto;
    WorkerPool* pool = nullptr;                       // the result does not depend on it
    std::function<bool(float done, float error)> progress;   // false stops with an exception
};
uint64_t sourceHash(const SurfaceMaps&);
NeuralSurface compress(const SurfaceMaps&, const CompressOptions& = {});
// What the shader sees at the texel centres of a mip level of the source.
SurfaceMaps decode(const NeuralSurface&, int level = 0, simd::SimdBackend = simd::SimdBackend::Auto);
SurfaceMaps mip(const SurfaceMaps&, int level);       // of the source, filtered as the GPU does it

struct Quality {                                      // against the source; dB, higher is closer; 99 = equal
    double color = 99, normal = 99, roughness = 99, metalness = 99, occlusion = 99;
    double normalDegrees = 0;                         // mean angle between the normals
    size_t bytes = 0;
};
struct Comparison { Quality neural, distant, blocks; size_t sourceBytes = 0; };   // distant: neural at mip 2; blocks: BC1 + BC5 + BC1
Quality measure(const SurfaceMaps& source, const SurfaceMaps& other);
Comparison compare(const SurfaceMaps& source, const NeuralSurface&);
Json comparisonJson(const Comparison&);

// The "neural" block of a material: {"size", "tier", "maps", "features": [two image paths], "weights", "source", "average"}.
Json toJson(const NeuralSurface&, const std::string& featuresA, const std::string& featuresB);
NeuralSurface fromJson(const Json& block);            // without pixels; throws with a readable reason
std::shared_ptr<const graph::Program> neuralProgram(const NeuralSurface&, const std::string& featuresA, const std::string& featuresB);
// Puts the surface on a material in place of its maps: `images` are the feature textures in Model::images. The colour of the
// material becomes tint * average: the shader takes the average out again, and light bounces see it.
void setNeural(Material&, const NeuralSurface&, const std::array<std::string, 2>& names, const std::array<int, 2>& images, float4 tint = {1, 1, 1, 1});
} // namespace aiverse::render::neural
