// Bunker Wars computer player: debuts (DebutPlayer: a recorded opening replayed while the bot's points look like
// the recording) and map bot triggers (Database/AI TriggerInfo / TriggerItem: timers, values, conditions on
// captures and groups, actions that steer the bot). fledge/script.fdg decides, here is the state and what the bot does.
#include "BwAIFledge.h"

namespace nemi::game {

using fledge::detail::BunkerWarsMemory;
using fledge::detail::copiedAs;
using fledge::detail::value;

namespace {
constexpr uint8_t kNoOwner = 254;
enum { kSetTimer = 0, kSetValue = 1, kSwitchGroups = 7 };   // the actions that the Fledge code does itself
struct Move { int32_t tick, kind, from, to; };               // BwMove there
struct Clock { Real left, value; int32_t state, known; };    // BwClock there

// A list of the bot that is changed in place
fledge::detail::Items inPlace(std::vector<uint8_t>& list) { return fledge::detail::items(std::span<const uint8_t>(list)); }
} // namespace

// ---- The triggers of a map as rows
void BwTrigger::flatten() {
    elementRows.clear(); whenRows.clear(); deedRows.clear(); switchRows.clear(); names.clear(); deedOf.clear();
    auto nameOf = [&](const std::string& name) {
        const auto it = std::find(names.begin(), names.end(), name);
        if (it != names.end()) return int32_t(it - names.begin());
        names.push_back(name);
        return int32_t(names.size()) - 1;
    };
    for (size_t gi = 0; gi < groups.size(); ++gi)
        for (const Element& e : groups[gi].elements) {
            const int element = int(elementRows.size());
            elementRows.push_back({int32_t(gi), e.all, int32_t(whenRows.size()), int32_t(deedRows.size())});
            for (const Cond& k : e.conds)   // of unitsMove `point` is the least number of units out of the source
                whenRows.push_back({k.value, k.progress, k.kind, k.kind == 1 || k.kind == 2 ? nameOf(k.name) : 0, int32_t(k.cmp), k.point, k.from, k.to, k.minCount, k.point, k.who, 0});
            for (size_t i = 0; i < e.actions.size(); ++i) {
                const Action& a = e.actions[i];
                for (size_t start = 0, end; a.kind == kSwitchGroups && start < a.name.size(); start = end + 1) {   // names of groups, each with a line end
                    end = std::min(a.name.find('\n', start), a.name.size());
                    for (size_t k = 0; k < groups.size(); ++k)
                        if (groups[k].name == a.name.substr(start, end - start)) switchRows.push_back({int32_t(deedRows.size()), int32_t(k), a.flag});
                }
                deedOf.emplace_back(element, int(i));
                deedRows.push_back({a.value, a.kind, a.kind == kSetTimer || a.kind == kSetValue ? nameOf(a.name) : 0});
            }
        }
    elementRows.push_back({0, 0, int32_t(whenRows.size()), int32_t(deedRows.size())});
}

const BwTrigger::Action& BwTrigger::action(int deed) const {
    auto [element, index] = deedOf[size_t(deed)];
    for (const Group& g : groups) {
        if (element < int(g.elements.size())) return g.elements[size_t(element)].actions[size_t(index)];
        element -= int(g.elements.size());
    }
    return groups.front().elements.front().actions.front();   // not reached
}

BwMode BwImpl::mode(Ctx& c) { return c.cfg.modeAuto ? BwMode(bwAsk(c, BW_CALL(mode))) : c.cfg.mode; }

bool BwImpl::givesUp(Ctx& c, const BwDefeat& d) {
    static_assert(sizeof(BwDefeatCheck) == 12);
    return bwAsk(c, BW_CALL(gives_up), bwList(d.checks));
}

void BwImpl::testAttack(Ctx& c) {
    BwAI& ai = c.ai;
    const std::vector<int>& side = c.prof.playerSidePoints;
    const bool first = ai.customFlags_.size() != side.size();
    if (first) ai.customFlags_.assign(side.size(), 0);
    ai.customState_ = uint8_t(bwAsk(c, BW_CALL(develops), int32_t(ai.customState_), c.prof.testAttackTarget, bwList(side), bwList(c.cfg.botSlots), inPlace(ai.customFlags_), first));
}

void BwImpl::initDebut(Ctx& c) {
    BwAI& ai = c.ai;
    ai.debut_ = -1; ai.debutPlaying_ = false; ai.debutCursor_ = 0;
    const BwMode mode = BwImpl::mode(c);
    for (size_t i = 0; i < c.cfg.debuts.size(); ++i) {
        const BwDebut& d = c.cfg.debuts[i];
        if (d.complexity && d.complexity != c.prof.complexity) continue;
        if (d.slot && d.slot != c.me()) continue;
        if (!d.anyMode && d.mode != mode) continue;
        if (d.actions.empty()) continue;
        ai.debut_ = int(i);
        ai.debutPlaying_ = true;
        // a debut belongs to the start of the match: skip what is already behind us (a bot created mid-match)
        while (ai.debutCursor_ < d.actions.size() && d.actions[ai.debutCursor_].tick < c.sim.tick()) ++ai.debutCursor_;
        break;
    }
}

bool BwImpl::debut(Ctx& c) {
    BwAI& ai = c.ai;
    if (ai.debut_ < 0 || !ai.debutPlaying_ || size_t(ai.debut_) >= c.cfg.debuts.size()) return false;
    const BwDebut& d = c.cfg.debuts[size_t(ai.debut_)];
    BwWorld& W = c.world();
    // ValidateDebut: an own point that changed type, or a point taken by someone else, ends the opening
    const BunkerWarsMemory memory;
    std::vector<Move> moves;
    for (const BwDebut::Act& a : d.actions) moves.push_back({int32_t(a.tick), a.kind, a.from, a.to});
    const auto answer = copiedAs<int32_t>(bwAsk(c, BW_CALL(opening), bwList(d.states), bwList(moves), int32_t(ai.debutCursor_), int32_t(c.sim.tick())));
    enum { Broken, Over, On };
    ai.debutPlaying_ = answer[0] == On;
    ai.debutCursor_ = uint32_t(answer[1]);
    if (answer[0] == Broken) return false;   // else this tick still belongs to it
    for (size_t i = 2; i < answer.size(); ++i) {
        const BwDebut::Act& a = d.actions[size_t(answer[i])];
        if (a.kind == 0) {
            Command cmd; cmd.type = kCmdSend; cmd.units = {W.pts[size_t(a.from)].e}; cmd.target = W.pts[size_t(a.to)].e; cmd.param = -int64_t(std::max(1, a.count));
            const uint32_t at = c.submit(cmd);
            ai.pending_.push_back({W.pts[size_t(a.from)].e, a.count, at, false});
        } else if (a.kind == 1) {
            c.upgrade(a.from, a.type);
        } else {
            c.cast(a.ability, a.point);
        }
    }
    return true;
}

void BwImpl::triggers(Ctx& c) {
    BwAI& ai = c.ai;
    const auto& groups = c.cfg.triggers.groups;
    if (groups.empty()) return;
    BwWorld& W = c.world();
    const BwTrigger& rows = c.cfg.triggers;
    const size_t n = W.pts.size(), elements = rows.elementRows.size() - 1;
    // capture bookkeeping (PointInfo.GetOldOwner)
    if (ai.lastOwners_.size() != n) { ai.lastOwners_.assign(n, 0); for (size_t i = 0; i < n; ++i) ai.lastOwners_[i] = W.pts[i].owner; ai.prevOwners_.assign(n, kNoOwner); }
    if (ai.trigGroupOn_.size() != groups.size()) { ai.trigGroupOn_.clear(); for (auto& g : groups) ai.trigGroupOn_.push_back(g.enabled ? 1 : 0); }
    if (ai.trigArrived_.size() != elements) ai.trigArrived_.assign(elements, 0);
    std::vector<Clock> clocks;
    for (const std::string& name : rows.names) {
        const auto t = ai.trigTimers_.find(name);
        const auto v = ai.trigValues_.find(name);
        clocks.push_back({});
        if (t != ai.trigTimers_.end()) clocks.back().left = t->second.first, clocks.back().state = t->second.second;
        if (v != ai.trigValues_.end()) clocks.back().value = v->second, clocks.back().known = 1;
    }
    const BunkerWarsMemory memory;
    const auto deeds = copiedAs<int32_t>(bwAsk(c, BW_CALL(fire), bwList(rows.elementRows), bwList(rows.whenRows), bwList(rows.deedRows), bwList(rows.switchRows), inPlace(ai.trigGroupOn_),
                                               inPlace(ai.trigArrived_), inPlace(ai.lastOwners_), inPlace(ai.prevOwners_), bwList(clocks), value(c.dt)));
    for (size_t i = 0; i < clocks.size(); ++i) {
        if (clocks[i].state) ai.trigTimers_[rows.names[i]] = {clocks[i].left, uint8_t(clocks[i].state)};
        if (clocks[i].known) ai.trigValues_[rows.names[i]] = clocks[i].value;
    }
    for (const int32_t deed : deeds) {
        const BwTrigger::Action& a = rows.action(deed);
        switch (a.kind) {
            case 2:
                if (a.mask & 1) { ai.objSources_ = a.a; ai.hasObjSources_ = !a.a.empty(); }
                if (a.mask & 2) { ai.objTargets_ = a.b; ai.hasObjTargets_ = !a.b.empty(); }
                if (a.mask & 4) ai.objCount_ = a.count;
                ai.attackTesting_ = a.flag2;
                ai.useAllUnitsForAttack_ = a.flag;
                break;
            case 3: ai.ignore_ = a.a; ai.hasIgnore_ = !a.a.empty(); break;
            case 4: ai.disabled_ = a.flag; break;
            case 5: resetBot(c); break;
            case 6:
                if (a.from < int(n) && a.to < int(n) && W.pts[size_t(a.from)].owner == c.me()) c.sendPercent(a.from, a.to, a.value / 100);
                break;
            case 8: {
                bool* flags[4] = {&ai.enableAttack_, &ai.enableRelocation_, &ai.enableDefense_, &ai.enableUpgrade_};
                for (int k = 0; k < 4; ++k)
                    if (a.mask & (1 << k)) *flags[k] = std::find(a.a.begin(), a.a.end(), k) != a.a.end();
                break;
            }
            default: break;
        }
    }
}

} // namespace nemi::game
