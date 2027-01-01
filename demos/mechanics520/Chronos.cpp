#include "Lab.h"
#include <nemilib/mechanics/portals-rewind/ChronosEcs.h>
#include "engine/mechanics/Locomotion.h"

namespace lab {
namespace {
using namespace lib::mechanics;
constexpr uint16_t walk = 45110;
constexpr uint32_t minimumFrames = 120;
struct Runner {
    Real x{};
    MotionState motion{};
    int direction = 0;
};
struct Vault {
    Entity player{}, echo{};
    bool recording = false, waiting = false, missing = false, unlocked = false;
    uint32_t frames = 0;
};
// Recorded actions and the player's next move enter the same motor.
void dispatch(Simulation& sim, const Command& cmd) {
    if (cmd.type != walk || cmd.tick != sim.tick() || cmd.player != 1 ||
        cmd.units.size() != 1 || (cmd.param != -1 && cmd.param != 1)) return;
    auto* actor = sim.world().tryGet<Runner>(cmd.units.front());
    if (actor) actor->direction = int(cmd.param);
}
void direct(Simulation& sim, Entity who, int direction, bool record) {
    Command cmd;
    cmd.tick = sim.tick();
    cmd.player = 1;
    cmd.type = walk;
    cmd.units = {who};
    cmd.param = direction;
    dispatch(sim, cmd);
    if (record) (void)captureChronosAction(sim,cmd);
}
void setup(Simulation& sim) {
    auto& w = sim.world();
    const auto id = w.create(), player = w.create();
    w.add<Vault>(id).player = player;
    w.add<Runner>(player);
    const auto host = SystemAccess::named("lab.actors").write<Vault, Runner>();
    sim.setCommandAccess(chronosCommandAccess().include(host));
    sim.addSystem(SystemAccess::named("lab.record").include(host)
        .include(chronosCommandAccess()).stage("input"), [](Simulation& current) {
            auto& world = current.world();
            world.eachExisting<Vault>([&](Entity, Vault& v) {
                if (!v.recording) return;
                v.frames = uint32_t(world.get<ChronosClip>(v.player).frames.size());
                if (v.waiting && v.frames >= minimumFrames) {
                    const auto copy = spawnChronosDouble(current, v.player, 1, 1);
                    if (!copy.valid()) return;
                    v.echo = copy;
                    world.add<Runner>(copy);
                    world.get<Runner>(v.player) = {};
                    direct(current,v.player,1,false);
                    v.recording = v.waiting = false;
                } else {
                    direct(current,v.player,-1,true);
                }
            });
        });
    addChronosPlayback(sim, dispatch, host);
    sim.addSystem(SystemAccess::named("lab.motor").include(host).stage("motion"),
        [](Simulation& current) {
            auto& world = current.world();
            world.eachExisting<Runner>([&](Entity, Runner& actor) {
                const auto wish = Real::fromInt(actor.direction);
                const auto step = stepMotion({}, actor.motion, {{wish,{}},true}, current.tick(), current.dt());
                if (step) actor.x = fxClamp(actor.x+step->velocity.x*current.dt(),-4_fx,4_fx);
            });
            world.eachExisting<Vault>([&](Entity, Vault& v) {
                const auto* copy = world.tryGetConst<Runner>(v.echo);
                if (copy && copy->x == -4_fx && world.get<Runner>(v.player).x == 4_fx)
                    v.unlocked = true;
            });
        });
    addChronosCleanup(sim, [](Simulation& current, Entity actor) {
        current.world().eachExisting<Vault>([&](Entity, Vault& v) {
            if (v.echo == actor) v.echo = {};
        });
    }, host);
}
void act(Simulation& sim, int action) {
    auto& w = sim.world();
    w.eachExisting<Vault>([&](Entity, Vault& v) {
        if (action && v.recording) {
            v.waiting = true;
            return;
        }
        if (action && !w.has<ChronosClip>(v.player)) {
            v.missing = true;
            return;
        }
        if (w.alive(v.echo)) {
            (void)cancelChronosDouble(sim, v.player, v.echo, 1);
            v.echo = {};
        }
        if (w.has<ChronosClip>(v.player)) w.remove<ChronosClip>(v.player);
        w.get<Runner>(v.player) = {};
        v.recording = beginChronosRecording(sim, v.player, 1);
        v.waiting = action != 0;
        v.missing = v.unlocked = false;
        v.frames = 0;
    });
}
std::string status(const World& world, bool ru) {
    Text text{"Два рычага держат сейф закрытым","Two levers guard the vault"};
    world.eachExistingConst<Vault>([&](Entity, const Vault& v) {
        if (v.missing) text = {"Сначала запишите путь","Record a path first"};
        else if (v.unlocked) text = {"Оба рычага сработали. Сейф открыт","Both levers engaged. Vault open"};
        else if (v.waiting) text = {"Двойник выйдет через мгновение","Double will start shortly"};
        else if (v.recording) text = v.frames < minimumFrames
            ? Text{"Записываем путь к левому рычагу","Recording the walk to the left lever"}
            : Text{"Путь записан. Вызовите двойника","Path recorded. Call the double"};
        else if (v.echo.valid()) text = {"Двойник слева. Вы идёте направо","Double goes left. You go right"};
    });
    return text.get(ru);
}
void draw(const World& world, Set& s) {
    world.eachExistingConst<Vault>([&](Entity, const Vault& v) {
        const auto& player = *world.tryGetConst<Runner>(v.player);
        const auto* echo = world.tryGetConst<Runner>(v.echo);
        s.add(nemi_demos_lab_chronos(float(s.seconds), num(player.x), player.direction, echo != nullptr, echo ? num(echo->x) : 0,
            echo ? echo->direction : 0, v.unlocked, float(std::min(v.frames, minimumFrames)) / float(minimumFrames)));
    });
}
} // namespace
const Exhibit chronos{"chronos", {"Временной двойник","Time double"},
    {"Запишите путь к левому рычагу. Вызовите двойника и идите к правому.",
     "Record the walk to the left lever. Call your double and head right."},
    {"Записать путь","Record path"},{"Вызвать двойника","Call double"},setup,act,status,draw};
} // namespace lab
