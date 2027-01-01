// COLLAB session (docs/collab.md): one host puts every change in order; participants keep a replica.
//
// The two exchange lines of JSON, which the caller moves over any reliable, ordered link (Link.h). Every line from the other side is taken
// as hostile, and the host never believes who somebody claims to be: that is the connection.
//
// The host does changes in the order in which they arrive and numbers them; the later write to a path wins; an item that is gone ignores
// later writes into it. A participant sees its own changes on top of what is confirmed, so all replicas end up with the document of the
// host. Undo belongs to the participant and leaves alone what somebody else changed after it.
//
// engine/fledge/collab_host.fdg and collab_guest.fdg do it; these classes hold them.
// GPU-TWIN: exempt: control and I/O, no bulk numeric work.
#pragma once
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include "engine/collab/Document.h"

namespace nemi::collab {

constexpr int kProtocol = 1;
using ActorId = uint32_t;

struct Limits {
    size_t maxOpsPerChange = 4096;
    size_t maxLabelBytes = 256;
    size_t maxPresenceBytes = 4096;
    size_t maxSelection = 256;
    size_t maxParticipants = 32;
    size_t maxNameBytes = 64;
};

// Some operations of one participant that go together: one step of undo.
struct Change {
    ActorId actor = 0;
    std::string name;    // of the participant, when it was accepted
    std::string label;
    std::string by;      // the agent that worked through the participant, "" = the participant itself
    Json json;           // all of it, as it goes over the wire: {"actor","cs","base","label","by","ops"}
};
bool decodeChange(const Json& json, Change& out, const Limits& limits, std::string* error = nullptr);

// Of what a participant tells about itself only what others may see: cursor {x,y,z}, pointer {panel,x,y}, selection [ids],
// camera {pos:[3],target:[3],fov}, panel, field, status, lease [ids or region], agent {name,status}.
Json sanitizePresenceState(const Json& state, const Limits& limits);

// ---------------------------------------------------------------- host
class Host {
public:
    struct Out { int conn; std::string line; bool close = false; };
    explicit Host(const Json& document, Limits limits = {});
    ~Host();
    Host(const Host&) = delete;
    Host& operator=(const Host&) = delete;

    // `conn` is the transport's id for one connection; the first line must be "hello".
    std::vector<Out> onLine(int conn, const std::string& line);
    std::vector<Out> onDisconnect(int conn);

    const Json& document() const;
    uint64_t seq() const;
    size_t online() const;
    // Everybody who ever was here: {"actor", "name", "color", "kind": "human" or "agent", "online", "state"}, by number.
    const Json& participants() const;
    // Each accepted change in order (journal, History with authors), after it is done.
    std::function<void(uint64_t seq, const Change&)> onAccepted;

private:
    friend class HostServer;
    friend class RelayHost;
    Host(const Json& document, const std::string& key, Limits limits);
    struct State;
    std::unique_ptr<State> state_;
};

// ---------------------------------------------------------------- participant
class Client {
public:
    explicit Client(const std::string& name, const std::string& kind = "human", const std::string& color = {}, Limits limits = {});
    ~Client();
    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    // First line on every connection: has the token to come back with after the first welcome.
    std::string helloLine() const;
    // A line from the host; returns the lines to send back (after a welcome what is not confirmed yet).
    std::vector<std::string> onLine(const std::string& line);
    // The connection is gone: changes go on and are sent after the next welcome.
    void disconnected();

    bool joined() const;
    bool everJoined() const;
    ActorId actor() const;
    uint64_t seq() const;
    std::string lastError() const;
    size_t pending() const;

    const Json& document() const;    // what is confirmed and what this one did since
    const Json& confirmed() const;
    // True once after remote changes, a rebase or a welcome changed document() (the UI refreshes).
    bool takeChanged();

    // Changes the document at once. Returns the line to send, "" without a connection (it is sent after the next welcome) or when
    // nothing changed. Needs a first welcome. `author` 0 is the participant, 1 the agent that works through it: each has its own undo, and
    // changes of the agent carry its name.
    std::string edit(const Json& operations, const std::string& label, int author = 0);
    // The same from a whole edited document.
    std::string commit(const Json& after, const std::string& label, int author = 0);
    void setAgentName(const std::string& name);

    struct UndoResult { std::string line; std::string label; size_t applied = 0, skipped = 0; bool done = false; };
    bool canUndo(int author = 0) const;
    bool canRedo(int author = 0) const;
    UndoResult undo(int author = 0);
    UndoResult redo(int author = 0);
    std::string undoLabel(int author = 0) const;

    // Returns the line to send ("" when nothing is new, or without a connection). How often is up to the caller.
    std::string setPresence(const Json& state);
    // The others who are here, by number, as Host::participants().
    const Json& peers() const;
    // The last confirmed changes, newest last: {"seq", "actor", "by", "label"}.
    const Json& recent() const;

private:
    friend class ParticipantLink;
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace nemi::collab
