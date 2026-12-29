// The messages of engine/net/Protocol.h and BattleProtocol.h as bytes are Fledge (net_message.fdg). A message goes there and comes
// back as a row of numbers; `fields` lists the values of each kind in the order of its layout, for both ways.
#include "engine/fledge/Call.h"
#include "engine/net/BattleProtocol.h"
#include <concepts>
#include <utility>

namespace nemi::net {
using namespace nemi::fledge::detail;

namespace {
constexpr int kMapRow = 200, kSettingsRow = 201;   // MAP and SETTINGS in net_message.fdg

template <class M, class T> concept Is = std::same_as<std::remove_const_t<M>, T>;
template <class T> concept Number = std::integral<T> || std::is_enum_v<T>;

constexpr size_t kSpare = 64;       // SPARE in net_message.fdg
constexpr size_t kKept = 1 << 16;   // numbers and bytes of a row whose memory the thread keeps for the next message

struct Row {
    std::vector<int64_t> numbers;
    Bytes bytes;
    void tidy() {
        if (numbers.capacity() > kKept) numbers = {};
        if (bytes.capacity() > kKept) bytes = {};
    }
};
Row& threadRow() {
    static thread_local Row row;
    return row;
}

// Fills a row.
class Out {
public:
    template <Number T> void one(const T& x) { row_.push_back(int64_t(x)); }
    void flag(uint8_t on) { one(on != 0); }
    void bytes(const auto& from) {
        row_.push_back(int64_t(bytes_.size()));
        row_.push_back(int64_t(from.size()));
        bytes_.insert(bytes_.end(), from.begin(), from.end());
    }
    void text(const std::string& s) { bytes(s); }
    void list(const auto& all, auto&& item) {
        one(all.size());
        for (auto& x : all) item(x);
    }
    void words(const NetText& t) {
        text(t.key);
        list(t.args, [&](const NetText::Arg& a) {
            text(a.name);
            one(a.isNum);
            if (!a.isNum) return text(a.text);
            one(a.n);
            one(0);
        });
    }
    void command(const Command& c) {
        one(c.tick); one(c.player); one(c.flags); one(c.type); one(c.seq);
        list(c.units, [&](Entity e) { one(e.packed()); });
        one(c.target.packed());
        one(c.point.x.bits()); one(c.point.y.bits()); one(c.point.z.bits());
        one(c.param);
        list(c.args, [&](int64_t x) { one(x); });
    }
    Bytes packet(int kind, bool named) {
        Bytes out(row_.size() * 8 + bytes_.size() + named);
        if (named) out[0] = uint8_t(kind);
        const SmallMemory memory;
        const int32_t size = nemi_fdg_message_write(kind, items(std::span(row_)), items(std::span(bytes_)), items(std::span(out).subspan(named)));
        out.resize(size_t(size) + named);
        return out;
    }
    Out() { row_.clear(); bytes_.clear(); }
    ~Out() { kept_.tidy(); }
    Out(const Out&) = delete;
    Out& operator=(const Out&) = delete;

private:
    Row& kept_ = threadRow();
    std::vector<int64_t>& row_ = kept_.numbers;
    Bytes& bytes_ = kept_.bytes;
};

// Takes the values out of a row that Fledge has checked.
class In {
public:
    In(const int64_t* row, const uint8_t* bytes) : at_(row), bytes_(bytes) {}
    template <Number T> void one(T& x) { x = T(*at_++); }
    void flag(uint8_t& on) { one(on); }
    void bytes(auto& to) {
        const uint8_t* from = bytes_ + next();
        to.assign(from, from + next());
    }
    void text(std::string& s) { bytes(s); }
    void list(auto& all, auto&& item) {
        all.clear();
        all.resize(size_t(next()));
        for (auto& x : all) item(x);
    }
    void words(NetText& t) {
        std::string s, value;
        text(s);
        t = NetText(std::move(s));
        for (int64_t n = next(); n > 0; --n) {
            text(s);
            if (next()) { t.num(std::move(s), next()); ++at_; }
            else { text(value); t.str(std::move(s), std::move(value)); }
        }
    }
    void command(Command& c) {
        one(c.tick); one(c.player); one(c.flags); one(c.type); one(c.seq);
        list(c.units, [&](Entity& e) { e = Entity::fromPacked(uint64_t(next())); });
        c.target = Entity::fromPacked(uint64_t(next()));
        c.point.x = realFromBits(uint64_t(next()));
        c.point.y = realFromBits(uint64_t(next()));
        c.point.z = realFromBits(uint64_t(next()));
        one(c.param);
        list(c.args, [&](int64_t& x) { one(x); });
    }

private:
    int64_t next() { return *at_++; }
    const int64_t* at_;
    const uint8_t* bytes_;
};

void commands(auto& f, auto& all) { f.list(all, [&](auto& c) { f.command(c); }); }

void fields(auto& f, Is<MapInfo> auto& m) {
    f.text(m.file); f.text(m.title); f.one(m.dataHash);
    f.list(m.slotTeams, [&](auto& team) { f.one(team); });
}
void fields(auto& f, Is<RoomSettings> auto& s) {
    f.one(s.tickRate); f.one(s.inputDelay); f.one(s.rollbackWindow); f.one(s.lagToleranceMs);
    f.one(s.checksumInterval); f.one(s.spectatorDelayTicks); f.one(s.allowSpectators);
}
void fields(auto& f, Is<HelloMsg> auto& m) {
    f.one(m.protocol); f.text(m.name); f.text(m.gameId); f.one(m.clientKey); f.one(m.reconnectToken);
    f.one(m.resumeSeed); f.one(m.resumeTick);
}
void fields(auto& f, Is<WelcomeMsg> auto& m) {
    f.one(m.clientId); f.one(m.reconnectToken); f.text(m.serverName); f.one(m.resumed);
    f.list(m.queues, [&](auto& q) { f.text(q.id); f.text(q.title); f.one(q.teams); f.one(q.teamSize); f.one(q.botFill); });
}
void fields(auto& f, Is<ErrorMsg> auto& m) { f.one(m.code); f.words(m.text); }
void fields(auto& f, Is<std::vector<RoomSummary>> auto& rooms) {
    f.list(rooms, [&](auto& s) {
        f.one(s.id); f.text(s.name); f.text(s.gameId); f.text(s.mapFile); f.text(s.mapTitle); f.one(s.dataHash);
        f.one(s.occupied); f.one(s.slots); f.one(s.phase);
    });
}
void fields(auto& f, Is<RoomStateMsg> auto& m) {
    f.one(m.id); f.one(m.hostId); f.text(m.name); f.text(m.gameId);
    fields(f, m.map); fields(f, m.settings);
    f.one(m.phase); f.one(m.matchmade);
    f.list(m.slots, [&](auto& s) { f.one(s.kind); f.one(s.clientId); f.text(s.name); f.one(s.ready); f.one(s.connected); });
    f.list(m.spectators, [&](auto& s) { f.one(s.clientId); f.text(s.name); });
}
void fields(auto& f, Is<QueueStatusMsg> auto& m) { f.one(m.state); f.text(m.queueId); f.one(m.waitedSec); f.one(m.inQueue); }
void fields(auto& f, Is<MatchStartMsg> auto& m) {
    f.one(m.roomId); f.one(m.seed); fields(f, m.settings); fields(f, m.map); f.text(m.gameId);
    f.list(m.players, [&](auto& p) { f.one(p.slot); f.one(p.team); f.one(p.kind); f.one(p.clientId); f.text(p.name); });
    f.one(m.localSlot);
    f.list(m.controlled, [&](auto& slot) { f.one(slot); });
    f.one(m.resumed);
}
void fields(auto& f, Is<TickBatchMsg> auto& m) { f.one(m.serverTick); f.one(m.first); f.one(m.count); commands(f, m.commands); }
void fields(auto& f, Is<InputFrameMsg> auto& m) { f.one(m.tick); commands(f, m.commands); }
void fields(auto& f, Is<ChecksumMsg> auto& m) { f.one(m.tick); f.one(m.hash); }
void fields(auto& f, Is<ClockRateMsg> auto& m) { f.one(m.tick); f.one(m.rate); }
void fields(auto& f, Is<VoiceControlMsg> auto& m) {
    f.one(m.op); f.one(m.target); f.flag(m.on); f.one(m.xCm); f.one(m.yCm); f.one(m.zCm);
}
void fields(auto& f, Is<MarkupPauseMsg> auto& m) { f.flag(m.on); }
void fields(auto& f, Is<MatchPauseMsg> auto& m) {
    f.one(m.paused); f.one(m.bySlot); f.one(m.orphaned); f.one(m.tick); f.one(m.byClient); f.text(m.byName);
}
void fields(auto& f, Is<LivePatchMsg> auto& m) { f.one(m.tick); f.one(m.byClient); f.one(m.first); commands(f, m.commands); }
void fields(auto& f, Is<MatchResultMsg> auto& m) { f.one(m.tick); f.one(m.result); f.one(m.hash); }
void fields(auto& f, Is<PlayerStatusMsg> auto& m) { f.one(m.slot); f.one(m.status); }
void fields(auto& f, Is<DesyncMsg> auto& m) {
    f.one(m.tick);
    f.list(m.hashes, [&](auto& h) { f.one(h.first); f.one(h.second); });
}
void fields(auto& f, Is<MatchEndMsg> auto& m) {
    f.one(m.result); f.words(m.reason);
    f.list(m.ratingDelta, [&](auto& d) { f.one(d.first); f.one(d.second); });
}
void fields(auto& f, Is<ChatMsg> auto& m) { f.one(m.from); f.text(m.name); f.text(m.text); }
void fields(auto& f, Is<MatchPayloadMsg> auto& m) {
    f.one(m.matchId); f.text(m.compatKey); f.text(m.mapId); f.bytes(m.gameData);
    f.list(m.players, [&](auto& p) { f.one(p.slot); f.one(p.team); f.one(p.kind); f.text(p.name); f.bytes(p.loadout); });
    f.one(m.joinTimeoutMs); f.one(m.maxDurationSec);
}
void fields(auto& f, Is<ResultReportMsg> auto& m) { f.one(m.tick); f.bytes(m.blob); }

template <class M> Bytes packed(int kind, const M& m, bool named = true) {
    Out out;
    fields(out, m);
    return out.packet(kind, named);
}
template <class M> Bytes packed(Msg kind, const M& m) { return packed(int(kind), m); }

template <class M> bool unpacked(int kind, ByteReader& r, M& m) {
    const std::span<const uint8_t> bytes = r.rest();
    if (!r.ok() || bytes.size() > kMost) return false;
    Row& kept = threadRow();
    if (kept.numbers.size() < bytes.size() + kSpare) kept.numbers.resize(bytes.size() + kSpare);
    int32_t used = -1;
    {
        const SmallMemory memory;
        used = nemi_fdg_message_read(kind, items(bytes), items(std::span(kept.numbers)));
    }
    if (used < 0) return false;
    In in(kept.numbers.data(), bytes.data());
    fields(in, m);
    kept.tidy();
    r.skip(size_t(used));
    return true;
}
template <class M> bool unpacked(Msg kind, ByteReader& r, M& m) { return unpacked(int(kind), r, m); }

void append(ByteWriter& w, const Bytes& bytes) { w.buf.insert(w.buf.end(), bytes.begin(), bytes.end()); }
} // namespace

void write(ByteWriter& w, const MapInfo& m) { append(w, packed(kMapRow, m, false)); }
bool read(ByteReader& r, MapInfo& m) { return unpacked(kMapRow, r, m); }
void write(ByteWriter& w, const RoomSettings& s) { append(w, packed(kSettingsRow, s, false)); }
bool read(ByteReader& r, RoomSettings& s) { return unpacked(kSettingsRow, r, s); }

Bytes encode(const HelloMsg& m) { return packed(Msg::Hello, m); }
bool decode(ByteReader& r, HelloMsg& m) { return unpacked(Msg::Hello, r, m); }
Bytes encode(const WelcomeMsg& m) { return packed(Msg::Welcome, m); }
bool decode(ByteReader& r, WelcomeMsg& m) { return unpacked(Msg::Welcome, r, m); }
Bytes encode(const ErrorMsg& m) { return packed(Msg::Error, m); }
bool decode(ByteReader& r, ErrorMsg& m) { return unpacked(Msg::Error, r, m); }
Bytes encode(const std::vector<RoomSummary>& rooms) { return packed(Msg::RoomList, rooms); }
bool decode(ByteReader& r, std::vector<RoomSummary>& rooms) { return unpacked(Msg::RoomList, r, rooms); }
Bytes encode(const RoomStateMsg& m) { return packed(Msg::RoomState, m); }
bool decode(ByteReader& r, RoomStateMsg& m) { return unpacked(Msg::RoomState, r, m); }
Bytes encode(const QueueStatusMsg& m) { return packed(Msg::QueueStatus, m); }
bool decode(ByteReader& r, QueueStatusMsg& m) { return unpacked(Msg::QueueStatus, r, m); }
Bytes encode(const MatchStartMsg& m) { return packed(Msg::MatchStart, m); }
bool decode(ByteReader& r, MatchStartMsg& m) { return unpacked(Msg::MatchStart, r, m); }
Bytes encode(const TickBatchMsg& m) { return packed(Msg::TickBatch, m); }
bool decode(ByteReader& r, TickBatchMsg& m) { return unpacked(Msg::TickBatch, r, m); }
Bytes encode(const InputFrameMsg& m) { return packed(Msg::InputFrame, m); }
bool decode(ByteReader& r, InputFrameMsg& m) { return unpacked(Msg::InputFrame, r, m); }
Bytes encode(const ChecksumMsg& m) { return packed(Msg::Checksum, m); }
bool decode(ByteReader& r, ChecksumMsg& m) { return unpacked(Msg::Checksum, r, m); }
Bytes encode(const ClockRateMsg& m, bool fromServer) { return packed(fromServer ? Msg::ClockRateSet : Msg::ClockRate, m); }
bool decode(ByteReader& r, ClockRateMsg& m) { return unpacked(Msg::ClockRate, r, m); }
Bytes encode(const VoiceControlMsg& m) { return packed(Msg::VoiceControl, m); }
bool decode(ByteReader& r, VoiceControlMsg& m) { return unpacked(Msg::VoiceControl, r, m); }
Bytes encode(const MarkupPauseMsg& m) { return packed(Msg::MarkupPause, m); }
bool decode(ByteReader& r, MarkupPauseMsg& m) { return unpacked(Msg::MarkupPause, r, m); }
Bytes encode(const MatchPauseMsg& m) { return packed(Msg::MatchPause, m); }
bool decode(ByteReader& r, MatchPauseMsg& m) { return unpacked(Msg::MatchPause, r, m); }
Bytes encode(const LivePatchMsg& m, bool fromServer) { return packed(fromServer ? Msg::LivePatchApply : Msg::LivePatchCommit, m); }
bool decode(ByteReader& r, LivePatchMsg& m) { return unpacked(Msg::LivePatchApply, r, m); }
Bytes encode(const MatchResultMsg& m) { return packed(Msg::MatchResult, m); }
bool decode(ByteReader& r, MatchResultMsg& m) { return unpacked(Msg::MatchResult, r, m); }
Bytes encode(const PlayerStatusMsg& m) { return packed(Msg::PlayerStatus, m); }
bool decode(ByteReader& r, PlayerStatusMsg& m) { return unpacked(Msg::PlayerStatus, r, m); }
Bytes encode(const DesyncMsg& m) { return packed(Msg::Desync, m); }
bool decode(ByteReader& r, DesyncMsg& m) { return unpacked(Msg::Desync, r, m); }
Bytes encode(const MatchEndMsg& m) { return packed(Msg::MatchEnd, m); }
bool decode(ByteReader& r, MatchEndMsg& m) { return unpacked(Msg::MatchEnd, r, m); }
Bytes encode(Msg type, const ChatMsg& m) { return packed(type, m); }
bool decode(ByteReader& r, ChatMsg& m) { return unpacked(Msg::Chat, r, m); }
Bytes encode(const MatchPayloadMsg& m) { return packed(Msg::MatchPayload, m); }
bool decode(ByteReader& r, MatchPayloadMsg& m) { return unpacked(Msg::MatchPayload, r, m); }
Bytes encode(const ResultReportMsg& m) { return packed(Msg::ResultReport, m); }
bool decode(ByteReader& r, ResultReportMsg& m) { return unpacked(Msg::ResultReport, r, m); }

Bytes encodeAway(bool away) { return {uint8_t(Msg::Away), uint8_t(away)}; }

Bytes encodeVoiceMessage(Msg type, const uint8_t* packet, size_t n) {
    Bytes out{uint8_t(type)};
    out.insert(out.end(), packet, packet + n);
    return out;
}

} // namespace nemi::net
