// Calls moving_lamps.fdg for LumaLightChoreography.h.
#include "engine/render/LumaLightChoreography.h"
#include "engine/render/fledge/LitScene.h"
#include <bit>
#include <cstddef>
#include <stdexcept>

namespace nemi::render {
using namespace lit;

static_assert(sizeof(LumaLight) == sizeof(SceneLamp));

LumaLightChoreography LumaLightChoreography::parse(const Json& j) {
    static_assert(sizeof(Group) == sizeof(MovingGroup) && offsetof(Group, shadows) == offsetof(MovingGroup, shadows) && sizeof(Halo) == sizeof(MovingHalo));
    LumaLightChoreography c;
    const ThreadMemory memory;
    const std::string settings = j.dump(-1);
    MovingSet set;
    if (nemi_fdg_moving_lamps_read(given(settings), {[](void* x, MovingGroup g) { static_cast<LumaLightChoreography*>(x)->groups.push_back(std::bit_cast<Group>(g)); }, &c},
                                              {[](void* x, vec3 v) { static_cast<LumaLightChoreography*>(x)->colors.push_back(back(v)); }, &c},
                                              {[](void* x, fl_str lightSwitch, fl_str cell) {
                                                   auto& to = *static_cast<LumaLightChoreography*>(x);
                                                   to.switchId = text(lightSwitch), to.cellId = text(cell);
                                               }, &c}, &set))
        throw std::runtime_error(nemi_fdg_error());
    c.sourceNamespace = set.space;
    c.hasRegion = set.bounded, c.regionMin = back(set.low), c.regionMax = back(set.high);
    return c;
}

void LumaLightChoreography::evaluate(double seconds, float level, std::vector<LumaLight>& out, std::vector<Halo>* halos) const {
    const size_t before = out.size(), glows = halos ? halos->size() : 0, n = count();
    out.resize(before + n);
    if (halos) halos->resize(glows + n);
    const SmallMemory memory;
    const auto part = [](auto* data, size_t from, size_t many) { return std::span(data->data() + from, many); };
    const int32_t made = nemi_fdg_moving_lamps_at({v3(regionMin), v3(regionMax), sourceNamespace, hasRegion}, listAs<fl_arr_MovingGroup>(groups), list(colors), seconds, level,
                                                  items(part(&out, before, n)), halos ? items(part(halos, glows, n)) : Items{});
    if (halos) halos->resize(glows + size_t(std::max(made, 0)));
    if (made < 0) {
        out.resize(before);
        throw std::runtime_error("movingLights: invalid light (check radius/colour)");
    }
}

} // namespace nemi::render
