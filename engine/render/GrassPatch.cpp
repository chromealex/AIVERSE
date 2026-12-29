// engine/render/TerraWeaveGrassRender.h in Fledge: grass_patch.fdg makes the blades, here they become a model.
#include "engine/render/TerraWeaveGrassRender.h"
#include "engine/world/fledge/Forest.h"
#include "engine/world/fledge/Meadow.h"
#include <bit>
#include <cstddef>
#include <exception>

namespace nemi::terraweave {
using namespace fledge::detail;
namespace {
int32_t whole(uint32_t v) { return int32_t(std::min(v, 0x7fffffffu)); }
GrassWish wish(const GrassRenderQuality& q) {
    GrassWish w{};
    w.source = whole(q.sourceSamples), w.most = whole(q.maxBladesPerPatch), w.patches = whole(q.maxGpuPatches), w.uploads = whole(q.maxUploadsPerFrame);
    w.segments = whole(q.bladeSegments), w.height = whole(q.bladeHeightCm), w.half_width = whole(q.bladeHalfWidthCm), w.per_tuft = whole(q.bladesPerTuft);
    w.tuft_radius = whole(q.tuftRadiusCm), w.stride = whole(q.sampleStride), w.vary = whole(q.heightVariationPermille);
    w.crossed = q.crossedBlades, w.natural = q.naturalBlades;
    return w;
}
void take(GrassRenderQuality& q, const GrassWish& w) {
    q.sourceSamples = uint32_t(w.source), q.maxBladesPerPatch = uint32_t(w.most), q.maxGpuPatches = uint32_t(w.patches), q.maxUploadsPerFrame = uint32_t(w.uploads);
    q.bladeSegments = uint32_t(w.segments), q.bladeHalfWidthCm = uint32_t(w.half_width), q.sampleStride = uint32_t(w.stride), q.crossedBlades = w.crossed;
}

// The functions of the host. What they throw must not go through the frames of Fledge: it waits here, and nobody is asked again.
struct Host {
    const GrassSoilHeight& ground;
    const GrassPlacementFilter& allows;
    const GrassPresentationOptions* look;
    std::exception_ptr wrong;

    template <class T, class Ask> T safe(T otherwise, const Ask& ask) {
        if (wrong) return otherwise;
        try {
            return ask();
        } catch (...) {
            wrong = std::current_exception();
            return otherwise;
        }
    }
    static int32_t soil(void* self, int64_t x, int64_t z) {
        auto& h = *static_cast<Host*>(self);
        return h.safe(int32_t(0), [&] { return h.ground(x, z); });
    }
    static bool mask(void* self, int64_t x, int64_t z) {
        auto& h = *static_cast<Host*>(self);
        return h.safe(false, [&] { return h.allows(x, z); });
    }
    static int32_t fire(void* self, int64_t x, int64_t z) {
        auto& h = *static_cast<Host*>(self);
        const auto f = h.safe(GrassFireSample{}, [&] { return h.look->fire(x, z); });
        return std::bit_cast<int32_t>(uint32_t(f.firePermille) << 16 | f.charPermille);
    }
    static int32_t snow(void* self, int64_t x, int64_t z) {
        auto& h = *static_cast<Host*>(self);
        return h.safe(int32_t(0), [&] { return h.look->snowDepth(x, z); });
    }
};

struct Made {
    std::vector<render::ModelVertex> vertices;
    std::vector<uint32_t> indices;
    uint32_t glowing = 0; // of the indices the last ones
};

Made blades(const GrassPatch& patch, const GrassSoilHeight& ground, const GrassRenderQuality& q, const GrassPlacementFilter& allows,
            const GrassPresentationOptions* look) {
    static_assert(sizeof(DraftVertex) == sizeof(render::ModelVertex) && offsetof(DraftVertex, colour) == offsetof(render::ModelVertex, color));
    static_assert(sizeof(PlantCare) == sizeof(PlantEnvironment));
    const bool mixed = q.meadow.enabled();
    Host host{ground, allows, look, {}};
    const auto numbers = meadowNumbers(q.meadow);
    const size_t most = size_t(std::min(q.maxBladesPerPatch, patch.maximumBlades)) * (mixed ? 2 * q.bladeSegments + 3 : 2 * (2 * q.bladeSegments - 1)) * 3;
    const auto corners = std::make_unique_for_overwrite<uint32_t[]>(most);
    int32_t counts[2] = {};
    const ThreadMemory memory;
    fl_arr_DraftVertex made{};
    const int bad = nemi_fdg_grass_patch(
        {.x0 = patch.bounds.minX, .z0 = patch.bounds.minZ, .x1 = patch.bounds.maxX, .z1 = patch.bounds.maxZ, .blades = patch.maximumBlades, .covered = patch.coveragePermille},
        std::bit_cast<PlantCare>(patch.environment), patch.key, patch.seed, wish(q),
        (allows ? 1 : 0) | (look && look->fire ? 2 : 0) | (look && look->snowDepth ? 4 : 0) | (look && look->windSway ? 8 : 0), meadowRules(q.meadow),
        items(std::span(numbers)), {Host::soil, &host}, {Host::mask, &host}, {Host::fire, &host}, {Host::snow, &host}, view(std::span<const uint32_t>(corners.get(), most)),
        {counts, 2}, &made);
    if (host.wrong) std::rethrow_exception(host.wrong);
    if (bad == 1) throw std::out_of_range(nemi_fdg_error());
    if (bad) throw std::runtime_error(nemi_fdg_error());
    return {copiedAs<render::ModelVertex>(made), {corners.get(), corners.get() + counts[0] + counts[1]}, uint32_t(counts[1])};
}

render::Material leaves(bool mixed, bool sway) {
    render::Material grass;
    grass.name = mixed ? "TerraWeave Meadow Grass" : "TerraWeave Grass Patch";
    grass.baseColor = mixed ? render::float4{1, 1, 1, 1} : render::float4{.38f, .64f, .25f, 1}; // the pigment of a meadow is in its vertices
    grass.roughness = mixed ? .92f : .95f;
    grass.doubleSided = true;
    grass.vertexColors = true;
    grass.castShadow = mixed; // shadows of the plain blades are not worth their price
    if (mixed) {
        grass.subsurface = render::subsurfacePreset("grass"); // engine/assets/materials/subsurface-presets.json
        grass.shadowDiffusion = .08f;
    }
    if (sway) grass.shaderGraph = canopyWindGraph();
    return grass;
}
} // namespace

void validateGrassRenderQuality(const GrassRenderQuality& q) {
    {
        const SmallMemory memory;
        if (!nemi_fdg_grass_wish_good(wish(q))) throw std::invalid_argument("TerraWeave grass RHI quality");
    }
    validateGrassMeadow(q.meadow);
}

uint32_t meadowBladeTriangleBound(uint32_t segments) {
    const SmallMemory memory;
    return uint32_t(nemi_fdg_grass_bound(int32_t(segments)));
}

GrassRenderQuality meadowGrassQuality(GrassTier tier, GrassMeadow meadow) {
    GrassRenderQuality q;
    q.meadow = std::move(meadow);
    {
        const SmallMemory memory;
        take(q, nemi_fdg_grass_budget(int32_t(tier), wish(q)));
    }
    validateGrassRenderQuality(q);
    return q;
}

uint64_t grassTriangleBudget(const GrassRenderQuality& q) {
    const SmallMemory memory;
    return uint64_t(nemi_fdg_grass_triangles(wish(q), q.meadow.enabled()));
}

std::unique_ptr<render::Model> makeGrassPatchModel(const GrassPatch& patch, const GrassSoilHeight& ground, GrassRenderQuality quality,
                                                   const GrassPlacementFilter& allows, const GrassPresentationOptions* presentation) {
    validateGrassRenderQuality(quality);
    if (!ground) throw std::invalid_argument("TerraWeave grass ground sampler");
    if (prepareGrassPatch(patch).bladeCount == 0) return {};
    auto made = blades(patch, ground, quality, allows, presentation);
    if (made.indices.empty()) return {}; // completely bare patch: no GPU object
    auto model = std::make_unique<render::Model>();
    model->path = "terraweave/grass/patch-" + std::to_string(patch.key);
    model->batching.autoLod = false;
    model->batching.allowGeometryPool = false;
    model->materials.push_back(leaves(quality.meadow.enabled(), presentation && presentation->windSway));
    if (presentation && presentation->fire) {
        render::Material burning = model->materials.front();
        burning.name = "TerraWeave Grass Burning";
        burning.baseColor = {1.0f, 1.0f, 1.0f, 1.0f};
        burning.emissive = {1.0f, 0.42f, 0.08f};
        burning.emissiveStrength = 3.0f;
        model->materials.push_back(burning);
    }
    model->vertices = std::move(made.vertices);
    model->indices = std::move(made.indices);
    render::MeshDef mesh;
    mesh.name = "Grass Batch";
    render::Primitive primitive;
    primitive.material = 0;
    primitive.vertexCount = uint32_t(model->vertices.size());
    primitive.indexCount = uint32_t(model->indices.size()) - made.glowing;
    if (primitive.indexCount) mesh.primitives.push_back(primitive);
    if (made.glowing) {
        primitive.material = 1;
        primitive.firstIndex = primitive.indexCount;
        primitive.indexCount = made.glowing;
        mesh.primitives.push_back(primitive);
    }
    model->meshes.push_back(std::move(mesh));
    render::Node node;
    node.name = "Grass Patch";
    node.mesh = 0;
    model->nodes.push_back(std::move(node));
    model->finalize();
    return model;
}

std::unique_ptr<render::Model> makeGrassPatchLodModel(const GrassPatch& patch, const GrassSoilHeight& ground, GrassRenderQuality quality,
                                                      const GrassPlacementFilter& allows, const GrassPresentationOptions* presentation) {
    auto model = makeGrassPatchModel(patch, ground, quality, allows, presentation);
    if (!model) return {};
    const bool mixed = quality.meadow.enabled();
    const auto maximum = std::min(quality.maxBladesPerPatch, patch.maximumBlades);
    for (const int part : {3, 8}) {
        auto tier = quality;
        float pixels;
        {
            const SmallMemory memory;
            take(tier, nemi_fdg_grass_coarser(wish(quality), mixed, int32_t(maximum), part));
            pixels = nemi_fdg_grass_far_pixels(mixed, part);
        }
        auto lod = makeGrassPatchModel(patch, ground, tier, allows, presentation);
        if (!lod) continue;
        const auto vo = uint32_t(model->vertices.size()), io = uint32_t(model->indices.size());
        model->vertices.insert(model->vertices.end(), lod->vertices.begin(), lod->vertices.end());
        for (auto index : lod->indices) model->indices.push_back(index + vo);
        auto mesh = lod->meshes[0];
        for (auto& primitive : mesh.primitives) primitive.firstVertex += vo, primitive.firstIndex += io;
        model->meshes[0].lods.push_back({int(model->meshes.size()), pixels});
        model->meshes.push_back(std::move(mesh));
    }
    model->batching.independentShadowLod = true;
    model->finalize();
    return model;
}
} // namespace nemi::terraweave
