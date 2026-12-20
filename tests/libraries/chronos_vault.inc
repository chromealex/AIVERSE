// A second native host. Both real and replayed actions use the same motor
// and the same exclusive lever owner. Only the player can open the vault.
namespace vault {
struct Walker {
    Vec3 position{};
    MotionState motion;
    Vec2 wish{};
};
struct Lock {
    Entity left{}, right{};
    uint32_t openedAt = UINT32_MAX;
};
void io(Archive& ar, Walker& w) { ar(w.position, w.motion, w.wish); }
void io(Archive& ar, Lock& v) { ar(v.left, v.right, v.openedAt); }
constexpr uint16_t move = 45110, grip = 45111, open = 45112;

struct VaultHost {
    std::string name() const { return "chronos-vault"; }
    void setup(Simulation& sim, const Json&, const Json&) {
        sim.registerPersistentComponent<Walker>("vault.walker");
        sim.registerPersistentComponent<Lock>("vault.lock");
        const auto actions = SystemAccess::named("vault.controls").write<Lock, Walker>().read<ChronosClip>();
        sim.setCommandAccess(chronosCommandAccess().include(actions));
        addChronosPlayback(sim, apply, actions);
        sim.addSystem(SystemAccess::named("vault.motor").write<Walker>().stage("motion"),
            [](Simulation& current) {
                current.world().eachExisting<Walker>([&](Entity, Walker& walker) {
                    const auto step = stepMotion({}, walker.motion, {walker.wish, true},
                                                 current.tick(), current.dt());
                    AIVERSE_TEST_CHECK(step);
                    walker.position += step->velocity * current.dt();
                    walker.wish = {};
                });
            });
        addChronosCleanup(sim, release, SystemAccess::named("vault.release").write<Lock>());
    }
    static void release(Simulation& sim, Entity who) {
        sim.world().eachExisting<Lock>([&](Entity, Lock& v) {
            if (v.left == who) v.left = {};
            if (v.right == who) v.right = {};
        });
    }
    static bool apply(Simulation& sim, const Command& cmd) {
        if (cmd.units.size() != 1 || cmd.player != 1 || cmd.tick != sim.tick()) return false;
        auto& world = sim.world();
        const auto who = cmd.units.front();
        auto* walker = world.tryGet<Walker>(who);
        auto* lock = world.tryGet<Lock>(cmd.target);
        if (!walker || !lock) return false;
        if (cmd.type == move) {
            walker->wish = {1_fx, {}};
            return true;
        }
        if (cmd.type == grip && (cmd.param == 0 || cmd.param == 1)) {
            auto& handle = cmd.param == 0 ? lock->left : lock->right;
            if (handle.valid() || walker->position.x <= Real{}) return false;
            handle = who;
            return true;
        }
        const auto* clip = world.tryGetConst<ChronosClip>(who);
        if (cmd.type != open || !clip || clip->actor.valid() || lock->openedAt != UINT32_MAX ||
            lock->right != who || !world.alive(lock->left) || lock->left == who) return false;
        lock->openedAt = sim.tick();
        return true;
    }
    void applyCommand(Simulation& sim, const Command& cmd) {
        if (apply(sim, cmd) && cmd.type != open) (void)captureChronosAction(sim, cmd);
    }
    void hashState(Simulation&, Hasher&) {}
    bool serializeState(Simulation&, Archive& a) { return a.ok(); }
    int result(Simulation&) { return 0; }
};

void exercise() {
    SimConfig cfg;
    cfg.inputDelayTicks = 0;
    Simulation sim(cfg, std::make_unique<VaultHost>());
    setup(sim);
    auto& w = sim.world();
    const auto source = w.create(), vault = w.create();
    w.add<Walker>(source);
    w.add<Lock>(vault);
    AIVERSE_TEST_CHECK(beginChronosRecording(sim, source, 1));
    for (int i = 0; i != 4; ++i) issue(sim, source, vault, move);
    const auto walked = w.get<Walker>(source).position.x;
    AIVERSE_TEST_CHECK(walked > Real{});
    issue(sim, source, vault, grip);
    for (int i = 0; i != 4; ++i) sim.step();
    VaultHost::release(sim, source);
    const auto a = spawnChronosDouble(sim, source, 1, 2);
    const auto b = spawnChronosDouble(sim, source, 1, 2);
    AIVERSE_TEST_CHECK(w.alive(a) && w.alive(b) && a.packed() < b.packed());
    AIVERSE_TEST_CHECK(!beginChronosRecording(sim, b, 1));
    AIVERSE_TEST_CHECK(!spawnChronosDouble(sim, source, 1, 2).valid());
    w.add<Walker>(a);
    w.add<Walker>(b);
    // Deliberately invert dense order before the contention tick.
    auto copy = w.get<ChronosClip>(a);
    w.remove<ChronosClip>(a);
    w.add<ChronosClip>(a, std::move(copy));
    for (int i = 0; i != 4; ++i) sim.step();
    AIVERSE_TEST_CHECK(w.get<Walker>(a).position.x == walked && w.get<Walker>(b).position.x == walked);
    SimSnapshot contest;
    sim.saveState(contest);
    issue(sim, source, vault, grip);
    AIVERSE_TEST_CHECK(w.get<Lock>(vault).left == source);
    sim.loadState(contest);
    sim.step();
    AIVERSE_TEST_CHECK(w.get<Lock>(vault).left == a);
    SimSnapshot held;
    sim.saveState(held);
    AIVERSE_TEST_CHECK(!cancelChronosDouble(sim, source, a, 2));
    AIVERSE_TEST_CHECK(!cancelChronosDouble(sim, b, a, 1));
    AIVERSE_TEST_CHECK(cancelChronosDouble(sim, source, a, 1));
    AIVERSE_TEST_CHECK(!cancelChronosDouble(sim, source, a, 1));
    sim.step();
    AIVERSE_TEST_CHECK(!w.alive(a) && w.alive(b) && !w.get<Lock>(vault).left.valid());
    sim.loadState(held);
    const auto bytes = sim.serialize();
    Simulation restored(cfg, std::make_unique<VaultHost>());
    setup(restored);
    AIVERSE_TEST_CHECK(!bytes.empty() && restored.deserialize(bytes));
    const auto expectedTick = sim.tick() + 1;
    for (auto* run : {&sim, &restored}) {
        Command c;
        c.type = grip;
        c.player = 1;
        c.units = {source};
        c.target = vault;
        c.param = 1;
        c.tick = run->tick();
        run->submit(c);
        run->step();
        issue(*run, source, vault, open);
        AIVERSE_TEST_CHECK(run->world().get<Lock>(vault).openedAt == expectedTick);
        run->step();
        run->step();
        const auto& lock = run->world().get<Lock>(vault);
        AIVERSE_TEST_CHECK(!lock.left.valid() && lock.right == source);
        AIVERSE_TEST_CHECK(!run->world().alive(a) && !run->world().alive(b));
        AIVERSE_TEST_CHECK(run->accessViolations().empty());
    }
    AIVERSE_TEST_CHECK(sim.checksum() == restored.checksum());
    std::cout << "CHRONOS second host, motion, deterministic contention, cancellation and vault reload passed\n";
}
} // namespace vault
