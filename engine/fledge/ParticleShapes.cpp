#include "ParticleShapes.h"
#include "Call.h"

namespace nemi::fledge {
ParticleShape particleShape(std::string_view name) {
    const detail::ThreadMemory memory;
    const auto text = detail::given(name);
    ParticleShape out;
    out.vertices = detail::copiedAs<float>(nemi_fdg_fx_shape(text));
    out.corners = detail::copied(nemi_fdg_fx_shape_corners(text));
    return out;
}

std::vector<uint8_t> particlePictures() {
    const detail::ThreadMemory memory;
    return detail::copiedAs<uint8_t>(nemi_fdg_fx_pictures());
}
} // namespace nemi::fledge
