#pragma once
// Status of the network of a Place group from the files its player writes, in Fledge (place_samples.fdg).
#include <span>
#include <string>
#include <string_view>

namespace nemi::fledge {

// JSON from the sample of the server and those of its two clients (empty: there is none); empty when the first is damaged.
// Clients are in it only when both samples are whole.
std::string placeStatus(std::string_view network, std::string_view first, std::string_view second, std::span<const std::string_view> profiles);

} // namespace nemi::fledge
