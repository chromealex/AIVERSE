// One player's purse without the services around it: engine/fledge/meta_economy.fdg.
#pragma once
#include "Types.h"
#include "engine/data/Json.h"
#include <functional>

namespace nemi::meta {
// Stores one whole profile or state at once; expectedRevision is the one that it follows, false keeps the old one.
// An online game runs this on its server and never trusts a profile of a client.
using Commit = std::function<bool(int64_t expectedRevision, const Json &next)>;

struct Profile {
    std::string player;
    int64_t revision = 0;
    Bundle balances;
};

// `definitions` is the economy of docs/meta-game.md, `profile` what save() gave before. Both constructors throw when something is
// wrong with them.
class Economy {
  public:
    Economy(const Json &definitions, const std::string &player);
    Economy(const Json &definitions, const Json &profile, Commit commit = {});
    const Profile &profile() const { return profile_; }
    const Json &save() const { return stored_; }
    Result transact(const std::string &operation, const Bundle &cost, const Bundle &reward);
    // Any other thing to do with a purse: buy, fulfill, reserve, paid, cancel, record, event, claim, daily, energy, mail,
    // deliver. `arguments` has what it needs: id, amount, tier, reward, expires, and `values` and `tags` of the player.
    Result run(const std::string &action, const Json &arguments, Time now, const std::string &operation);

  private:
    void take(Json profile);
    std::string definitions_;
    Json stored_;
    Profile profile_;
    Commit commit_;
};
} // namespace nemi::meta
