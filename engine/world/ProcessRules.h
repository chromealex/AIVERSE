#pragma once
// Who had a thing and what witnesses say, in Fledge (forensics.fdg, which says what each number is); and what weather does to a region of
// EVOLVE (climate_links.fdg).
#include <array>
#include <cstdint>
#include <span>

namespace nemi::fledge {

using TransferRow = std::array<int64_t, 10>;
using ClaimRow = std::array<int64_t, 7>;
bool soundTransfer(const TransferRow& transfer, int32_t before, const TransferRow& last);
bool soundClaim(std::span<const int64_t> cases, std::span<const ClaimRow> claims, const ClaimRow& claim);
// Accusations, and 256 for each claim against them.
int32_t countClaims(std::span<const ClaimRow> claims, uint64_t incident, uint64_t suspect, uint64_t known);
int32_t claimSupport(int32_t accusations, int32_t against);

bool soundClimateLink(std::span<const int64_t, 8> rates);
// Rain, wetness and warmth in steps of 1/65536; all of the pressure but the recovery is written.
void pressByClimate(std::span<const int64_t, 8> rates, int64_t rain, int64_t wet, int64_t warmth, std::span<int64_t, 8> pressure);

} // namespace nemi::fledge
