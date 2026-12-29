#include "engine/world/ProcessRules.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
Items flat(std::span<const ClaimRow> claims) { return {const_cast<ClaimRow*>(claims.data()), claims.size() * std::tuple_size_v<ClaimRow>, sizeof(int64_t)}; }
}
bool soundTransfer(const TransferRow& transfer, int32_t before, const TransferRow& last) { return nemi_fdg_transfer_sound(items(std::span(transfer)), before, items(std::span(last))); }
bool soundClaim(std::span<const int64_t> cases, std::span<const ClaimRow> claims, const ClaimRow& claim) { return nemi_fdg_claim_sound(items(cases), flat(claims), items(std::span(claim))); }
int32_t countClaims(std::span<const ClaimRow> claims, uint64_t incident, uint64_t suspect, uint64_t known) {
    return nemi_fdg_claims_counted(flat(claims), int64_t(incident), int64_t(suspect), int64_t(known));
}
int32_t claimSupport(int32_t accusations, int32_t against) { return nemi_fdg_claims_support(accusations, against); }
bool soundClimateLink(std::span<const int64_t, 8> rates) { return nemi_fdg_climate_link_sound(items(rates)); }
void pressByClimate(std::span<const int64_t, 8> rates, int64_t rain, int64_t wet, int64_t warmth, std::span<int64_t, 8> pressure) {
    nemi_fdg_climate_link_press(items(rates), rain, wet, warmth, items(pressure));
}

} // namespace nemi::fledge
