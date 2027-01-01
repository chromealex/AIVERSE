// The city economy in the client (rules "commerce", engine/game/Commerce.h): at a door the top bar names the
// place, E opens the list of deals, the number keys make them (kCmdCommerce). Walking away closes the list.
#include "GameClient.h"
#include "engine/fledge/CityDeals.h"
#include <algorithm>
#include <bit>
#include <cstdio>

namespace nemi::client {

using game::CommerceOp;

namespace {
std::string fmt(const char* f, auto... args) {
    char buf[256];
    std::snprintf(buf, sizeof buf, f, args...);
    return buf;
}
long long whole(Real v) { return (long long)v.toInt(); }
// A distance, not below 0, as a number of the same order.
[[maybe_unused]] int64_t ordered(Fixed v) { return int64_t(v.bits()); }
[[maybe_unused]] int64_t ordered(FloatReal v) { return std::bit_cast<int64_t>(v.v); }
bool has(const std::vector<std::string>& v, const std::string& s) { return v.empty() || std::find(v.begin(), v.end(), s) != v.end(); }
}

// The premises whose door the hero stands at (the nearest in range), -1: none.
int GameClient::commerceDoor() {
    const game::CommerceRules* c = sim_ ? game::commerceRules(sim_->world()) : nullptr;
    if (!c || spectator_ || !directControlRules(sim_->world())) return -1;
    const Entity hero = directControlHeroOf(*sim_, human_);
    if (!hero.valid() || !sim_->world().alive(hero)) return -1;
    const Vec3 hp = sim_->world().get<Transform>(hero).pos;
    const Real range = c->range > Real{} ? c->range : Real::fromInt(3);
    std::vector<int64_t> far;
    for (const auto& p : game::commerceStore(*sim_)->premises) {
        Vec3 d = hp - p.at;
        d.y = Real{};
        far.push_back(ordered(d.length()));
    }
    return fledge::city::nearestDoor(far, ordered(range));
}

std::vector<GameClient::CommerceChoice> GameClient::commerceChoices(int premise, std::string& title) {
    std::vector<CommerceChoice> out;
    const game::CommerceRules* c = game::commerceRules(sim_->world());
    const auto& st = *game::commerceStore(*sim_);
    const game::Premise& p = st.premises[size_t(premise)];
    const auto& R = *c;
    const game::CommerceAccount* mineAcc = game::commerceAccount(*sim_, human_);
    if (!mineAcc) return out;
    const game::CommerceAccount& acc = *mineAcc;
    const game::BusinessType* b = p.business >= 0 ? &R.businesses[size_t(p.business)] : nullptr;
    fledge::city::Door d;
    d.price = whole(p.price); d.rent = whole(p.rentWeek); d.sells = whole(p.price * R.sellShare);
    d.debt = whole(acc.debt); d.credit = p.isPublic && p.kind == "bank" ? whole(game::commerceCreditLimit(*sim_, human_)) : 0;
    d.stash = whole(p.stashCash); d.net = whole(p.lastNet);
    d.wage = b ? whole(b->wageWeek) : 0; d.managerWage = whole(R.managerWageWeek);
    d.staff = p.staff; d.needed = b ? b->staff : 0;
    d.atWork = b && b->staff > 0 && p.attendance < Real::fromInt(1) ? int((p.attendance * 100).toInt()) : -1;
    d.owes = acc.debt > Real{}; d.saved = p.stashCash > Real{};
    d.city = p.isPublic; d.free = p.owner == 0 && p.tenant == 0;
    d.mine = p.runBy() != 0 && game::commerceSlotOf(*sim_, p.runBy()) == human_;
    d.rented = p.tenant != 0 && game::commerceSlotOf(*sim_, p.tenant) == human_;
    d.home = std::find(R.storage.begin(), R.storage.end(), p.kind) != R.storage.end();
    d.armed = game::arsenalRules(sim_->world()) != nullptr;
    d.works = b != nullptr; d.managed = p.manager;
    std::vector<fledge::city::Ware> wares;
    using fledge::city::Ware;
    if (const game::CareerRules* cr = game::careerRules(sim_->world()))   // the place where one signs up for a service
        for (size_t k = 0; k < cr->careers.size(); ++k) {
            const game::CareerType& ct = cr->careers[k];
            if (!ct.open || ct.office.empty() || ct.office != p.kind) continue;
            const int r = game::careerRank(sim_->world(), human_, int(k));
            wares.push_back({Ware::Service, int(k), r, ct.name, r >= 0 ? ct.ranks[size_t(r)].name : std::string()});
        }
    for (size_t i = 0; i < R.offers.size(); ++i)
        if (has(R.offers[i].kinds, p.kind) && !R.offers[i].kinds.empty()) wares.push_back({Ware::Thing, int(i), whole(R.offers[i].price), R.offers[i].name, {}});
    for (size_t i = 0; i < R.businesses.size(); ++i)
        if (has(R.businesses[i].kinds, p.kind)) wares.push_back({Ware::Business, int(i), whole(R.businesses[i].setup), R.businesses[i].name, {}});
    for (auto& deal : fledge::city::deals(p.kind, b ? b->name : std::string(), d, wares, title))
        out.push_back({std::move(deal.label), CommerceOp(deal.what), premise, deal.worth, deal.career});
    return out;
}

// E opens / closes the list at a door; with the list open 1..9 make the deal. true: the key is used up.
bool GameClient::commerceAction(int choice) {
    if (choice < 0 || choice > 9) return false;
    if (sim_ && game::promptStore(*sim_) && !spectator_) {   // a talk / an offer from a script
        const game::Prompt* open = game::promptOf(*sim_, human_);
        if (open) {
            if (choice == 0) return true;
            const int pick = choice - 1;
            if (pick < int(open->options.size())) { Command c; c.type = game::kCmdPrompt; c.param = pick; issue(c); }
            return true;
        }
        if (choice == 0 && commerceDoor() < 0) { Command c; c.type = game::kCmdPrompt; c.param = game::kPromptInteract; issue(c); return true; }
    }
    const int door = commerceDoor();
    if (door < 0) { comMenu_ = false; return false; }
    if (choice == 0) { comMenu_ = !comMenu_; return true; }
    if (!comMenu_ || choice == 0) return false;
    std::string title;
    const auto choices = commerceChoices(door, title);
    const size_t pick = size_t(choice - 1);
    if (pick >= choices.size()) return true;
    const CommerceChoice& ch = choices[pick];
    if (ch.career >= 0) {   // signing up / quitting (rules "careers")
        Command c;
        c.type = game::kCmdCareer;
        c.param = game::careerPack(game::CareerOp(ch.value), ch.career);
        issue(c);
        return true;
    }
    if (const char* why = game::commerceRefusal(*sim_, mod(), human_, ch.op, ch.premise, ch.value)) { notice(why); return true; }
    Command c;
    c.type = game::kCmdCommerce;
    c.param = game::commercePack(ch.op, ch.premise, ch.value);
    issue(c);
    return true;
}

// Top bar: the debt, the day, and what the door in front of the hero offers.
void GameClient::commerceTop(std::vector<UiItem>& top) {
    const game::CommerceRules* c = sim_ ? game::commerceRules(sim_->world()) : nullptr;
    if (!c || spectator_) return;
    const game::CommerceAccount* mineAcc = game::commerceAccount(*sim_, human_);
    if (!mineAcc) return;
    const game::CommerceAccount& acc = *mineAcc;
    top.push_back({fmt("Day %u", unsigned(game::commerceDay(*sim_) + 1)), "", "", false});
    if (acc.debt > Real{}) top.push_back({fmt("Debt: %lld", whole(acc.debt)), "", "", acc.missed > 0});
    if (const game::CareerRules* cr = game::careerRules(sim_->world()))   // the ranks on the paths the player follows
        for (size_t k = 0; k < cr->careers.size(); ++k)
            if (const int r = game::careerRank(sim_->world(), human_, int(k)); r >= 0)
                top.push_back({cr->careers[k].name + ": " + cr->careers[k].ranks[size_t(r)].name, "", "", false});
    if (game::promptStore(*sim_))
        if (const game::Prompt* open = game::promptOf(*sim_, human_)) {   // a talk / an offer: it replaces the door menu while open
            if (!open->title.empty()) top.push_back({open->title, "", "", false});
            for (auto& l : open->lines) top.push_back({l, "", "", false});
            for (size_t i = 0; i < open->options.size(); ++i) top.push_back({fmt("%d %s", int(i + 1), open->options[i].c_str()), "", "", false});
            return;
        }
    const int door = commerceDoor();
    if (door < 0) { comMenu_ = false; return; }
    std::string title;
    const auto choices = commerceChoices(door, title);
    if (choices.empty()) { top.push_back({title, "", "", false}); return; }
    top.push_back({title + (comMenu_ ? "" : "  [E]"), "", "", false});
    if (!comMenu_) return;
    for (size_t i = 0; i < choices.size() && i < 9; ++i)
        top.push_back({fmt("%d %s", int(i + 1), choices[i].label.c_str()), "", "",
                       choices[i].career < 0 && game::commerceRefusal(*sim_, mod(), human_, choices[i].op, choices[i].premise, choices[i].value) != nullptr});
}

} // namespace nemi::client
