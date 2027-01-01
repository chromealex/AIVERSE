#include "Lab.h"
#include <nemilib/mechanics/Parallax.h>

namespace lab {
namespace {
using namespace lib::mechanics;
struct Gap {
    world::SpatialWorld space{};
    nav::NavLink route{19};
    bool denied = false;
    bool spans() const {
        return route.enabled && route.from.x <= -2_fx && route.to.x >= 2_fx &&
               route.from.z == 8_fx && route.to.z == 8_fx;
    }
};
void setup(Simulation& sim) {
    auto& w = sim.world();
    const auto plank = w.create();
    auto& gap = w.add<Gap>(plank);
    auto& prop = w.add<CarryableDef>(plank);
    prop.id = 1;
    prop.collider = 11;
    prop.half = {1_fx, Real::fromRatio(1,4), Real::fromRatio(1,2)};
    const auto& pose = w.add<CarryObjectPose>(plank, CarryObjectPose{1, {{}, prop.half.y, 4_fx}});
    gap.route.enabled = false;
    gap.route.bidirectional = true;
    gap.space.add({prop.collider, physBox(pose.position, prop.half)});
    gap.space.add({2, {{-1_fx,-1_fx,3_fx},{1_fx,{},5_fx}}});
    const Real half = Real::fromRatio(1,2);
    gap.space.add({3, {{-half,-2_fx,7_fx},{half,{},9_fx}}});
    gap.space.add({4, {{-4_fx,-2_fx,7_fx},{-2_fx,1_fx,9_fx}}});
    gap.space.add({5, {{2_fx,-2_fx,7_fx},{4_fx,1_fx,9_fx}}});
    sim.setCommandAccess(SystemAccess::named("lab.plank")
        .write<Gap, CarryableDef, CarryObjectPose>().hasOrderedEffects());
}
void act(Simulation& sim, int action) {
    auto& w = sim.world();
    w.eachExisting<Gap>([&](Entity id, Gap& gap) {
        const auto* prop = w.tryGetConst<CarryableDef>(id);
        const auto* pose = w.tryGetConst<CarryObjectPose>(id);
        if (!prop || !pose) return;
        const Real depth = action ? 4_fx : 8_fx;
        if (pose->position.z == depth) return;
        ParallaxView from, to;
        from.eye.y = pose->position.y;
        to.eye.y = depth / 16_fx;
        const auto gen = gap.space.colliderGeneration(prop->collider);
        const auto review = checkParallaxPlacement(gap.space, gen, *prop, *pose, from, to, depth);
        if (!review.placement) {
            gap.denied = true;
            return;
        }
        const ParallaxRequest request{id, gen, review.support, review.supportGeneration, depth};
        const auto placed = confirmParallaxPlacement(w, gap.space, request, from, to, {},
            ParallaxMass::KeepDensity, gap.route, [](const World& world, Entity e) {
                return world.has<Gap>(e) && world.has<CarryObjectPose>(e);
            });
        gap.denied = !placed.placement;
    });
}
std::string status(const World& world, bool ru) {
    Text text{"Доска на ближней опоре. Прохода нет", "Board on near stand. Gap open"};
    world.eachExistingConst<Gap>([&](Entity, const Gap& gap) {
        if (gap.denied) text = {"Нельзя поставить доску", "Placement refused"};
        else if (gap.spans()) text = {"Доска стала вдвое длиннее. Мост готов", "Twice the length. Bridge complete"};
    });
    return text.get(ru);
}
void draw(const World& world, Set& s) {
    world.eachExistingConst<Gap>([&](Entity id, const Gap& gap) {
        const auto& prop = *world.tryGetConst<CarryableDef>(id);
        const auto& at = world.tryGetConst<CarryObjectPose>(id)->position;
        s.add(nemi_demos_lab_parallax(gap.spans(), num(prop.half.x), num(prop.half.y), num(prop.half.z), num(at.y), num(at.z),
            std::max(1, int(prop.mass.toInt()))));
    });
}
} // namespace
const Exhibit parallax{"parallax", {"Мост в перспективе","Perspective bridge"},
    {"Перенесите доску вдвое дальше. Сохраните видимый размер и сравните массу.",
     "Move the board twice as far. Keep its apparent size and compare mass."},
    {"Положить дальше","Place farther"},{"Вернуть ближе","Bring closer"},setup,act,status,draw};
} // namespace lab
