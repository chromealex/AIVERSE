#include "CityDeals.h"
#include "Call.h"

namespace nemi::fledge::city {
using namespace nemi::fledge::detail;

std::vector<Deal> deals(const std::string& kind, const std::string& business, const Door& door, std::span<const Ware> wares, std::string& title) {
    const ThreadMemory memory;
    std::vector<DealWare> goods;
    std::vector<std::string> names;
    for (const auto& w : wares) {
        goods.push_back({w.number, int32_t(w.what), w.index});
        names.push_back(w.name);
        names.push_back(w.rank);
    }
    const DealDoor at{door.price, door.rent, door.sells, door.debt, door.credit, door.stash, door.net, door.wage, door.managerWage, door.staff, door.needed, door.atWork,
                      door.owes, door.saved, door.city, door.mine, door.free, door.rented, door.home, door.armed, door.works, door.managed};
    std::vector<::Deal> room(wares.size() + 10);
    const auto labels = texts(nemi_fdg_city_deals(given(kind), given(business), at, items(std::span(goods)), GivenTexts(names), items(std::span(room))));
    title = labels[0];
    std::vector<Deal> out;
    for (size_t i = 1; i < labels.size(); ++i) out.push_back({labels[i], room[i - 1].what, room[i - 1].worth, room[i - 1].career});
    return out;
}

int nearestDoor(std::span<const int64_t> far, int64_t reach) { return nemi_fdg_city_door(items(far), reach); }

} // namespace nemi::fledge::city
