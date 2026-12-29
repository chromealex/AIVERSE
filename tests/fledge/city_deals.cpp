// The deals at the doors of a city (CityDeals.h) are the ones that C++ made: titles, labels, operations, values.
#include "engine/fledge/CityDeals.h"
#include "tests/TestCheck.h"
#include <cstdarg>
#include <cstdio>
#include <random>

using namespace nemi::fledge::city;

namespace {
std::mt19937 dice(7);
int whole(int most) { return int(dice() % unsigned(most)); }
int64_t money() { return whole(4) ? whole(100000) : int64_t(dice()) * 1000; }

#ifdef __GNUC__
__attribute__((format(printf, 1, 2)))
#endif
std::string printed(const char* format, ...) {
    char out[256];
    va_list list;
    va_start(list, format);
    std::vsnprintf(out, sizeof out, format, list);
    va_end(list);
    return out;
}

enum { None, Rent, Leave, Buy, Sell, Open, Close, Borrow, Repay, Hire, Fire, Manager, Purchase, Stash, Unstash, StashWeapons, TakeWeapons };
using ll = long long;

std::vector<Deal> made(const std::string& kind, const std::string& business, const Door& d, const std::vector<Ware>& wares, std::string& title) {
    std::vector<Deal> out;
    const auto add = [&](std::string label, int what, int64_t worth = 0, int career = -1) { out.push_back({std::move(label), what, worth, career}); };
    title = kind;
    if (!title.empty() && title[0] >= 'a' && title[0] <= 'z') title[0] = char(title[0] - 32);
    for (const auto& w : wares) {
        if (w.what != Ware::Service) continue;
        title = w.name + (w.number >= 0 ? ": " + w.rank : "");
        add(w.number >= 0 ? "Quit the service" : "Join: " + w.name, None, w.number >= 0 ? 2 : 1, w.index);
    }
    if (d.city) {
        if (kind == "bank") {
            title = printed("Bank: debt %lld of %lld", ll(d.debt), ll(d.credit));
            add("Borrow 500", Borrow, 500);
            add("Borrow 2000", Borrow, 2000);
            if (d.owes) {
                add("Repay 500", Repay, 500);
                add(printed("Repay all (%lld)", ll(d.debt) + 1), Repay, d.debt + 1);
            }
        }
        for (const auto& w : wares) if (w.what == Ware::Thing) add(printed("%s: %lld", w.name.c_str(), ll(w.number)), Purchase, w.index);
        return out;
    }
    if (!d.mine) {
        if (!d.free) { title += ": taken"; return out; }
        title += printed(": rent %lld a week, price %lld", ll(d.rent), ll(d.price));
        add(printed("Rent (%lld a week)", ll(d.rent)), Rent);
        add(printed("Buy (%lld)", ll(d.price)), Buy);
        return out;
    }
    if (d.home) {
        title = printed("Home: %lld in the stash", ll(d.stash));
        add("Put 500 in the stash", Stash, 500);
        if (d.saved) add("Take 500 from the stash", Unstash, 500);
        if (d.armed) { add("Put weapons away", StashWeapons); add("Take weapons", TakeWeapons); }
    } else if (!d.works) {
        title += ": yours, empty";
        for (const auto& w : wares) if (w.what == Ware::Business) add(printed("Open %s (%lld)", w.name.c_str(), ll(w.number)), Open, w.index);
    } else {
        title = printed("%s: %+lld yesterday, staff %d of %d%s", business.c_str(), ll(d.net), d.staff, d.needed, d.managed ? ", manager" : "");
        if (d.atWork >= 0) title += printed(", at work %d%%", d.atWork);
        if (d.staff < d.needed) add(printed("Hire (%lld a week)", ll(d.wage)), Hire);
        if (d.staff > 0) add("Fire one", Fire);
        add(d.managed ? "Dismiss the manager" : printed("Hire a manager (%lld a week)", ll(d.managerWage)), Manager);
        add("Close the business", Close);
    }
    if (d.rented) {
        add(printed("Buy the place (%lld)", ll(d.price)), Buy);
        add("End the lease", Leave);
    } else add(printed("Sell (%lld)", ll(d.sells)), Sell);
    return out;
}
} // namespace

int main() {
    const std::string kinds[] = {"bank", "bar", "", "Home", "\xd0\xb1\xd0\xb0\xd1\x80", "gun shop"};
    for (int round = 0; round < 20000; ++round) {
        Door d;
        for (int64_t* n : {&d.price, &d.rent, &d.sells, &d.debt, &d.credit, &d.stash, &d.wage, &d.managerWage}) *n = money();
        d.net = whole(2) ? money() : -money();
        if (!whole(9)) d.net = 0;
        d.staff = whole(5), d.needed = whole(5), d.atWork = whole(102) - 1;
        for (bool* b : {&d.owes, &d.saved, &d.city, &d.mine, &d.free, &d.rented, &d.home, &d.armed, &d.works, &d.managed}) *b = whole(2);
        std::vector<Ware> wares;
        for (const auto what : {Ware::Service, Ware::Thing, Ware::Business})
            for (int i = 0; i < whole(4); ++i) wares.push_back({what, i, what == Ware::Service ? whole(3) - 1 : money(), kinds[whole(6)] + std::to_string(i), "rank \"" + kinds[whole(6)]});
        std::string title, wanted;
        const auto& kind = kinds[whole(6)];
        const auto got = deals(kind, "The " + kind, d, wares, title), want = made(kind, "The " + kind, d, wares, wanted);
        NEMI_TEST_CHECK(title == wanted && got.size() == want.size());
        for (size_t i = 0; i < got.size() && i < want.size(); ++i)
            NEMI_TEST_CHECK(got[i].label == want[i].label && got[i].what == want[i].what && got[i].worth == want[i].worth && got[i].career == want[i].career);

        std::vector<int64_t> far;
        for (int i = whole(6); i > 0; --i) far.push_back(whole(9));
        const int64_t reach = whole(9);
        int best = -1;
        int64_t least = reach;
        for (size_t i = 0; i < far.size(); ++i) if (far[i] <= least) least = far[i], best = int(i);
        NEMI_TEST_CHECK(nearestDoor(far, reach) == best);
    }
    std::puts("ok");
}
