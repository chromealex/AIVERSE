#pragma once
// Hashes, hidden bytes and signatures: engine/fledge/blake.fdg, sealing.fdg, signing.fdg. The caller gives the memory for
// results, so no copy of a secret stays behind.
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace nemi::fledge {

using Bytes = std::span<const uint8_t>;
inline Bytes bytesOf(std::string_view text) { return {reinterpret_cast<const uint8_t*>(text.data()), text.size()}; }

// BLAKE2b (RFC 7693) of 1 to 64 bytes, with a key of up to 64 bytes if there is one.
void blake2b(std::span<uint8_t> out, Bytes data, Bytes key = {});

// XChaCha20-Poly1305. `once` is a number of 24 bytes that is used one time for a key of 32 bytes; `extra` is not hidden but
// no one can change it. `out` has the size of `plain` and 16 bytes more.
inline constexpr size_t kSealMark = 16;
void seal(std::span<uint8_t> out, Bytes key, Bytes once, Bytes extra, Bytes plain);
// False, and nothing in `out`, if anything was changed. `out` is 16 bytes smaller than `sealed`.
bool unseal(std::span<uint8_t> out, Bytes key, Bytes once, Bytes extra, Bytes sealed);

// Ed25519 (RFC 8032). The engine only checks; signing is for tests.
std::array<uint8_t, 64> sha512(Bytes data);
bool isSigned(std::span<const uint8_t, 32> key, Bytes message, std::span<const uint8_t, 64> mark);
std::array<uint8_t, 32> publicKeyOf(std::span<const uint8_t, 32> secret);
std::array<uint8_t, 64> sign(std::span<const uint8_t, 32> secret, Bytes message);

// Takes the same time for all bytes.
bool sameBytes(Bytes a, Bytes b);
// Zeros that the compiler does not leave out.
void wipe(void* data, size_t size);

} // namespace nemi::fledge
