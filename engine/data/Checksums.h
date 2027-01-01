// CRC-32 (IEEE 802.3, reflected polynomial 0xEDB88320, as in PNG, zlib and gzip) and Adler-32 (zlib).
// The one copy for the engine: engine/fledge/digests.fdg. PNG chunks, region WAL frames, SpectraFX SDF binaries and GPU
// checkpoint exports all call these.
// No GPU twin (outside the GPU-twin rule): byte checksums of files and network frames (I/O), not simulation or bulk compute.
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace nemi::data {

uint32_t crc32(const uint8_t* bytes, size_t size);
inline uint32_t crc32(std::span<const uint8_t> bytes) { return crc32(bytes.data(), bytes.size()); }
inline uint32_t crc32(std::string_view bytes) {
    return crc32(reinterpret_cast<const uint8_t*>(bytes.data()), bytes.size());
}

// Adler-32 of a byte run (the trailer of a zlib stream).
uint32_t adler32(const uint8_t* bytes, size_t size);

} // namespace nemi::data
