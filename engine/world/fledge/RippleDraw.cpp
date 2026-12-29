// Rings on water as triangles; apart from Ripples.cpp, so that programs without a renderer can use the rings.
#include "engine/fledge/Call.h"
#include "engine/render/Renderer3D.h"
#include "engine/world/NereidRipples.h"

namespace nemi::world {
using namespace fledge::detail;
void NereidRippleField::draw(render::Renderer3D& renderer, double originX, double originY, double originZ) const {
    std::vector<int32_t> clear(ripples_.size());
    const ThreadMemory memory;
    const auto corners = nemi_fdg_ripple_bands(items(std::span(ripples_)), originX, originY, originZ, items(std::span(clear)));
    const float* at = corners.ptr;
    for (const int32_t seen : clear) {
        if (!seen) continue;
        const uint32_t color = render::rgba(190, 220, 230, uint8_t(seen));
        for (int k = 0; k < 24; ++k, at += 12) {
            const auto p = [at](int c) { return render::float3{at[3 * c], at[3 * c + 1], at[3 * c + 2]}; };
            renderer.triangle(p(0), p(1), p(2), color);
            renderer.triangle(p(0), p(2), p(3), color);
        }
    }
}
} // namespace nemi::world
