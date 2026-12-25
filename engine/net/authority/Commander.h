// A seat of a shared match played from above over an authority server (docs/fps.md, "Commanders").
//
// A character's player gets snapshots of what is near. A commander gives orders to units and buildings of the whole
// map, so its client runs the match too: it receives the state once, then the commands of every tick, and steps the
// same simulation. Orders go to the server, which checks and executes them; nothing is predicted. Once a second the
// client confirms its checksum; the server sends the state again when it differs.
// The client therefore holds the whole match, also what its team does not see: a project allows it with
// rules actor.commanders. Both sides must run the deterministic numeric mode.
#pragma once
#include "engine/net/Conn.h"
#include "engine/data/Json.h"
#include "engine/sim/Command.h"
#include <cstdint>
#include <deque>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace aiverse { class Simulation; }
namespace aiverse::net::authority {
constexpr size_t kMaxOrderBytes=32*1024,kMaxOrderUnits=2000,kMaxOrdersPerTick=16,kMaxQueuedOrders=64;
constexpr size_t kMaxMatchBytes=64u*1024u*1024u,kMatchPartBytes=256u*1024u;
constexpr uint32_t kCommanderSilenceSeconds=30;   // without a confirmation the seat is freed

struct MatchHeader {
    uint64_t seed=0;uint32_t tickRate=0,snapshotRate=0,tick=0,bytes=0;uint8_t slot=0;
};
struct Frame { uint32_t tick=0;std::vector<Command> commands; };   // what the server executed in one tick

// Orders a commander may send: its own seat's unit orders. System commands and character inputs are refused.
bool decodeOrder(const std::string& packet,Command& out);

// The server's side: the commands of each tick, and checksums to compare. Owned by authority::Server.
class CommandFeed {
public:
    struct Seat { std::deque<Command> orders;uint32_t sequence=0,confirmed=0,restarts=0; };
    void staged(const Command& c){staged_.push_back(c);}
    void executed(Simulation&,uint32_t tick,bool watched);
    std::vector<Bytes> takeFrames();                                   // since the last call
    static std::vector<Bytes> match(Simulation&,uint8_t slot,uint32_t snapshotRate);   // empty: the state cannot be sent
    enum class Verdict : uint8_t { Ok, Differs, Unknown };
    Verdict confirm(uint32_t tick,uint64_t checksum) const;
private:
    std::vector<Command> staged_;
    std::vector<Frame> frames_;
    std::map<uint32_t,uint64_t> checksums_;
};

// The client's side. Set up a Simulation from the same rules and map with header()'s seed and tick rate, attach() it,
// then call update() once per frame instead of Simulation::advance.
class Commander {
public:
    Commander(const Json& rules,const Json& map,std::unique_ptr<Conn> connection);
    ~Commander();
    void poll(uint64_t now);
    bool ready() const { return ready_; }                              // the match has arrived
    bool connected() const { return conn_->state()!=ConnState::Closed; }
    const MatchHeader& header() const { return header_; }
    // Loads the match into `sim` and sends the orders its client submits to the server. `sim` must outlive this object
    // or be detached first.
    bool attach(Simulation& sim,std::string* error=nullptr);
    void detach();
    int update(double seconds);                                        // ticks stepped
    float alpha() const { return alpha_; }
    size_t waiting() const { return frames_.size(); }                  // ticks received and not yet shown
    uint32_t restarts() const { return restarts_; }                    // how often the state had to be sent again
private:
    bool load(std::string* error);
    std::unique_ptr<Conn> conn_;
    Simulation* sim_=nullptr;
    uint64_t content_=0;
    MatchHeader header_;
    std::string state_;
    std::deque<Frame> frames_;
    double clock_=0;
    float alpha_=0;
    uint32_t restarts_=0;
    bool sentHello_=false,ready_=false,reload_=false,receiving_=false;
};
}
