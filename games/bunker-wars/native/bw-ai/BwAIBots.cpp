// Bunker Wars computer player: the older algorithms (Impl/AIAshley.cs, Impl/AIBishop.cs + Tasks/*). What they decide is in
// fledge/ashley.fdg and fledge/bishop.fdg; here are their clocks, their tasks and the commands.
#include "BwAIFledge.h"

namespace nemi::game {

namespace {
using fledge::detail::BunkerWarsMemory;
using fledge::detail::copiedAs;
using fledge::detail::value;

struct Step {   // BwStep of fledge/ashley.fdg
    enum Kind : int32_t { Send, Upgrade, Busy, Need };
    int32_t kind, from, to, units;
};
struct Planner {   // BwPlanner of fledge/bishop.fdg
    Real attackShare, defenseShare, attackDelay, defenseDelay, breeds, pause, mistake;
    int32_t attackLeast, defenseLeast, attackPoints, defensePoints, extra, mostAttacks, attacks, everything, supports, morale, picked, helps, converts, denied;
};
struct Errand {   // BwErrand there
    Real wait;
    int32_t task, kind, from, to, units, spare;
};
} // namespace

// ======================================================================= Ashley
void BwImpl::ashley(Ctx& c) {
    BwAI& ai = c.ai;
    ai.ashleyTimer_ += c.dt;
    if (ai.ashleyTimer_ < Real::fromInt(1)) return;
    ai.ashleyTimer_ = Real{};
    BwWorld& W = c.world();
    ai.activeTargets_.erase(std::remove_if(ai.activeTargets_.begin(), ai.activeTargets_.end(), [&](auto& t) { return t.second <= W.time; }), ai.activeTargets_.end());
    std::vector<Real> breed;
    std::vector<int32_t> busy, needs;
    for (const BwPoint& p : W.pts) {
        const Real every = c.R.types[p.type].spawnInterval;
        breed.push_back(every > Real{} ? every : Real::fromInt(1));
        busy.push_back(std::any_of(ai.activeTargets_.begin(), ai.activeTargets_.end(), [&](auto& t) { return t.first == p.e; }));
    }
    for (auto& [e, units] : ai.ashleyNeed_)
        if (const int i = W.pointOf(e); i >= 0) needs.insert(needs.end(), {i, units});
    const BunkerWarsMemory memory;
    const auto steps = copiedAs<Step>(bwAsk(c, BW_CALL(ashley), bwList(breed), bwList(busy), bwList(needs)));
    ai.ashleyNeed_.clear();
    for (const Step& s : steps) switch (s.kind) {
        case Step::Send: c.sendPercent(s.from, s.to, Real::fromRatio(s.units, 4)); break;
        case Step::Upgrade: c.upgrade(s.from, s.to); break;
        case Step::Busy: ai.activeTargets_.push_back({W.pts[size_t(s.to)].e, W.time + Real::fromInt(5)}); break;
        case Step::Need: ai.ashleyNeed_.push_back({W.pts[size_t(s.from)].e, s.units}); break;
        default: break;
    }
}

// ======================================================================= Bishop
namespace {
Planner plannerOf(const BwAI::Ctx& c) {
    const BwAI& ai = c.ai;
    const BwProfile& p = c.prof;
    Planner m{};
    m.attackShare = p.attack.minPercent; m.defenseShare = p.defense.minPercent;
    m.attackDelay = p.attack.delay; m.defenseDelay = p.defense.delay;
    m.breeds = p.increaseUnitsCoefficient; m.pause = ai.bAttack_; m.mistake = ai.bError_;
    m.attackLeast = p.attack.minCount; m.defenseLeast = p.defense.minCount;
    m.attackPoints = p.attack.maxBuildings; m.defensePoints = p.defense.maxBuildings;
    m.extra = p.additionalAttackCount; m.mostAttacks = p.maxAttackTargets; m.attacks = ai.bAttacks_;
    m.everything = ai.useAllUnitsForAttack_; m.supports = ai.enableRelocation_; m.morale = !c.R.perUnitResources.empty();
    m.picked = ai.hasObjSources_; m.helps = ai.enableDefense_; m.converts = !p.disablePointsConvertation;
    m.denied = (p.deniedConvertRoles >> int(BwRole::House) & 1) | (p.deniedConvertRoles >> int(BwRole::Tower) & 1) << 1;
    return m;
}

const std::vector<int> kNoPoints;
const std::vector<int>& ignored(const BwAI& ai) { return ai.hasIgnore_ ? ai.ignore_ : kNoPoints; }

void look(BwAI::Ctx& c) {
    const BunkerWarsMemory memory;
    BwAI& ai = c.ai;
    const BwWorld& W = c.world();
    ai.bOutlook_.assign(W.pts.size(), {});
    ai.bScans_ = copiedAs<BwAI::Scan>(bwAsk(c, BW_CALL(scan), value(c.prof.increaseUnitsCoefficient), value(c.prof.attack.delay), bwList(ignored(ai)), bwList(ai.bOutlook_)));
    ai.bOutlook_.resize(ai.bScans_.size());
    ai.bClusters_ = copiedAs<int32_t>(bwAsk(c, BW_CALL(clusters), value(ai.bError_), bwList(ai.bScans_), bwList(ai.bOutlook_)));
    ai.bAttacks_ = int(std::count_if(ai.bOutlook_.begin(), ai.bOutlook_.end(), [](auto& o) { return o.attacked != 0; }));
    ai.bReserved_.clear();
    for (auto& o : ai.bOutlook_) {
        int units = 0;
        for (auto& t : ai.tasks_)
            for (auto& s : t.src) if (W.pointOf(s.from) == o.point) { units += s.count; break; }
        ai.bReserved_.push_back(units);
    }
}

// Plans groups (job 0: help, 1: attack) and makes them tasks
void plan(BwAI::Ctx& c, int job) {
    const BunkerWarsMemory memory;
    BwAI& ai = c.ai;
    const BwWorld& W = c.world();
    std::vector<int32_t> tasked, tally{0, ai.bAttacks_};
    for (const BwPoint& p : W.pts)
        tasked.push_back(std::any_of(ai.tasks_.begin(), ai.tasks_.end(), [&](auto& t) { return t.target == p.e; }));
    const auto errands = copiedAs<Errand>(bwAsk(c, BW_CALL(plan), value(plannerOf(c)), job, bwList(ai.bScans_), bwList(ai.bOutlook_), bwList(ai.bClusters_),
        bwList(ai.bReserved_), bwList(tasked), bwList(ai.objSources_), bwList(ai.hasObjTargets_ ? ai.objTargets_ : kNoPoints), bwList(ignored(ai)), bwList(tally)));
    ai.bAttacks_ = tally[1];
    for (size_t i = 0; i < errands.size(); ++i) {
        const Errand& e = errands[i];
        const Entity target = W.pts[size_t(e.to)].e;
        if (i == 0 || errands[i - 1].task != e.task) {
            std::erase_if(ai.tasks_, [&](auto& t) { return t.target == target; });
            ai.tasks_.push_back({uint8_t(e.kind), target, {}});
        }
        ai.tasks_.back().src.push_back({W.pts[size_t(e.from)].e, e.units, e.wait});
    }
}

void build(BwAI::Ctx& c) {
    const BunkerWarsMemory memory;
    BwAI& ai = c.ai;
    const auto found = bwAsk(c, BW_CALL(build), value(plannerOf(c)), bwList(ai.bScans_), bwList(ai.bOutlook_), bwList(ai.bReserved_));
    if (found.len == 2) c.upgrade(found.ptr[0], found.ptr[1]);
}

const BwAI::Scan* scanOf(const BwAI& ai, int point) {
    for (size_t i = 0; i < ai.bOutlook_.size(); ++i) if (ai.bOutlook_[i].point == point) return &ai.bScans_[i];
    return nullptr;
}

void runTasks(BwAI::Ctx& c) {
    BwAI& ai = c.ai;
    BwWorld& W = c.world();
    for (auto& t : ai.tasks_) {
        const int tp = W.pointOf(t.target);
        if (tp < 0) { t.src.clear(); continue; }
        if (t.type == 0 && ai.attackTesting_) {   // AttackPoint.TestAttack
            bool ready = false;
            for (auto& s : t.src) if (s.timer - c.dt <= Real{}) ready = true;
            if (ready) {
                if (c.ally(W.pts[size_t(tp)].owner, c.me())) t.src.clear();
                else if (const auto* td = scanOf(ai, tp)) {
                    Real dmg{};
                    for (auto& s : t.src) {
                        const int sp = W.pointOf(s.from);
                        if (sp < 0 || W.pts[size_t(sp)].owner != c.me()) continue;
                        const auto* sd = scanOf(ai, sp);
                        if (sd && sd->fullDefense() <= Real{}) continue;
                        dmg += W.players[c.me()].damage * s.count;
                    }
                    if (dmg < td->fullDefense()) t.src.clear();
                }
            }
        }
        for (auto& s : t.src) {
            s.timer -= c.dt;
            const int sp = W.pointOf(s.from);
            if (s.timer <= Real{} && sp >= 0 && W.pts[size_t(sp)].owner == c.me()) {
                c.send(sp, tp, std::min(s.count, W.pts[size_t(sp)].value));
                ai.bError_ = Real{};   // MoveUnits resets the error
            }
        }
        t.src.erase(std::remove_if(t.src.begin(), t.src.end(), [](const BwAI::TaskSrc& s) { return s.timer <= Real{}; }), t.src.end());
    }
    ai.tasks_.erase(std::remove_if(ai.tasks_.begin(), ai.tasks_.end(), [](const BwAI::Task& t) { return t.src.empty(); }), ai.tasks_.end());
}
} // namespace

void BwImpl::bishop(Ctx& c) {
    BwAI& ai = c.ai;
    const BwProfile& p = c.prof;
    // AwaitForAction
    bool wait = false;
    if (!ai.bReady_) {
        if (p.awaitForPlayerAction) {
            bool any = false;
            for (auto& cmd : c.sim.executedCommands())
                if (cmd.player != c.me() && std::find(c.cfg.botSlots.begin(), c.cfg.botSlots.end(), int(cmd.player)) == c.cfg.botSlots.end()) { any = true; break; }
            wait = !any;
        }
        if (!wait) {
            if (ai.bAwait_ < Real{}) ai.bAwait_ = fxMax(p.firstActionDelay, Real{});
            ai.bAwait_ -= c.dt;
            if (ai.bAwait_ > Real{}) wait = true;
            else ai.bReady_ = true;
        }
    }
    if (!wait) {
        ai.bScan_ -= c.dt;
        if (ai.bScan_ <= Real{} || ai.bScans_.empty()) { ai.bScan_ = p.analyzePeriod; look(c); }
        ai.bDefense_ -= c.dt;
        if (ai.bDefense_ <= Real{}) {
            ai.bDefense_ = p.defense.delay;
            ai.bDefense_ += ai.rng_.unit() * (ai.bDefense_ / 2);
            plan(c, 0);
        }
        ai.bAttack_ -= c.dt;
        if (ai.bAttack_ <= Real{}) {
            ai.bAttack_ = p.attack.delay;
            ai.bAttack_ += ai.rng_.unit() * (ai.bAttack_ / 2);
            if ((p.maxAttackTargets <= 0 || ai.bAttacks_ < p.maxAttackTargets) && (ai.enableAttack_ || ai.hasObjSources_)) plan(c, 1);
        }
        ai.bUpgrade_ -= c.dt;
        if (ai.bUpgrade_ <= Real{}) {
            ai.bUpgrade_ = p.upgradePeriod;
            if (ai.enableUpgrade_) build(c);
        }
        ai.bError_ = fxClamp(ai.bError_ + c.dt * p.errorPercentPerSecond / 100, Real{}, Real::fromInt(1));
    }
    runTasks(c);
}

} // namespace nemi::game
