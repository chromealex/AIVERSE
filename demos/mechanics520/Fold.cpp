#include "Lab.h"
#include <nemilib/mechanics/portals-rewind/Fold.h>

namespace lab {
namespace {
using namespace lib::mechanics;
struct Hall {
    PortalSet seams;
    nav::NavLink link{9};
    uint64_t revision = 1;
    bool loaded = true;
    bool resident(Vec3 p) const { return loaded || p.x < 5_fx; }
};
struct Courier {
    PortalBody body{1, {{}, {}, 2_fx}, {}, {{}, {}, -1_fx}};
    Vec3 up{{}, 1_fx, {}};
    FoldBudget budget;
    Entity hall;
    uint32_t arrival = 0;
    bool blocked = false;
};
void setup(Simulation& sim) {
    auto& w = sim.world();
    const auto scene = w.create(), actor = w.create();
    auto& hall = w.add<Hall>(scene);
    auto& a = hall.seams[1];
    auto& b = hall.seams[2];
    a.id = b.link = 1;
    b.id = a.link = 2;
    b.center = {10_fx, {}, {}};
    b.normal = {1_fx, {}, {}};
    (void)refreshFoldLink(hall.seams, 1, hall.link, [&](Vec3 p) { return hall.resident(p); });
    w.add<Courier>(actor).hall = scene;
    sim.setCommandAccess(SystemAccess::named("lab.fold").write<Courier, Hall>().hasOrderedEffects());
    sim.addSystem(SystemAccess::named("lab.arrival").write<Courier>().stage("motion"),
        [](Simulation& current) {
            current.world().eachExisting<Courier>([](Entity, Courier& c) {
                if (c.arrival) --c.arrival;
            });
        });
}
void act(Simulation& sim, int action) {
    auto& w = sim.world();
    w.eachExisting<Courier>([&](Entity, Courier& c) {
        auto& hall = w.get<Hall>(c.hall);
        const auto resident = [&](Vec3 p) { return hall.resident(p); };
        const int64_t seam = c.body.position.x < 5_fx ? 1 : 2;
        if (action) {
            hall.loaded = !hall.loaded;
            ++hall.revision;
            (void)refreshFoldLink(hall.seams, seam, hall.link, resident);
            c.blocked = false;
            return;
        }
        const Vec3 start = c.body.position;
        auto incoming = c.body;
        incoming.facing = hall.seams.at(seam).normal * -1_fx;
        incoming.velocity = incoming.facing * 6_fx;
        incoming.position = start + incoming.facing * 4_fx;
        const FoldRequest move{hall.revision, seam, incoming.id, sim.tick(), c.budget,
                               {start, incoming.position}};
        const auto path = confirmFoldBody(hall.seams, seam, hall.link, resident, hall.revision,
            move, sim.tick(), start, incoming, c.up, Real::fromRatio(1,4), c.budget);
        c.blocked = !path;
        if (path) {
            c.body = incoming;
            c.arrival = 20;
        }
    });
}
std::string status(const World& world, bool ru) {
    Text text{"Курьер у входа А", "Courier at gate A"};
    world.eachExistingConst<Courier>([&](Entity, const Courier& c) {
        const auto& hall = *world.tryGetConst<Hall>(c.hall);
        if (c.blocked) text = {"Переход отклонён. Курьер на месте", "Crossing denied. Courier stayed put"};
        else if (!hall.link.enabled) text = {"Зал Б недоступен. Проход закрыт", "Hall B unavailable. Gate closed"};
        else if (c.body.position.x > 5_fx) text = {"Зал Б. Направление изменилось на 90°", "Hall B. Heading turned 90 degrees"};
        else if (c.budget.used) text = {"Курьер вернулся в зал А", "Courier returned to hall A"};
    });
    return text.get(ru);
}
void draw(const World& world, Set& s) {
    world.eachExistingConst<Courier>([&](Entity, const Courier& actor) {
        const auto& hall = *world.tryGetConst<Hall>(actor.hall);
        const auto seam = hall.link.from.x < 5_fx ? 1 : 2;
        const bool open = visibleFoldPoint(hall.seams, seam, hall.link, {},
            [&](Vec3 p) { return hall.resident(p); }).has_value();
        const auto& body = actor.body;
        s.add(nemi_demos_lab_fold(s.seconds, open, hall.loaded, body.position.x > 5_fx, actor.blocked, int(actor.arrival),
            num(body.facing.x), num(body.facing.z)));
    });
}
} // namespace
const Exhibit fold{"fold", {"Складка пространства","Folded space"},
    {"Пройдите через шов. Отключите зал Б и попробуйте пройти снова.",
     "Cross the seam. Switch hall B off and try again."},
    {"Пройти через шов","Cross seam"},{"Вкл. / выкл. зал Б","Toggle hall B"},setup,act,status,draw};
} // namespace lab
