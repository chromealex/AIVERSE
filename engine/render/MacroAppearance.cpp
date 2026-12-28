// Calls engine/fledge/macro_look.fdg.
#include "MacroAppearance.h"
#include "MacroAnalytic.h"
#include "MacroFlat.h"

namespace nemi::render::macro {
namespace {

::ColourPlace flat(const AppearanceSample& s) {
    return {s.domainKey, s.uMetres, s.vMetres, s.footprintMetres, s.baseLinear.x, s.baseLinear.y, s.baseLinear.z, s.mask, int32_t(s.detail)};
}

bool take(const ::FineColour& c, AppearanceResult& out) {
    if (c.good) out = {{c.red, c.green, c.blue}, uint32_t(c.bands), c.coarse};
    return c.good;
}

} // namespace

bool evaluateAppearance(const MaterialProfile& profile, const AppearanceSample& s, AppearanceResult& out) {
    return take(nemi_fdg_macro_colour(flatMaterial(profile), flat(s)), out);
}

bool evaluateGrainAppearance(const MaterialProfile& profile, const AppearanceSample& s, const AnalyticHit& hit, AppearanceResult& out) {
    const ::GrainPlace at{hit.cellU, hit.cellV, hit.localMetres.x, hit.localMetres.y, hit.localFootprintMetres, hit.visibility, hit.hit};
    return take(nemi_fdg_macro_grain_colour(flatMaterial(profile), flat(s), at), out);
}

} // namespace nemi::render::macro
