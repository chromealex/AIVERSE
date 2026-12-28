// Base64 / base64url (RFC 4648). The one copy for the engine: engine/fledge/digests.fdg. Decoders accept both alphabets.
// No GPU twin (outside the GPU-twin rule): text encoding (I/O).
#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::data {

std::string base64Encode(const uint8_t* p, size_t n, bool url = false, bool pad = true);
inline std::string base64Encode(std::string_view s, bool url = false, bool pad = true) {
    return base64Encode(reinterpret_cast<const uint8_t*>(s.data()), s.size(), url, pad);
}

// Lenient: stops at the first '=', ignores trailing bits; any other character fails, except '\n', '\r' and
// ' ' when skipWhitespace (data URIs). `out` holds the bytes decoded so far.
bool base64DecodeLenient(std::string_view in, std::string& out, bool skipWhitespace = false);

// Strict: at most two '=' and only at the end, no partial sextet; nullopt otherwise.
std::optional<std::vector<uint8_t>> base64DecodeStrict(std::string_view s);

} // namespace nemi::data
