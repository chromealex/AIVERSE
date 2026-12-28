// Bunker Wars computer player: the controller loop (AIBase.Update / AI6.Update), the per-map custom factories (AI6Map17005,
// AI6Map11001), AI6ActionDetector, defeat conditions and the bot save state. What AI6 decides is in fledge/ranks.fdg. Port of MW2Data/Gameplay/Battle/Modules/AIModule;
// float maths became Fixed, "#AI6FIX" notes mark where a BW crash path (division by zero, -1 routes) is guarded.
#include "BwAIInternal.h"
#include "engine/core/Archive.h"
#include "engine/game/ComputerPlayer.h"

namespace nemi::game {

namespace {
constexpr Real kOne = Real::fromInt(1);

BwMode modeOf(BwAI::Ctx& c) {
    if (!c.cfg.modeAuto) return c.cfg.mode;
    for (auto& p : c.world().pts) { if (p.dom) return BwMode::Domination; if (p.koth) return BwMode::KingOfTheHill; }
    return BwMode::Standard;
}
} // namespace

Real BwImpl::calcTimeout(Ctx& c) {
    const BwProfile& p = c.prof;
    if (p.algorithm != BwAlgo::AI6) return kOne + c.ai.rng_.unit() * 2;
    const Real avg = p.ignoreAverageActionTime ? Real{} : c.ai.avgActionTime_;
    if (avg == Real{}) return p.minDelay + (p.maxDelay - p.minDelay) / 2;
    return fxClamp(avg, p.minDelay, p.maxDelay);
}

// ---- AI6ActionDetector: how often the fastest non-bot player acts (sends / upgrades), averaged over 15 s windows
void BwImpl::actionDetector(Ctx& c) {
    BwAI& ai = c.ai;
    const auto& cmds = c.sim.executedCommands();
    if (ai.cmdCursor_ > cmds.size()) ai.cmdCursor_ = cmds.size();
    if (ai.actionCounts_.size() < 256) ai.actionCounts_.assign(256, 0);
    for (; ai.cmdCursor_ < cmds.size(); ++ai.cmdCursor_) {
        const Command& cmd = cmds[size_t(ai.cmdCursor_)];
        if (cmd.player == c.me() || (cmd.type != kCmdSend && cmd.type != kCmdUpgrade)) continue;
        if (std::find(c.cfg.botSlots.begin(), c.cfg.botSlots.end(), int(cmd.player)) != c.cfg.botSlots.end()) continue;
        // The local host drives these seats. Remote input arrives only as commands.
        if (c.sim.world().has<ComputerPlayerState>(c.sim.playerEntity(cmd.player))) continue;
        ++ai.actionCounts_[cmd.player];
    }
    const Real period = Real::fromInt(15);
    ai.actionClock_ += c.dt;
    if (ai.actionClock_ < period) return;
    Real best = kBwInf;
    for (int n : ai.actionCounts_) if (n > 0) best = fxMin(best, period / int64_t(n));
    if (best < kBwInf) {
        ai.avgActionTime_ = ai.lastAvgActionTime_ > Real{} ? (ai.lastAvgActionTime_ + best) / 2 : best;
        ai.lastAvgActionTime_ = best;
    } else ai.avgActionTime_ = ai.lastAvgActionTime_ = Real{};
    ai.actionClock_ = Real{};
    std::fill(ai.actionCounts_.begin(), ai.actionCounts_.end(), 0);
}

// ---- AI6Worker.Update: structured attacks wait so all groups arrive together
void BwImpl::ai6Worker(Ctx& c) {
    BwAI& ai = c.ai;
    if (ai.deferred_.empty()) return;
    BwWorld& W = c.world();
    for (auto& d : ai.deferred_) {
        if (d.dead) continue;
        d.left -= c.dt;
        if (d.left > Real{}) continue;
        const int s = W.pointOf(d.from), t = W.pointOf(d.to);
        const bool ok = s >= 0 && t >= 0 && W.pts[size_t(s)].value >= d.units && W.pts[size_t(s)].owner == c.me();
        if (!ok) { for (auto& o : ai.deferred_) if (o.batch == d.batch) o.dead = true; }
        else c.send(s, t, d.units);
        d.dead = true;
    }
    for (size_t i = 0; i < ai.deferred_.size();) {
        const auto& d = ai.deferred_[i];
        if (!d.dead) { ++i; continue; }
        const int s = W.pointOf(d.from);
        if (s >= 0 && size_t(s) < ai.reserved_.size()) ai.reserved_[size_t(s)] -= d.units;
        ai.deferred_.erase(ai.deferred_.begin() + long(i));
    }
}

void BwImpl::ai6(Ctx& c) {
    const BwMode mode = modeOf(c);
    const bool m11001 = c.prof.custom == "map11001", m17005 = c.prof.custom == "map17005";
    if (m11001) {   // AI6Map11001 events: a group sent at the test target, the player taking its side
        BwWorld& W = c.world();
        BwAI& ai = c.ai;
        if (ai.customFlags_.size() != c.prof.playerSidePoints.size()) {
            ai.customFlags_.assign(c.prof.playerSidePoints.size(), 0);
            for (size_t k = 0; k < c.prof.playerSidePoints.size(); ++k) {
                const int pi = c.prof.playerSidePoints[k];
                if (pi < int(W.pts.size())) {
                    const uint8_t o = W.pts[size_t(pi)].owner;
                    const bool bot = o == c.me() || std::find(c.cfg.botSlots.begin(), c.cfg.botSlots.end(), int(o)) != c.cfg.botSlots.end();
                    if (o != 0 && !bot) ai.customFlags_[k] = 1;
                }
            }
        }
        if (ai.customState_ == 0)
            for (auto& g : W.groups) if (g.to == c.prof.testAttackTarget) ai.customState_ = 1;
        if (ai.customState_ == 1) {
            bool all = true;
            for (size_t k = 0; k < c.prof.playerSidePoints.size(); ++k) {
                const int pi = c.prof.playerSidePoints[k];
                if (pi < int(W.pts.size())) {
                    const uint8_t o = W.pts[size_t(pi)].owner;
                    const bool bot = o == c.me() || std::find(c.cfg.botSlots.begin(), c.cfg.botSlots.end(), int(o)) != c.cfg.botSlots.end();
                    if (o != 0 && !bot) ai.customFlags_[k] = 1;
                }
                all = all && ai.customFlags_[k];
            }
            if (all) ai.customState_ = 2;
        }
    }
    BwAI& ai = c.ai;
    const BwProfile& p = c.prof;
    BwWorld& W = c.world();
    ai.attackStrategy_ = !ai.attackStrategy_;   // attacks and moves between own points in turn
    BwMind mind{};
    mind.safety = p.attackDistanceSafety; mind.reserve = p.reserveUnitsForCounterAttackFactor;
    mind.scan = p.counterAttackScanRadiusFactor; mind.defendTime = p.canDefendPointMinTimeFactor;
    mind.towerFactor = p.towerRankFactor; mind.smithyFactor = p.smithyRankFactor; mind.distanceFactor = p.attackDistanceFactor;
    mind.upgradeAfter = p.upgradeTimeout; mind.develop = p.playerDevelopTimeout;
    mind.frostEvery = p.freezeWaveInterval; mind.frostRest = p.refreshTimeAfterFreezeWave;
    if (mind.frostEvery <= Real{} && p.freezeWaveAbility >= 0) mind.frostEvery = c.R.playerAbilities[size_t(p.freezeWaveAbility)].autoEvery;
    mind.near = c.px(200); mind.far = c.px(2400);   // AI6Ranker.maxDistance = 160 / (4 / 60)
    if (mode == BwMode::KingOfTheHill) mind.hillGoal = c.kothMax();
    mind.minGroup = p.minGroup(); mind.attacks = p.attackLimitPerUpdate; mind.defenses = p.defenseLimitPerUpdate;
    mind.oneUpgrade = p.limitOneUpgrade; mind.structured = p.structuredAttacks; mind.converts = p.allowConvert;
    mind.frostAttacks = p.avoidFreezeWaveForAttacks; mind.frostDefenses = p.avoidFreezeWaveForDefenses;
    mind.custom = m11001 ? 1 : m17005 ? 2 : 0; mind.mode = int32_t(mode); mind.state = ai.customState_; mind.target = p.testAttackTarget;
    mind.attacking = ai.attackStrategy_; mind.ownPoints = ai.ownPoints_; mind.players = int32_t(c.sim.players().size());
    for (const BwOrder& o : think(c, mind, p.playerSidePoints)) switch (o.kind) {
        case BwOrder::Send: c.send(o.from, o.to, o.units); break;
        case BwOrder::Upgrade: c.upgrade(o.from, o.to); break;
        case BwOrder::State: ai.customState_ = uint8_t(o.to); break;
        case BwOrder::Wait:
            ai.deferred_.push_back({int((W.tick << 8) | uint32_t(o.to & 0xFF)), W.pts[size_t(o.from)].e, W.pts[size_t(o.to)].e, o.units, o.wait, false});
            if (size_t(o.from) < ai.reserved_.size()) ai.reserved_[size_t(o.from)] += o.units;
            break;
        default: break;
    }
}

// ---- AI6.CheckDefeat (the bot surrenders when the profile's conditions hold)
void BwImpl::checkDefeat(Ctx& c) {
    BwAI& ai = c.ai;
    for (auto& d : c.prof.defeat) {
        ai.defeatClock_ += c.dt;   // BW: one clock for all conditions
        if (ai.defeatClock_ < d.timeToCheck) continue;
        ai.defeatClock_ = Real{};
        const int rnd = int(ai.rng_.below(100));
        if (d.chance <= 0 || d.chance < rnd) continue;
        BwWorld& W = c.world();
        bool pass = true;
        for (auto& ck : d.checks) {
            int my = 0, other = 0;
            bool ok = false;
            switch (ck.kind) {
                case BwDefeatCheck::Points:
                case BwDefeatCheck::Units: {
                    if (ck.kind == BwDefeatCheck::Points) for (auto& p : W.pts) (p.owner == c.me() ? my : other)++;
                    else {
                        my = W.players[c.me()].units;
                        for (auto& pi : c.sim.players()) if (pi.slot != c.me() && pi.alive) other += W.players[pi.slot].units;
                    }
                    const int all = my + other;
                    if (all > 0) ok = bwCompare(ck.cmp, Real::fromInt(my * 100 / all + ck.delta), Real::fromInt(other * 100 / all));
                    break;
                }
                case BwDefeatCheck::Morale: {
                    Real lo = kBwInf;
                    for (auto& pi : c.sim.players()) if (pi.slot != c.me() && pi.alive) lo = fxMin(lo, W.players[pi.slot].morale);
                    ok = lo < kBwInf && bwCompare(ck.cmp, W.players[c.me()].morale + Real::fromInt(ck.delta), lo);
                    break;
                }
                case BwDefeatCheck::Time: ok = bwCompare(ck.cmp, W.time, Real::fromInt(ck.delta)); break;
            }
            if (!ok) { pass = false; break; }
        }
        if (pass) { Command s; s.type = kCmdSurrender; c.submit(s); return; }
    }
}

void BwImpl::resetBot(Ctx& c) {
    BwAI& ai = c.ai;
    ai.objSources_.clear(); ai.objTargets_.clear(); ai.ignore_.clear();
    ai.hasObjSources_ = ai.hasObjTargets_ = ai.hasIgnore_ = false;
    ai.objCount_ = -1; ai.attackTesting_ = false;
    initDebut(c);
    initCasters(c);
    ai.moveTasks_.clear();
    ai.timeout_ = kOne + ai.rng_.unit() * 2;
    // AI6.CreateInternals: fresh ranker / worker / action detector (reservations of dropped deferred sends released)
    for (auto& d : ai.deferred_) { const int s = c.world().pointOf(d.from); if (s >= 0 && size_t(s) < ai.reserved_.size()) ai.reserved_[size_t(s)] -= d.units; }
    ai.deferred_.clear(); ai.attackStrategy_ = false;
    ai.actionClock_ = ai.avgActionTime_ = ai.lastAvgActionTime_ = Real{};
    std::fill(ai.actionCounts_.begin(), ai.actionCounts_.end(), 0);
    ai.customState_ = 0; ai.customFlags_.clear();
    // Bishop / Ashley
    ai.tasks_.clear(); ai.bScans_.clear(); ai.bOutlook_.clear(); ai.bReserved_.clear(); ai.bClusters_.clear(); ai.bError_ = Real{}; ai.bReady_ = false; ai.bAwait_ = Real::fromInt(-1);
    ai.ashleyTimer_ = Real{}; ai.activeTargets_.clear();
}

static void updateBwAI(Simulation& sim, BwAI& ai) {
    GameCore& m = sim.module().as<GameCore>();
    const auto& cfg = *sim.world().resourceConst<BwAIConfig>();
    const BwProfile& prof = cfg.profileFor(ai.player_);
    const uint32_t now = sim.tick();
    if (ai.init_ && now <= ai.lastTick_) return;   // once per tick
    const Real dt = ai.init_ ? Real::fromInt(int64_t(now - ai.lastTick_)) / int64_t(sim.tickRate()) : sim.dt();
    ai.lastTick_ = now;
    BwAI::Ctx c(sim, m, ai, cfg, prof, dt);
    ai.pending_.erase(std::remove_if(ai.pending_.begin(), ai.pending_.end(), [&](const BwAI::Pending& p) { return p.until < now; }), ai.pending_.end());
    if (!ai.init_) {
        ai.init_ = true;
        ai.timeout_ = kOne + ai.rng_.unit() * 2;
        BwImpl::initCasters(c);
        BwImpl::initDebut(c);
        ai.trigGroupOn_.clear();
        for (auto& g : cfg.triggers.groups) ai.trigGroupOn_.push_back(g.enabled ? 1 : 0);
        BwImpl::updateMapState(c);
        if (prof.algorithm == BwAlgo::Bishop) {
            ai.bAttack_ = prof.attack.delay; ai.bDefense_ = prof.defense.delay; ai.bUpgrade_ = prof.upgradePeriod; ai.bScan_ = prof.analyzePeriod;
            ai.bAwait_ = fxMax(prof.firstActionDelay, Real{});
        }
    }
    auto* pi = sim.player(ai.player_);
    if (!pi || !pi->alive || sim.result() != 0 || prof.algorithm == BwAlgo::None) return;
    const bool played = BwImpl::debut(c);   // AIDebutModule.AdvanceTick + AIBase.Update's ValidateDebut
    if (!ai.disabled_ && !played) {
        // AIBase.Update
        if (ai.timeout_ <= Real{}) ai.timeout_ = BwImpl::calcTimeout(c);
        ai.timeout_ -= dt;
        if (ai.timeout_ <= Real{}) BwImpl::updateMapState(c);
        if (prof.useSkills) BwImpl::skills(c);
        switch (prof.algorithm) {
            case BwAlgo::AI6:
                BwImpl::actionDetector(c);
                BwImpl::ai6Worker(c);
                if (ai.timeout_ <= Real{}) BwImpl::ai6(c);
                BwImpl::checkDefeat(c);
                break;
            case BwAlgo::Ashley: BwImpl::ashley(c); break;
            case BwAlgo::Bishop: BwImpl::bishop(c); break;
            default: break;
        }
    }
    BwImpl::triggers(c);   // Module.TickBots: triggers after the bots
}

// ---- save state (next to Simulation::serialize; ComputerPlayer::saveState v4)
namespace {
template <class T, class F> void ioVec(Archive& a, std::vector<T>& v, F&& f) {
    uint32_t n = a.count(v.size(), 4);
    if (!a.writing()) v.assign(n, T{});
    for (uint32_t i = 0; i < n && a.ok(); ++i) f(v[i]);
}
} // namespace

static void archiveBwAI(Archive& a, BwAI& ai, uint8_t player) {
    using nemi::io;
    uint32_t version = 2;
    io(a, version);
    if (version < 1 || version > 2) { a.fail(); return; }
    uint64_t rs = ai.rng_.state(), ri = ai.rng_.inc();
    io(a, rs); io(a, ri);
    if (!a.writing()) ai.rng_.restore(rs, ri);
    io(a, ai.player_);
    if (!a.ok() || ai.player_ != player) { a.fail(); return; }
    io(a, ai.init_); io(a, ai.lastTick_); io(a, ai.timeout_);
    io(a, ai.disabled_); io(a, ai.useAllUnitsForAttack_); io(a, ai.attackTesting_);
    io(a, ai.enableAttack_); io(a, ai.enableRelocation_); io(a, ai.enableDefense_); io(a, ai.enableUpgrade_);
    io(a, ai.objSources_); io(a, ai.objTargets_); io(a, ai.ignore_); io(a, ai.objCount_); io(a, ai.hasObjSources_); io(a, ai.hasObjTargets_); io(a, ai.hasIgnore_);
    io(a, ai.reserved_);
    ioVec(a, ai.pending_, [&](BwAI::Pending& p) { io(a, p.e); io(a, p.units); io(a, p.until); io(a, p.upgrade); });
    io(a, ai.attackStrategy_);
    ioVec(a, ai.deferred_, [&](BwAI::Deferred& d) { io(a, d.batch); io(a, d.from); io(a, d.to); io(a, d.units); io(a, d.left); io(a, d.dead); });
    io(a, ai.actionCounts_); io(a, ai.actionClock_); io(a, ai.avgActionTime_); io(a, ai.lastAvgActionTime_); io(a, ai.cmdCursor_);
    io(a, ai.defeatClock_); io(a, ai.customState_); io(a, ai.customFlags_);
    ioVec(a, ai.casters_, [&](BwAI::Caster& k) { io(a, k.ability); io(a, k.slot); io(a, k.kind); io(a, k.timer); io(a, k.heat); io(a, k.a); io(a, k.b); io(a, k.n); });
    ioVec(a, ai.moveTasks_, [&](BwAI::MoveTask& t) { io(a, t.from); io(a, t.owner); io(a, t.timer); io(a, t.duration); io(a, t.percent); });
    io(a, ai.lastGroupId_);
    const size_t slots = ai.ms_.empty() ? 0 : ai.msUnits_.size() / ai.ms_.size();
    size_t point = 0;
    if (!a.writing()) ai.msTimes_.clear(), ai.msUnits_.clear();
    ioVec(a, ai.ms_, [&](BwAI::PS& p) {   // all of one point, then of the next one
        std::vector<int32_t> units;
        if (a.writing()) units.assign(ai.msUnits_.begin() + long(point * slots), ai.msUnits_.begin() + long((point + 1) * slots));
        else ai.msTimes_.push_back({});
        BwAI::PSTimes& t = ai.msTimes_[point++];
        io(a, p.total); io(a, p.attackers); io(a, p.defenders); io(a, p.firstEnemy); io(a, units);
        if (!a.writing()) ai.msUnits_.insert(ai.msUnits_.end(), units.begin(), units.end());
        io(a, p.available); io(a, p.attackOnWay); io(a, p.defenseOnWay); io(a, p.attack); io(a, p.defense);
        io(a, t.minTimeAttack); io(a, t.minTimeDefense); io(a, t.lastTimeAttack); io(a, t.lastTimeDefense);
    });
    io(a, ai.ownPoints_);
    io(a, ai.debut_); io(a, ai.debutPlaying_); io(a, ai.debutCursor_);
    io(a, ai.trigGroupOn_); io(a, ai.trigArrived_);
    io(a, ai.trigTimers_); io(a, ai.trigValues_); io(a, ai.lastOwners_); io(a, ai.prevOwners_);
    io(a, ai.ashleyTimer_); io(a, ai.activeTargets_); io(a, ai.ashleyNeed_);
    io(a, ai.bScan_); io(a, ai.bAttack_); io(a, ai.bDefense_); io(a, ai.bUpgrade_); io(a, ai.bAwait_); io(a, ai.bError_); io(a, ai.bReady_);
    ioVec(a, ai.tasks_, [&](BwAI::Task& t) {
        io(a, t.type); io(a, t.target);
        ioVec(a, t.src, [&](BwAI::TaskSrc& s) { io(a, s.from); io(a, s.count); io(a, s.timer); });
    });
    io(a, ai.bAttacks_);
    if (version >= 2) io(a, ai.screenSince_);   // stage 2: multiscreen time of the points
    if (!a.writing()) ai.routes_ = BwRoutes{};   // derived: rebuilt from the lanes on the next think
}

AIControllerKind bwAIControllerKind() {
    auto k = makeAIController<BwAI, updateBwAI, archiveBwAI>("bw");
    k.load = [](World* world, const Json& rulesAi, const Json& map, const Rules& rules) {
        const auto config = loadBwAIConfig(rulesAi, map, rules);
        if (world) world->setResource<BwAIConfig>(*config);
    };
    k.pointStats = true;   // the bots read per point produced / kill counters
    return k;
}

namespace {
// Linked only into builds of a project that uses this module (games/bunker-wars/native): the engine core never
// names the controller.
const AIControllerRegistrar bwAIRegistrar{bwAIControllerKind()};
}

} // namespace nemi::game
