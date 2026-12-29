// Diplomacy of campaigns in Fledge (campaign_treaties.fdg): random campaigns, orders and rounds give what the C++ before gave.
// With an argument: times.
#include "engine/game/Strategic.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace nemi;
using namespace nemi::strategic;
namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(const std::string& s) { for (const char c : s) value = (value ^ uint8_t(c)) * 1099511628211ull; }
};
struct Dice {
    std::mt19937_64 numbers;
    int in(int low, int high) { return low + int(numbers() % uint64_t(high - low + 1)); }
    bool one(int of) { return in(1, of) == 1; }
};
const char* const kTreaties[] = {"peace", "nonAggression", "openBorders", "tradePact", "alliance", "vassal", "war"};
Json number(int64_t n) { return Json::number(n); }
Json list() { return Json::array(); }
Json object() { return Json::object(); }

Json things(Dice& dice, int a, int b, bool every) {
    Json out = list();
    const int first = dice.in(0, 5);
    const int count = dice.in(1, 3);
    for (int i = 0; i < count; ++i) {
        const int at = first + i;
        Json t = object();
        t.set("giver", number(at % 2 && !every ? a : b));
        t.set("resource", Json::string(at / 2 % 3 == 0 ? "gold" : at / 2 % 3 == 1 ? "iron" : "wo\"od"));
        const int now = every ? 0 : dice.in(0, 60), each = every || !now ? dice.in(1, 9) : dice.in(0, 9);
        if (now || dice.one(2)) t.set("amount", number(now));
        if (each) t.set("perRound", number(each));
        out.push(t);
    }
    return out;
}

Json campaign(Dice& dice, int players) {
    Json j = object(), seats = list(), provinces = list(), armies = list(), machines = list(), pairs = list();
    for (int p = 1; p <= players; ++p) {
        Json seat = object(), purse = object();
        seat.set("name", Json::string("P\"" + std::to_string(p)));
        for (const char* r : {"gold", "iron", "wo\"od"}) if (!dice.one(5)) purse.set(r, number(dice.in(0, 400)));
        seat.set("resources", purse), seat.set("treasury", purse);
        seats.push(seat);
        if (!dice.one(3)) machines.push(number(p));
    }
    const int lands = dice.in(players, players * 2);
    for (int i = 0; i < lands; ++i) {
        Json land = object(), adj = list(), income = object();
        land.set("id", Json::string("l" + std::to_string(i)));
        land.set("owner", number(i < players ? i + 1 : dice.in(0, players)));
        for (int k = i + 1; k < lands; ++k) if (k == i + 1 || dice.one(3)) adj.push(Json::string("l" + std::to_string(k)));
        land.set("adj", adj);
        if (!dice.one(3)) income.set("gold", number(dice.in(1, 30))), income.set("iron", number(dice.in(0, 9))), land.set("income", income);
        provinces.push(land);
        if (dice.one(2) && i < players) {
            Json army = object(), units = object();
            units.set("unit", number(dice.in(1, 400)));
            army.set("id", number(i + 1)), army.set("owner", number(i + 1)), army.set("at", Json::string("l" + std::to_string(i))), army.set("units", units);
            armies.push(army);
        }
    }
    for (int a = 1; a <= players; ++a)
        for (int b = a + 1; b <= players; ++b) {
            if (dice.one(4)) continue;
            Json p = object();
            p.set("a", number(a)), p.set("b", number(b));
            if (dice.one(4)) {
                Json moods = list();
                for (int k = dice.in(0, 4); k > 0; --k) {
                    Json m = object();
                    m.set("key", number(k * 7 + dice.in(0, 3))), m.set("value", number(dice.in(-500, 700))), m.set("expires", number(dice.one(2) ? 0 : dice.in(1, 9))), m.set("decay", number(dice.in(0, 90)));
                    moods.push(m);
                }
                p.set("modifiers", moods);
            } else if (!dice.one(3)) p.set("relation", number(dice.in(-400, 1000)));
            if (dice.one(4)) p.set("war", number(0));
            else {
                for (int k = 0; k < 5; ++k) if (dice.one(7)) p.set(kTreaties[k], number(dice.in(0, 1)));
                if (p.has("peace") && dice.one(2)) p.set("truceUntil", number(dice.in(1, 9)));
            }
            pairs.push(p);
        }
    Json d = object(), trade = object();
    trade.set("wo\"od", number(dice.in(1, 9))), trade.set("gold", number(dice.in(1, 20)));
    d.set("schema", number(1)), d.set("aiPlayers", machines), d.set("tradeIncome", trade), d.set("pairs", pairs);
    Json resources = list();
    for (const char* r : {"gold", "iron", "wo\"od"}) resources.push(Json::string(r));
    j.set("resources", resources), j.set("players", seats), j.set("provinces", provinces), j.set("armies", armies), j.set("diplomacy", d);
    return j;
}

Json order(Dice& dice, int player, int players) {
    Json j = object();
    const int other = dice.one(20) ? dice.in(0, 17) : dice.in(1, players);
    static const char* const kinds[] = {"offer", "accept", "deal", "break", "accept", "offer", "war", "deal", "endDeal", "cancel", "reject", "offer", "what"};
    const std::string kind = kinds[dice.in(0, dice.one(12) ? 12 : 11)];
    j.set("action", Json::string(kind)), j.set("other", number(other));
    if (kind == "offer" || kind == "break") {
        const int t = dice.in(0, dice.one(9) ? 6 : 5);
        j.set("treaty", Json::string(dice.one(40) ? "love" : kTreaties[t]));
        if (t == 5 && kind == "offer") j.set("items", things(dice, player, other, true));
    }
    if (kind == "deal") {
        j.set("items", things(dice, player, other, false));
        bool each = false;
        for (const auto& t : j["items"].items()) each |= t.has("perRound");
        if (each != dice.one(12)) j.set("duration", number(dice.in(1, 6)));
    }
    if (dice.one(40)) j.set("duration", Json::parse(dice.one(2) ? "1.5" : "101"));
    if (dice.one(60)) j.set("extra", number(1));
    return j;
}

// Damages one value somewhere.
void damage(Dice& dice, Json& j) {
    Json* at = &j;
    for (;;) {
        std::vector<Json*> below;
        if (at->isObject()) for (const auto& [k, v] : std::vector<std::pair<std::string, Json>>(at->members())) below.push_back(&at->member(k));
        if (at->isArray()) for (size_t i = 0; i < at->size(); ++i) below.push_back(&at->at(i));
        if (below.empty() || dice.one(6)) break;
        at = below[size_t(dice.in(0, int(below.size()) - 1))];
    }
    static const char* const values[] = {"null", "0", "-1", "3", "1.5", "2", "true", "\"war\"", "[]", "{}", "1000001", "99999999999", "\"deal\"", "false", "[1]", "17", "2.0"};
    if (at->isObject() && dice.one(3)) at->set("other", number(1));
    else *at = Json::parse(values[dice.in(0, int(std::size(values)) - 1)]);
}
const Json kRules = Json::parse(R"({"resources":{"gold":{},"iron":{},"wo\"od":{}},"types":{"unit":{"health":{"max":100}}}})");
} // namespace

int main(int argc, char**) {
    Dice dice{std::mt19937_64(5)};
    if (argc > 1) {
        double rounds = 0, orders = 0, texts = 0, views = 0;
        int turned = 0, asked = 0;
        const auto now = [] { return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now().time_since_epoch()).count(); };
        for (int i = 0; i < 40; ++i) {
            StrategicGame g;
            try { g = campaignCreate(campaign(dice, 8), kRules); } catch (const std::exception&) { continue; }
            for (int turn = 0; turn < 80; ++turn) {
                const int player = campaignCurrent(g);
                const Json o = order(dice, player, 8);
                double t = now();
                try { campaignDiplomaticOrder(g, player, o); } catch (const std::exception&) {}
                orders += now() - t, ++asked, t = now();
                campaignEndTurn(g, player);
                rounds += now() - t, ++turned, t = now();
                campaignToJson(g);
                texts += now() - t, t = now();
                campaignDiplomacyView(g);
                views += now() - t;
            }
        }
        printf("8 players: an order %.1f us, the end of a turn %.1f, saved %.1f, shown %.1f\n", orders / asked, rounds / turned, texts / turned, views / turned);
        return 0;
    }
    Digest runs, faults;
    int games = 0, taken = 0, good = 0;
    for (int i = 0; i < 400; ++i) {
        const int players = dice.in(2, i % 10 ? 5 : 16);
        StrategicGame g;
        const Json start = campaign(dice, players);
        try { g = campaignCreate(start, kRules); } catch (const std::exception& e) { runs.add(e.what()); continue; }
        ++games;
        for (int turn = 0; turn < 90; ++turn) {
            const int player = campaignCurrent(g);
            for (int k = dice.in(0, 2); k > 0; --k) {
                std::string error;
                const Json o = order(dice, player, players);
                try { taken += campaignDiplomaticOrder(g, player, o, &error); } catch (const std::exception& e) { error = e.what(); }
                runs.add(error);
            }
            runs.add(std::to_string(campaignEndTurn(g, player)));
            for (int p = 0; p < 4; ++p) runs.add(std::to_string(campaignMayEnterProvince(g, player, p)) + std::to_string(campaignMayConquerProvince(g, player, p)) + std::to_string(campaignCanBotPlay(g, p)));
            if (turn % 5) continue;
            const Json saved = campaignToJson(g);
            runs.add(saved.dump()), runs.add(campaignDiplomacyView(g).dump());
            if (turn % 15 == 0) g = campaignFromJson(saved, kRules);
            // damaged saves
            for (int k = 0; k < 4; ++k) {
                Json bad = saved;
                damage(dice, bad.member("diplomacy"));
                try {
                    faults.add(campaignToJson(campaignFromJson(bad, kRules)).dump());
                    ++good;
                } catch (const std::exception& e) { faults.add(e.what()); }
            }
        }
    }
    printf("%d campaigns, %d orders taken %016llx; damaged: %d still good %016llx\n", games, taken, (unsigned long long)runs.value, good, (unsigned long long)faults.value);
    return NEMI_NUMERIC_FLOAT || (runs.value == 0x6f1cf4b0344be55e && faults.value == 0x5b09c5ab16104bec) ? 0 : 1;   // of the C++ before
}
