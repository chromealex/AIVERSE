// engine/world/TerraWeaveSlopeFailure.h in Fledge: slopes.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveSlopeFailure.h"
#include <exception>
#include <stdexcept>

namespace nemi::terraweave {
using namespace fledge::detail;
namespace {
SlopeRules rules(const SlopeFailureSettings& s) {
    return {.slides = int32_t(s.maxSlidesPerTick), .most = int32_t(s.maxMoveCmPerSlide), .stands = int32_t(s.slopeFactorPermille),
            .wet = int32_t(s.waterWeakeningPermille), .roots = int32_t(s.rootStrengthPermille)};
}
bool good(const SlopeSoil& s) { return s.waterSaturationPermille <= 1000 && s.rootBindingPermille <= 1000; }
// What the ground or the soil of the caller throws waits here until the Fledge call is over.
struct Asked {
    const EarthworksLayer& earth;
    const SlopeSoilSampler& soil;
    std::exception_ptr thrown;
    static int32_t height(void* user, int64_t x, int64_t z) {
        auto& a = *static_cast<Asked*>(user);
        if (a.thrown) return 0;
        try {
            return a.earth.heightAt({x, z});
        } catch (...) {
            a.thrown = std::current_exception();
            return 0;
        }
    }
    static int64_t ground(void* user, int64_t x, int64_t z) {
        auto& a = *static_cast<Asked*>(user);
        if (a.thrown) return -1;
        try {
            const SlopeSoil s = a.soil({x, z});
            return good(s) ? int64_t(s.soil) | int64_t(s.waterSaturationPermille) << 8 | int64_t(s.rootBindingPermille) << 19 : -1;
        } catch (...) {
            a.thrown = std::current_exception();
            return -1;
        }
    }
};
} // namespace

uint32_t slopeReposePermille(lib::nereid::ShoreSoil soil) {
    if (soil > lib::nereid::ShoreSoil::Rock) throw std::invalid_argument("TerraWeave unknown slope soil");
    const int32_t stands = nemi_fdg_slope_rest(int32_t(soil));
    return stands == INT32_MAX ? UINT32_MAX : uint32_t(stands);
}
void validateSlopeFailureSettings(const SlopeFailureSettings& s) {
    if (!nemi_fdg_slope_good(rules(s))) throw std::invalid_argument("TerraWeave slope failure settings");
}
uint32_t criticalSlopePermille(SlopeSoil soil, SlopeFailureSettings s) {
    validateSlopeFailureSettings(s);
    if (soil.soil > lib::nereid::ShoreSoil::Rock) throw std::invalid_argument("TerraWeave unknown slope soil");
    if (!good(soil)) throw std::invalid_argument("TerraWeave slope moisture/root strength");
    const int32_t stands = nemi_fdg_slope_holds(int32_t(soil.soil), int32_t(soil.waterSaturationPermille), int32_t(soil.rootBindingPermille), rules(s));
    return stands == INT32_MAX ? UINT32_MAX : uint32_t(stands);
}

SlopeFailurePlan planSlopeFailures(const EarthworksLayer& earth, const std::vector<EarthVertex>& changed, const SlopeSoilSampler& soil, SlopeFailureSettings settings) {
    validateSlopeFailureSettings(settings);
    if (!soil || changed.size() > 16384u) throw std::invalid_argument("TerraWeave slope trigger budget/sampler");
    SlopeFailurePlan out;
    if (changed.empty()) return out;
    static_assert(sizeof(EarthVertex) == 2 * sizeof(int64_t));
    const std::span<const int64_t> corners(&changed[0].x, 2 * changed.size());
    std::vector<Slide> slides(std::min<size_t>(settings.maxSlidesPerTick, 5 * changed.size()));
    auto r = rules(settings);
    r.slides = int32_t(slides.size());
    Asked asked{earth, soil, nullptr};
    const ThreadMemory memory;
    const int32_t n = nemi_fdg_slope_slide(items(corners), earth.spacingCm(), earth.bedrockCm(), r, {Asked::height, &asked}, {Asked::ground, &asked}, items(std::span(slides)));
    if (asked.thrown) std::rethrow_exception(asked.thrown);
    switch (n) {
    case -1: throw std::out_of_range("TerraWeave invalid slope trigger");
    case -2: throw std::length_error("TerraWeave slope candidate budget");
    case -3: throw std::invalid_argument("TerraWeave unknown slope soil");
    case -4: throw std::invalid_argument("TerraWeave slope moisture/root strength");
    default: slides.resize(size_t(n));
    }
    const uint64_t area = uint64_t(earth.spacingCm()) * uint64_t(earth.spacingCm());
    out.slides.reserve(slides.size());
    for (const Slide& s : slides) {
        out.movedVolumeCm3 += uint64_t(s.moved) * area;
        out.slides.push_back({{s.x, s.z}, {s.to_x, s.to_z}, uint32_t(s.moved), lib::nereid::ShoreSoil(s.soil), uint32_t(s.slope), uint32_t(s.holds)});
    }
    if (!slides.empty()) out.edits = copiedAs<EarthVertexEdit>(nemi_fdg_slope_edits(items(std::span(slides))));
    return out;
}
} // namespace nemi::terraweave
