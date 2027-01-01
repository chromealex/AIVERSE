// Messages of a match as bytes, whole and damaged (engine/net/fledge/NetMessage.cpp). The digest is that of the C++ that the Fledge code
// took the place of.
#include "engine/net/BattleProtocol.h"
#include <cstdio>
#include <string>
using namespace nemi;
using namespace nemi::net;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state >> 20u) % n;
}
static uint32_t hash = 2166136261u;
static void add(uint64_t x) { hash = (hash ^ uint32_t(x ^ x >> 32u)) * 16777619u; }
static void add(const Bytes& bytes) {
    add(bytes.size());
    for (const auto b : bytes) add(b);
}

template <class T> static void number(T& x) {
    uint64_t v = below(1u << 30u);
    if (below(3) == 0) v = v * 0x9E3779B97F4A7C15u;
    if (below(3) == 0) v %= 5;
    x = T(v);
}
static void text(std::string& s) {
    for (uint32_t n = below(20) ? below(12) : 60 + below(80); n > 0; --n) s += char(32 + below(90));
}
static void bytes(Bytes& b) {
    for (uint32_t n = below(40); n > 0; --n) b.push_back(uint8_t(below(256)));
}
template <class T, class F> static void several(std::vector<T>& list, F&& fill) {
    list.resize(below(6));
    for (auto& x : list) fill(x);
}

static void fill(std::vector<Command>& list, bool live) {
    several(list, [&](Command& c) {
        number(c.tick);
        number(c.flags);
        number(c.seq);
        number(c.param);
        if (live) c.type = kLiveEditCommand;
        else {
            number(c.type);
            number(c.player);
        }
        several(c.units, [](Entity& e) { e = Entity::fromPacked(below(1000000)); });
        c.target = Entity::fromPacked(below(1000000));
        several(c.args, [](int64_t& x) { number(x); });
    });
}
static void fill(NetText& t) {
    text(t.key);
    for (uint32_t n = below(19); n > 0; --n) {
        std::string name, value;
        text(name);
        text(value);
        if (below(2)) t.num(name, int64_t(below(1000)) - 500);
        else t.str(name, value);
    }
}
static void fill(MapInfo& m) {
    text(m.file);
    text(m.title);
    number(m.dataHash);
    several(m.slotTeams, [](uint8_t& team) { number(team); });
}
static void fill(RoomSettings& s) {
    number(s.tickRate);
    number(s.inputDelay);
    number(s.rollbackWindow);
    number(s.lagToleranceMs);
    number(s.checksumInterval);
    number(s.spectatorDelayTicks);
    s.allowSpectators = below(2) != 0;
}

// Reads a message, whole and with damage, and writes what was read again.
template <class M, class Again> static void check(const Bytes& message, Again&& again) {
    add(message);
    for (int round = 0; round < 6; ++round) {
        Bytes body(message.begin() + 1, message.end());
        if (round && !body.empty()) {
            const size_t at = below(uint32_t(body.size()));
            const uint32_t way = below(3);
            if (way == 0) body.resize(at);
            else if (way == 1) body[at] = uint8_t(below(256));
            else body.insert(body.begin() + std::ptrdiff_t(at), uint8_t(below(4)));
        }
        ByteReader r(body.data(), body.size());
        M m;
        const bool good = decode(r, m);
        add(good);
        if (!good) continue;
        add(r.atEnd());
        add(again(m));
    }
}
template <class M> static void check(const M& m) {
    check<M>(encode(m), [](const M& read) { return encode(read); });
}

static void lobby() {
    HelloMsg hello;
    if (below(4) == 0) number(hello.protocol);
    text(hello.name);
    text(hello.gameId);
    number(hello.clientKey);
    number(hello.resumeSeed);
    check(hello);
    WelcomeMsg welcome;
    text(welcome.serverName);
    number(welcome.clientId);
    several(welcome.queues, [](QueueInfo& q) { text(q.id); text(q.title); number(q.teams); });
    check(welcome);
    ErrorMsg error;
    number(error.code);
    fill(error.text);
    check(error);
    std::vector<RoomSummary> rooms;
    several(rooms, [](RoomSummary& s) { number(s.id); text(s.name); text(s.mapTitle); number(s.dataHash); number(s.slots); });
    check(rooms);
    RoomStateMsg room;
    text(room.name);
    fill(room.map);
    fill(room.settings);
    room.phase = RoomPhase(below(3));
    several(room.slots, [](SlotEntry& s) { s.kind = SlotKind(below(4)); number(s.clientId); text(s.name); s.ready = below(2) != 0; });
    several(room.spectators, [](Spectator& s) { number(s.clientId); text(s.name); });
    check(room);
    QueueStatusMsg queue;
    number(queue.state);
    text(queue.queueId);
    number(queue.waitedSec);
    check(queue);
    ChatMsg chat;
    number(chat.from);
    text(chat.name);
    text(chat.text);
    check<ChatMsg>(encode(Msg::Chat, chat), [](const ChatMsg& m) { return encode(Msg::ChatMsg, m); });
}

static void match() {
    MatchStartMsg start;
    number(start.seed);
    fill(start.settings);
    fill(start.map);
    several(start.players, [](MatchPlayer& p) { number(p.slot); number(p.team); p.kind = SlotKind(below(4)); text(p.name); });
    several(start.controlled, [](uint8_t& slot) { number(slot); });
    check(start);
    TickBatchMsg batch;
    number(batch.first);
    fill(batch.commands, false);
    check(batch);
    InputFrameMsg input;
    number(input.tick);
    fill(input.commands, false);
    check(input);
    LivePatchMsg patch;
    patch.first = below(4200);
    fill(patch.commands, true);
    check<LivePatchMsg>(encode(patch, below(2) != 0), [](const LivePatchMsg& m) { return encode(m, true); });
    ClockRateMsg rate;
    rate.rate = below(2) ? kClockRateMin - 2 + below(4) : kClockRateMax - 2 + below(4);
    check<ClockRateMsg>(encode(rate, below(2) != 0), [](const ClockRateMsg& m) { return encode(m, true); });
    ChecksumMsg sum;
    number(sum.hash);
    check(sum);
    MatchResultMsg result;
    number(result.result);
    number(result.hash);
    check(result);
    PlayerStatusMsg status;
    number(status.slot);
    check(status);
    DesyncMsg desync;
    several(desync.hashes, [](std::pair<uint8_t, uint64_t>& h) { number(h.first); number(h.second); });
    check(desync);
    MatchEndMsg end;
    number(end.result);
    fill(end.reason);
    several(end.ratingDelta, [](std::pair<uint8_t, int32_t>& d) { number(d.first); number(d.second); });
    check(end);
}

static void rest() {
    VoiceControlMsg voice;
    voice.op = VoiceOp(below(10));
    number(voice.target);
    number(voice.on);
    number(voice.xCm);
    number(voice.zCm);
    check(voice);
    MarkupPauseMsg markup;
    number(markup.on);
    check(markup);
    MatchPauseMsg pause;
    pause.paused = uint8_t(below(3));
    number(pause.tick);
    text(pause.byName);
    check(pause);
    MatchPayloadMsg payload;
    number(payload.matchId);
    text(payload.compatKey);
    bytes(payload.gameData);
    several(payload.players, [](BattlePlayer& p) { number(p.slot); text(p.name); bytes(p.loadout); });
    check(payload);
    ResultReportMsg report;
    number(report.tick);
    bytes(report.blob);
    check(report);
}

// The most that a message may hold, and one more.
static void limits() {
    for (const size_t size : {kMaxReportBytes, kMaxReportBytes + 1}) {
        ResultReportMsg report;
        report.blob.resize(size, 7);
        check(report);
    }
    for (const size_t size : {kLivePatchMaxCommands, kLivePatchMaxCommands + 1}) {
        LivePatchMsg patch;
        patch.commands.resize(size);
        for (auto& c : patch.commands) c.type = kLiveEditCommand;
        check<LivePatchMsg>(encode(patch, true), [](const LivePatchMsg& m) { return encode(m, true); });
    }
    for (const size_t size : {64u, 65u}) {
        MatchStartMsg start;
        start.map.slotTeams.resize(size);
        check(start);
    }
    add(encodeAway(true));
    add(encodeVoiceMessage(Msg::Voice, encodeAway(false).data(), 2));
}

int main() {
    for (int round = 0; round < 400; ++round) {
        lobby();
        match();
        rest();
    }
    limits();
    std::printf("messages of a match: digest %08x\n", hash);
    return hash != 0xafdc05f8u;
}
