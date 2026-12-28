#include "ClothRules.h"
#include "Call.h"

namespace nemi::fledge {
using detail::ThreadMemory;
using detail::copiedAs;
using detail::items;
using detail::value;

std::vector<float> clothPoints(const ClothTraits& traits) {
    const ThreadMemory memory;
    return copiedAs<float>(nemi_fdg_cloth_points(value(traits)));
}
std::vector<ClothLink> clothLinks(const ClothTraits& traits, std::span<const float> rest) {
    const ThreadMemory memory;
    return copiedAs<ClothLink>(nemi_fdg_cloth_links(value(traits), items(rest)));
}
float stepCloth(const ClothTraits& traits, const ClothAir& air, std::span<const float> capsules, const ClothMemory& c, float seconds) {
    const ThreadMemory memory;
    return nemi_fdg_cloth_step(value(traits), value(air), items(capsules), items(c.links), items(c.rest), items(c.place), items(c.before), items(c.speed), items(c.forces), items(c.weights), seconds);
}
float clothStretch(std::span<const ClothLink> links, std::span<const float> place) {
    const ThreadMemory memory;
    return nemi_fdg_cloth_stretch(items(links), items(place));
}
bool clothHealthy(std::span<const float> place) {
    const ThreadMemory memory;
    return nemi_fdg_cloth_healthy(items(place));
}
} // namespace nemi::fledge
