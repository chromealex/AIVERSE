#pragma once
// MARKUP Stage 6A: repro bundle. Reuses the existing replay owner (engine/sim/
// Replay.h: setup identity + executed command stream + checksums), the same
// data the client's replay MatchFile carries, so an agent can reproduce the
// marked frame exactly: replay to the captured tick, compare the authoritative
// checksum, then verify a fix on the same frame. Commands include accepted
// LivePatch object edits (recorded player-0 system commands). No new
// serialization, no private paths, bounded size, explicit consent only.
#include "MarkupSession.h"
#include "engine/sim/Replay.h"
#include "engine/sim/Simulation.h"
#include <cstdio>
#include <optional>
#include <string>
#include <string_view>

namespace aiverse::markup {

// Logical project-relative content paths only (as the client's content reader
// uses them). Absolute paths, drive letters, parent segments and URLs refused.
inline bool reproPath(std::string_view p) noexcept {
    if(p.empty()||p.size()>256||p.front()=='/'||p.front()=='\\'||p.find(':')!=std::string_view::npos||
       p.find('\\')!=std::string_view::npos)return false;
    std::size_t start=0;
    while(start<=p.size()) {
        const auto end=p.find('/',start);
        const auto seg=p.substr(start,end==std::string_view::npos?std::string_view::npos:end-start);
        if(seg.empty()||seg==".."||seg==".")return false;
        if(end==std::string_view::npos)break;
        start=end+1;
    }
    for(char c:p)if(static_cast<unsigned char>(c)<0x20)return false;
    return true;
}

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
struct ReproPoint {
    std::uint32_t tick=0;
    std::uint64_t checksum=0;
    std::size_t executedCount=0;
    bool valid=false;
};
inline ReproPoint reproPoint(Simulation& sim) {
    return {sim.tick(),sim.checksum(),sim.executedCommands().size(),true};
}

// Replay from match start to the marked frame. Call on the simulation owner
// between ticks; it does not mutate. Refuses when the command history no
// longer extends the marked frame (restart, rollback below it, other match).
inline std::optional<Replay> reproReplay(Simulation& sim,const ReproSource& src,const ReproPoint& at,
                                         ReproLimits limits={}) {
    if(!at.valid||!reproPath(src.rulesPath)||!reproPath(src.mapPath)||src.module.empty()||src.module.size()>64)return {};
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

// Human/agent readable manifest next to the replay. No paths beyond the
// logical content paths, no account or device identity.
inline std::string reproManifest(const Replay& r,FrameKey frame,std::optional<std::uint64_t> mapIndex,
                                 std::string_view replayFile) {
    char checksum[24];
    std::snprintf(checksum,sizeof checksum,"%016llx",static_cast<unsigned long long>(r.finalChecksum));
    std::string s="{\n  \"schema\": 1,\n  \"kind\": \"aiverse-markup-repro\",\n";
    s+="  \"replay\": \""+std::string(replayFile)+"\",\n";
    s+="  \"module\": \""+r.module+"\",\n  \"rules\": \""+r.rulesPath+"\",\n  \"map\": \""+r.mapPath+"\",\n";
    if(mapIndex)s+="  \"mapIndex\": "+std::to_string(*mapIndex)+",\n";
    s+="  \"seed\": "+std::to_string(r.seed)+",\n  \"tickRate\": "+std::to_string(r.tickRate)+",\n";
    s+="  \"tick\": "+std::to_string(r.endTick)+",\n  \"checksum\": \""+checksum+"\",\n";
    s+="  \"commands\": "+std::to_string(r.commands.size())+",\n";
    s+="  \"frame\": {\"epoch\": "+std::to_string(frame.epoch)+", \"serial\": "+std::to_string(frame.serial)+
       ", \"width\": "+std::to_string(frame.width)+", \"height\": "+std::to_string(frame.height)+"},\n";
    s+="  \"verify\": \"Replay to tick and compare checksum; the client replay slot fails with 'Replay checksum mismatch' otherwise.\"\n}\n";
    return s;
}

// Deterministic reproduction check used by tests and tools: a fresh
// simulation built by the caller from the same rules/map/seed replays the
// commands to the captured tick and must reach the captured checksum.
inline bool reproReaches(Simulation& fresh,const Replay& r) {
    if(fresh.tick()!=0||fresh.config().seed!=r.seed||fresh.tickRate()!=r.tickRate)return false;
    for(const auto& c:r.commands)fresh.inject(c);
    while(fresh.tick()<r.endTick)fresh.step();
    return fresh.tick()==r.endTick&&fresh.checksum()==r.finalChecksum;
}

} // namespace aiverse::markup
