#pragma once
// Data in the format of zstd (RFC 8878). The code is Fledge, package `zstd`.
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace nemi::fledge {

// A block of zstd decodes to at most this many bytes and takes at least 3.
inline constexpr size_t kZstdBlock = 128 << 10;

// Writes what `data` holds to `out`. False if it is not zstd, is damaged or does not hold exactly `size` bytes; `out` stays as
// it was then. Takes less than 2 GB.
bool unzstd(const void* data, size_t bytes, void* out, size_t size);

// Compresses into one frame with a checksum; the same data and level always give the same bytes. Levels are those of zstd:
// from 1, quick, to 9, small; higher ones count as 9. No text for 2 GB and more.
std::string zstd(std::string_view data, int level);

} // namespace nemi::fledge
