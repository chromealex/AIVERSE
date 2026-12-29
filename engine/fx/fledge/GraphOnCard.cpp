// The C++ side of engine/fledge/graph_on_card.fdg: whether the graphics card can have an effect, a graph for how its particles look and their curves.
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraGpuMaterial.h"
#include "engine/fx/SpectraGpuProgram.h"
#include "engine/fx/SpectraGraphRuntime.h"
#include "engine/fx/fledge/EffectFile.h"
#include <bit>
#include <exception>

namespace nemi::spectra {
using namespace fledge::detail;

namespace {
// The bits of graph_on_card.fdg.
enum : int32_t {
    kHasLook = 1, kHasInputs = 2, kHasProgram = 4, kHasLattice = 8, kLatticeSound = 16, kLooksAllowed = 32, kProgramsAllowed = 64, kClouds = 128,
    kCloudSound = 256, kReports = 512, kOnCardOnly = 1024, kColoured = 2048, kDepth = 4096
};
enum : int32_t { kOwnSize = 1, kOwnColour = 2, kOwnDrag = 4 };

template<class Key> Items floats(const std::vector<Key>& keys) {
    return {const_cast<Key*>(keys.data()), keys.size() * (sizeof(Key) / sizeof(float)), sizeof(float)};
}
static_assert(sizeof(fx::FxSizeKey) == 8 && sizeof(fx::FxColorKey) == 20);

int32_t bit(bool has, int32_t value) { return has ? value : 0; }
} // namespace

bool appendLegacyCurvePayload(std::vector<uint32_t>& words, const std::vector<fx::FxSizeKey>& size, const std::vector<fx::FxColorKey>& color,
                              const std::vector<fx::FxSizeKey>& drag) {
    if (words.size() != 4) return false;
    const SmallMemory memory;
    const auto tail = nemi_fdg_graph_curves(floats(size), floats(color), floats(drag));
    for (int64_t i = 0; i < tail.len; ++i) words.push_back(std::bit_cast<uint32_t>(tail.ptr[i]));
    return tail.len != 0;
}

namespace gpu_material {
bool compile(const Json& graph, const Json& inputs, Material& output, std::string& reason, bool allowBirthRandom) {
    output = {};
    const std::string both = "[" + graph.dump(-1) + "," + inputs.dump(-1) + "]";
    std::array<int32_t, 4> sources{};
    {
        const SmallMemory memory;
        reason = text(nemi_fdg_graph_look_fault({reinterpret_cast<uint8_t*>(const_cast<char*>(both.data())), int64_t(both.size())}, allowBirthRandom, items(std::span(sources))));
    }
    if (!reason.empty()) return false;
    try {
        // This cross-backend contract bounds both generated source sizes.
        auto compiled = render::graph::compile(graph, "particle", render::graph::SourceTarget::Both);
        if (!compiled.textures.empty() || !compiled.vertexMsl.empty() || !compiled.vertexGlsl.empty() || compiled.samples > 1 ||
            compiled.msl.size() > 16384 || compiled.glsl.size() > 16384 || compiled.outputs.count("color") != 1) {
            reason = "GPU material requires one builtin sprite sample, no extra textures or vertex graph";
            return false;
        }
        output.compiled = std::move(compiled);
        std::copy(sources.begin(), sources.end(), output.sources.begin());
        return true;
    } catch (const std::exception& ex) {
        reason = std::string("GPU material graph compile: ") + ex.what();
        return false;
    }
}
} // namespace gpu_material

bool validComputeEmitter(const ComputeEmitterDesc& d, std::string* why) {
    const auto& c = d.staticSphereCenter;
    std::array<float, 12> numbers{d.lifetime, d.speed, d.size, d.gravityY, d.drag, d.staticSphereRadius, c.x, c.y, c.z, d.collisionBounce,
                                  d.collisionDampen, d.collisionRadiusScale};
    const int32_t has = bit(!d.shaderGraph.isNull(), kHasLook) | bit(!d.graphInputs.isNull(), kHasInputs) | bit(!d.particleProgram.isNull(), kHasProgram) |
                        bit(d.staticSdf.dimension, kHasLattice) | bit(d.staticSdf.valid(), kLatticeSound) | bit(d.gpuMaterial, kLooksAllowed) |
                        bit(d.volumeMaterial.enabled, kClouds) | bit(d.volumeMaterial.valid(), kCloudSound) | bit(d.reportCollisionEvents, kReports) |
                        bit(d.backend == ComputePreference::RequireGpu, kOnCardOnly) | bit(d.legacyColorEnabled, kColoured) | bit(d.depthCollision, kDepth);
    const SmallMemory memory;
    const std::string fault = text(nemi_fdg_graph_settings_fault(d.capacity, d.burst, has, items(std::span(numbers)), floats(d.legacySizeOverLife), floats(d.legacyColor),
                                                                 floats(d.legacyDragCurve)));
    if (why) *why = fault;
    return fault.empty();
}

GraphGpuEligibility inspectGraphGpuEligibility(const fx::EffectDef& effect, const GraphRuntimeOptions& options) {
    GraphGpuEligibility result;
    auto& gpu = result.gpu;
    gpu.capacity = options.capacity;
    gpu.quality = options.quality;
    gpu.backend = options.preference;
    gpu.gpuIndirect = options.gpuIndirect;
    gpu.proceduralBillboards = options.proceduralBillboards;
    gpu.volumeMaterial = options.volumeMaterial;
    gpu.gpuOwnedAllocation = options.gpuOwnedAllocation;
    gpu.gpuProgram = options.gpuProgram;
    gpu.reportCollisionEvents = options.reportCollisionEvents;
    gpu.gpuMaterial = options.gpuMaterial;
    gpu.gpuBirthRandom = options.gpuBirthRandom;
    gpu.gpuBirthSeed = options.gpuBirthSeed;
    gpu.checkpointEveryFrames = options.checkpointEveryFrames;
    gpu.adaptiveCheckpoint = options.adaptiveCheckpoint;
    gpu.checkpointBudget = options.checkpointBudget;
    gpu.allocationBudget = options.allocationBudget;
    gpu.sharedSdfCache = options.sharedSdfCache;

    // What has a compiler of its own.
    std::string look, program;
    int32_t has = bit(options.gpuMaterial, kLooksAllowed) | bit(options.gpuProgram, kProgramsAllowed) | bit(options.volumeMaterial.enabled, kClouds) |
                  bit(options.reportCollisionEvents, kReports);
    if (effect.emitters.size() == 1 && effect.forceFields.empty()) {
        const auto& e = effect.emitters[0];
        has |= bit(!e.shaderGraph.isNull(), kHasLook) | bit(!e.graphInputs.isNull(), kHasInputs) | bit(!e.particleProgram.isNull(), kHasProgram) |
               bit(e.collision.staticSdf.dimension, kHasLattice) | bit(e.collision.staticSdf.valid(), kLatticeSound);
        if (options.gpuMaterial && !e.shaderGraph.isNull()) {
            gpu_material::Material compiled;
            if (!gpu_material::compile(e.shaderGraph, e.graphInputs, compiled, look, options.gpuBirthRandom) && look.empty()) look = "GPU shaderGraph unsupported";
        }
        if (options.gpuProgram && !e.particleProgram.isNull()) {
            gpu_program::Payload payload;
            if (!gpu_program::prepareForMetal(e.particleProgram, payload, program, options.gpuBirthRandom) && program.empty())
                program = "GPU VM cannot execute this program";
        }
    }
    std::array<int32_t, 1> customs{};
    {
        const auto bytes = fledge::effectBytes(effect, false);
        const SmallMemory memory;
        result.reason = text(nemi_fdg_graph_card_fault({const_cast<uint8_t*>(bytes.data()), int64_t(bytes.size())}, has, given(look), given(program), items(std::span(customs))));
    }
    if (!result.reason.empty()) return result;

    const auto& e = effect.emitters[0];
    const auto& hit = e.collision;
    gpu.burst = uint32_t(e.burst);
    gpu.lifetime = e.life.min;
    gpu.speed = e.speed.min;
    gpu.size = e.size.min;
    gpu.gravityY = e.gravity.y;
    gpu.drag = e.drag.min;
    if (customs[0] & kOwnSize) gpu.legacySizeOverLife = e.sizeOverLife;
    if (customs[0] & kOwnColour) {
        gpu.legacyColorEnabled = true;
        gpu.legacyColor = e.color;
    }
    if (customs[0] & kOwnDrag) gpu.legacyDragCurve = e.drag.curve;
    if (hit.enabled) {
        gpu.staticSdf = hit.staticSdf;
        gpu.staticSphereRadius = hit.staticSphereRadius;
        gpu.staticSphereCenter = hit.staticSphereCenter;
        gpu.collisionBounce = hit.bounce;
        gpu.collisionDampen = hit.dampen;
        gpu.collisionRadiusScale = hit.radius;
    }
    gpu.particleProgram = e.particleProgram;
    gpu.shaderGraph = e.shaderGraph;
    gpu.graphInputs = e.graphInputs;
    std::string why;
    if (validComputeEmitter(gpu, &why)) result.eligible = true;
    else result.reason = "GPU v1 configuration: " + why;
    return result;
}

} // namespace nemi::spectra
