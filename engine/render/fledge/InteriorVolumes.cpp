// Calls lamp_frame.fdg for engine/render/InteriorVolumes.h.
#include "engine/render/InteriorVolumes.h"
#include "engine/fledge/Call.h"
#include <cstddef>

namespace nemi::render::interior_volume {
using namespace fledge::detail;
namespace {
static_assert(sizeof(InteriorVolume) == sizeof(LampRoom) && offsetof(InteriorVolume, yawRadians) == offsetof(LampRoom, turn) &&
              offsetof(InteriorVolume, portal) == offsetof(LampRoom, door) && offsetof(InteriorVolume, fill) == offsetof(LampRoom, least));

fl_arr_LampRoom flat(const std::vector<InteriorVolume>& list) {
    return {reinterpret_cast<LampRoom*>(const_cast<InteriorVolume*>(list.data())), int64_t(list.size())};
}
} // namespace

std::string validate(const InteriorVolume& v) {
    const SmallMemory memory;
    return text(nemi_fdg_lamp_room_fault(value(v)));
}

float skyVisibility(const std::vector<InteriorVolume>& volumes, float3 p, float3 n) {
    return nemi_fdg_lamp_room_sky(flat(volumes), {p.x, p.y, p.z}, {n.x, n.y, n.z});
}

void pack(const std::vector<InteriorVolume>& volumes, float info[4], float (*out)[4]) {
    nemi_fdg_lamp_rooms(flat(volumes), {reinterpret_cast<vec4*>(info), 1}, {reinterpret_cast<vec4*>(out), kMaxInteriorVolumes * 4});
}
} // namespace nemi::render::interior_volume
