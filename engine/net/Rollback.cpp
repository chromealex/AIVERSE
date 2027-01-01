// The rules are Fledge (engine/fledge/net_rollback.fdg); here are the simulation, its saved states, the commands and the callbacks.
#include "Rollback.h"
#include "LockstepMode.h"
#include "../fledge/HeldObject.h"
#include "../sim/LocalInputHistory.h"
#include <algorithm>
#include <chrono>

namespace nemi::net {

struct RollbackSession::Rules : fledge::HeldObject<fl_fn_PeerOp_long_long_f64__long> {
    using HeldObject::HeldObject;
};

static bool canonicalLess(const Command& a, const Command& b) {
    return a.player != b.player ? a.player < b.player : a.seq < b.seq;
}

RollbackSession::RollbackSession(Simulation& sim, SessionConfig cfg, std::vector<uint8_t> controlled, SendFrame sendFrame,
                                 SendChecksum sendChecksum)
    : sim_(sim), cfg_(cfg), sendFrame_(std::move(sendFrame)), sendChecksum_(std::move(sendChecksum)) {
    requireLockstepMode();   // float build: refuse before touching the simulation (LockstepMode.h)
    if (!sim_.canAttachSession(WorldRole::LockstepPeer))
        throw std::invalid_argument("incompatible rollback simulation");
    previousCowSnapshots_ = sim_.world().cowSnapshotsEnabled();
    if (cfg_.incrementalWorldSnapshots) sim_.world().enableCowSnapshots(true);
    setControlled(std::move(controlled));
    const uint32_t window = controlled_.empty() ? 0 : cfg_.rollbackWindow;
    ring_.resize(window + 2);
    nextFrame_ = sim_.tick() + cfg_.inputDelay;
    static_assert(offsetof(Facts, seconds) == offsetof(PeerFacts, seconds) && offsetof(Facts, result) == offsetof(PeerFacts, result) &&
                  offsetof(Facts, broken) == offsetof(PeerFacts, broken) && offsetof(SessionStats, predictedTicks) == offsetof(PeerCounts, predicted));
    rules_ = std::make_unique<Rules>(4096, [&] {
        const auto asked = [](void* self, PeerAsk what, int64_t x, int64_t y, int64_t z, int64_t w) {
            const fledge::detail::InMemory outside(nullptr);
            return static_cast<RollbackSession*>(self)->ask(what, x, y, z, w);
        };
        return nemi_fdg_net_peer({asked, this}, fledge::sameLayout<fl_arr_PeerFacts>(facts_), fledge::sameLayout<fl_arr_PeerCounts>(stats_), cfg_.inputDelay,
                                 window, cfg_.checksumInterval, cfg_.catchUpBudgetMs, cfg_.retainCheckpoints);
    });
    sim_.bindSession(WorldRole::LockstepPeer, [this](Command&& c) { return submitLocal(std::move(c)); });
}

RollbackSession::~RollbackSession() {
    sim_.setCommandSink(nullptr);
    if (cfg_.incrementalWorldSnapshots && !previousCowSnapshots_) {
        // Release shared snapshots before returning World to legacy deep-copy mode.
        ring_.clear();
        sim_.world().enableCowSnapshots(false);
    }
}

int64_t RollbackSession::tell(int op, int64_t x, int64_t y, double seconds) {
    const int64_t r = rules_->call(PeerOp(op), x, y, seconds);
    if (thrown_) std::rethrow_exception(std::exchange(thrown_, nullptr));
    return r;
}

uint32_t RollbackSession::submitLocal(Command&& c) {
    if (std::find(controlled_.begin(), controlled_.end(), c.player) == controlled_.end()) return 0; // not ours: ignore
    collecting_.push_back(std::move(c));
    return std::max(nextFrame_, sim_.tick() + cfg_.inputDelay);
}

void RollbackSession::confirm(uint32_t first, uint32_t count, const std::vector<Command>& cmds) {
    if (first <= facts_.confirmedNext && first + count > facts_.confirmedNext)
        for (auto& c : cmds) if (c.tick >= first && c.tick < first + count) arrived_[c.tick].push_back(c);
    tell(PeerOp_CONFIRM, first, count, 0);
    arrived_.clear();
}

// The confirmed commands of a tick. True when the tick is past and ran with others.
bool RollbackSession::take(uint32_t tick, bool past) {
    std::vector<Command> list;
    if (auto it = arrived_.find(tick); it != arrived_.end()) list = std::move(it->second);
    std::sort(list.begin(), list.end(), canonicalLess);
    bool other = false;
    if (past) {
        auto it = applied_.find(tick);
        other = it != applied_.end() ? !(list == it->second) : !list.empty();
        if (it != applied_.end()) applied_.erase(it);
    }
    confirmed_[tick] = std::move(list);
    local_.erase(tick);
    return other;
}

void RollbackSession::serverTime(uint32_t serverTick, uint32_t rttMs, uint64_t nowMs) {
    facts_.serverTick = serverTick; facts_.rtt = rttMs; facts_.serverAt = int64_t(nowMs); facts_.haveServerTime = true;
}

void RollbackSession::clockRate(uint32_t serverTick, uint32_t rateQ16, uint32_t rttMs, uint64_t nowMs) {
    // the server's clock was re-based at serverTick: take it as a clock sample at the old rate first
    serverTime(serverTick, rttMs, nowMs);
    facts_.rate = double(rateQ16) / 65536.0;
}

int32_t RollbackSession::drift(uint64_t nowMs) const {
    if (!facts_.haveServerTime) return 0;
    const fledge::detail::SmallMemory memory;
    return nemi_fdg_pace_ahead(sim_.tick(), facts_.serverTick, nowMs - uint64_t(facts_.serverAt), facts_.rtt, sim_.tickRate(), facts_.rate);
}

bool RollbackSession::step(bool frame, uint32_t tick, bool confirmed, size_t place) {
    // Readiness and input injection are one Simulation owner operation.
    return sim_.stepWithInput([&] {
        const uint32_t s = sim_.tick();
        if (frame) {   // everything issued until now executes in `tick`
            std::map<uint8_t, uint32_t> seq;
            for (auto& c : collecting_) { c.tick = tick; c.seq = ++seq[c.player]; }
            std::sort(collecting_.begin(), collecting_.end(), canonicalLess);
            sendFrame_(tick, collecting_);
            if (tick >= facts_.confirmedNext) local_[tick] = collecting_;
            collecting_.clear();
            nextFrame_ = tick + 1;
        }
        std::vector<Command> inputs;
        const auto& from = confirmed ? confirmed_ : local_;
        if (!confirmed) sim_.saveState(ring_[place]);
        if (auto it = from.find(s); it != from.end()) inputs = it->second;
        if (!confirmed) applied_[s] = inputs;
        for (auto& c : inputs) sim_.injectSessionFrame(std::move(c));
    });
}

std::shared_ptr<const SimSnapshot> RollbackSession::checkpoint(uint32_t tick, uint64_t hash) const {
    if (facts_.broken || !tick || tick > facts_.confirmedNext || facts_.rollbackTo != UINT32_MAX) return {};
    for (const auto& state : recovery_) {
        if (!state || state->tick != tick) continue;
        for (auto it = confirmedChecksums_.rbegin(); it != confirmedChecksums_.rend() && it->first >= tick; ++it)
            if (it->first == tick && it->second == hash) return state;
    }
    return {};
}

void RollbackSession::rewind(size_t place) {
    if (rollbackHook_) rollbackHook_(true);
    // Already submitted inputs are replayed below. Keep the local producer
    // clock at the send frontier even when the predicted world rolls back.
    if (const auto* history = sim_.world().resourceConst<LocalInputHistory>(); history && history->carryToPrediction)
        history->carryToPrediction(sim_.world(), ring_[place].world);
    sim_.loadState(ring_[place]);
}

int64_t RollbackSession::ask(int what, int64_t x, int64_t y, int64_t z, int64_t w) {
    if (what == PeerAsk_TICK) return sim_.tick();
    if (thrown_) return 0;
    try {
        switch (PeerAsk(what)) {
        case PeerAsk_STEP: return step(x != 0, uint32_t(y), z == 1, size_t(w));
        case PeerAsk_TAKE: return take(uint32_t(x), y != 0);
        case PeerAsk_FORGET:   // confirmed inputs below the oldest tick we could still roll back to
            while (!confirmed_.empty() && int64_t(confirmed_.begin()->first) + 1 < x) confirmed_.erase(confirmed_.begin());
            return 0;
        case PeerAsk_CHECKSUM: return int64_t(sim_.checksum());
        case PeerAsk_CHECKPOINT: {
            auto& state = recovery_[x];
            if (!state || state.use_count() > 1) state = std::make_shared<SimSnapshot>();
            sim_.saveState(*state);
            return 0;
        }
        case PeerAsk_RESULT: return sim_.result();
        case PeerAsk_REWIND: rewind(size_t(x)); return 0;
        case PeerAsk_REWOUND: if (rollbackHook_) rollbackHook_(false); return 0;
        case PeerAsk_SEND_CHECKSUM:
            sendChecksum_(uint32_t(x), uint64_t(y));
            confirmedChecksums_.emplace_back(uint32_t(x), uint64_t(y));   // match recording (lockstep/MatchRecord.h)
            return 0;
        case PeerAsk_WANTED_RATE: return sendClockRate_ ? nemi_fdg_pace_asked(sim_.module().speedScale(sim_)) : 0;
        case PeerAsk_SEND_RATE: sendClockRate_(uint32_t(x), uint32_t(y)); return 0;
        case PeerAsk_CLOCK: return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        case PeerAsk_TICK: break;
        }
    } catch (...) { thrown_ = std::current_exception(); }
    return 0;
}

double RollbackSession::renderAlpha() const {
    // A stall or the catch-up budget can leave one or more full ticks queued. Never extrapolate.
    return std::clamp(facts_.seconds * sim_.tickRate(), 0.0, 1.0);
}

int RollbackSession::update(double seconds, uint64_t nowMs) {
    facts_.tickRate = int32_t(sim_.tickRate());
    return int(tell(PeerOp_UPDATE, int64_t(nowMs), 0, seconds));
}

} // namespace nemi::net
