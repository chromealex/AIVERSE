// Grown plants of TerraWeave: trees behind TreeProfile::grownForm, their levels, pictures and grass tufts (CPU).
#include "engine/render/TerraWeaveGrownTreeModel.h"
#include "engine/render/TerraWeaveImpostorAtlas.h"
#include "engine/world/TerraWeaveGrassTuft.h"
#include "engine/world/TerraWeavePlantImpostor.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <future>

using namespace nemi;
using namespace nemi::terraweave;

namespace {
uint64_t mix(uint64_t h, uint64_t v) { return terraweave::detail::mix64(h ^ v); }
uint64_t digest(const ArborGrowth& g) {
    uint64_t h = g.nodes.size();
    for (const auto& n : g.nodes) for (int64_t v : {int64_t(n.x), int64_t(n.y), int64_t(n.z), int64_t(n.parent), int64_t(n.load), int64_t(n.radiusUm), int64_t(n.chain)}) h = mix(h, uint64_t(v));
    return h;
}
TreeProfile sized(std::string_view form, int heightCm, int trunkCm, int crownCm) {
    TreeProfile p; p.speciesId = 7; p.minHeightCm = heightCm * 85 / 100; p.maxHeightCm = heightCm * 115 / 100; p.trunkRadiusCm = trunkCm;
    p.grownForm = grownFormIndex(form); p.crownRadiusCm = crownCm;
    return p;
}

void growth() {
    // The wood is integers: these numbers hold on every compiler and processor.
    struct Case { const char* form; int height, trunk, crown; uint64_t want; };
    for (const Case& c : {Case{"oak", 1900, 44, 860, 0x52467b0db2c5775d}, Case{"spruce", 2100, 30, 330, 0xffe439b065c2175e}, Case{"shrub", 150, 2, 90, 0xb756dc23d016b1c2}, Case{"umbrella-acacia", 760, 19, 540, 0xd594d8c6a04c5bca},
                          Case{"pine", 2100, 25, 360, 0xe358073102c8775a}, Case{"birch", 1700, 15, 330, 0xda1a524fc4516104}, Case{"palm", 1300, 15, 470, 0x1f4a2981264e2ddf}}) {
        const auto p = sized(c.form, c.height, c.trunk, c.crown); assert(p.grownForm);
        const auto g = growArbor(grownForm(p, 5), 5);
        const uint64_t got = digest(g);
        std::printf("%s nodes %zu digest 0x%016llx\n", c.form, g.nodes.size(), (unsigned long long)got);
        assert(got == c.want);
        assert(digest(growArbor(grownForm(p, 5), 5)) == got && digest(growArbor(grownForm(p, 6), 6)) != got);
        for (size_t i = 1; i < g.nodes.size(); ++i) { assert(g.nodes[i].parent >= 0 && size_t(g.nodes[i].parent) < i); assert(g.nodes[i].radiusUm <= g.nodes[size_t(g.nodes[i].parent)].radiusUm); }
        for (size_t i = 1; i < g.chains.size(); ++i) assert(g.chainParent[i] >= 0 && size_t(g.chainParent[i]) < i);

        // The skeleton is of the same tree and small enough for colliders and rigs.
        const auto s = generateTree(p, 5, TreeLOD::High);
        assert(!s.branches.empty() && s.branches.size() <= 221 && s.heightCm >= p.minHeightCm && s.heightCm <= p.maxHeightCm);
        assert(s.branches[0].parent == -1 && s.branches[0].y0 == 0);
        for (size_t i = 1; i < s.branches.size(); ++i) assert(s.branches[i].parent >= 0 && size_t(s.branches[i].parent) < i);
        assert(generateTree(p, 5, TreeLOD::Low).branches.size() <= 25 && generateTree(p, 5, TreeLOD::Impostor).branches.empty());
    }
    TreeProfile bad = sized("oak", 1900, 44, 860); bad.grownForm = 999; bool threw = false;
    try { (void)generateTree(bad, 1); } catch (const std::invalid_argument&) { threw = true; } assert(threw);
    // A profile without a form is still the recipe tree.
    TreeProfile old; assert(old.grownForm == 0 && old.crownRadiusCm == 0);
}

// No limb of a tall narrow crown may end bare outside the leaves.
void limbs() {
    for (uint64_t seed = 1; seed < 9; ++seed) {
        const auto f = grownForm(sized("oak", 2400, 22, 420), seed); const auto g = growArbor(f, seed);
        for (const auto& n : g.nodes) assert(std::hypot(double(n.x), double(n.z)) < f.crownRadiusCm * 10 * 1.45);
    }
}

// A palm: one stem that ends in its bud, every frond on it, pieces of the size of their sprig.
void palm() {
    assert(makeSprig("palm", 1).sizeCm == grown_detail::kFrondPieceCm);
    for (uint64_t seed = 1; seed < 9; ++seed) {
        const auto p = sized("palm", 1300, 15, 470); const auto g = growArbor(grownForm(p, seed), seed);
        assert(g.chains.size() == g.form.limbs + 1); int32_t top = 0;
        for (size_t c = 1; c < g.chains.size(); ++c) assert(g.chainParent[c] == 0);
        for (const auto& n : g.nodes) { top = std::max(top, n.y); assert(std::hypot(double(n.x - g.nodes[size_t(g.chains[0].back())].x), double(n.z - g.nodes[size_t(g.chains[0].back())].z)) < g.form.crownRadiusCm * 10 * 1.35); }
        assert(top > g.form.heightCm * 9 && top < g.form.heightCm * 12);
        const auto a = growthSprigs(g, {}, 4); assert(a.size() > g.form.limbs * 4u && a.size() < g.form.limbs * 12u);
        for (const auto& q : a) assert(q.open > 0 && q.open <= 1 && std::isfinite(q.along.x + q.face.y));
    }
    const auto p = sized("palm", 1300, 15, 470); const auto m = makeGrownTreeModel(p, 4, {128});
    for (const auto& mesh : m->meshes) for (const auto& part : mesh.primitives) for (uint32_t i = part.firstVertex; i < part.firstVertex + part.vertexCount; ++i) {
        const auto& v = m->vertices[i]; assert(std::isfinite(v.nrm.x)); if (part.material == 1) assert(v.uv.x >= 0 && v.uv.x <= 1 && v.uv.y >= 0 && v.uv.y <= 1); }
}

// Far levels keep the outline and the light of the near one.
void levels(const char* form, int height, int trunk, int crown) {
    const auto p = sized(form, height, trunk, crown); const auto& species = grownSpecies(p);
    const auto g = growArbor(grownForm(p, 3), 3); std::vector<int32_t> owner; (void)growthSkeleton(g, p.speciesId, &owner);
    const auto places = growthSprigs(g, owner, 4);
    SprigAtlas atlas(512); const float cm = cardSprigCm(species, 98);
    for (int k = 0; k < 4; ++k) paintSprig(atlas, cardSprig(species, 98 + uint64_t(k)), {k * 128, 0, 128, 128}, cm, 2);
    bleedSprigAtlas(atlas);
    double cover[3] = {}, light[3] = {}; size_t triangles[3] = {};
    for (int l = 0; l < 3; ++l) {
        auto tier = speciesTier(species, TreeLOD(l), cm, places.size()); tier.cells = 4;
        const auto mesh = buildGrownMesh(g, owner, places, tier); triangles[l] = mesh.indices.size() / 3;
        const auto view = bakePlantImpostor(mesh, atlas, 256, 2);
        size_t n = 0; double sum = 0;
        for (size_t y = 0; y < 128; ++y) for (size_t x = 0; x < 128; ++x) { const uint8_t* c = &view.pictures.colour[(y * 256 + x) * 4]; if (c[3] > 127) { ++n; sum += c[2]; } }
        cover[l] = double(n) * view.radius * view.radius; light[l] = sum / double(n);
    }
    std::printf("%s: triangles %zu %zu %zu, outline %.2f %.2f, light %.2f %.2f\n", form, triangles[0], triangles[1], triangles[2], cover[1] / cover[0], cover[2] / cover[0], light[1] / light[0], light[2] / light[0]);
    assert(triangles[0] < 30000 && triangles[1] < triangles[0] / 2 && triangles[2] < triangles[1] / 2);
    // Compilers round the leaf cards differently.
    for (int l = 1; l < 3; ++l) { assert(std::abs(cover[l] / cover[0] - 1) < .20); assert(std::abs(light[l] / light[0] - 1) < .10); }
}

void model() {
    const auto p = sized("oak", 1500, 30, 520); std::vector<int32_t> owners;
    const auto m = makeGrownTreeModel(p, 4, {128}, &owners);
    assert(owners.size() == m->vertices.size() && m->meshes.size() == 3 && m->materials.size() == 2 && m->images.size() == 6 && m->meshes[0].lods.size() == 2);
    const auto skeleton = generateTree(p, 4); int32_t top = 0;
    for (int32_t o : owners) { assert(o >= 0 && size_t(o) < skeleton.branches.size()); top = std::max(top, o); } assert(top > 0);
    for (const auto& mesh : m->meshes) { assert(mesh.primitives.size() == 2 && mesh.primitives[0].material == 0 && mesh.primitives[1].material == 1);
        for (const auto& part : mesh.primitives) for (uint32_t i = part.firstVertex; i < part.firstVertex + part.vertexCount; ++i) {
            const auto& v = m->vertices[i]; assert(std::isfinite(v.pos.x) && std::abs(v.nrm.x * v.nrm.x + v.nrm.y * v.nrm.y + v.nrm.z * v.nrm.z - 1) < .01f);
            if (part.material == 1) assert(v.uv.x >= 0 && v.uv.x <= 1 && v.uv.y >= 0 && v.uv.y <= 1);
        } }
    for (const auto& image : m->images) assert(image.rgba.size() == size_t(image.width) * size_t(image.height) * 4);
    // A small page leaves out the closest detail; what remains is the same tree.
    GrownTreeModelSettings small; small.sprigPixels = 128; small.finest = TreeLOD::Medium; small.smallBark = true;
    const auto light = makeGrownTreeModel(p, 4, small);
    assert(light->meshes.size() == 2 && light->meshes[0].lods.size() == 1 && light->meshes[0].primitives[1].indexCount == m->meshes[1].primitives[1].indexCount);
    assert(light->vertices.size() < m->vertices.size() && light->images[3].width * 2 == m->images[3].width && light->images[3].repeat == m->images[3].repeat);
    // Without leaves the tree shows finer wood than in summer.
    const auto bare = makeBareGrownTreeModel(p, 4, {}, &owners);
    assert(owners.size() == bare->vertices.size() && bare->materials.size() == 1 && bare->meshes.size() == 3);
    for (size_t l = 0; l < 3; ++l) assert(bare->meshes[l].primitives[0].indexCount > m->meshes[l].primitives[0].indexCount && bare->meshes[l].primitives[0].indexCount < 3 * 24000);
    std::printf("bare oak: triangles %u %u %u\n", bare->meshes[0].primitives[0].indexCount / 3, bare->meshes[1].primitives[0].indexCount / 3, bare->meshes[2].primitives[0].indexCount / 3);
    // The far picture carries a relief that the frame's own light falls on.
    ArborImpostorAtlasSettings far; far.relief = true;
    auto picture = makeArborImpostorAtlas(p, 4, far); bakeArborImpostorFromModel(picture, *m, far);
    assert(picture.model->images.size() == 2 && picture.model->materials[0].normalTex == 1);
    assert(picture.model->materials[1].subsurface.thinTransmission > 0); // light through the leaves, as near by
    // uploadModel() replaces tangents that look missing by generated ones: here both must be the same.
    auto card = picture.model->vertices; render::generateTangents(card, picture.model->indices, 0, uint32_t(picture.model->indices.size()));
    for (size_t i = 0; i < card.size(); ++i) assert(card[i].tangent.w == picture.model->vertices[i].tangent.w && card[i].tangent.x > .99f);
    // The upper half of the far crown faces the sky, whatever way its leaves are turned.
    const auto& colour = picture.model->images[0]; const auto& relief = picture.model->images[1]; const int tile = colour.width / int(picture.views * 2);
    for (uint32_t view = 0; view < picture.views; ++view) {
        size_t n = 0, down = 0; double up = 0; int top = colour.height;
        for (int y = 0; y < colour.height * 4 / 10; ++y) for (int x = 0; x < tile; ++x) {
            const size_t k = (size_t(y) * size_t(colour.width) + size_t(tile * int(picture.views + view) + x)) * 4; if (!colour.rgba[k + 3]) continue;
            top = std::min(top, y); if (y > top + colour.height / 5) continue;
            const double v = (relief.rgba[k + 1] / 127.5 - 1) * card[4].tangent.w; ++n; up += v; down += v < -.1;
        }
        assert(n > 100 && up / double(n) > .35 && down * 20 < n);
    }
    // Every leaf card has both windings and one normal.
    const auto& leaves = m->meshes[0].primitives[1]; assert(!m->materials[1].doubleSided && leaves.indexCount % 6 == 0);
    for (uint32_t i = 0; i < leaves.indexCount / 2; i += 3) { const uint32_t* q = &m->indices[leaves.firstIndex + i]; const uint32_t* r = q + leaves.indexCount / 2; assert(q[0] == r[0] && q[1] == r[2] && q[2] == r[1]); }
}

void grass() {
    for (const auto& s : grassTufts()) for (int level = 0; level < 3; ++level) {
        const auto a = buildGrassTuft(s, 9, grassTuftTier(level)), b = buildGrassTuft(s, 9, grassTuftTier(level));
        assert(!a.indices.empty() && a.indices == b.indices && a.vertices.size() == b.vertices.size());
        for (const auto& v : a.vertices) assert(std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z));
    }
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    growth(); limbs(); palm();
    std::future<void> work[] = {std::async(std::launch::async, [] { levels("oak", 1900, 44, 860); }), std::async(std::launch::async, [] { levels("shrub", 160, 3, 100); }),
        std::async(std::launch::async, [] { levels("umbrella-acacia", 760, 19, 540); levels("pine", 2100, 25, 360); levels("birch", 1700, 15, 330); levels("palm", 1300, 15, 470); }),
        std::async(std::launch::async, [] { levels("linden", 1400, 19, 400); levels("maple", 1300, 19, 480); levels("plane", 1800, 31, 620); levels("chestnut", 1400, 24, 520); }),
        std::async(std::launch::async, [] { levels("poplar", 2200, 27, 210); levels("blue-spruce", 1200, 16, 300); levels("silver-birch", 1500, 14, 330); }), std::async(std::launch::async, model), std::async(std::launch::async, grass)};
    for (auto& w : work) w.get();
    std::puts("terraweave grown plants: ok");
}
