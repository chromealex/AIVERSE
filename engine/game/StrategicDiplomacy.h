// Diplomacy of a campaign: requests of the players, treaties with payments, vassals. The rules are Fledge:
// engine/fledge/campaign_treaties.fdg on diplomacy.fdg. An offer is not consent: its recipient accepts or rejects it, a machine
// when the round begins. At most one ready request is carried out per round, the oldest one; else two machines may agree on a treaty.
#pragma once
#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>
#include "engine/core/Fixed.h"
#include "engine/data/Json.h"

namespace nemi::strategic {

struct CampaignDiplomacy {
    // What it asks about the campaign.
    struct Lands {
        std::vector<int64_t> facts;    // of each player: slot, soldiers, wealth (both up to 1000000), provinces, 1 for a machine that plays
        std::vector<int64_t> routes;   // pairs of players whose lands touch
    };
    std::vector<int64_t> kept;         // numbers that only campaign_treaties.fdg reads

    // Throws std::invalid_argument for a document that is not sound.
    static CampaignDiplomacy read(const Json& j, int players, int round);
    Json json() const;
    Json view(const Lands& lands, const std::vector<std::string>& names, const std::vector<std::string>& resources, int round) const;

    bool payable(const std::vector<std::string>& resources) const;             // all that is asked and owed is among them
    std::string strangeTrade(const std::vector<std::string>& resources) const; // an income of trade that is not, or ""
    bool autonomous(int player) const;
    bool protects(int a, int b, int round) const;
    bool passage(int a, int b) const;

    // `money`: a row of resources for each player, from 0 on. False, and nothing changes, if it is not allowed.
    bool request(int player, const Json& order, int round, const Lands& lands, const std::vector<std::string>& resources, std::vector<Real>& money);
    bool advance(int round, const Lands& lands, const std::vector<std::string>& resources, std::vector<Real>& money);

    // For orders from outside: throw std::invalid_argument.
    static int64_t integer(const Json& value, int64_t low, int64_t high);
    static void keys(const Json& j, std::initializer_list<std::string_view> allowed);
};

} // namespace nemi::strategic
