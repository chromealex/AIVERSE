#include "engine/world/fledge/Plants.h"
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveGrassTuft.h"
#include "engine/world/TerraWeavePlantImpostor.h"
#include "engine/world/TerraWeavePlantMacro.h"
#include <algorithm>
#include <array>
#include <bit>

namespace nemi::fledge {
using namespace terraweave;
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::given;
using detail::items;

static_assert(sizeof(terraweave::LeafForm) == sizeof(::LeafForm) && offsetof(terraweave::LeafForm, lobeDepth) == offsetof(::LeafForm, lobe_depth) &&
              offsetof(terraweave::LeafForm, veins) == offsetof(::LeafForm, veins) && offsetof(terraweave::LeafForm, hair) == offsetof(::LeafForm, hair) &&
              offsetof(terraweave::LeafForm, fingers) == offsetof(::LeafForm, fingers));
static_assert(sizeof(GrassTuftNumbers) == sizeof(TuftForm) && offsetof(GrassTuftNumbers, dryTip) == offsetof(TuftForm, dry_tip) &&
              offsetof(GrassTuftNumbers, culmCm) == offsetof(TuftForm, culm) && offsetof(GrassTuftNumbers, head) == offsetof(TuftForm, head) &&
              offsetof(GrassTuftNumbers, petalCm) == offsetof(TuftForm, petal));
static_assert(sizeof(GrassTuftTier) == sizeof(TuftTier) && offsetof(GrassTuftTier, headShare) == offsetof(TuftTier, head_share) &&
              offsetof(GrassTuftTier, seedRings) == offsetof(TuftTier, seed_rings) && offsetof(GrassTuftTier, hairs) == offsetof(TuftTier, hairs));

template <class T> static auto all(std::vector<T>& list) { return items(std::span(list)); }
template <class T> static auto all(const std::vector<T>& list) { return items(std::span(list)); }

static fl_fn_TreeFace__void into(std::vector<uint32_t>& corners) {
    return {[](void* list, TreeFace f) {
        auto& to = *static_cast<std::vector<uint32_t>*>(list);
        for (const int32_t i : {f.a, f.b, f.c}) to.push_back(uint32_t(i));
    }, &corners};
}

terraweave::LeafForm leafForm(std::string_view species) {
    const SmallMemory memory;
    return std::bit_cast<terraweave::LeafForm>(nemi_fdg_leaf_form(given(species)));
}
float sprigSize(const LeafSprig& s) {
    const ThreadMemory memory;
    return nemi_fdg_sprig_size(given(s.species), s.seed, s.sides, s.length);
}
void paintSprig(SprigAtlas& a, const LeafSprig& s, const SprigCell& c, float widthCm, int samples) {
    const ThreadMemory memory;
    nemi_fdg_sprig_paint(given(s.species), s.seed, s.sides, s.length, a.size, all(a.colour), all(a.normal), all(a.surface), c.x, c.y, c.width, c.height, widthCm, samples);
}
void bleedSprigs(SprigAtlas& a) {
    const ThreadMemory memory;
    nemi_fdg_sprig_bleed(a.size, all(a.colour), all(a.normal), all(a.surface));
}

ArborMesh sprigMesh(const LeafSprig& s) {
    const ThreadMemory memory;
    ArborMesh out;
    out.vertices = detail::copiedAs<ArborVertex>(nemi_fdg_sprig_macro(given(s.species), s.seed, s.sides, s.length, into(out.indices)));
    return out;
}
void paintLeafSheet(SprigAtlas& a, const LeafSprig& s, int firstRow, int lastRow) {
    const ThreadMemory memory;
    nemi_fdg_leaf_sheet(given(s.species), s.seed, s.sides, s.length, a.size, all(a.colour), all(a.normal), all(a.surface), firstRow, lastRow);
}
void paintLeafMicro(SprigAtlas& a, bool blade) {
    const ThreadMemory memory;
    nemi_fdg_leaf_micro(a.size, all(a.colour), all(a.normal), blade);
}
void paintBarkMicro(SprigAtlas& a, float rough, uint64_t seed) {
    const ThreadMemory memory;
    nemi_fdg_bark_micro(a.size, all(a.colour), all(a.normal), rough, seed);
}
void paintPalmBark(SprigAtlas& a, float sizeCm, int rings, uint64_t seed) {
    const ThreadMemory memory;
    nemi_fdg_palm_bark(a.size, all(a.colour), all(a.normal), sizeCm, rings, seed);
}
void colourBark(std::span<const uint8_t> tile, std::span<const float, 3> wood, std::span<uint8_t> colour, std::span<uint8_t> surface) {
    const ThreadMemory memory;
    nemi_fdg_bark_colour(items(tile), wood[0], wood[1], wood[2], items(colour), items(surface));
}

void photographPlant(PlantImpostor& out, const ArborMesh& mesh, const SprigAtlas& sprigs, float bark, float cutoff, int samples, int firstRow, int lastRow) {
    const ThreadMemory memory;
    SprigAtlas& to = out.pictures;
    const fl_arr_f32 seen = nemi_fdg_plant_photograph(all(mesh.vertices), detail::view(mesh.indices), sprigs.size, all(sprigs.colour), all(sprigs.surface), to.size,
        all(to.colour), all(to.normal), all(to.surface), out.frames, bark, cutoff, samples, firstRow, lastRow);
    if (seen.len != 8) return;
    float* const fields[] = {&out.centreY, &out.radius, &out.crownRadius, &out.height, &out.topBrightness, &out.topLight, &out.topCover, &out.topHeight};
    for (size_t i = 0; i < std::size(fields); ++i) *fields[i] = seen.ptr[i];
}
void plantDirection(int i, int j, int n, std::span<float, 3> out) {
    const auto d = nemi_fdg_plant_direction(i, j, n);
    out[0] = d.x; out[1] = d.y; out[2] = d.z;
}
void plantRight(std::span<const float, 3> d, std::span<float, 3> out) {
    const auto r = nemi_fdg_plant_right({d[0], d[1], d[2]});
    out[0] = r.x; out[1] = r.y; out[2] = r.z;
}

std::vector<GrassTuftForm> grassTufts() {
    const ThreadMemory memory;
    const auto numbers = detail::copiedAs<GrassTuftNumbers>(nemi_fdg_tuft_forms());
    const auto names = detail::texts(nemi_fdg_tuft_names());
    std::vector<GrassTuftForm> out;
    for (size_t i = 0; i < numbers.size(); ++i) out.push_back({numbers[i], names[2 * i], names[2 * i + 1]});
    return out;
}
terraweave::GrassTuftTier grassTuftTier(int level) {
    return std::bit_cast<GrassTuftTier>(nemi_fdg_tuft_tier(level));
}
ArborMesh grassTuft(const GrassTuftForm& form, uint64_t seed, const GrassTuftTier& tier) {
    const ThreadMemory memory;
    ArborMesh out;
    out.vertices = detail::copiedAs<ArborVertex>(nemi_fdg_tuft(std::bit_cast<TuftForm>(static_cast<const GrassTuftNumbers&>(form)), given(form.broadLeaf), seed,
        std::bit_cast<TuftTier>(tier), into(out.indices)));
    return out;
}
void paintGrass(SprigAtlas& a, std::string_view broadLeaf, uint64_t seed, int samples, int firstRow, int lastRow) {
    const ThreadMemory memory;
    nemi_fdg_grass_paint(a.size, all(a.colour), all(a.normal), all(a.surface), given(broadLeaf), seed, samples, firstRow, lastRow);
}
} // namespace nemi::fledge
