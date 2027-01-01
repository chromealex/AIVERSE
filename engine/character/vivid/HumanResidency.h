// Memory of whole people that waits for the GPU. In Fledge: engine/fledge/people_show.fdg.
#pragma once
#include <cstdint>
#include <span>

namespace nemi::vivid {
// The sum of (count, bytes of one) pairs, or the largest number.
std::uint64_t humanBytes(std::span<const std::uint64_t> pairs) noexcept;
// May one more person of `next` bytes wait beside `waiting` others that hold `held` bytes?
bool humanRoom(std::uint64_t waiting,std::uint64_t most,std::uint64_t held,std::uint64_t next,std::uint64_t limit) noexcept;
} // namespace nemi::vivid
