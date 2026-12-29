#pragma once
// MARKUP Stage 6A: repro bundle. Reuses the existing replay owner (engine/sim/
// Replay.h: setup identity + executed command stream + checksums), the same
// data the client's replay MatchFile carries, so an agent can reproduce the
// marked frame exactly: replay to the captured tick, compare the authoritative
// checksum, then verify a fix on the same frame. Commands include accepted
// LivePatch object edits (recorded player-0 system commands). No new
// serialization, no private paths, bounded size, explicit consent only.
#include "MarkupCauses.h"
#include "MarkupEdits.h"
#include "MarkupRedact.h"
#include "MarkupSession.h"
#include "engine/data/Json.h"
#include "engine/sim/LiveEdit.h"
#include "engine/sim/Replay.h"
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::markup {

// Logical project-relative content paths only (as the client's content reader
// uses them). Absolute paths, drive letters, parent segments and URLs refused.
bool reproPath(std::string_view p) noexcept;

struct ReproLimits {
    std::size_t maxCommands=1u<<20;      // executed commands since match start
    std::size_t maxEncodedBytes=64u<<20; // Replay::encode size
};
struct ReproSource {
    std::string module, rulesPath, mapPath;
    std::uint64_t dataHash=0;
};

// The marked frame: recorded when the paused frame is captured, BEFORE any
// developer or agent edit at that tick. Executed commands only grow (an exact
// rollback restores the earlier count), so the prefix is that frame's input.
struct ReproEvent {
    Entity a,b;
    std::uint16_t type;
    SimEvent::Presentation presentation;
};
struct ReproPoint {
    std::uint32_t tick=0;
    std::uint64_t checksum=0;
    std::size_t executedCount=0;
    bool valid=false;
    std::vector<ReproEvent> eventTail{};
    std::size_t skippedEvents=0;
    std::shared_ptr<const CauseReport> causes{};
    std::uint64_t restoreSerial=0;
};
inline ReproPoint reproPoint(Simulation& sim) {
    ReproPoint point{sim.tick(),sim.checksum(),sim.executedCommands().size(),true};
    point.restoreSerial=sim.stateRestoreSerial();
    if(const auto* trace=sim.executionTrace())point.causes=std::make_shared<CauseReport>(*trace);
    // A later preview can clear or replace the buffer. Freeze only identities
    // and numeric tags, never messages, positions or presentation payloads.
    const auto& events=sim.events();
    constexpr std::size_t limit=64;
    point.skippedEvents=events.size()>limit?events.size()-limit:0;
    point.eventTail.reserve(events.size()-point.skippedEvents);
    for(std::size_t i=point.skippedEvents;i<events.size();++i) {
        const auto& e=events[i];
        point.eventTail.push_back({e.a,e.b,e.type,e.presentation});
    }
    return point;
}

// Replay from match start to the marked frame. Call on the simulation owner
// between ticks; it does not mutate. Refuses when the command history no
// longer extends the marked frame (restart, rollback below it, other match).
inline std::optional<Replay> reproReplay(Simulation& sim,const ReproSource& src,const ReproPoint& at,
                                         ReproLimits limits={}) {
    if(!at.valid||at.restoreSerial!=sim.stateRestoreSerial()||!reproPath(src.rulesPath)||!reproPath(src.mapPath)||src.module.empty()||src.module.size()>64)return {};
    const auto& commands=sim.executedCommands();
    if(at.executedCount>commands.size()||at.executedCount>limits.maxCommands||sim.tick()<at.tick)return {};
    for(std::size_t i=0;i<at.executedCount;++i)if(commands[i].tick>at.tick)return {};
    Replay r;
    r.module=src.module;r.rulesPath=src.rulesPath;r.mapPath=src.mapPath;r.dataHash=src.dataHash;
    r.seed=sim.config().seed;r.tickRate=sim.tickRate();r.inputDelay=sim.config().inputDelayTicks;
    r.endTick=at.tick;r.finalChecksum=at.checksum;
    r.commands.assign(commands.begin(),commands.begin()+std::ptrdiff_t(at.executedCount));
    if(r.encode().size()>limits.maxEncodedBytes)return {};
    return r;
}

struct ReproSelection {
    std::uint64_t packed;
    bool projected;
};

// GPU-TWIN: exempt — bounded diagnostic export on explicit local save.
// Command references are observations. Even an executed order may have
// been ignored by its owner. No causal links are inferred from proximity.
Json reproEntityTrace(const Replay& r,const ReproPoint& at,ReproSelection pick,
                      std::span<const std::string> terms={});

// Human/agent readable manifest next to the replay. No paths beyond the
// logical content paths, no account or device identity.
std::string reproManifest(const Replay& r,FrameKey frame,std::optional<std::uint64_t> mapIndex,
                          std::string_view replayFile,const ReproPoint* at=nullptr,
                          std::optional<ReproSelection> selection={},std::span<const std::string> terms={});

// Deterministic reproduction check used by tests and tools: a fresh
// simulation built by the caller from the same rules/map/seed replays the
// commands to the captured tick and must reach the captured checksum.
inline bool reproReaches(Simulation& fresh,const Replay& r) {
    if(fresh.tick()!=0||fresh.config().seed!=r.seed||fresh.tickRate()!=r.tickRate)return false;
    for(const auto& c:r.commands)fresh.inject(c);
    while(fresh.tick()<r.endTick)fresh.step();
    return fresh.tick()==r.endTick&&fresh.checksum()==r.finalChecksum;
}

} // namespace nemi::markup
