// A match while the game layer in Fledge has it.
#include "engine/game/fledge/MatchSession.h"
#include "engine/core/Hash.h"
#include "engine/core/WorkerPool.h"
#include "engine/game/ComputerPlayer.h"
#include "engine/game/GameCore.h"
#include "engine/game/Script.h"
#include "engine/game/fledge/MatchCrossing.h"
#include "engine/game/fledge/generated/nemi_game_fdg.h"
#include "engine/sim/HostSystems.h"
#include "engine/world/nereid/NereidSphereInteractions.h"
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <bit>
#include <cstring>
#include <exception>
#include <memory>
#include <stdexcept>
#include <string>

namespace nemi::game {
namespace {

int64_t bitsOf(Real v) {
    return std::bit_cast<int64_t>(v);
}

// The operations of the function that nemi_game_fdg_match gives.
enum Operation { Load = 0, RunSystem = 1, RunCommand = 2, Think = 3, Save = 4, CopyOut = 5, Refresh = 6, Call = 7,
                 LoadScripts = 8, SaveScripts = 9, LoadEffects = 10 };
// What Fledge asks of scripts and native modules (engine/fledge/game/script.fdg).
enum Ask { Damage, AllowCast, AllowCommand, ScriptCommand, Standard, AllowBuild, AllowTrain, Action, AllowNamed, HasFunction, QueueEffect, Condition, ModuleCommand, ModuleFilter, Sight };

// crossing.give_str packs eight bytes per word, including embedded zeroes in canonical script state.
void giveText(std::vector<int64_t>& out, const std::string& text) {
    out.push_back(int64_t(text.size()));
    for (size_t i = 0; i < text.size(); i += 8) {
        uint64_t word = 0;
        for (size_t k = 0; k < 8 && i + k < text.size(); ++k) word |= uint64_t(uint8_t(text[i + k])) << (8 * k);
        out.push_back(int64_t(word));
    }
}

std::string textFrom(MatchReader& in) {
    std::string s(size_t(in.next()), '\0');
    for (size_t at = 0; at < s.size(); at += 8) { const uint64_t v = uint64_t(in.next()); for (size_t k = 0; k < 8 && at + k < s.size(); ++k) s[at + k] = char(v >> (8 * k)); }
    return s;
}
Entity entityFrom(MatchReader& in) { return Entity::fromPacked(uint64_t(in.next())); }
Real realFrom(MatchReader& in) { return matchReal(in.next()); }
Vec3 pointFrom(MatchReader& in) { const Real x = realFrom(in), y = realFrom(in); return {x, y, realFrom(in)}; }

Command commandFrom(MatchReader& in, size_t end) {
    Command c;
    c.tick = uint32_t(in.next()); c.player = uint8_t(in.next()); c.flags = decltype(c.flags)(in.next()); c.type = decltype(c.type)(in.next()); c.seq = decltype(c.seq)(in.next());
    c.target = entityFrom(in); c.point = pointFrom(in); c.param = in.next();
    for (int64_t n = in.next(); n > 0; --n) c.units.push_back(entityFrom(in));
    while (in.at < end) c.args.push_back(decltype(c.args)::value_type(in.next()));
    return c;
}

// A command as `_sent` in nemi_game_fdg.fdg writes it.
Command sentFrom(MatchReader& in) {
    Command c;
    c.player = uint8_t(in.next()); c.flags = decltype(c.flags)(in.next()); c.type = decltype(c.type)(in.next());
    c.target = entityFrom(in); c.point = pointFrom(in); c.param = in.next();
    for (int64_t n = in.next(); n > 0; --n) c.units.push_back(entityFrom(in));
    for (int64_t n = in.next(); n > 0; --n) c.args.push_back(decltype(c.args)::value_type(in.next()));
    return c;
}

class Session {
public:
    explicit Session(Simulation& s) : sim(s), core(s.module().as<GameCore>()) {
        // Adjacent loans usually transfer the same pools. Keep only a size
        // hint per thread, never the state of a prior match or a borrowed pointer.
        static thread_local size_t words = 0, sections = 0;
        had.w.reserve(words);
        had.cuts.reserve(sections);
        giveMatch(had, sim);
        words = std::min<size_t>(had.w.size() + had.w.size() / 8, 131072);
        sections = had.cuts.size();
        memory.reset(nemi_game_fdg_memory_new(int64_t(had.w.size()) * 32));
        if (!memory) throw std::bad_alloc();
        const auto* scripts = core.scripts();
        Inside in(memory.get());
        match = nemi_game_fdg_match(scripts ? int(scripts->hooks()) | (scripts->hasUserScripts() ? 1 << 30 : 0) : 0, scripts ? int(scripts->ownStandard()) : 255, int(core.native().hooks()),
            {[](void* me, int32_t what, void* at, int64_t n) { return static_cast<Session*>(me)->host(what, static_cast<int64_t*>(at), size_t(n)); }, this});
        call(Load, 0, had.w.data(), int64_t(had.w.size()));
        loadScripts();
    }
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    int64_t run(int what, int64_t a, const void* at, int64_t n) {
        Inside in(memory.get());
        if (what == RunSystem && a == int(MatchSystem::ScriptTick) && scriptHost) {
            MatchArgs pending;
            scriptHost->takeFledgeEffects(pending);
            if (!pending.w.empty() && call(LoadEffects, 0, pending.w.data(), int64_t(pending.w.size())) != 1)
                throw std::logic_error("inconsistent Fledge effect queue");
        }
        return call(what, a, at, n);
    }
    // What the last operation left: of Save, or of Call.
    std::unique_ptr<int64_t[]> copyOut(int64_t n) {
        // Both transfer.write and the flat reply copy fill every word.
        auto out = std::make_unique_for_overwrite<int64_t[]>(size_t(n));
        Inside in(memory.get());
        call(CopyOut, 0, out.get(), n);
        return out;
    }
    // C++ gets what Fledge did. The commands that were sent stay here.
    void bring() {
        // CopyOut shares one result slot with Save, so take a private copy before the regular transfer.
        const auto count = scriptHost ? run(SaveScripts, 0, nullptr, 0) : 0;
        if (scriptHost && count < 4) throw std::logic_error("incomplete script state");
        const auto scripts = scriptHost ? copyOut(count) : nullptr;
        const auto n = run(Save, 0, nullptr, 0);
        const auto out = copyOut(n);
        MatchReader in;
        in.size = size_t(out[0]); in.sections = size_t(out[1]); in.cuts = out.get() + 2; in.w = in.cuts + in.sections; in.had = &had;
        if (in.sections != had.cuts.size()) throw std::logic_error("the game layer gives back other sections of a match");
        takeMatch(in, sim);
        if (scripts) takeScripts(scripts.get(), size_t(count));
        floatShips();
        sent.insert(sent.end(), out.get() + 2 + in.sections + in.size, out.get() + n);
    }
    // Ships that came to a planet with water: their probes are components that only C++ has yet.
    void floatShips() {
        World& w = sim.world();
        if (!w.count<lib::nereid::WaterSphereComponent>()) return;
        const auto& types = core.rules().types;
        std::vector<Entity> ships;
        std::as_const(w).eachExistingConst<Unit>([&](Entity e, const Unit& u) {
            if ((types[u.type].layer & kLayerNaval) && !w.has<lib::nereid::WaterProbeComponent>(e)) ships.push_back(e);
        });
        for (Entity e : ships) lib::nereid::attachSphereWaterActor(w, e);
    }
    static void back(Simulation&, void* me) { static_cast<Session*>(me)->bring(); }

    std::vector<int64_t> sent;

private:
    struct Inside {   // the memory of the match is the one in use
        fl_memory* before;
        explicit Inside(fl_memory* m) : before(nemi_game_fdg_memory_use(m)) {}
        ~Inside() { nemi_game_fdg_memory_use(before); }
    };
    int64_t call(int what, int64_t a, const void* at, int64_t n) {
        const int64_t r = match.fn(match.ctx, what, a, const_cast<void*>(at), n);
        if (thrown) std::rethrow_exception(std::exchange(thrown, nullptr));
        if (const char* e = nemi_game_fdg_error()) throw std::runtime_error(std::string("game layer: ") + e);
        return r;
    }

    // Called with this session's arena active, also after nested native commands.
    void loadScripts() {
        scriptHost = core.scripts();
        if (!scriptHost || scriptHost->fledgeRules().empty()) { scriptHost = nullptr; return; }
        const auto* store = sim.world().resourceConst<ScriptStore>();
        if (!store) { scriptHost = nullptr; return; } // setup can borrow the match before ScriptEngine::load
        const auto& token = scriptHost->fledgeRules();
        std::vector<int64_t> words;
        const bool sendData = token == "fledge:bench";
        const auto& world = sim.world();
        const auto dataCount = sendData ? world.countExisting<ScriptData>() : 0;
        words.reserve(6 + token.size() / 8 + store->state.size() / 8 + store->disabled.size() +
                      (sendData ? 1 + dataCount * 12 : 0)); // size hint for x, z, hp rows
        giveText(words, token);
        giveText(words, store->state);
        words.push_back(store->started);
        words.push_back(int64_t(store->disabled.size()));
        words.insert(words.end(), store->disabled.begin(), store->disabled.end());
        if (sendData) {
            words.push_back(int64_t(dataCount));
            world.eachExistingConst<ScriptData>([&](Entity e, const ScriptData& data) {
                words.push_back(int64_t(e.packed()));
                giveText(words, data.blob);
            });
        }
        if (!call(LoadScripts, 0, words.data(), int64_t(words.size())))
            throw std::logic_error("inconsistent Fledge rule state");
    }

    void takeScripts(const int64_t* words, size_t count) {
        MatchReader in;
        in.w = words;
        auto require = [&](bool ok) {
            if (!ok) throw std::logic_error("invalid script state from the game layer");
        };
        auto text = [&] {
            require(in.at < count && words[in.at] >= 0 && (uint64_t(words[in.at]) + 7) / 8 < count - in.at);
            return textFrom(in);
        };
        auto state = text();
        require(count - in.at >= 3);
        const bool started = in.next() != 0;
        const auto length = size_t(in.next());
        require(length < count - in.at);
        const auto* disabled = words + in.at;
        in.at += length;
        auto& world = sim.world();
        const auto* store = world.resourceConst<ScriptStore>();
        require(store != nullptr);
        if (state != store->state || started != store->started ||
            !std::equal(store->disabled.begin(), store->disabled.end(), disabled, disabled + length)) {
            auto* target = world.resource<ScriptStore>(); // COW only when the authoritative data changed
            target->state = std::move(state);
            target->started = started;
            target->disabled.assign(disabled, disabled + length);
        }
        for (auto left = in.next(); left > 0; --left) {
            require(count - in.at >= 3);
            const bool wrong = in.next() != 0;
            const auto tick = uint32_t(in.next());
            scriptHost->fledgeLog(wrong, tick, text());
        }
        if (scriptHost->fledgeRules() == "fledge:bench") {
            require(in.at < count);
            const auto rows = size_t(in.next());
            require(rows <= (count - in.at) / 2);
            // Lua pushData creates components on first touch. Keep data_dirty order:
            // saves and the checksum iterate the dense ScriptData pool.
            for (size_t i = 0; i < rows; ++i) {
                require(count - in.at >= 2);
                const auto e = entityFrom(in);
                require(world.alive(e));
                const auto* old = world.tryGetConst<ScriptData>(e);
                if constexpr (std::endian::native == std::endian::little) {
                    // A stationary unit often writes identical data. Avoid allocating or detaching a COW pool.
                    if (old && int64_t(old->blob.size()) == words[in.at]) {
                        const auto span = 1 + (old->blob.size() + 7) / 8;
                        require(span <= count - in.at);
                        if (!std::memcmp(old->blob.data(), words + in.at + 1, old->blob.size())) {
                            in.at += span;
                            continue;
                        }
                    }
                }
                auto blob = text();
                if (old && old->blob == blob) continue;
                Hasher hash;
                hash.bytes(blob.data(), blob.size());
                auto& data = old ? world.get<ScriptData>(e) : world.add<ScriptData>(e);
                data.blob = std::move(blob);
                data.hash = hash.value();
                data.serial = 0; // Lua VM cache stamp, excluded from saves and hashes
            }
        }
        require(in.at == count);
    }

    // A script or a native module works on the match of C++: that gets what Fledge did, and Fledge what they did.
    int64_t host(int what, int64_t* w, size_t n) noexcept {
        MatchReader in; in.w = w;
        auto* scripts = core.scripts();
        try {
            if (what == HasFunction) return scripts && scripts->hasFunction(textFrom(in));
            if (what == QueueEffect) { if (scripts) queueEffect(*scripts, in, n); return 1; }
            const auto me = sim.pauseLoan();
            if (what == Sight) {   // of the characters only the host knows, Fledge changes nothing of theirs
                struct Again { Simulation& sim; const decltype(me)& held; ~Again() { sim.lend(held, back); } } again{sim, me};
                const auto slot = size_t(in.next());
                const auto characters = core.systems()->characters(sim);
                return core.systems()->lineClear(pointFrom(in), characters.at(slot - 1).pos + Vec3{Real{}, Real::fromInt(1), Real{}});
            }
            struct Stay { Simulation& sim; bool had; ~Stay() { sim.setMayStayLent(had); } } stay{sim, sim.setMayStayLent(false)};
            bring();
            const int64_t answer = asked(what, w, in, n);
            sim.settle();   // what they asked of the game layer in turn
            had.w.clear();
            had.cuts.clear();
            giveMatch(had, sim);
            call(Refresh, 0, had.w.data(), int64_t(had.w.size()));
            loadScripts();
            sim.lend(me, back);
            return answer;
        } catch (...) {   // it goes on when Fledge has returned
            if (!thrown) thrown = std::current_exception();
            return 0;
        }
    }
    static void queueEffect(ScriptEngine& scripts, MatchReader& in, size_t n) {
        const auto* args = reinterpret_cast<const Json*>(intptr_t(in.next()));
        const auto fn = textFrom(in);
        const bool inlineJson = !args && !scripts.fledgeRules().empty();
        auto json = inlineJson ? textFrom(in) : std::string{};
        EffectCtx c;
        c.caster = entityFrom(in); c.target = entityFrom(in); c.budgetEnt = entityFrom(in);
        c.owner = uint8_t(in.next()); c.sourceType = uint16_t(in.next()); c.depth = int(in.next()); c.group = uint32_t(in.next()); c.budgetDef = int16_t(in.next());
        c.scale = realFrom(in); c.areaRadius = realFrom(in); c.point = pointFrom(in); c.origin = pointFrom(in);
        std::vector<Entity> targets; while (in.at < n) targets.push_back(entityFrom(in));
        if (inlineJson) scripts.queueFledgeEffect(fn, std::move(json), c, std::move(targets));
        else scripts.queueEffect(fn, args, c, std::move(targets));
    }
    int64_t asked(int what, int64_t* w, MatchReader& in, size_t n) {
        if (what == ModuleCommand) { core.native().command(core, sim, commandFrom(in, n)); return 1; }
        if (what == ModuleFilter) {
            auto c = commandFrom(in, n);
            if (!core.native().filterCommand(core, sim, c)) return 0;
            const size_t units = std::min(c.units.size(), size_t(w[10]));   // a module may only take units away
            w[2] = int64_t(c.flags); w[3] = int64_t(c.type); w[5] = int64_t(c.target.packed());
            w[6] = bitsOf(c.point.x); w[7] = bitsOf(c.point.y); w[8] = bitsOf(c.point.z); w[9] = int64_t(c.param); w[10] = int64_t(units);
            for (size_t k = 0; k < units; ++k) w[11 + k] = int64_t(c.units[k].packed());
            return 1;
        }
        auto* scripts = core.scripts();
        if (!scripts) return 1;
        switch (what) {
            case Damage: { const auto t = entityFrom(in), s = entityFrom(in); const auto o = uint8_t(in.next()); const auto a = realFrom(in); return bitsOf(scripts->beforeDamage(sim, t, s, o, a, uint16_t(in.next()))); }
            case AllowCast: { const int k = int(in.next()); const auto c = entityFrom(in), t = entityFrom(in); return scripts->allowCast(sim, c, k, t, pointFrom(in)); }
            case AllowCommand: return scripts->allowCommand(sim, commandFrom(in, n));
            case ScriptCommand: scripts->runCommand(sim, commandFrom(in, n)); return 1;
            case Standard: {
                const auto f = StdFn(in.next());
                if (n > 2) { const int64_t a = in.next(), b = in.next(); scripts->callStd(sim, f, {a, b}); } else scripts->callStd(sim, f);
                return 1;
            }
            case AllowBuild: { const auto p = uint8_t(in.next()); const auto t = uint16_t(in.next()); const auto at = pointFrom(in); return scripts->allowBuild(sim, p, t, at, entityFrom(in)); }
            case AllowTrain: { const auto p = uint8_t(in.next()); const auto t = uint16_t(in.next()); return scripts->allowTrain(sim, p, t, entityFrom(in)); }
            case Action: case Condition: {   // of a trigger: its arguments are an object here, or made in Fledge and come as text
                const auto* args = reinterpret_cast<const Json*>(intptr_t(in.next()));
                const auto p = uint8_t(in.next()); const auto u = entityFrom(in); const auto at = pointFrom(in);
                const auto fn = textFrom(in), trigger = textFrom(in), own = textFrom(in);
                const Json made = args ? Json() : Json::parse(own);
                if (what == Condition) return scripts->callCondition(sim, fn, args ? *args : made, p, u, at);
                scripts->callAction(sim, fn, args ? *args : made, p, u, at, trigger);
                return 1;
            }
            case AllowNamed: { const auto p = uint8_t(in.next()); const auto fn = textFrom(in); return scripts->allowNamed(sim, fn, p, textFrom(in)); }
        }
        throw std::logic_error("the game layer asks something unknown");
    }

    Simulation& sim;
    GameCore& core;
    ScriptEngine* scriptHost = nullptr;
    std::unique_ptr<fl_memory, decltype(&nemi_game_fdg_memory_free)> memory{nullptr, nemi_game_fdg_memory_free};
    decltype(nemi_game_fdg_match(0, 0, 0, {})) match{};
    MatchWords had;   // the match as Fledge got it last
    std::exception_ptr thrown;
};

// The match in Fledge, lent for this if it is not there yet.
template <class F> auto onLoan(Simulation& sim, F&& work) {
    std::shared_ptr<Session> held;
    if (!sim.lentTo()) { held = std::make_shared<Session>(sim); sim.lend(held, Session::back); }
    auto& session = *static_cast<Session*>(sim.lentTo());
    struct Failed { Simulation& sim; bool yes = true; ~Failed() { if (yes) sim.pauseLoan(); } } failed{sim};   // C++ keeps the match as it was
    auto result = work(session);
    failed.yes = false;
    if (!sim.mayStayLent()) sim.settle();
    return result;
}

}   // namespace

Real matchReal(int64_t bits) {
    return std::bit_cast<Real>(bits);
}
MatchArgs& MatchArgs::add(Real v) { w.push_back(bitsOf(v)); return *this; }
MatchArgs& MatchArgs::text(const std::string& v) { giveText(w, v); return *this; }

uint64_t runMatchSystem(Simulation& sim, MatchSystem system) {
    // RunSystem has no data buffer. The count is the current number of helpers.
    const auto* pool = sim.workers();
    return uint64_t(onLoan(sim, [&](Session& s) { return s.run(RunSystem, int(system), nullptr, pool ? int64_t(pool->workerCount()) : 0); }));
}

void runMatchCommand(Simulation& sim, const Command& c) {
    MatchArgs a;
    a.add(int64_t(c.tick)).add(int64_t(c.player)).add(int64_t(c.flags)).add(int64_t(c.type)).add(int64_t(c.seq)).add(c.target).add(c.point).add(int64_t(c.param)).add(int64_t(c.units.size()));
    for (const auto& e : c.units) a.add(e);
    a.w.insert(a.w.end(), c.args.begin(), c.args.end());
    onLoan(sim, [&](Session& s) { return s.run(RunCommand, 0, a.w.data(), int64_t(a.w.size())); });
}

int64_t callMatch(Simulation& sim, MatchCall what, const MatchArgs& args, std::vector<int64_t>* more) {
    auto invoke = [&](Session& s) {
        const auto n = s.run(Call, int(what), args.w.data(), int64_t(args.w.size()));
        const auto out = s.copyOut(n);
        if (more) more->assign(out.get() + 1, out.get() + n);
        return out[0];
    };
    // A report only reads the snapshot. Never write the serialized copy back over native project state.
    if (what == MatchCall::HeadlessReport && !sim.lentTo()) {
        Session snapshot(sim);
        return invoke(snapshot);
    }
    return onLoan(sim, invoke);
}

void thinkInMatch(Simulation& sim, uint8_t player) {
    std::vector<int64_t> sent;
    {
        const auto session = std::make_shared<Session>(sim);
        const int64_t seed = 0;   // the seat has its state already
        sim.lend(session, Session::back);
        try { session->run(Think, player, &seed, 1); } catch (...) { sim.pauseLoan(); throw; }
        sim.settle();
        sent = std::move(session->sent);
    }
    MatchReader in; in.w = sent.data();
    while (in.at < sent.size()) sim.submit(sentFrom(in));
}

bool readSentCommand(const std::vector<int64_t>& words, Command& out) {
    if (words.empty()) return false;
    MatchReader in; in.w = words.data();
    out = sentFrom(in);
    return true;
}

std::string readMatchText(const std::vector<int64_t>& words) {
    MatchReader in; in.w = words.data();
    return textFrom(in);
}

}   // namespace nemi::game
