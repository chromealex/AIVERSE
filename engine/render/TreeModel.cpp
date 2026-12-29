// Models of trees: tree_model.fdg behind TerraWeaveModelAdapter.h, TerraWeaveGrownTreeModel.h and TerraWeaveArborLifeModel.h.
#include "engine/render/TerraWeaveArborLifeModel.h"
#include "engine/render/TerraWeaveGrownTreeModel.h"
#include "engine/world/fledge/TreeLook.h"
#include <cstddef>

namespace nemi::terraweave {
using namespace fledge::detail;
namespace {
static_assert(sizeof(DraftVertex) == sizeof(render::ModelVertex) && offsetof(DraftVertex, colour) == offsetof(render::ModelVertex, color));
static_assert(sizeof(Skin) == sizeof(ArborVertex) && offsetof(Skin, colour) == offsetof(ArborVertex, color));
static_assert(sizeof(LifePoint) == sizeof(ArborLifeKeyVertex) && offsetof(LifePoint, normal) == offsetof(ArborLifeKeyVertex, n) &&
              offsetof(LifePoint, along) == offsetof(ArborLifeKeyVertex, t) && offsetof(LifePoint, u) == offsetof(ArborLifeKeyVertex, u) &&
              offsetof(LifePoint, colour) == offsetof(ArborLifeKeyVertex, color));

enum class Way { Ordered, Merged, Used };
// Adds a mesh of `from`: a part of wood and a part of leaves. `scale` is only for Ordered; `tall` is the height that gives the leaves their way
// in the wind, or -1.
void add(render::Model& model, const ArborMesh& from, std::string name, Way way, float scale, int32_t tall, std::vector<int32_t>* owners, bool known = true) {
    const ThreadMemory memory;
    std::vector<uint32_t> corners(from.indices.size() * 2);
    std::vector<int32_t> owner(from.vertices.size());
    int32_t wood[4] = {};
    const auto points = items(std::span(from.vertices));
    const auto index = view(from.indices), out = view(std::span<const uint32_t>(corners));
    const fl_arr_int own = items(std::span(owner)), counts{wood, 4};
    const auto made = way == Way::Ordered  ? nemi_fdg_tree_ordered(points, index, scale, tall, out, own, counts)
                      : way == Way::Merged ? nemi_fdg_tree_merged(points, index, tall, out, own, counts)
                                           : nemi_fdg_tree_used(points, index, out, own, counts);
    if (!wood[2]) throw std::logic_error("TerraWeave Arbor mesh: order of materials or an index");
    const auto base = uint32_t(model.vertices.size()), first = uint32_t(model.indices.size());
    const auto* vertices = reinterpret_cast<const render::ModelVertex*>(made.ptr);
    model.vertices.insert(model.vertices.end(), vertices, vertices + made.len);
    if (owners) owners->insert(owners->end(), owner.begin(), owner.begin() + made.len);
    if (owners && !known) std::fill(owners->end() - made.len, owners->end(), -1);
    for (int32_t i = 0; i < wood[3]; ++i) model.indices.push_back(base + corners[size_t(i)]);
    render::MeshDef mesh;
    mesh.name = std::move(name);
    const uint32_t woodPoints = uint32_t(wood[0]), woodCorners = uint32_t(wood[1]);
    for (int material = 0; material < 2; ++material) {
        render::Primitive p;
        p.material = material;
        p.firstVertex = material ? base + woodPoints : base, p.vertexCount = material ? uint32_t(made.len) - woodPoints : woodPoints;
        p.firstIndex = material ? first + woodCorners : first, p.indexCount = material ? uint32_t(wood[3]) - woodCorners : woodCorners;
        if (p.indexCount) mesh.primitives.push_back(p);
    }
    model.meshes.push_back(std::move(mesh));
}

void close(render::Model& model, std::string name) {
    if (!name.empty()) {
        render::Node node;
        node.name = std::move(name);
        node.mesh = 0;
        model.nodes.push_back(std::move(node));
    }
    render::generateTangents(model.vertices, model.indices, 0, uint32_t(model.indices.size()));
    model.finalize();
}

std::unique_ptr<render::Model> empty(std::string path) {
    auto model = std::make_unique<render::Model>();
    model->path = std::move(path);
    model->batching.independentShadowLod = true; // the levels are made here, the camera and the shadows choose them on their own
    model->batching.autoLod = false;
    return model;
}
std::string id(uint32_t species, uint64_t seed) { return std::to_string(species) + "/" + std::to_string(seed); }

// Until a project gives a picture of leaves with alpha, the crossed cards are plain green.
void addMaterials(render::Model& model, bool organic, const std::string& name, bool ownColours) {
    render::Material bark;
    bark.name = name + " Bark";
    bark.baseColor = {0.31f, 0.18f, 0.11f, 1.0f};
    bark.roughness = 0.9f;
    render::Material foliage;
    foliage.name = name + " Foliage";
    foliage.baseColor = {0.21f, 0.43f, 0.16f, 1.0f};
    foliage.roughness = 0.85f;
    foliage.doubleSided = true;
    if (organic) foliage.subsurface = render::subsurfacePreset("foliage");
    foliage.alpha = render::AlphaMode::Opaque;
    if (!ownColours) foliage.vertexColors = false; // the alpha of the points is how they move in the wind, not a colour
    model.materials.push_back(bark);
    model.materials.push_back(foliage);
}
void addLevels(render::Model& model, const ArborMeshSettings& mesh) {
    const SmallMemory memory;
    model.meshes[0].lods = {{1, nemi_fdg_tree_far_pixels(treeLook(mesh), 1)}, {2, nemi_fdg_tree_far_pixels(treeLook(mesh), 2)}};
}
ArborMeshSettings tierSettings(const ArborMeshSettings& mesh, TreeLOD tier) {
    const SmallMemory memory;
    return cutTo(mesh, nemi_fdg_tree_cut(treeLook(mesh), int32_t(tier)));
}
template <class Settings> void check(const Settings& s, const char* what) {
    if (!std::isfinite(s.reducedPixels) || !std::isfinite(s.minimalPixels) || s.reducedPixels <= s.minimalPixels || s.minimalPixels <= 0 ||
        s.mesh.radialSegments < 3 || s.mesh.radialSegments > 16 || s.mesh.leafPlanes < 1 || s.mesh.leafPlanes > 2)
        throw std::invalid_argument(what);
}
constexpr TreeLOD kTiers[] = {TreeLOD::High, TreeLOD::Medium, TreeLOD::Low};
constexpr BranchDetail kDetails[] = {BranchDetail::Full, BranchDetail::Reduced, BranchDetail::Minimal};
} // namespace

std::unique_ptr<render::Model> makeArborModel(const TreeProfile& profile, uint64_t seed, ArborMeshSettings mesh, std::vector<int32_t>* vertexOwners) {
    if (vertexOwners) vertexOwners->clear();
    auto model = empty("terraweave/arbor/" + id(profile.speciesId, seed));
    addMaterials(*model, mesh.organicBranches, "TerraWeave", true);
    const bool natural = mesh.naturalConifer || mesh.naturalBroadleaf;
    for (const TreeLOD tier : kTiers)
        add(*model, buildArborMesh(generateTree(profile, seed, natural ? TreeLOD::High : tier), tierSettings(mesh, tier)),
            "Arbor LOD" + std::to_string(int(tier)), Way::Ordered, .01f, -1, vertexOwners, natural || tier == TreeLOD::High);
    addLevels(*model, mesh);
    close(*model, "TerraWeave Arbor");
    return model;
}

std::unique_ptr<render::Model> makeArborBranchLodModel(const TreeProfile& profile, uint64_t seed, BranchLodSettings settings, std::vector<int32_t>* vertexOwners) {
    if (vertexOwners) vertexOwners->clear();
    check(settings, "TerraWeave BranchLOD settings");
    const TreeSkeleton tree = generateTree(profile, seed, TreeLOD::High);
    auto model = empty("terraweave/arbor-branches/" + id(profile.speciesId, seed));
    addMaterials(*model, settings.mesh.organicBranches, "TerraWeave Branch", false);
    for (size_t branch = 0; branch < tree.branches.size(); ++branch) {
        const int primary = int(model->meshes.size());
        for (const BranchDetail detail : kDetails) {
            const size_t before = vertexOwners ? vertexOwners->size() : 0;
            add(*model, buildArborBranchMesh(tree, branch, detail, settings.mesh),
                "Arbor branch " + std::to_string(branch) + " LOD" + std::to_string(int(detail)), Way::Ordered, .01f, std::max(1, tree.heightCm), vertexOwners);
            if (vertexOwners) std::fill(vertexOwners->begin() + std::ptrdiff_t(before), vertexOwners->end(), int32_t(branch));
        }
        model->meshes[size_t(primary)].lods = {{primary + 1, settings.reducedPixels}, {primary + 2, settings.minimalPixels}};
        render::Node node;
        node.name = branch == 0 ? "Arbor trunk" : "Arbor branch " + std::to_string(branch);
        node.mesh = primary;
        node.parent = tree.branches[branch].parent;
        model->nodes.push_back(std::move(node));
    }
    close(*model, {});
    return model;
}

std::unique_ptr<render::Model> makeArborTreeLodModel(const TreeProfile& profile, uint64_t seed, TreeLodSettings settings, std::vector<int32_t>* vertexOwners) {
    if (vertexOwners) vertexOwners->clear();
    check(settings, "TerraWeave tree LOD settings");
    const TreeSkeleton tree = generateTree(profile, seed, TreeLOD::High);
    auto model = empty("terraweave/arbor-tree/" + id(profile.speciesId, seed));
    addMaterials(*model, settings.mesh.organicBranches, "TerraWeave Branch", false);
    for (const BranchDetail detail : kDetails) {
        ArborMesh all;
        for (size_t branch = 0; branch < tree.branches.size(); ++branch) {
            const ArborMesh one = buildArborBranchMesh(tree, branch, detail, settings.mesh);
            const auto base = uint32_t(all.vertices.size());
            all.vertices.insert(all.vertices.end(), one.vertices.begin(), one.vertices.end());
            for (size_t i = base; i < all.vertices.size(); ++i) all.vertices[i].owner = int32_t(branch);
            for (const uint32_t i : one.indices) all.indices.push_back(base + i);
        }
        add(*model, all, "Arbor tree LOD" + std::to_string(int(detail)), Way::Merged, .01f, std::max(1, tree.heightCm), vertexOwners);
    }
    model->meshes[0].lods = {{1, settings.reducedPixels}, {2, settings.minimalPixels}};
    close(*model, "Arbor tree");
    return model;
}

// --- Grown trees ---------------------------------------------------------------------------------------------------------------------------

namespace {
constexpr int kSprigs = 4, kLight = 3; // tree_model.fdg: SPRIGS, LIGHTS

fl_arr_u8 bytes(const std::vector<uint8_t>& list) { return items(std::span(list)); }
render::Image halved(const render::Image& in, std::string name) {
    render::Image out;
    out.name = std::move(name), out.repeat = false, out.width = in.width / 2, out.height = in.height / 2;
    out.rgba.resize(size_t(out.width) * size_t(out.height) * 4);
    const SmallMemory memory;
    nemi_fdg_tree_halved(bytes(in.rgba), in.width, in.height, bytes(out.rgba));
    return out;
}
struct LeafPictures {
    std::vector<render::Image> images;
    float sprigCm = 0;
};
// Painted once per kind of leaf and size, every prototype copies them.
std::shared_ptr<const LeafPictures> leafPictures(const ArborSpecies& species, int cell) {
    static std::mutex lock;
    static std::map<std::tuple<std::string, uint32_t, uint32_t, int>, std::shared_ptr<const LeafPictures>> made;
    const std::lock_guard guard(lock);
    auto& slot = made[{std::string(species.leaf), species.boughSides, species.boughPermille, cell}];
    if (slot) return slot;
    auto out = std::make_shared<LeafPictures>();
    // The shoots stand in the top row; the other rows repeat them with less light.
    const int n = cell * kSprigs;
    SprigAtlas atlas(n);
    std::vector<LeafSprig> sprigs;
    for (uint32_t k = 0; k < uint32_t(kSprigs); ++k) sprigs.push_back(cardSprig(species, 98 + k));
    for (const auto& s : sprigs) out->sprigCm = std::max(out->sprigCm, s.sizeCm);
    const auto paint = [&](int k) { paintSprig(atlas, sprigs[size_t(k)], {k * cell, 0, cell, cell}, out->sprigCm, 2); };
#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)
    for (int k = 0; k < kSprigs; ++k) paint(k); // a page without threads
#else
    std::vector<std::thread> work; // not std::jthread: Android NDK libc++ has none
    for (int k = 0; k < kSprigs; ++k) work.emplace_back(paint, k);
    for (auto& worker : work) worker.join();
#endif
    bleedSprigAtlas(atlas);
    const auto rows = [&] {
        render::Image i;
        i.repeat = false, i.width = n, i.height = cell * kLight;
        i.rgba.resize(size_t(cell) * size_t(n) * 4 * size_t(kLight));
        return i;
    };
    render::Image colour = rows(), relief = rows(), surface = rows();
    const ThreadMemory memory;
    colour.name = "TerraWeave sprigs";
    colour.preserveAlphaCoverage = true;
    nemi_fdg_tree_sunlit(bytes(atlas.colour), cell, n, bytes(colour.rgba));
    nemi_fdg_tree_shaded(bytes(atlas.surface), cell, n, bytes(surface.rgba));
    const size_t row = relief.rgba.size() / size_t(kLight);
    for (size_t r = 0; r < size_t(kLight); ++r) std::copy_n(atlas.normal.begin(), row, relief.rgba.begin() + std::ptrdiff_t(row * r));
    out->images = {std::move(colour), halved(relief, "TerraWeave sprigs relief"), halved(surface, "TerraWeave sprigs surface")};
    return slot = std::move(out);
}
// A tile of 60 cm: colour, relief, and occlusion with roughness.
std::shared_ptr<const std::vector<render::Image>> barkPictures(std::string_view bark) {
    static std::mutex lock;
    static std::array<std::shared_ptr<const std::vector<render::Image>>, 3> made;
    const std::lock_guard guard(lock);
    const size_t kind = bark == "palm_bark" ? 2 : bark == "birch_bark" ? 1 : 0;
    auto& slot = made[kind];
    if (slot) return slot;
    const int n = 512;
    SprigAtlas tile(n);
    if (kind == 2) paintPalmBark(tile, 60, 8, 11);
    else paintBarkMicro(tile, kind ? .1f : .8f, 11);
    static constexpr std::array<std::array<float, 3>, 3> wood{{{.135f, .106f, .078f}, {.30f, .27f, .21f}, kPalmWood}};
    auto out = std::make_shared<std::vector<render::Image>>(3);
    const std::array<const char*, 3> names{"TerraWeave bark", "TerraWeave bark relief", "TerraWeave bark surface"};
    for (size_t k = 0; k < 3; ++k) (*out)[k].name = names[k], (*out)[k].width = (*out)[k].height = n;
    colourBark(tile, wood[kind], (*out)[0].rgba, (*out)[2].rgba);
    (*out)[1].rgba = tile.normal;
    return slot = std::move(out);
}
// Adds the pictures of the bark and returns its material.
render::Material barkMaterial(render::Model& model, const ArborSpecies& species, bool small) {
    const auto tile = barkPictures(species.bark);
    const int first = int(model.images.size());
    for (const auto& i : *tile) {
        model.images.push_back(small ? halved(i, i.name) : i);
        model.images.back().repeat = i.repeat;
    }
    render::Material m;
    m.name = "TerraWeave Branch Bark";
    m.roughness = 1;
    m.vertexColors = false;
    m.baseColor = {species.barkTint[0], species.barkTint[1], species.barkTint[2], 1};
    m.baseTex = first;
    m.normalTex = first + 1;
    m.mrTex = m.occlusionTex = first + 2;
    m.uvScale = {2, 2}; // the wood repeats every 120 cm
    return m;
}
void finishGrown(render::Model& model, const GrownTreeModelSettings& settings) {
    if (model.meshes.size() == 3) model.meshes[0].lods = {{1, settings.reducedPixels}, {2, settings.minimalPixels}};
    else model.meshes[0].lods = {{1, settings.minimalPixels}};
    render::Node node;
    node.name = "Grown tree";
    node.mesh = 0;
    model.nodes.push_back(std::move(node));
    render::generateTangents(model.vertices, model.indices, 0, uint32_t(model.indices.size()));
    for (auto& v : model.vertices) v.tangent.w = -v.tangent.w; // it follows the rows of a picture down, the relief of leaves and bark is +y up
    model.finalize();
}
std::string grownName(TreeLOD level) { return "Grown tree LOD" + std::to_string(int(level)); }
} // namespace

std::unique_ptr<render::Model> makeGrownTreeModel(const TreeProfile& profile, uint64_t seed, const GrownTreeModelSettings& settings, std::vector<int32_t>* vertexOwners) {
    if (settings.sprigPixels < 64 || settings.sprigPixels > 1024 || settings.sprigPixels % 8 || !(settings.reducedPixels > settings.minimalPixels) ||
        !(settings.minimalPixels > 0) || settings.finest > TreeLOD::Medium)
        throw std::invalid_argument("TerraWeave grown tree model settings");
    if (vertexOwners) vertexOwners->clear();
    const ArborSpecies& species = grownSpecies(profile);
    const auto growth = growArbor(grownForm(profile, seed), seed);
    std::vector<int32_t> owner;
    (void)growthSkeleton(growth, profile.speciesId, &owner);
    const auto sprigs = growthSprigs(growth, owner, uint32_t(kSprigs));
    auto model = empty("terraweave/grown-tree/" + std::string(species.name) + "/" + id(profile.speciesId, seed));
    const auto pictures = leafPictures(species, settings.sprigPixels);
    model->images = pictures->images;
    const auto bark = barkMaterial(*model, species, settings.smallBark);
    render::Material foliage;
    foliage.name = "TerraWeave Branch Foliage";
    foliage.roughness = 1;
    foliage.doubleSided = false;
    foliage.vertexColors = false;
    foliage.alpha = render::AlphaMode::Mask;
    foliage.alphaCutoff = .4f;
    foliage.baseTex = 0;
    foliage.normalTex = 1;
    foliage.mrTex = foliage.occlusionTex = 2;
    foliage.subsurface = render::subsurfacePreset("foliage");
    model->materials = {bark, foliage};
    for (const TreeLOD level : kTiers) {
        if (level < settings.finest) continue;
        auto tier = speciesTier(species, level, pictures->sprigCm, sprigs.size());
        tier.cells = uint32_t(kSprigs);
        ArborMesh mesh = buildGrownMesh(growth, owner, sprigs, tier);
        {
            // After thinning, when a card has the light of its group.
            const SmallMemory memory;
            nemi_fdg_tree_light_rows(items(std::span(mesh.vertices)), int32_t((tier.bends + 1) * sprigCardColumns(tier, growth.form.crown)),
                                     growth.form.crown == ArborCrown::Palm ? int32_t(sprigs.size()) : -1);
        }
        add(*model, mesh, grownName(level), Way::Used, .01f, -1, vertexOwners);
    }
    finishGrown(*model, settings);
    return model;
}

std::unique_ptr<render::Model> makeBareGrownTreeModel(const TreeProfile& profile, uint64_t seed, const GrownTreeModelSettings& settings, std::vector<int32_t>* vertexOwners) {
    if (vertexOwners) vertexOwners->clear();
    const ArborSpecies& species = grownSpecies(profile);
    const auto growth = growArbor(grownForm(profile, seed), seed);
    std::vector<int32_t> owner;
    (void)growthSkeleton(growth, profile.speciesId, &owner);
    auto model = empty("terraweave/bare-tree/" + std::string(species.name) + "/" + id(profile.speciesId, seed));
    model->materials = {barkMaterial(*model, species, false)};
    for (const TreeLOD level : kTiers)
        add(*model, buildGrownWood(growth, owner, bareTier(level, float(growth.form.trunkRadiusCm))), grownName(level), Way::Used, .01f, -1, vertexOwners);
    finishGrown(*model, settings);
    return model;
}

// --- A tree that ages ------------------------------------------------------------------------------------------------------------------------

std::unique_ptr<render::Model> makeArborLifeKeyModel(const ArborLifePlan& plan, const ArborMeshSettings& mesh, const ArborLifeState& state) {
    const auto view = arborGrowthView(plan, state);
    auto model = empty("terraweave/arbor-life/" + id(plan.reference.speciesId, plan.reference.seed));
    model->batching.allowGeometryPool = false; // dynamic vertices own their GPU VB
    addMaterials(*model, mesh.organicBranches, "TerraWeave", true);
    const float scale = .01f * float(state.sizePermille) * .001f;
    for (const TreeLOD tier : kTiers)
        add(*model, buildArborGrowthMesh(view, tierSettings(mesh, tier)), "Arbor LOD" + std::to_string(int(tier)), Way::Ordered, scale, -1, nullptr);
    addLevels(*model, mesh);
    close(*model, "TerraWeave Arbor");
    const SmallMemory memory;
    if (!nemi_fdg_tree_mend(items(std::span(model->vertices)))) throw std::logic_error("TerraWeave Arbor life: nonfinite vertex");
    return model;
}

ArborLifeKeys makeArborLifeKeys(const ArborLifePlan& plan, const ArborMeshSettings& meshSettings, std::vector<float> ages, std::vector<ArborLifeState> states) {
    if (ages.size() < 2 || ages.size() != states.size()) throw std::invalid_argument("TerraWeave Arbor life keys");
    for (size_t i = 1; i < ages.size(); ++i)
        if (!(ages[i] > ages[i - 1])) throw std::invalid_argument("TerraWeave Arbor life key ages");
    ArborLifeKeys out;
    out.ages = std::move(ages), out.states = std::move(states);
    out.keys.reserve(out.ages.size());
    size_t largest = 0;
    float largestSize = -1;
    for (size_t k = 0; k < out.ages.size(); ++k) {
        auto model = makeArborLifeKeyModel(plan, meshSettings, out.states[k]);
        if (out.model && (model->vertices.size() != out.model->vertices.size() || model->indices != out.model->indices))
            throw std::logic_error("TerraWeave Arbor life: key topology differs");
        auto& key = out.keys.emplace_back(model->vertices.size());
        {
            const SmallMemory memory;
            nemi_fdg_tree_life_pack(items(std::span(model->vertices)), items(std::span(key)));
        }
        if (!out.model) out.model = std::move(model);
        const float size = float(out.states[k].sizePermille) * (out.states[k].deadwoodPermille ? 0.f : 1.f);
        if (size > largestSize) largestSize = size, largest = k;
    }
    // The model has the largest tree, and its boxes hold the tree at every age.
    auto& m = *out.model;
    std::vector<render::ModelVertex> vertices;
    blendArborLifeKeys(out, out.ages[largest], vertices);
    m.vertices = std::move(vertices);
    m.finalize();
    const SmallMemory memory;
    for (auto& mesh : m.meshes) {
        for (auto& p : mesh.primitives) {
            float box[] = {p.boundsMin.x, p.boundsMin.y, p.boundsMin.z, p.boundsMax.x, p.boundsMax.y, p.boundsMax.z};
            for (const auto& key : out.keys) nemi_fdg_tree_life_reach(items(std::span(key)), view(m.indices), int32_t(p.firstIndex), int32_t(p.indexCount), {box, 6});
            p.boundsMin = {box[0], box[1], box[2]}, p.boundsMax = {box[3], box[4], box[5]};
            mesh.boundsMin = render::min3(mesh.boundsMin, p.boundsMin), mesh.boundsMax = render::max3(mesh.boundsMax, p.boundsMax);
            m.boundsMin = render::min3(m.boundsMin, p.boundsMin), m.boundsMax = render::max3(m.boundsMax, p.boundsMax);
        }
    }
    return out;
}

void blendArborLifeKeys(const ArborLifeKeys& keys, float age, std::vector<render::ModelVertex>& out) {
    if (keys.keys.empty()) throw std::invalid_argument("TerraWeave Arbor life: no keys");
    const SmallMemory memory;
    const LifeStep s = nemi_fdg_tree_life_step(view(keys.ages), age);
    const auto& a = keys.keys[size_t(s.first)];
    const auto& b = keys.keys[std::min(size_t(s.first) + 1, keys.keys.size() - 1)];
    out.resize(a.size());
    nemi_fdg_tree_life_blend(items(std::span(a)), items(std::span(b)), s.share, items(std::span(out)));
}
} // namespace nemi::terraweave
