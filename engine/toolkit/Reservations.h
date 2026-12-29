#pragma once
#include <cstdint>
#include <map>
namespace nemi::lib::systems {
using Quantities=std::map<std::int64_t,std::int64_t>;
struct Reservation {std::int64_t owner=0;Quantities amounts;bool operator==(const Reservation&)const=default;};
struct ReservationBook {std::map<std::int64_t,Reservation> tickets;};
enum class ReserveResult {Ok,Duplicate,Conflict,Invalid,Insufficient,Missing};
inline bool validAmounts(const Quantities& amounts){if(amounts.empty())return false;for(auto [id,n]:amounts)if(id<=0||n<=0)return false;return true;}
// Stock is total capacity, including reservations. Only this API may consume custom stock while reserved.
// Read-only capacity check; stock includes existing reservations. No ticket is
// allocated here. Use the same admission rule for discovery and actual reserve.
// The rules are in Fledge (engine/fledge/stock.fdg).
bool canReserve(const ReservationBook& book,const Quantities& stock,const Quantities& requested);
ReserveResult reserve(ReservationBook& book,const Quantities& stock,std::int64_t ticket,std::int64_t owner,const Quantities& requested);
ReserveResult release(ReservationBook& book,std::int64_t ticket,std::int64_t owner);
ReserveResult commit(ReservationBook& book,Quantities& stock,std::int64_t ticket,std::int64_t owner);
}
