#include "SoftlockLook.h"
#include "Call.h"

namespace nemi::fledge::softlock {
using namespace detail;

std::string report(const Look& look, const char* status, const std::function<double(int, int)>& place) {
    const ThreadMemory memory;
    const auto asked = [](void* env, int32_t cell, int32_t axis) { return (*static_cast<const std::function<double(int, int)>*>(env))(cell, axis); };
    return text(nemi_fdg_softlock_report(items(std::span(look.row)), GivenTexts(look.names), given(status), {asked, const_cast<std::function<double(int, int)>*>(&place)}));
}

std::vector<uint8_t> picture(const Look& look, const std::vector<uint8_t>& walkable, int finding, int size, int& width, int& height) {
    const ThreadMemory memory;
    int32_t sides[2]{};
    const auto px = nemi_fdg_softlock_picture(items(std::span(look.row)), GivenTexts(look.names), items(std::span(walkable)), finding, size, items(std::span(sides)));
    width = sides[0];
    height = sides[1];
    return copiedAs<uint8_t>(px);
}

} // namespace nemi::fledge::softlock
