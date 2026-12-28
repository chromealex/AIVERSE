#include "Ed25519.h"

#include <algorithm>

#include "engine/data/Base64.h"
#include "engine/fledge/Secrets.h"

namespace nemi::mods {

namespace {
template <size_t N>
std::optional<std::array<uint8_t, N>> fromBase64(std::string_view text) {
    while (!text.empty() && (text.back() == ' ' || text.back() == '\n' || text.back() == '\r')) text.remove_suffix(1);
    while (!text.empty() && (text.front() == ' ' || text.front() == '\n')) text.remove_prefix(1);
    if (text.size() != (N + 2) / 3 * 4 || text.find_first_of("-_") != text.npos) return std::nullopt;
    const auto bytes = data::base64DecodeStrict(text);
    if (!bytes || bytes->size() != N) return std::nullopt;
    std::array<uint8_t, N> out;
    std::copy(bytes->begin(), bytes->end(), out.begin());
    return out;
}
} // namespace

bool ed25519Verify(const PublicKey& key, std::string_view message, const Signature& sig) {
    return fledge::isSigned(key, fledge::bytesOf(message), sig);
}

std::optional<PublicKey> publicKeyFromBase64(std::string_view text) { return fromBase64<32>(text); }
std::optional<Signature> signatureFromBase64(std::string_view text) { return fromBase64<64>(text); }

} // namespace nemi::mods
