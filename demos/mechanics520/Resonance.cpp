#include "Lab.h"
#include "engine/world/ResonanceLinks.h"
#include <cmath>

namespace lab {
namespace {
using namespace lib::mechanics::resonance;

struct Bench {
    Entity driver{}, neck{}, coupling{}, low{}, high{};
};
struct Fork {
    Resonator tuning;
    Real level{};
    uint32_t lastRise = UINT32_MAX;
};

void setup(Simulation& sim) {
    auto& w = sim.world();
    auto member = [&]{
        const auto e = w.create();
        w.add<fracture::Member>(e,fracture::Member{true});
        return e;
    };
    auto join = [&](Entity a, Entity b) {
        const auto bond = w.create();
        w.add<fracture::Bond>(bond,fracture::Bond{a,b,100});
        return bond;
    };
    const auto source = member(), neck = member(), a = member(), b = member();
    w.setResource<Bench>(Bench{source,neck,join(source,neck),a,b});
    join(neck,a);
    join(neck,b);
    w.add<Drive>(source,Drive{80_fx,1_fx});
    auto fork = [&](Entity e,Real hz) {
        w.add<Fork>(e,Fork{{hz,6_fx,Real::fromRatio(1,10),Real::fromRatio(1,10)}});
    };
    fork(a,80_fx);
    fork(b,160_fx);
    sim.setCommandAccess(SystemAccess::named("commands").readResource<Bench>().write<Drive,fracture::Bond>());
    sim.addSystem(SystemAccess::named("lab.resonance.forks").include(linkAccess()).readResource<Bench>()
        .read<Drive>().write<Fork>().stage("resonance"), [](Simulation& s) {
        auto& world = s.world();
        const auto bench = *world.resourceConst<Bench>();
        const auto arrivals = propagate(world,bench.driver,*world.tryGetConst<Drive>(bench.driver),1_fx,2);
        for (auto e : {bench.low,bench.high}) {
            Drive pulse;
            if (arrivals) for (const auto& arrival : *arrivals)
                if (arrival.member == e) pulse = arrival.drive;
            auto& target = world.get<Fork>(e);
            const auto response = advance(pulse,target.tuning,target.level);
            if (response.crossed) target.lastRise = s.tick();
            target.level = response.level;
        }
    });
}
void act(Simulation& sim,int action) {
    auto& w = sim.world();
    const auto ids = *w.resourceConst<Bench>();
    if (action == 0) {
        auto& f = w.get<Drive>(ids.driver).frequencyHz;
        f = f == 80_fx ? 160_fx : 80_fx;
    } else {
        auto& link = w.get<fracture::Bond>(ids.coupling);
        link.enabled = !link.enabled;
    }
}

std::string status(const World& world,bool ru) {
    const auto& ids = *world.resourceConst<Bench>();
    const auto hz = world.tryGetConst<Drive>(ids.driver)->frequencyHz;
    auto active = [&](Entity e) {
        const auto& fork = *world.tryGetConst<Fork>(e);
        return fork.level >= fork.tuning.threshold;
    };
    const bool joined = world.tryGetConst<fracture::Bond>(ids.coupling)->enabled;
    std::string text = std::to_string(hz.toInt()) + (ru ? " Гц · " : " Hz · ");
    if (!joined) text += ru ? "Связь разомкнута · " : "Link open · ";
    if (active(ids.low)) return text + (ru ? "Отклик слева" : "Left resonating");
    if (active(ids.high)) return text + (ru ? "Отклик справа" : "Right resonating");
    return text + (ru ? "Ниже порога" : "Below threshold");
}

void draw(const World& world,Set& s) {
    const auto ids = *world.resourceConst<Bench>();
    const auto& low = *world.tryGetConst<Fork>(ids.low);
    const auto& high = *world.tryGetConst<Fork>(ids.high);
    constexpr float most = 6; // one over the largest local share in this topology
    s.add(nemi_demos_lab_resonance(s.seconds,world.tryGetConst<fracture::Bond>(ids.coupling)->enabled,
        world.tryGetConst<Drive>(ids.driver)->frequencyHz.toInt() == 80,
        num(low.level)*most,low.level >= low.tuning.threshold,num(high.level)*most,high.level >= high.tuning.threshold));
}
} // namespace

const Exhibit resonance{
    "resonance", {"Два камертона","Two tuning forks"},
    {"Смените частоту и найдите отклик. Разомкните связь, чтобы погасить колебания.",
     "Switch the frequency to excite each fork. Open the link and watch the vibration fade."},
    {"Сменить частоту","Switch frequency"}, {"Разомкнуть / замкнуть","Open / close link"},
    setup,act,status,draw
};
} // namespace lab
