// engine/world/TerraWeaveGrassSpecies.h in Fledge: meadow.fdg, and TerraWeaveGrassSpeciesJson.h: meadow_papers.fdg.
#include "engine/world/TerraWeaveGrassSpecies.h"
#include "engine/fledge/Packet.h"
#include "engine/fledge/RulesDoc.h"
#include "engine/world/TerraWeaveGrassSpeciesJson.h"
#include "engine/world/fledge/Meadow.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <stdexcept>

namespace nemi::terraweave {
using namespace fledge::detail;
namespace {
constexpr size_t kNumbers = 28, kColors = 23;
using Row = std::array<int32_t, kNumbers>;
// The order of `_NAMES` in meadow.fdg; the head is null.
constexpr uint32_t GrassSpecies::* numbers[kColors] = {
    &GrassSpecies::weightPermille, &GrassSpecies::heightCm, &GrassSpecies::heightVariationPermille, &GrassSpecies::halfWidthMm,
    &GrassSpecies::widthVariationPermille, &GrassSpecies::curvaturePermille, &GrassSpecies::droopPermille, &GrassSpecies::leanPermille,
    &GrassSpecies::twistPermille, &GrassSpecies::taperPermille, &GrassSpecies::shoulderPermille, &GrassSpecies::segments,
    &GrassSpecies::basalLeaves, &GrassSpecies::colorJitterPermille, &GrassSpecies::dryPermille, nullptr, &GrassSpecies::headPermille,
    &GrassSpecies::stemHeightPermille, &GrassSpecies::headLengthMm, &GrassSpecies::headHalfWidthMm, &GrassSpecies::fieldAffinityPermille,
    &GrassSpecies::fieldTolerancePermille, &GrassSpecies::flexPermille};
constexpr GrassRgb GrassSpecies::* colors[kNumbers - kColors] = {&GrassSpecies::rootColor, &GrassSpecies::midColor, &GrassSpecies::tipColor,
                                                                &GrassSpecies::dryColor, &GrassSpecies::headColor};

Row row(const GrassSpecies& s) {
    Row out;
    for (size_t i = 0; i < kColors; ++i) out[i] = numbers[i] ? int32_t(std::min(s.*numbers[i], 0x7fffffffu)) : int32_t(s.head);
    for (size_t i = kColors; i < kNumbers; ++i) {
        const GrassRgb c = s.*colors[i - kColors];
        out[i] = c.r << 16 | c.g << 8 | c.b;
    }
    return out;
}
GrassSpecies species(std::string name, const int32_t* from) {
    GrassSpecies s;
    s.name = std::move(name);
    for (size_t i = 0; i < kColors; ++i)
        if (numbers[i]) s.*numbers[i] = uint32_t(from[i]);
        else s.head = GrassHead(from[i]);
    for (size_t i = kColors; i < kNumbers; ++i) s.*colors[i - kColors] = {uint8_t(from[i] >> 16), uint8_t(from[i] >> 8), uint8_t(from[i])};
    return s;
}
int32_t whole(uint32_t v) { return int32_t(std::min(v, 0x7fffffffu)); }
struct Kinds {
    std::array<MeadowKind, kMaxGrassSpecies> list;
    size_t count;
    explicit Kinds(const GrassMeadow& m) : count(std::min(m.species.size(), kMaxGrassSpecies)) {
        for (size_t i = 0; i < count; ++i)
            list[i] = {.share = whole(m.species[i].weightPermille), .likes = whole(m.species[i].fieldAffinityPermille), .bears = whole(m.species[i].fieldTolerancePermille)};
    }
    std::span<const MeadowKind> span() const { return {list.data(), count}; }
};
} // namespace

MeadowRules meadowRules(const GrassMeadow& m) {
    return {.seed = m.worldSeed, .spacing = whole(m.clumps.spacingCm), .radius = whole(m.clumps.radiusCm), .radius_vary = whole(m.clumps.radiusVariationPermille),
            .clumped = whole(m.clumps.clumpedPermille), .gap = whole(m.clumps.gapPermille), .mix = whole(m.clumps.mixPermille),
            .centre = whole(m.clumps.centreDensityPermille), .fill = whole(m.clumps.fillHeightPermille), .period = whole(m.field.periodCm),
            .thin = whole(m.field.densityContrastPermille), .tall = whole(m.field.heightContrastPermille), .dry = whole(m.field.dryPatchPermille)};
}
std::vector<int32_t> meadowNumbers(const GrassMeadow& m) {
    std::vector<int32_t> out;
    for (const auto& s : m.species) {
        const Row r = row(s);
        out.insert(out.end(), r.begin(), r.end());
    }
    return out;
}

void validateGrassMeadow(const GrassMeadow& m) {
    if (m.species.empty()) return;
    if (m.species.size() > kMaxGrassSpecies) throw std::invalid_argument("TerraWeave grass meadow: at most 8 species");
    const SmallMemory memory;
    bool any = false;
    for (const auto& s : m.species) {
        const Row r = row(s);
        if (const int bad = nemi_fdg_meadow_wrong(items(std::span(r))); bad >= 0)
            throw std::invalid_argument("TerraWeave grass species '" + s.name + "': " + text(nemi_fdg_meadow_name(bad)) + " out of range");
        any = any || s.weightPermille;
    }
    if (!any) throw std::invalid_argument("TerraWeave grass meadow: all species weights are 0");
    if (const int bad = nemi_fdg_meadow_good(meadowRules(m)))
        throw std::invalid_argument(bad == 1 ? "TerraWeave grass meadow: clumps out of range" : "TerraWeave grass meadow: field out of range");
}

std::optional<GrassSpecies> grassSpeciesPreset(std::string_view name) {
    const SmallMemory memory;
    if (name.empty()) return std::nullopt;
    const auto r = nemi_fdg_meadow_kind(given(name));
    if (r.len != int64_t(kNumbers)) return std::nullopt;
    return species(std::string(name), r.ptr);
}
std::vector<std::string> grassSpeciesPresetNames() {
    const SmallMemory memory;
    return texts(nemi_fdg_meadow_kinds());
}
std::vector<std::string> grassMeadowPresetNames() {
    const SmallMemory memory;
    return texts(nemi_fdg_meadow_all());
}
std::optional<GrassMeadow> grassMeadowPreset(std::string_view name) {
    const SmallMemory memory;
    const auto known = texts(nemi_fdg_meadow_all());
    if (std::find(known.begin(), known.end(), name) == known.end()) return std::nullopt;
    GrassMeadow m;
    const auto names = texts(nemi_fdg_meadow_names(given(name)));
    const auto all = nemi_fdg_meadow_numbers(given(name));
    for (size_t i = 0; i < names.size(); ++i) m.species.push_back(species(names[i], all.ptr + i * kNumbers));
    const auto r = nemi_fdg_meadow_rules(given(name));
    const auto n = [](int32_t v) { return uint32_t(v); };
    m.clumps = {n(r.spacing), n(r.radius), n(r.radius_vary), n(r.clumped), n(r.gap), n(r.mix), n(r.centre), n(r.fill)};
    m.field = {n(r.period), n(r.thin), n(r.tall), n(r.dry)};
    m.worldSeed = r.seed;
    return m;
}

namespace {
template <class Read> GrassMeadow meadowOf(const Json& json, const std::string& where, Read read) {
    const fledge::RulesDoc doc(json);
    const ThreadMemory memory;
    fl_arr_long out{};
    if (read(doc.texts(), doc.spots(), doc.hears(), doc.tell(), given(where), &out)) {
        const std::string what = nemi_fdg_error();
        if (what.starts_with("number '") || what.starts_with("integer '")) throw JsonError(what);
        throw std::invalid_argument(what);
    }
    GrassMeadow m;
    fledge::Unpacked in(out);
    auto& c = m.clumps;
    auto& f = m.field;
    in(m.worldSeed, c.spacingCm, c.radiusCm, c.radiusVariationPermille, c.clumpedPermille, c.gapPermille, c.mixPermille, c.centreDensityPermille, c.fillHeightPermille,
       f.periodCm, f.densityContrastPermille, f.heightContrastPermille, f.dryPatchPermille);
    m.species.resize(in.get<size_t>());
    for (auto& s : m.species) {
        std::string name;
        Row numbers;
        in(name, numbers);
        s = species(std::move(name), numbers.data());
    }
    return m;
}
} // namespace
GrassMeadow parseGrassMeadow(const Json& j, const std::string& where) { return meadowOf(j, where, pick<Real>(nemi_fdg_paper_meadow, nemi_fdg_paper_meadow_float)); }
GrassSpecies parseGrassSpecies(const Json& j, const std::string& where) {
    return meadowOf(j, where, pick<Real>(nemi_fdg_paper_grass, nemi_fdg_paper_grass_float)).species.front();
}

GrassFieldSample sampleGrassField(const GrassMeadow& m, int64_t x, int64_t z) {
    const SmallMemory memory;
    return std::bit_cast<GrassFieldSample>(nemi_fdg_meadow_field(meadowRules(m), x, z));
}
uint32_t pickGrassSpecies(const GrassMeadow& m, uint32_t field, uint64_t roll) {
    const SmallMemory memory;
    return uint32_t(nemi_fdg_meadow_pick(items(Kinds(m).span()), int32_t(field), roll));
}
GrassClump grassClumpCentre(const GrassMeadow& m, int64_t cx, int64_t cz) {
    const SmallMemory memory;
    return std::bit_cast<GrassClump>(nemi_fdg_meadow_middle(meadowRules(m), cx, cz));
}
GrassClump grassClumpAt(const GrassMeadow& m, int64_t cx, int64_t cz) {
    const SmallMemory memory;
    return std::bit_cast<GrassClump>(nemi_fdg_meadow_tuft(meadowRules(m), items(Kinds(m).span()), cx, cz));
}
void placeMeadowBlades(const GrassMeadow& m, const RectCm& bounds, std::span<const uint64_t> hashes, std::span<GrassBladeSite> out) {
    static_assert(sizeof(GrassBladeSite) == sizeof(MeadowBlade) && offsetof(GrassBladeSite, clumpHash) == offsetof(MeadowBlade, tuft) &&
                  offsetof(GrassBladeSite, outwardX) == offsetof(MeadowBlade, east) && offsetof(GrassBladeSite, placed) == offsetof(MeadowBlade, there));
    if (hashes.size() != out.size()) throw std::invalid_argument("TerraWeave grass meadow: a site for each hash");
    const SmallMemory memory;
    nemi_fdg_meadow_blades(meadowRules(m), items(Kinds(m).span()), {.x0 = bounds.minX, .z0 = bounds.minZ, .x1 = bounds.maxX, .z1 = bounds.maxZ}, items(hashes), items(out));
}
std::optional<GrassBladeSite> placeMeadowBlade(const GrassMeadow& m, const RectCm& bounds, uint64_t hash) {
    GrassBladeSite site;
    placeMeadowBlades(m, bounds, {&hash, 1}, {&site, 1});
    return site.placed ? std::optional(site) : std::nullopt;
}
} // namespace nemi::terraweave
