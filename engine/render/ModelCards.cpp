// Pictures and cards that stand for models far away. engine/fledge/model_cards.fdg draws them.
#include "PoseCalls.h"
#include "StaticImpostorLod.h"
#include "TerraWeaveImpostorAtlas.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <string>

namespace nemi::render {
namespace {
constexpr int kFine = 2; // samples of a pixel along each side

template <class T> Items list(const std::vector<T>& from) { return items(std::span(from)); }

const std::vector<uint8_t>* pixelsOf(const Image* image) {
    if (!image || image->width <= 0 || image->height <= 0) return nullptr;
    const std::vector<uint8_t>* out = !image->rgba.empty() || !image->sharedRgba ? &image->rgba : image->sharedRgba.get();
    return size_t(image->width) > out->size() / 4 / size_t(image->height) ? nullptr : out;
}

// The samples of a view, and the parts of a model drawn into them.
struct Room {
    std::vector<float> depth, colour, normal;
    std::vector<uint8_t> cover;

    Room(int wide, int tall, bool relief) : depth(size_t(wide) * size_t(tall)), colour(depth.size() * 3), normal(relief ? depth.size() * 3 : 0), cover(depth.size()) {}

    void clear() { nemi_fdg_card_clear(view(depth), list(cover)); }

    void draw(const Model& m, const Primitive& p, const CardShot& shot) {
        const Material& look = m.materials[size_t(p.material)];
        const Image* image = resolveMaterialImage(m, look, &Material::baseTex);
        const Image* shade = shot.kind == CardKind_Relief ? resolveMaterialImage(m, look, &Material::occlusionTex) : nullptr;
        const std::vector<uint8_t>*colours = pixelsOf(image), *shades = pixelsOf(shade);
        CardLook l{};
        l.colour = {look.baseColor.x, look.baseColor.y, look.baseColor.z, look.baseColor.w};
        l.scale = {look.uvScale.x, look.uvScale.y};
        l.offset = {look.uvOffset.x, look.uvOffset.y};
        l.cut = look.alpha == AlphaMode::Mask ? look.alphaCutoff : 0.01f;
        if (colours) l.wide = image->width, l.tall = image->height;
        if (shades) l.shade_wide = shade->width, l.shade_tall = shade->height;
        l.both_sides = look.doubleSided;
        nemi_fdg_card_draw(list(m.vertices), view(m.indices), int(p.firstIndex), int(p.indexCount), l, colours ? list(*colours) : Items{}, shades ? list(*shades) : Items{}, shot,
                           view(depth), view(colour), view(normal), list(cover));
    }
};
} // namespace

ImpostorRect ImpostorMaskBounds::select(int width, int height, ImpostorFit fit) const {
    static_assert(int(ImpostorFit::Auto) == CardFit_Auto && int(ImpostorFit::Full) == CardFit_Full && int(ImpostorFit::Trim) == CardFit_Trim);
    const CardBox b = nemi_fdg_card_fitted({left, top, right, bottom}, width, height, CardFit(fit));
    return {b.x0, b.y0, b.x1, b.y1};
}

bool appendStaticImpostorLod(Model& m, StaticImpostorSettings s, std::string* why) {
    auto fail = [&](const char* reason) { if (why) *why = reason; return false; };
    if (!std::isfinite(s.maxPixels) || s.maxPixels <= 0.f) return fail("invalid maxPixels");
    s.tile = std::clamp(s.tile, 64, 1024);
    if (!m.skins.empty() || !m.clips.empty()) return fail("animated or skinned model");
    int nodeIndex = -1;
    for (size_t n = 0; n < m.nodes.size(); ++n)
        if (m.nodes[n].mesh >= 0) {
            if (nodeIndex >= 0) return fail("more than one mesh node");
            nodeIndex = int(n);
        }
    if (nodeIndex < 0) return fail("no mesh node");
    const int baseIndex = m.nodes[size_t(nodeIndex)].mesh;
    if (baseIndex < 0 || size_t(baseIndex) >= m.meshes.size()) return fail("invalid base mesh");
    {
        const MeshDef& base = m.meshes[size_t(baseIndex)];
        for (const auto& p : base.primitives)
            if (p.morphTargets) return fail("morph targets");
        if (base.primitives.empty()) return fail("empty base mesh");
    }

    // Bounds of the finest mesh in its local space.
    float3 lo{1e30f, 1e30f, 1e30f}, hi{-1e30f, -1e30f, -1e30f};
    for (const auto& p : m.meshes[size_t(baseIndex)].primitives)
        for (uint32_t i = 0; i < p.indexCount; ++i) {
            const uint32_t v = m.indices[p.firstIndex + i];
            if (v >= m.vertices.size()) return fail("index out of range");
            const float3 q = m.vertices[v].pos;
            lo = {std::min(lo.x, q.x), std::min(lo.y, q.y), std::min(lo.z, q.z)};
            hi = {std::max(hi.x, q.x), std::max(hi.y, q.y), std::max(hi.z, q.z)};
        }
    const float spanX = hi.x - lo.x, spanY = hi.y - lo.y, spanZ = hi.z - lo.z;
    if (!(spanX > 1e-4f && spanY > 1e-4f && spanZ > 1e-4f)) return fail("degenerate bounds");
    const float cx = (lo.x + hi.x) * .5f, cz = (lo.z + hi.z) * .5f;

    // Card resolution: height = tile, width by aspect (rounded to 4).
    const int H = s.tile;
    const int WA = std::clamp((int(float(H) * spanX / spanY) + 3) & ~3, 16, H * 2);
    const int WB = std::clamp((int(float(H) * spanZ / spanY) + 3) & ~3, 16, H * 2);
    CardBox seen[2];
    Image atlas;
    atlas.name = m.path + "#impostor";
    atlas.width = WA + WB;
    atlas.height = H;
    atlas.repeat = false;
    atlas.rgba.assign(size_t(atlas.width) * size_t(H) * 4, 0);

    // From +Z with x to the right, and from +X with -z to the right.
    for (int side = 0; side < 2; ++side) {
        const ThreadMemory memory;
        const int W = side == 0 ? WA : WB;
        Room room(W * kFine, H * kFine, false);
        room.clear();
        CardShot shot{};
        shot.low = given(lo), shot.high = given(hi);
        shot.light = side == 0 ? vec3{0.35f, 0.8f, 0.48f} : vec3{0.48f, 0.8f, -0.35f};
        shot.wide = W * kFine, shot.tall = H * kFine;
        shot.kind = side == 0 ? CardKind_Front : CardKind_Side;
        for (const auto& p : m.meshes[size_t(baseIndex)].primitives)
            if (p.material >= 0 && size_t(p.material) < m.materials.size()) room.draw(m, p, shot);
        seen[side] = nemi_fdg_card_plain(view(room.colour), list(room.cover), W, H, list(atlas.rgba), atlas.width, side == 0 ? 0 : WA);
    }

    // Two crossed cards in base-mesh local space.
    const int imageIndex = int(m.images.size());
    m.images.push_back(std::move(atlas));
    Material card{};
    card.name = "impostor";
    card.baseColor = {1, 1, 1, 1};
    card.roughness = 0.95f;
    card.alpha = AlphaMode::Mask;
    card.alphaCutoff = 0.5f;
    card.doubleSided = true;
    card.baseTex = imageIndex;
    const int materialIndex = int(m.materials.size());
    m.materials.push_back(card);

    const uint32_t firstVertex = uint32_t(m.vertices.size());
    const auto vert = [&](float3 p, float2 uv) {
        ModelVertex v{};
        v.pos = p;
        v.nrm = {0.f, 1.f, 0.f}; // lit like a canopy from above
        v.uv = uv;
        v.tangent = {1.f, 0.f, 0.f, 1.f};
        m.vertices.push_back(v);
    };
    for (int view=0; view<2; ++view) {
        const int w = view==0 ? WA : WB;
        const CardBox rect = nemi_fdg_card_fitted(seen[view], w, H, CardFit(s.fit));
        for (int corner : {0,1,3,2}) {
            const int x = corner&1 ? rect.x1 : rect.x0;
            const int y = corner&2 ? rect.y1 : rect.y0;
            const float u = float(x)/w, v = float(y)/H;
            const float3 pos = view==0 ? float3{lo.x+spanX*u,hi.y-spanY*v,cz}
                                      : float3{cx,hi.y-spanY*v,hi.z-spanZ*u};
            vert(pos,{float((view==0 ? 0 : WA)+x)/(WA+WB),v});
        }
    }
    const uint32_t firstIndex = uint32_t(m.indices.size());
    for (uint32_t c = 0; c < 2; ++c) {
        const uint32_t b = firstVertex + c * 4;
        for (uint32_t i : {0u, 1u, 2u, 0u, 2u, 3u}) m.indices.push_back(b + i);
    }
    MeshDef mesh{};
    mesh.name = m.meshes[size_t(baseIndex)].name + "#impostor";
    Primitive prim{};
    prim.firstIndex = firstIndex;
    prim.indexCount = 12;
    prim.material = materialIndex;
    prim.firstVertex = firstVertex;
    prim.vertexCount = 8;
    prim.boundsMin = lo;
    prim.boundsMax = hi;
    mesh.primitives.push_back(std::move(prim));
    const int impostorIndex = int(m.meshes.size());
    m.meshes.push_back(std::move(mesh));

    // Last level of the chain: strictly below the previous threshold.
    MeshDef& base = m.meshes[size_t(baseIndex)];
    float threshold = s.maxPixels;
    if (!base.lods.empty())
        threshold = std::min(threshold, base.lods.back().maxPixels * 0.75f);
    ModelLod lod{};
    lod.mesh = impostorIndex;
    lod.maxPixels = threshold;
    base.lods.push_back(lod);
    m.finalize();
    return true;
}

} // namespace nemi::render

namespace nemi::terraweave {
using namespace render;
namespace {
static_assert(sizeof(TreeBranch) == sizeof(Bough) && offsetof(TreeBranch, startRadiusCm) == offsetof(Bough, from) && offsetof(TreeBranch, parent) == offsetof(Bough, parent));
static_assert(sizeof(LeafCluster) == sizeof(Tuft) && offsetof(LeafCluster, radiusCm) == offsetof(Tuft, radius) && offsetof(LeafCluster, variation) == offsetof(Tuft, bits));

// How large a tree is on its card, in centimetres.
struct Reach {
    int32_t half, tall;
    Reach(const TreeSkeleton& tree, const TreeProfile& profile)
        : half(std::max(100, tree.crownRadiusCm)), tall(std::max(tree.heightCm, tree.heightCm + int32_t(profile.leafRadiusCm))) {}
};

void paint(const TreeSkeleton& tree, const CardTree& t, bool plus, Image& to, int wood, int leaves) {
    const fl_arr_u32 pixels{reinterpret_cast<uint32_t*>(to.rgba.data()), int64_t(to.rgba.size() / 4)};
    nemi_fdg_card_stand_in(list(tree.branches), list(tree.leaves), t, plus, pixels, to.width, wood, leaves);
}

CardTree laid(const Reach& reach, const ArborBillboardSettings& s) {
    CardTree t{};
    t.wide = int(s.width), t.tall = int(s.height), t.edge = int(s.margin);
    t.across = float(t.wide / 2 - t.edge) / float(reach.half);
    t.up = float(t.tall - 2 * t.edge) / float(reach.tall);
    return t;
}
} // namespace

std::unique_ptr<Model> makeArborBillboardModel(const TreeProfile& profile, uint64_t seed, ArborBillboardSettings settings) {
    if (settings.width < 32 || settings.width > 1024 ||
        settings.height < 32 || settings.height > 1024 ||
        settings.margin < 2 || settings.margin * 3 >= settings.width ||
        settings.margin * 3 >= settings.height)
        throw std::invalid_argument("TerraWeave billboard resolution");

    const TreeSkeleton tree = generateTree(profile, seed, TreeLOD::High);
    const Reach reach(tree, profile);
    const float widthMetres = float(reach.half) * 0.02f;
    const float heightMetres = float(reach.tall) * 0.01f;

    Image image;
    image.name = "TerraWeave Arbor silhouette";
    image.width = int(settings.width);
    image.height = int(settings.height);
    image.repeat = false;
    image.nearest = false;
    image.rgba.resize(size_t(settings.width) * settings.height * 4, 0);

    // From one side, with some of the depth, so that the crown keeps its volume.
    CardTree t = laid(reach, settings);
    t.x = 0.83f, t.z = 0.42f;
    paint(tree, t, true, image, 0, 0);

    auto model = std::make_unique<Model>();
    model->path = "terraweave/arbor-billboard/" + std::to_string(profile.speciesId) +
                  "/" + std::to_string(seed);
    model->batching.autoLod = false;
    Material foliage;
    foliage.name = "TerraWeave tree billboard cutout";
    foliage.alpha = AlphaMode::Mask;
    foliage.alphaCutoff = 0.45f;
    foliage.baseTex = 0;
    foliage.doubleSided = true;
    // A flat camera-facing silhouette should not cast a long fake tree shadow.
    foliage.castShadow = false;
    foliage.roughness = 0.85f;
    model->materials.push_back(foliage);
    model->images.push_back(std::move(image));

    ModelVertex a, b, c, d;
    a.pos = {-widthMetres * 0.5f, 0, 0}; a.nrm = {0, 0, 1}; a.uv = {0, 1};
    b.pos = {widthMetres * 0.5f, 0, 0}; b.nrm = {0, 0, 1}; b.uv = {1, 1};
    c.pos = {widthMetres * 0.5f, heightMetres, 0}; c.nrm = {0, 0, 1}; c.uv = {1, 0};
    d.pos = {-widthMetres * 0.5f, heightMetres, 0}; d.nrm = {0, 0, 1}; d.uv = {0, 0};
    model->vertices = {a, b, c, d};
    model->indices = {0, 1, 2, 0, 2, 3};
    Primitive primitive;
    primitive.material = 0;
    primitive.firstVertex = 0; primitive.vertexCount = 4;
    primitive.firstIndex = 0; primitive.indexCount = 6;
    MeshDef mesh;
    mesh.name = "Arbor full-tree billboard";
    mesh.primitives.push_back(primitive);
    model->meshes.push_back(std::move(mesh));
    Node node;
    node.name = "Arbor impostor";
    node.mesh = 0;
    model->nodes.push_back(std::move(node));
    model->finalize();
    return model;
}

ArborImpostorAtlas makeArborImpostorAtlas(const TreeProfile& profile, uint64_t seed, ArborImpostorAtlasSettings settings) {
    const uint32_t views = settings.azimuthViews;
    const uint32_t width = settings.tile.width;
    const uint32_t height = settings.tile.height;
    const uint32_t gutter = settings.tile.margin;
    if ((views != 4 && views != 8 && views != 16) ||
        width < 32 || width > 512 || height < 32 || height > 1024 ||
        gutter < 2 || gutter * 3 >= width || gutter * 3 >= height ||
        uint64_t(width) * views * 2u > 8192u)
        throw std::invalid_argument("TerraWeave impostor atlas settings");

    // Reuse the generic quad geometry, then add a second coplanar-ish quad
    // for foliage, only 2 extra triangles. Bark/leaf share one GPU texture,
    // so foliage can become transparent without fading the trunk.
    ArborImpostorAtlas out;
    out.model = makeArborBillboardModel(profile, seed, settings.tile);
    out.views = views;
    out.model->path = "terraweave/arbor-impostor-atlas/" +
                      std::to_string(profile.speciesId) + "/" +
                      std::to_string(seed) + "/" + std::to_string(views);

    Image& atlas = out.model->images[0];
    atlas.name = "TerraWeave Arbor bark + foliage azimuth atlas";
    atlas.width = static_cast<int>(width * views * 2u);
    atlas.height = static_cast<int>(height);
    atlas.rgba.assign(static_cast<size_t>(atlas.width) * atlas.height * 4, 0);
    atlas.repeat = false;

    // Derive all viewpoints from the *same* full skeleton. Never regenerate
    // branches with a different seed as the camera azimuth changes.
    const TreeSkeleton tree = generateTree(profile, seed, TreeLOD::High);
    CardTree t = laid(Reach(tree, profile), settings.tile);
    for (uint32_t frame = 0; frame < views; ++frame) {
        const double angle = 2 * std::numbers::pi * double(frame) / double(views);
        t.x = float(std::cos(angle)), t.z = float(std::sin(angle));
        // Bark azimuths occupy the first half, foliage the second.
        paint(tree, t, false, atlas, int(frame * width), int((views + frame) * width));
    }

    // One model, one texture, two independent alpha-masked materials.
    // A tiny front offset keeps foliage ahead of bark under depth testing,
    // while the root-origin transform and camera-facing yaw remain shared.
    auto& model=*out.model;
    if(model.vertices.size()!=4 || model.indices.size()!=6 ||
       model.meshes.size()!=1 || model.meshes[0].primitives.size()!=1 ||
       model.materials.size()!=1)
        throw std::logic_error("TerraWeave impostor expected one source quad");
    Material bark=model.materials[0];
    bark.name="TerraWeave impostor bark";
    bark.baseTex=0;
    bark.alpha=AlphaMode::Mask;
    Material leaves=bark;
    leaves.name="TerraWeave impostor foliage";
    // Vertex alpha stores GPU wind height weight on foliage only.
    // Do not use it for cutout opacity: the atlas alpha remains authoritative.
    leaves.vertexColors=false;
    model.materials={std::move(bark),std::move(leaves)};
    for(size_t i=0;i<4;++i){
        auto vertex=model.vertices[i];
        vertex.pos.z+=0.02f; // 2cm toward camera reduces far-LOD depth fighting
        vertex.color=(i>=2 ? 0xff000000u : 0u)|0x00ffffffu;
        model.vertices.push_back(vertex);
    }
    model.indices.insert(model.indices.end(),{4u,5u,6u,4u,6u,7u});
    model.meshes[0].primitives[0].material=0;
    auto foliagePrimitive=model.meshes[0].primitives[0];
    foliagePrimitive.material=1;
    foliagePrimitive.firstVertex=4;
    foliagePrimitive.vertexCount=4;
    foliagePrimitive.firstIndex=6;
    foliagePrimitive.indexCount=6;
    model.meshes[0].primitives.push_back(foliagePrimitive);
    // makeArborBillboardModel already finalized a single-quad model.
    // Recompute its bounds/material batches after the two-layer conversion.
    model.finalize();

    // Two material slots per view, matching Primitive.material 0/1.
    // Both materials sample disjoint regions of the SAME atlas image.
    out.viewMaterials.reserve(views);
    for(uint32_t frame=0;frame<views;++frame){
        auto materials=model.materials;
        for(uint32_t layer=0;layer<2u;++layer){
            auto& m=materials[layer];
            const float atlasWidth=float(width*views*2u);
            const float tileX=float((layer*views+frame)*width);
            m.uvOffset.x=(tileX+0.5f)/atlasWidth;
            m.uvOffset.y=0.5f/float(height);
            m.uvScale.x=(float(width)-1.0f)/atlasWidth;
            m.uvScale.y=(float(height)-1.0f)/float(height);
        }
        out.viewMaterials.push_back(std::move(materials));
    }
    return out;
}

void enableArborImpostorCasters(ArborImpostorAtlas& atlas) {
    if(!atlas.model||atlas.model->uploadPrepared||atlas.model->vb.valid()||
       atlas.model->ib.valid()||atlas.model->materials.size()!=2||
       atlas.viewMaterials.size()!=atlas.views)
        throw std::logic_error("TerraWeave impostor caster policy requires unuploaded atlas");
    const auto valid=[](const auto& materials){
        return materials.size()==2&&materials[0].alpha==AlphaMode::Mask&&
               materials[1].alpha==AlphaMode::Mask&&materials[0].baseTex==0&&materials[1].baseTex==0;
    };
    if(!valid(atlas.model->materials)||atlas.model->images.empty()||atlas.model->images.size()>2)
        throw std::logic_error("TerraWeave impostor caster material layout");
    for(const auto& materials:atlas.viewMaterials)
        if(!valid(materials))throw std::logic_error("TerraWeave impostor caster variant layout");
    // Bark vertices are white; foliage alpha is a wind weight, never a
    // coverage multiplier. Use the same alpha-only contract in all passes.
    for(auto& material:atlas.model->materials){material.castShadow=true;material.vertexColors=false;}
    for(auto& materials:atlas.viewMaterials)
        for(auto& material:materials){material.castShadow=true;material.vertexColors=false;}
    atlas.model->images[0].preserveAlphaCoverage=true;
    atlas.model->images[0].retainAlphaVisibility=true;
    atlas.model->markMaterialChanged();
}

void bakeArborImpostorFromModel(ArborImpostorAtlas& out, const Model& nearModel, ArborImpostorAtlasSettings settings) {
    if (!out.model || out.views == 0 || out.model->images.empty() ||
        out.model->vertices.size() != 8)
        throw std::invalid_argument("TerraWeave impostor atlas not built");
    const uint32_t views = out.views;
    const int W = int(settings.tile.width), H = int(settings.tile.height);
    const int gutter = int(settings.tile.margin);
    if (settings.relief && out.model->images.size() == 1) {
        Image relief; relief.name = "TerraWeave Arbor impostor relief"; relief.width = W * int(views) * 2; relief.height = H; relief.repeat = false;
        relief.rgba.resize(size_t(relief.width) * size_t(H) * 4);
        for (size_t i = 0; i < relief.rgba.size(); i += 4) { relief.rgba[i] = relief.rgba[i + 1] = 128; relief.rgba[i + 2] = relief.rgba[i + 3] = 255; }
        out.model->images.push_back(std::move(relief));
    }
    Image& atlas = out.model->images[0];
    if (atlas.width != W * int(views) * 2 || atlas.height != H)
        throw std::invalid_argument("TerraWeave impostor atlas size");

    // Real extent of the near geometry (metres).
    float radius = 0.5f, top = 1.0f;
    for (const auto& node : nearModel.nodes) {
        if (node.mesh < 0) continue;
        for (const auto& p : nearModel.meshes[size_t(node.mesh)].primitives)
            for (uint32_t i = p.firstVertex; i < p.firstVertex + p.vertexCount && i < nearModel.vertices.size(); ++i) {
                const auto& v = nearModel.vertices[i].pos;
                radius = std::max(radius, std::sqrt(v.x * v.x + v.z * v.z));
                top = std::max(top, v.y);
            }
    }
    // Resize both coplanar quads (bark 0..3, foliage 4..7) to that extent.
    for (size_t i = 0; i < 8; ++i) {
        auto& pos = out.model->vertices[i].pos;
        pos.x = pos.x < 0 ? -radius : radius;
        pos.y = pos.y > 0.001f ? top : 0.0f;
    }
    out.model->finalize();

    const ThreadMemory memory;
    Room room(W * kFine, H * kFine, settings.relief);
    CardShot shot{};
    shot.wide = W * kFine, shot.tall = H * kFine;
    shot.across = float(shot.wide / 2 - gutter * kFine) / radius;
    shot.up = float(shot.tall - 2 * gutter * kFine) / top;
    shot.foot = float(shot.tall - 1 - gutter * kFine);
    shot.kind = settings.relief ? CardKind_Relief : CardKind_Tree;
    std::fill(atlas.rgba.begin(), atlas.rgba.end(), uint8_t(0));
    ImpostorMaskBounds seen[2]; // in all views
    for (uint32_t frame = 0; frame < views; ++frame) {
        const double angle = 2 * std::numbers::pi * double(frame) / double(views);
        const float c = shot.cosine = float(std::cos(angle)), s = shot.sine = float(std::sin(angle));
        const float3 l{s * 0.6f + c * 0.35f, 0.75f, c * 0.6f - s * 0.35f};
        const float n = std::sqrt(l.x * l.x + l.y * l.y + l.z * l.z);
        shot.light = {l.x / n, l.y / n, l.z / n};
        for (int layer = 0; layer < 2; ++layer) {
            shot.leaves = layer == 1;
            room.clear();
            if (size_t(layer) < nearModel.materials.size())
                for (const auto& node : nearModel.nodes)
                    if (node.mesh >= 0)
                        for (const auto& p : nearModel.meshes[size_t(node.mesh)].primitives)
                            if (p.material == layer) room.draw(nearModel, p, shot);
            const CardBox box = nemi_fdg_card_crown(view(room.colour), view(room.normal), list(room.cover), W, H, list(atlas.rgba),
                                                    settings.relief ? list(out.model->images[1].rgba) : Items{}, atlas.width, (layer * int(views) + int(frame)) * W);
            if (box.x1) seen[layer].include(box.x0, box.y0), seen[layer].include(box.x1 - 1, box.y1 - 1);
        }
    }
    out.trimBakedLayers = std::any_of(std::begin(seen), std::end(seen), [&](const auto& mask) { return mask.select(W, H, ImpostorFit::Auto).area() < W * H; });
    // Textured bake: the atlas already carries the albedo; keep the impostor
    // materials untinted, and copy the near foliage cutout threshold.
    for (auto& variant : out.viewMaterials)
        for (auto& m : variant) { m.baseColor = {1, 1, 1, 1}; m.alphaCutoff = 0.5f; }
    for (auto& m : out.model->materials) { m.baseColor = {1, 1, 1, 1}; m.alphaCutoff = 0.5f; }
    if (settings.relief) {
        // The relief's green runs down the picture with its rows, the side that generateTangents() gives a card:
        // uploadModel() takes the tangent (1, 0, 0, 1) for a missing one and turns the relief over.
        for (auto& v : out.model->vertices) { v.nrm = {0, 0, 1}; v.tangent = {1, 0, 0, -1}; }
        for (auto& variant : out.viewMaterials) for (size_t k = 0; k < variant.size(); ++k) { variant[k].normalTex = 1; variant[k].roughness = .85f; if (k == 1 && nearModel.materials.size() > 1) { variant[k].thinTransmission = nearModel.materials[1].thinTransmission; variant[k].subsurface = nearModel.materials[1].subsurface; } }
        out.model->materials = out.viewMaterials.front();
        out.model->finalize();
    }
}

void trimArborImpostorCards(ArborImpostorAtlas& atlas, int bands) {
    if (!atlas.model || !atlas.views || (bands != 1 && bands != 3 && bands != 8))
        throw std::invalid_argument("expected one, three or eight tree atlas bands");
    auto& model = *atlas.model;
    const auto& image = model.images.at(0);
    if (model.vertices.size() != 8 || model.indices.size() != 12 ||
        image.rgba.size() != size_t(image.width) * size_t(image.height) * 4)
        throw std::logic_error("expected baked CPU impostor cards");

    const auto corners = model.vertices;
    const ThreadMemory memory;
    model.vertices.clear();
    model.indices.clear();
    for (int layer = 0; layer < 2; ++layer) {
        std::array<ModelVertex, 32> made;
        const int count = nemi_fdg_card_cut(list(image.rgba), image.width, image.height, int(atlas.views), layer * int(atlas.views), bands,
                                            items(std::span(corners).subspan(size_t(layer) * 4, 4)), layer == 1, items(std::span(made)));
        auto& prim = model.meshes[0].primitives[size_t(layer)];
        prim.firstVertex = uint32_t(model.vertices.size());
        prim.firstIndex = uint32_t(model.indices.size());
        model.vertices.insert(model.vertices.end(), made.begin(), made.begin() + count * 4);
        for (uint32_t first = prim.firstVertex; first < model.vertices.size(); first += 4)
            for (uint32_t offset : {0u, 1u, 2u, 0u, 2u, 3u}) model.indices.push_back(first + offset);
        prim.vertexCount = uint32_t(model.vertices.size()) - prim.firstVertex;
        prim.indexCount = uint32_t(model.indices.size()) - prim.firstIndex;
    }
    model.finalize();
}

uint32_t selectArborImpostorAzimuth(uint32_t instanceYawMilliDegrees, int64_t treeXcm, int64_t treeZcm, int64_t cameraXcm, int64_t cameraZcm, uint32_t views) {
    if ((views != 4 && views != 8 && views != 16) ||
        instanceYawMilliDegrees >= 360000 ||
        treeXcm < -kWorldLimitCm || treeXcm > kWorldLimitCm ||
        treeZcm < -kWorldLimitCm || treeZcm > kWorldLimitCm ||
        cameraXcm < -kWorldLimitCm || cameraXcm > kWorldLimitCm ||
        cameraZcm < -kWorldLimitCm || cameraZcm > kWorldLimitCm)
        throw std::invalid_argument("TerraWeave impostor selection");
    // Whole numbers first: places far from the origin lose nothing.
    return uint32_t(nemi_fdg_card_view_from(int(instanceYawMilliDegrees), double(cameraXcm - treeXcm), double(cameraZcm - treeZcm), int(views)));
}

} // namespace nemi::terraweave
