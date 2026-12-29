#include "ParticleShapes.h"
#include "Call.h"

namespace nemi::fledge {
ParticleShape particleShape(std::string_view name) {
    const detail::ThreadMemory memory;
    const auto row = nemi_fdg_fx_shape(detail::given(name));
    const auto vertices = size_t(*row.ptr);
    const std::span numbers(row.ptr + 1, size_t(row.len) - 1);
    ParticleShape out;
    out.vertices.assign(numbers.begin(), numbers.begin() + vertices);
    out.corners.assign(numbers.begin() + vertices, numbers.end());
    return out;
}

std::vector<uint8_t> particlePictures() {
    const detail::ThreadMemory memory;
    return detail::copiedAs<uint8_t>(nemi_fdg_fx_pictures());
}
} // namespace nemi::fledge
