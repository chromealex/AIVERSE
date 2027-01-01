#pragma once
#include <set>
#include <string>

namespace nemi::meta {
// The parts of the services that a server offers; one that was not picked answers Unsupported.
struct Modules {
    std::set<std::string> features;
};
namespace modules {
inline void economy(Modules &m) { m.features.insert("economy"); }
inline void social(Modules &m) { m.features.insert("social"); }
inline void clans(Modules &m) { m.features.insert("clans"); }
inline void items(Modules &m) { m.features.insert("items"); }
inline void backend(Modules &m) { m.features.insert("backend"); }
inline void tournaments(Modules &m) { m.features.insert("tournaments"); }
inline void progression(Modules &m) { m.features.insert("progression"); }
inline void loot(Modules &m) { m.features.insert("loot"); }
inline void albums(Modules &m) { m.features.insert("albums"); }
inline void research(Modules &m) { m.features.insert("research"); }
inline void offline(Modules &m) { m.features.insert("offline"); }
inline void jobs(Modules &m) { m.features.insert("jobs"); }
inline void quests(Modules &m) { m.features.insert("quests"); }
inline void events(Modules &m) { m.features.insert("events"); }
inline void notifications(Modules &m) { m.features.insert("notifications"); }
inline void referrals(Modules &m) { m.features.insert("referrals"); }
inline void ads(Modules &m) { m.features.insert("ads"); }
inline void chains(Modules &m) { m.features.insert("chains"); }
inline void wars(Modules &m) { m.features.insert("wars"); }
inline void asyncPvp(Modules &m) { m.features.insert("asyncPvp"); }
inline void ratings(Modules &m) { m.features.insert("ratings"); }
inline void matchmaking(Modules &m) { m.features.insert("matchmaking"); }
inline void world(Modules &m) { m.features.insert("world"); } // accounts of a world that runs on; not part of all()
inline Modules all() {
    return {{"economy", "social", "clans",  "items",         "backend",   "tournaments", "progression", "loot", "albums",   "research", "offline",
             "jobs",    "quests", "events", "notifications", "referrals", "ads",         "chains",      "wars", "asyncPvp", "ratings",  "matchmaking"}};
}
} // namespace modules
} // namespace nemi::meta
