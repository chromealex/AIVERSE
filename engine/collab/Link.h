// COLLAB transport (docs/collab.md, stage C2): the session's lines over net::Conn, sealed with the key of the invite.
//
// Natively the host listens with WebSocket (net::WsListener); tests use pairs in the process. Every message is
//     nonce (24 bytes) || XChaCha20-Poly1305(key, nonce, extra, mark and part of a line)
// where `extra` names the direction and a challenge that the host sends first on each connection, so a message that somebody recorded opens
// nowhere else. Only who has the key can join or read the document. A message that does not open ends the link.
//
// Participants connect again on their own (after 250 ms .. 5 s); what the host did not confirm is sent after the welcome, so nothing is lost.
// engine/fledge/collab_line.fdg, collab_host.fdg and collab_guest.fdg do it; these classes move the bytes.
// GPU-TWIN: exempt: control and I/O, no bulk numeric work.
#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include "engine/collab/Session.h"
#include "engine/net/Conn.h"
#include "engine/net/Crypto.h"

namespace nemi::net { class WsListener; }

namespace nemi::collab {

constexpr uint16_t kDefaultPort = 47390;

// "aiverse-collab:1:<address>#<64 hex key>", address like "ws://192.168.1.20:47390".
struct Invite {
    std::string address;
    net::Key key{};
    std::string text() const;
    static bool parse(const std::string& text, Invite& out);
    static Invite create(const std::string& address);   // fresh random key
};

constexpr size_t kFrameBytes = size_t(1) << 20;   // the longest part of a line in one message
// `more`: 'M' for a part that others follow, 'E' for the last one.
net::Bytes sealFrame(const net::Key& key, const std::string& extra, char more, const std::string& part);
bool openFrame(const net::Key& key, const std::string& extra, const net::Bytes& sealed, char& more, std::string& part);

class HostServer {
public:
    HostServer(const Json& document, const net::Key& key, Limits limits = {});
    ~HostServer();
    // WebSocket listener (native only); port 0 picks a free port.
    bool listen(uint16_t port, bool loopbackOnly = false);
    uint16_t port() const;
    // Any accepted reliable connection.
    void addConn(std::unique_ptr<net::Conn> conn);
    void poll(uint64_t now);
    Host& host() { return host_; }
    size_t connections() const;
    size_t refused() const;   // links that ended for a wrong key, a changed message or a wrong line

private:
    friend class RelayHost;
    struct Link { int id; std::unique_ptr<net::Conn> conn; };
    void send();   // what the host said
    Host host_;
    std::unique_ptr<net::WsListener> listener_;
    std::vector<Link> links_;
    int nextId_ = 1;
    std::function<void(const std::string&, bool close)> relay_;   // set by RelayHost
};

class ParticipantLink {
public:
    using Connect = std::function<std::unique_ptr<net::Conn>(const std::string& address)>;
    enum class State { Offline, Connecting, Joined };
    // `client` must outlive the link. `connect` defaults to net::connectTo.
    ParticipantLink(Client& client, Invite invite, Connect connect = {});
    void poll(uint64_t now);
    // Sends a line of the Client (edit, undo, presence). Without a connection it is dropped: the Client sends it after the next welcome.
    void send(const std::string& line);
    void disconnect();   // for good
    State state() const;
    size_t reconnects() const;
    bool changed() { return client_.takeChanged(); }

private:
    void deliver();
    Client& client_;
    Invite invite_;
    Connect connect_;
    std::unique_ptr<net::Conn> conn_;
};

} // namespace nemi::collab
