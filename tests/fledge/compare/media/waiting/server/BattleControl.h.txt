// Control plane of a battle server process: an orchestrator (matchmaker) allocates and releases
// matches, reads status / capacity and collects results. One JSON request per line over TCP
// (private network or loopback), each line "<mac> <json>" with mac = keyed BLAKE2b of the JSON under
// the control key, plus a timestamp and a nonce against replays. Responses are signed the same way.
// Requests are read and answered by Fledge (engine/fledge/battle_control.fdg).
// The channel carries no secrets: tickets are issued by the matchmaker itself (MatchTicket.h).
//
//   {"op":"allocate","ts":<unix ms>,"nonce":"r1","match":{"matchId":"42","gameId":"...","compatKey":"...",
//     "mapId":"square","map":"maps/square.json" | {"file":..,"dataHash":"<hex>","slotTeams":[1,2]},
//     "seed":"7","tickRate":20,"joinTimeoutMs":30000,"maxDurationSec":1800,"gameData":"<hex>",
//     "allowedCommands":[61696,61697],"maxCommandsPerTick":16,
//     "players":[{"playerId":"u1","slot":1,"team":1,"name":"Alex","loadout":"<hex>"},{"slot":2,"team":2,"bot":true}]}}
//   {"op":"release","matchId":"42"}   {"op":"status"}   {"op":"reports"}   (each with ts + nonce)
#pragma once
#include <map>
#include <memory>
#include <string>
#include "Server.h"

namespace nemi::net {

struct BattleControlConfig {
    Key controlKey{};
    uint32_t maxMatches = 64;            // capacity of this process (allocate fails beyond)
    std::string publicAddress;           // "host:port" players connect to (returned by allocate)
    uint32_t clockSkewMs = 30000;
    std::function<uint64_t()> clock = unixMs;
};

std::string signControl(const Key& key, const std::string& json);           // "<mac> <json>"
bool verifyControl(const Key& key, const std::string& line, std::string& json);

class BattleControl {
public:
    BattleControl(Server& server, BattleControlConfig cfg, std::map<std::string, std::string> gameDirs = {});
    ~BattleControl();
#ifndef __EMSCRIPTEN__
    bool listen(uint16_t port, bool loopbackOnly, std::string* error = nullptr);
    uint16_t port() const;
#endif
    void update(uint64_t now);
    // One signed request line -> one signed response line (also usable in-process without TCP).
    std::string handleLine(const std::string& line);
    uint32_t running() const;

private:
    struct Net;   // the desk and the connections
    Server& server_;
    BattleControlConfig cfg_;
    std::map<std::string, std::string> gameDirs_;
    std::unique_ptr<Net> net_;
};

} // namespace nemi::net
