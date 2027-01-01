#include "Lab.h"
#include "engine/mechanics/Polaris.h"
#include <cmath>

namespace lab {
namespace {
using namespace lib::mechanics::polaris;

struct Rail { Entity left{}, right{}, sled{}; };
struct Slide { Vec3 position{}; Real thrust{}; };

Real pull(const World& world, Rail rail, Real x) {
    auto field = [&](Entity e, Real centre) {
        return force(*world.tryGetConst<Magnet>(rail.sled),*world.tryGetConst<Magnet>(e),
                     {centre-x,{}, {}}).x;
    };
    return field(rail.left,-5_fx) + field(rail.right,5_fx);
}

void setup(Simulation& sim) {
    auto& w = sim.world();
    const auto ids = w.setResource<Rail>(Rail{w.create(),w.create(),w.create()});
    w.add<Magnet>(ids.left,Magnet{Pole::North,1_fx,12_fx,8_fx});
    w.add<Magnet>(ids.right,Magnet{Pole::South,1_fx,12_fx,8_fx});
    w.add<Magnet>(ids.sled,Magnet{Pole::North,1_fx,12_fx,18_fx});
    w.add<Slide>(ids.sled).thrust = pull(w,ids,{});
    sim.setCommandAccess(SystemAccess::named("commands").readResource<Rail>().write<Magnet,Slide>());
    sim.addSystem(SystemAccess::named("lab.polaris.rail").readResource<Rail>().read<Magnet>()
        .write<Slide>().stage("movement"), [](Simulation& s) {
        auto& world = s.world();
        const auto rail = *world.resourceConst<Rail>();
        auto& slide = world.get<Slide>(rail.sled);
        slide.thrust = pull(world,rail,slide.position.x);
        // A guided, speed-controlled drive. Mobility is one metre per second per newton.
        const Vec3 stop{slide.thrust < 0_fx ? -3_fx : 3_fx,{},{}};
        moveTowards(slide.position,stop,fxAbs(slide.thrust)*s.dt());
    });
}
void act(Simulation& sim, int action) {
    auto& w = sim.world();
    const auto rail = *w.resourceConst<Rail>();
    auto& a = w.get<Magnet>(rail.left);
    auto& b = w.get<Magnet>(rail.right);
    if (action == 0) std::swap(a.pole,b.pole);
    else {
        a.maxForceN = b.maxForceN = a.maxForceN == 8_fx ? 18_fx : 8_fx;
        w.get<Slide>(rail.sled).position = {}; // repeat from the same measuring mark
    }
}

std::string status(const World& w, bool ru) {
    const auto& rail = *w.resourceConst<Rail>();
    const auto& left = *w.tryGetConst<Magnet>(rail.left);
    const auto& slide = *w.tryGetConst<Slide>(rail.sled);
    const bool west = left.pole == Pole::South;
    const bool stopped = slide.position.x == (west ? -3_fx : 3_fx);
    const char* direction = west ? (ru ? "влево" : "left") : (ru ? "вправо" : "right");
    return std::string(ru ? "Тяга " : "Pull ") + direction + " · " + std::to_string(left.maxForceN.toInt())
        + (ru ? " Н на полюс" : " N per pole") + (stopped ? (ru ? " · Упор" : " · At stop") : "");
}

void draw(const World& w, Set& s) {
    const auto ids = *w.resourceConst<Rail>();
    const auto& slide = *w.tryGetConst<Slide>(ids.sled);
    const auto& left = *w.tryGetConst<Magnet>(ids.left);
    s.add(nemi_demos_lab_polaris(s.seconds, num(slide.position.x), num(slide.thrust), left.maxForceN > 8_fx,
        left.pole == Pole::North, w.tryGetConst<Magnet>(ids.right)->pole == Pole::North));
}
} // namespace

const Exhibit polaris{
    "polaris", {"Магнитная каретка","Magnetic shuttle"},
    {"Смените полюса. Измените силу поля, чтобы повторить заезд от центра.",
     "Reverse the poles. Change the field strength to repeat the run from the centre."},
    {"Сменить полюса","Reverse poles"}, {"Изменить силу","Change strength"},
    setup,act,status,draw
};
} // namespace lab
