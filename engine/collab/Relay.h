// COLLAB over the internet (docs/collab.md, C8): a room relay the game developer runs on any machine with a public
// address (their own VPS, a home server with a forwarded port). Nothing is hosted by Nemi.
//
// The hosting Studio keeps one WebSocket to the relay and registers a room; each participant dials the relay and
// names the room. The relay only forwards bytes: every frame is already sealed with the invite key (Link.h), so it
// can neither read nor change the session, and the host refuses a participant without the key.
//
// Wire format. First message from any client: JSON text {"aiverseRelay":1,"role":"host"|"join","room":"<id>"}.
// Relay -> host: 'R' (registered), 'O'+u32 channel (participant arrived), 'D'+u32+payload, 'C'+u32 (participant gone),
//                'E'+text (refused, then closed). Host -> relay: 'D'+u32+payload, 'C'+u32 (drop that participant).
// Relay <-> participant: payload bytes unchanged.
// Invite address: "relay+ws://<relay-host>:<port>/<room>".
//
// engine/fledge/collab_relay.fdg has the rooms, collab_host.fdg the side of the host; these classes move the bytes.
// GPU-TWIN: exempt: control and I/O, no bulk numeric work.
#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "engine/collab/Link.h"
#include "engine/net/Conn.h"

namespace nemi::net { class WsListener; }

namespace nemi::collab {

constexpr uint16_t kDefaultRelayPort = 47391;

// "relay+ws://host:port/room" -> ("ws://host:port", room). Room: 16..64 of [A-Za-z0-9_-].
bool parseRelayAddress(const std::string& address, std::string& wsUrl, std::string& room);
bool validRoom(const std::string& room);
std::string newRoomId();   // 32 random hex characters

struct RelayLimits {
    size_t maxRooms = 1000;
    size_t maxChannelsPerRoom = 32;
    size_t maxMessageBytes = kFrameBytes + 4096;
    uint64_t helloTimeoutMs = 10000;
};

class RelayServer {
public:
    explicit RelayServer(RelayLimits limits = {});
    ~RelayServer();
    bool listen(uint16_t port, bool loopbackOnly = false);   // native WebSocket listener; port 0 = free port
    uint16_t port() const;
    void addConn(std::unique_ptr<net::Conn> conn);           // any reliable connection (tests)
    void poll(uint64_t now);
    size_t rooms() const;
    size_t channels() const;
    size_t refused() const;

private:
    struct Visitor { int id; std::unique_ptr<net::Conn> conn; bool closed = false; };
    struct State;
    void deliver(const net::Bytes& heard);
    std::unique_ptr<State> state_;
    std::unique_ptr<net::WsListener> listener_;
    std::vector<Visitor> visitors_;
    int nextId_ = 1;
};

// Host side: keeps the room registered (connects again after a while) and lets the HostServer talk with everybody who comes to it.
// One for each server, which must outlive it.
class RelayHost {
public:
    using Connect = ParticipantLink::Connect;
    RelayHost(HostServer& server, std::string wsUrl, std::string room, Connect connect = {});
    ~RelayHost();
    void poll(uint64_t now);
    bool registered() const;
    std::string error() const;
    size_t reconnects() const;

private:
    void lost(uint64_t now, const std::string& why);
    HostServer& server_;
    std::string url_, room_;
    Connect connect_;
    std::unique_ptr<net::Conn> conn_;
};

// Participant side: a connection to the relay that has already asked for `room`; use as ParticipantLink::Connect.
std::unique_ptr<net::Conn> connectViaRelay(const std::string& address, const ParticipantLink::Connect& dial = {});

} // namespace nemi::collab
