// The C++ side of engine/fledge/campaign_treaties.fdg.
#include "StrategicDiplomacy.h"
#include <algorithm>
#include <cmath>
#include <set>
#include <stdexcept>
#include "engine/fledge/Call.h"
#include "engine/fledge/JsonOut.h"

namespace nemi::strategic {
using namespace fledge::detail;

namespace {
template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }
Items letters(std::string_view s) { return items(std::span(reinterpret_cast<const uint8_t*>(s.data()), s.size())); }
[[noreturn]] void refuse() { throw std::invalid_argument(nemi_fdg_error()); }
} // namespace

CampaignDiplomacy CampaignDiplomacy::read(const Json& j, int players, int round) {
    JsonRows doc;
    doc.add(j);
    const ThreadMemory memory;
    fl_arr_long out{};
    if (nemi_fdg_treaties_read(letters({doc.texts.data(), doc.texts.size()}), items(std::span(doc.rows)), players, round, &out)) refuse();
    return {{out.ptr, out.ptr + out.len}};
}

Json CampaignDiplomacy::json() const {
    const ThreadMemory memory;
    return fledge::jsonFrom(nemi_fdg_treaties_write(all(kept)));
}

Json CampaignDiplomacy::view(const Lands& lands, const std::vector<std::string>& names, const std::vector<std::string>& resources, int round) const {
    const ThreadMemory memory;
    return fledge::jsonFrom(nemi_fdg_treaties_view(all(kept), all(lands.facts), all(lands.routes), GivenTexts(names), GivenTexts(resources), round));
}

bool CampaignDiplomacy::payable(const std::vector<std::string>& resources) const {
    const ThreadMemory memory;
    return nemi_fdg_treaties_known(all(kept), GivenTexts(resources));
}

std::string CampaignDiplomacy::strangeTrade(const std::vector<std::string>& resources) const {
    const ThreadMemory memory;
    return text(nemi_fdg_treaties_strange(all(kept), GivenTexts(resources)));
}

bool CampaignDiplomacy::autonomous(int player) const { return nemi_fdg_treaties_machine(all(kept), player); }
bool CampaignDiplomacy::protects(int a, int b, int round) const { return nemi_fdg_treaties_protects(all(kept), a, b, round); }
bool CampaignDiplomacy::passage(int a, int b) const { return nemi_fdg_treaties_passage(all(kept), a, b); }

bool CampaignDiplomacy::request(int player, const Json& order, int round, const Lands& lands, const std::vector<std::string>& resources, std::vector<Real>& money) {
    JsonRows doc;
    doc.add(order);
    const ThreadMemory memory;
    fl_arr_long out{};
    if (pick<Real>(nemi_fdg_treaties_request, nemi_fdg_treaties_request_float)(all(kept), player, letters({doc.texts.data(), doc.texts.size()}), items(std::span(doc.rows)), round, all(lands.facts),
            all(lands.routes), GivenTexts(resources), all(money), &out)) refuse();
    if (out.len) kept.assign(out.ptr, out.ptr + out.len);
    return out.len > 0;
}

bool CampaignDiplomacy::advance(int round, const Lands& lands, const std::vector<std::string>& resources, std::vector<Real>& money) {
    const ThreadMemory memory;
    const auto out = pick<Real>(nemi_fdg_treaties_advance, nemi_fdg_treaties_advance_float)(all(kept), round, all(lands.facts), all(lands.routes),
        GivenTexts(resources), all(money));
    if (out.len) kept.assign(out.ptr, out.ptr + out.len);
    return out.len > 0;
}

int64_t CampaignDiplomacy::integer(const Json& value, int64_t low, int64_t high) {
    const double n = value.toDouble();
    if (!value.isNumber() || !(n >= double(low) && n <= double(high)) || std::floor(n) != n) throw std::invalid_argument("Invalid strategic diplomacy integer");
    return value.integer();
}

void CampaignDiplomacy::keys(const Json& j, std::initializer_list<std::string_view> allowed) {
    if (!j.isObject()) throw std::invalid_argument("Invalid strategic diplomacy object");
    std::set<std::string_view> seen;
    for (const auto& [key, value] : j.members())
        if (std::find(allowed.begin(), allowed.end(), key) == allowed.end() || !seen.insert(key).second)
            throw std::invalid_argument("Unknown or duplicate strategic diplomacy field: " + key);
}

} // namespace nemi::strategic
