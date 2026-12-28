#pragma once
#include <cstdint>
#include <string>

// Adds a word as GLB files have it, the low byte first.
inline void studioGlbAppendU32(std::string& bytes, uint32_t value) {
    for (unsigned shift = 0; shift < 32; shift += 8) bytes.push_back(static_cast<char>((value >> shift) & 255u));
}
