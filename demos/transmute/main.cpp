#include "engine/mechanics/EcsTransmuteLease.h"
#include "engine/mechanics/Weapons.h"
#include "engine/platform/input/InputFlowCore.h"
#include "engine/platform/Platform.h"
#include "engine/sim/Simulation.h"
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#define DEMO_API extern "C" EMSCRIPTEN_KEEPALIVE
#else
#include "tests/AlwaysCheck.h"
#include <iostream>
#define DEMO_API extern "C"
#endif

namespace {
using namespace aiverse;
namespace motion = aiverse::lib::mechanics;
namespace tx = motion::transmute;
namespace flow = aiverse::lib::gameplay::inputflow;

struct Material { Real mass{}, rebound{}; };
using Mass = tx::Rule<Material, &Material::mass, units::Unit::Kilogram>;
using Bounce = tx::Rule<Material, &Material::rebound, units::Unit::Ratio>;
using Access = tx::TransferAccess<Bounce>;
using Slot = tx::Lease<Bounce>;
struct Plate { Real threshold = 5_fx; bool pressed = false; };
struct Lab { Entity weight, coin, plate, floor, spring, ball; };
struct Reading { Real peak{}; };
constexpr uint32_t kRate = 60;
constexpr uint32_t kDuration = 6 * kRate;
constexpr Real kRadius = Real::fromRatio(1, 4);
enum Control : uint16_t { MassSwap = 41001, SpringSwap, Drop, Reset };

void drop(World& w, const Lab& lab) {
    auto& ball = w.get<motion::ProjectileState>(lab.ball);
    ball = {};
    ball.position.y = 3_fx + kRadius;
    w.get<Reading>(lab.ball) = {};
}

// GPU-TWIN: exempt — one command and a single plate comparison.
// SIMD: exempt — discrete interaction dispatch, one projectile uses engine motion.
struct Demo {
    std::string name() const { return "transmute"; }
    void setup(Simulation& sim, const Json&, const Json&) {
        auto& w = sim.world();
        const Lab lab{w.create(), w.create(), w.create(), w.create(), w.create(), w.create()};
        w.setResource<Lab>(lab);
        w.add<Material>(lab.weight, Material{9_fx, {}});
        w.add<Material>(lab.coin, Material{1_fx, {}});
        for (auto e : {lab.weight, lab.coin}) w.add<Mass>(e, Mass{1_fx, 9_fx, true});
        w.add<Plate>(lab.plate);
        w.add<Material>(lab.spring, Material{{}, Real::fromRatio(9, 10)});
        w.add<Material>(lab.floor, Material{{}, Real::fromRatio(1, 5)});
        for (auto e : {lab.floor, lab.spring}) {
            w.add<Bounce>(e, Bounce{0_fx, 1_fx, true});
            w.add<Access>(e, Access{true, true});
            w.add<Slot>(e);
        }
        w.add<motion::ProjectileState>(lab.ball);
        w.add<Reading>(lab.ball);
        drop(w, lab);
        auto& colliders = w.setResource<world::SpatialWorld>();
        if (!colliders.add({1, {{-5_fx, -1_fx, -5_fx}, {5_fx, 0_fx, 5_fx}}}))
            throw std::runtime_error("Floor registration failed");
        sim.setCommandAccess(SystemAccess::named("transmute.commands").readResource<Lab>()
            .read<Mass, Bounce, tx::Lease<Mass>>().write<Access, Slot, Material, Reading, motion::ProjectileState>());
        sim.addSystem(SystemAccess::named("transmute.plate_and_flight").stage("motion")
            .readResource<Lab, world::SpatialWorld>().read<Material>()
            .write<Plate, Reading, motion::ProjectileState>(), [](Simulation& current) {
                auto& w = current.world();
                const auto& lab = *w.resourceConst<Lab>();
                auto& plate = w.get<Plate>(lab.plate);
                plate.pressed = w.tryGetConst<Material>(lab.coin)->mass >= plate.threshold;
                auto& ball = w.get<motion::ProjectileState>(lab.ball);
                if (!ball.alive) return;
                motion::ProjectileConfig config;
                config.gravity = Real::fromRatio(981, 100);
                config.retention = w.tryGetConst<Material>(lab.floor)->rebound;
                config.radius = kRadius;
                config.maxBounces = 24;
                const auto step = motion::stepProjectile(config, ball,
                    *w.resourceConst<world::SpatialWorld>(), current.dt());
                if (step.impact && ball.velocity.y < Real::fromRatio(1, 2)) ball.alive = false;
                auto& peak = w.get<Reading>(lab.ball).peak;
                if (ball.bounces) peak = fxMax(peak, ball.position.y - kRadius);
            });
        // Expire at the next command boundary so same-tick requests see unlocked slots.
        sim.addSystem(SystemAccess::named("transmute.expire").stage("cleanup")
            .write<Slot, Material>(), [](Simulation& current) {
                tx::advance<Bounce>(current.world(), current.tick() + 1);
            });
    }
    void applyCommand(Simulation& sim, const Command& cmd) {
        if (cmd.player != 1 || cmd.tick != sim.tick() || cmd.flags || !cmd.args.empty() ||
            !cmd.units.empty() || cmd.target.valid()) return;
        auto& w = sim.world();
        const auto& lab = *w.resourceConst<Lab>();
        if (cmd.type == MassSwap) {
            (void)tx::exchange<Mass>(w, lab.weight, lab.coin);
        } else if (cmd.type == SpringSwap) {
            tx::Transfer exchange{lab.spring, lab.floor, {}, cmd.seq};
            if (tx::leaseExchange<Bounce>(w, exchange, sim.tick(), kDuration) == tx::Result::Allowed)
                drop(w, lab);
        } else if (cmd.type == Drop) {
            drop(w, lab);
        } else if (cmd.type == Reset) {
            const auto sequence = w.get<Slot>(lab.spring).sequence;
            if (sequence) (void)tx::cancel<Bounce>(w, lab.spring, sequence);
            if (w.get<Material>(lab.coin).mass != 1_fx) (void)tx::exchange<Mass>(w, lab.weight, lab.coin);
            drop(w, lab);
        }
    }
    int result(Simulation&) { return 0; }
    void hashState(Simulation&, Hasher&) {}
};

std::unique_ptr<Simulation> runtime;
flow::InputFlow ui;
}

DEMO_API int initialize() {
    if (runtime) return 1;
    SimConfig cfg;
    cfg.inputDelayTicks = 0;
    cfg.tickRate = kRate;
    cfg.recordCommands = false;
    runtime = std::make_unique<Simulation>(cfg, std::make_unique<Demo>());
    runtime->setup(Json::object(), Json::object());
    flow::InputContext panel{"Transmute.Panel"};
    if (!ui.defineAction({"Activate", flow::ValueType::Boolean})) return 0;
    for (auto key : {flow::Control{flow::Device::Keyboard, int(platform::Key::Enter)},
                     flow::Control{flow::Device::Keyboard, int(platform::Key::Space)},
                     flow::Control{flow::Device::MouseButton, 0}, flow::Control{flow::Device::Touch, 0}})
        panel.bind("Activate", key, {}, {flow::Trigger::pressed()});
    return ui.registerContext(panel) && ui.activateContext("Transmute.Panel");
}
DEMO_API void cancelInput() { ui.cancelAll(); }
DEMO_API void pulse(int device, int widget) {
    // The browser reports a completed widget activation and its input family.
    // InputFlow controls the trigger. Only a semantic command leaves this layer.
    if (!runtime || widget < 0 || widget > 3 || device < 0 || device > 3) return;
    const flow::Control channels[]{{flow::Device::MouseButton, 0}, {flow::Device::Touch, 0},
        {flow::Device::Keyboard, int(platform::Key::Enter)}, {flow::Device::Keyboard, int(platform::Key::Space)}};
    const uint16_t actions[]{MassSwap, SpringSwap, Drop, Reset};
    ui.setControl(channels[device], 1);
    for (const auto& event : ui.update(0.0f)) {
        if (event.action == "Activate" && event.phase == flow::Phase::Triggered) {
            Command cmd;
            cmd.type = actions[widget]; cmd.player = 1;
            runtime->submit(std::move(cmd));
        }
    }
    ui.setControl(channels[device], 0);
    ui.update(0.0f);
}
DEMO_API void tick() { runtime->step(); }
DEMO_API double readLab(int field) {
    const auto& w = runtime->world();
    const auto& lab = *w.resourceConst<Lab>();
    const auto& ball = *w.tryGetConst<motion::ProjectileState>(lab.ball);
    switch (field) {
        case 0: return w.tryGetConst<Material>(lab.coin)->mass.toDouble();
        case 1: return w.tryGetConst<Material>(lab.weight)->mass.toDouble();
        case 2: return w.tryGetConst<Plate>(lab.plate)->pressed;
        case 3: return w.tryGetConst<Material>(lab.floor)->rebound.toDouble();
        case 4: return w.tryGetConst<Material>(lab.spring)->rebound.toDouble();
        case 5: return (ball.position.y - kRadius).toDouble();
        case 6: return w.tryGetConst<Reading>(lab.ball)->peak.toDouble();
        case 7: {
            const auto expiry = w.tryGetConst<Slot>(lab.spring)->expires;
            return expiry > runtime->tick() ? (expiry - runtime->tick()) / double(kRate) : 0;
        }
        default: return 0;
    }
}

#ifndef __EMSCRIPTEN__
int main() {
    AIVERSE_TEST_CHECK(initialize());
    runtime->setAccessAudit(true);
    for (int i = 0; i < 120; ++i) tick();
    AIVERSE_TEST_CHECK(readLab(0) == 1 && readLab(1) == 9 && !readLab(2));
    AIVERSE_TEST_CHECK(readLab(6) > 0.06 && readLab(6) < 0.2);
    pulse(0, 0); tick();
    AIVERSE_TEST_CHECK(readLab(0) == 9 && readLab(1) == 1 && readLab(2));
    pulse(1, 1); tick();
    AIVERSE_TEST_CHECK(readLab(3) > 0.89 && readLab(4) < 0.21);
    for (int i = 1; i < 120; ++i) tick();
    AIVERSE_TEST_CHECK(readLab(6) > 2.2 && readLab(6) < 2.6);
    pulse(2, 1); tick();
    AIVERSE_TEST_CHECK(readLab(7) < 4);
    for (int i = 121; i < 360; ++i) tick();
    AIVERSE_TEST_CHECK(readLab(3) < 0.21 && !readLab(7));
    pulse(2, 1); tick();
    pulse(3, 3); tick();
    AIVERSE_TEST_CHECK(!readLab(2) && !readLab(7) && readLab(0) == 1);
    AIVERSE_TEST_CHECK(runtime->accessViolations().empty());
    std::cout << "TRANSMUTE mass, plate, rebound, slot expiry, reset and ECS access checks passed\n";
}
#endif
