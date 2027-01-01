// Byte encodings and hashes used by remote-backend adapters: base64 / base64url, hex,
// SHA-256 and HMAC-SHA256 (FIPS 180-4, RFC 2104). The work is done by engine/fledge/digests.fdg. Not for simulation state.
#pragma once
#include "../data/Base64.h"
#include "../data/Sha256.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::meta::enc {

inline std::string base64(const uint8_t* p, size_t n, bool url = false, bool pad = true) { return data::base64Encode(p, n, url, pad); }
inline std::string base64(std::string_view s, bool url = false, bool pad = true) { return data::base64Encode(s, url, pad); }
// Accepts both alphabets, with or without padding; nullopt on any other character.
inline std::optional<std::vector<uint8_t>> unbase64(std::string_view s) { return data::base64DecodeStrict(s); }

std::string hexUpper(const uint8_t* p, size_t n);
std::optional<std::vector<uint8_t>> unhex(std::string_view s);   // case-insensitive, even length

inline std::array<uint8_t, 32> sha256(const void* data, size_t n) { return nemi::data::sha256(data, n); }
std::array<uint8_t, 32> hmacSha256(std::string_view key, std::string_view message);
// Constant-time equality for signatures.
bool equalBytes(const uint8_t* a, size_t an, const uint8_t* b, size_t bn);

} // namespace nemi::meta::enc
