#pragma once
#include "Meta.h"
#include "Modules.h"
#include "Protocol.h"
#include <memory>

namespace nemi::meta {
// Trusted host supplies identity, time and privilege; never deserialize these from client arguments.
struct Principal {
    std::string player;
    bool authority = false;
};
// The definitions of a game: {economy, boards, chats, extensions}. parse throws when something is wrong with them.
struct ServiceConfig {
    Json definitions = Json::object();
    static ServiceConfig parse(const Json &);
};
// What is wrong with definitions of a kind (service, economy, boards, chats), "" for nothing.
std::string wrongDefinitions(const std::string &kind, const Json &);

// Trusted host RNG returns a uniform integer in [1,total]; omitted disables loot.
using RewardDraw = std::function<int64_t(int64_t)>;
// The services of a game for all its players, with their state in memory. The rules are in engine/fledge/meta_service.fdg, which
// gets only the rows that a request touches. A request changes everything or nothing; Commit gets the whole next state.
// For small services and tests; a large one keeps the rows in a database and uses the Fledge module on them.
class Service {
  public:
    explicit Service(ServiceConfig config, Json state = {}, Commit commit = {}, RewardDraw draw = {});
    Service(Modules modules, ServiceConfig config, Json state = {}, Commit commit = {}, RewardDraw draw = {});
    ServiceReply execute(const Principal &, const ServiceRequest &, Time now);
    Json view(const std::string &player, Time now) const;
    const Json &save() const { return state_; }

  private:
    std::string definitions_;
    std::vector<std::string> picked_;
    Json state_;
    Commit commit_;
    RewardDraw draw_;
};
} // namespace nemi::meta
