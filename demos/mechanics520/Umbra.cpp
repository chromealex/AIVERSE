#include "Lab.h"
#include "engine/mechanics/UmbraSupport.h"
#include <cmath>

namespace lab {
namespace {
using namespace lib::mechanics;
using namespace lib::mechanics::umbra;

struct Stage { Entity light{}, caster{}, rider{}; };
struct Lamp { Vec3 position{-3_fx,8_fx,{}}; bool right = false; };
struct Screen { std::array<Vec3,3> vertices; };
struct Walker { Vec2 foot{3_fx,-1_fx}; bool toggle = false; };

Contour shadow(const Lamp& lamp, const Screen& screen) {
    // The light rail is horizontal and the screen stays halfway to the fixed floor.
    return *project(Projection{lamp.position,screen.vertices,{}});
}
Real centre(const Contour& s) { return (s[0].x+s[1].x)/2_fx; }

void setup(Simulation& sim) {
    auto& w = sim.world();
    const auto ids = w.setResource<Stage>(Stage{w.create(),w.create(),w.create()});
    w.add<Lamp>(ids.light);
    const auto edge = Real::fromRatio(3,2);
    w.add<Screen>(ids.caster,Screen{{{{-edge,4_fx,-1_fx},{edge,4_fx,-1_fx},{{},4_fx,2_fx}}}});
    w.add<Walker>(ids.rider);
    w.add<Pin>(ids.rider);
    w.add<LocomotionStateComponent>(ids.rider);
    w.add<LocomotionOutputComponent>(ids.rider);
    w.add<LocomotionInputComponent>(ids.rider).value.wish.x = 1_fx;
    w.add<LocomotionParametersComponent>(ids.rider).value.groundSpeed = 2_fx;
    sim.setCommandAccess(SystemAccess::named("commands").readResource<Stage>().write<Lamp,Walker>());
    sim.addSystem(SystemAccess::named("lab.umbra.walk").include(riderAccess())
        .readResource<Stage>().read<Screen>().write<Lamp,Walker>().stage("movement"), [](Simulation& s) {
        auto& world = s.world();
        const auto stage = *world.resourceConst<Stage>();
        auto& lamp = world.get<Lamp>(stage.light);
        const auto& screen = *world.tryGetConst<Screen>(stage.caster);
        const auto before = shadow(lamp,screen);
        moveTowards(lamp.position,{lamp.right ? 3_fx : -3_fx,8_fx,{}},8_fx*s.dt());
        const auto after = shadow(lamp,screen);
        auto& walker = world.get<Walker>(stage.rider);
        const Layer layer{stage.caster,stage.light,{before,after,walker.foot,Real::fromRatio(1,5)},0_fx,true};
        auto& wish = world.get<LocomotionInputComponent>(stage.rider).value.wish.x;
        const Real offset = walker.foot.x-centre(before);
        if (fxAbs(offset) >= Real::fromRatio(3,2)) wish = offset > 0_fx ? -1_fx : 1_fx;
        const bool held = world.tryGetConst<Pin>(stage.rider)->owner.valid();
        SupportFrame frame{s.tick(),{},{},false,walker.toggle && !held,walker.toggle && held,{&layer,1}};
        walker.toggle = false;
        // The lab track has no obstructions between the end stops.
        const bool accepted = stepRider(world,stage.rider,s.tick(),s.dt(),frame,[&](Vec3 delta) {
            const auto next = walker.foot+delta.xz();
            if (fxAbs(next.x) > 6_fx) return false;
            walker.foot = next;
            return true;
        });
        if (accepted)
            walker.foot += world.tryGetConst<LocomotionOutputComponent>(stage.rider)->value.velocity.xz()*s.dt();
    });
}

void act(Simulation& sim,int action) {
    auto& w = sim.world();
    const auto ids = *w.resourceConst<Stage>();
    if (action == 0) {
        auto& right = w.get<Lamp>(ids.light).right;
        right = !right;
    } else {
        auto& pin = w.get<Walker>(ids.rider).toggle;
        pin = !pin;
    }
}

std::string status(const World& world,bool ru) {
    const auto ids = *world.resourceConst<Stage>();
    const bool west = world.tryGetConst<Lamp>(ids.light)->right;
    const bool held = world.tryGetConst<Pin>(ids.rider)->owner.valid();
    const bool settled = world.tryGetConst<Lamp>(ids.light)->position.x == (west ? 3_fx : -3_fx);
    const auto side = west ? (ru ? "Тень слева" : "Shadow left") : (ru ? "Тень справа" : "Shadow right");
    const auto travel = west ? (ru ? "Тень движется влево" : "Shadow moving left")
                              : (ru ? "Тень движется вправо" : "Shadow moving right");
    return std::string(settled ? side : travel)
        + (held ? (ru ? " · Приколот" : " · Pinned") : (ru ? " · Идёт" : " · Walking"));
}

void draw(const World& w,Set& s) {
    const auto ids = *w.resourceConst<Stage>();
    const auto& light = *w.tryGetConst<Lamp>(ids.light);
    const auto& screen = *w.tryGetConst<Screen>(ids.caster);
    const auto shape = shadow(light,screen);
    const auto& foot = w.tryGetConst<Walker>(ids.rider)->foot;
    constexpr float flat = .72f; // heights of the scene are a little lower
    std::vector<float> plate,ground;
    for (size_t i = 0; i < 3; ++i) {
        const auto& p = screen.vertices[i];
        plate.insert(plate.end(),{num(p.x),num(p.y)*flat,num(p.z)});
        ground.insert(ground.end(),{num(shape[i].x),.09f,num(shape[i].y)});
    }
    s.add(nemi_demos_lab_umbra(float(s.seconds),num(light.position.x),num(light.position.y)*flat,num(light.position.z),
        demo::row(plate),demo::row(ground),num(foot.x),num(foot.y),w.tryGetConst<Pin>(ids.rider)->owner.valid(),
        w.tryGetConst<LocomotionInputComponent>(ids.rider)->value.wish.x > 0_fx));
}
} // namespace

const Exhibit umbra{
    "umbra", {"Мост из тени","Shadow bridge"},
    {"Сдвиньте свет. Приколите тень путника и переместите его вместе с мостом.",
     "Move the light. Pin the walker to the shadow and carry them across on the bridge."},
    {"Сдвинуть свет","Move light"}, {"Приколоть / отпустить","Pin / release"},
    setup,act,status,draw
};
} // namespace lab
