#include "engine/fledge/Secrets.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(Bytes list) { return items(list); }

template <size_t N> std::array<uint8_t, N> taken(const fl_arr_u8& row) {
    std::array<uint8_t, N> out;
    std::copy_n(row.ptr, N, out.begin());
    return out;
}
} // namespace

void blake2b(std::span<uint8_t> out, Bytes data, Bytes key) {
    const ThreadMemory memory;
    nemi_fdg_blake_hash(items(out), bytes(key), bytes(data));
}

void seal(std::span<uint8_t> out, Bytes key, Bytes once, Bytes extra, Bytes plain) {
    const ThreadMemory memory;
    nemi_fdg_sealed_bytes(items(out), bytes(key), bytes(once), bytes(extra), bytes(plain));
}

bool unseal(std::span<uint8_t> out, Bytes key, Bytes once, Bytes extra, Bytes sealed) {
    const ThreadMemory memory;
    return nemi_fdg_opened_bytes(items(out), bytes(key), bytes(once), bytes(extra), bytes(sealed));
}

std::array<uint8_t, 64> sha512(Bytes data) {
    const ThreadMemory memory;
    return taken<64>(nemi_fdg_sha512(bytes(data)));
}

bool isSigned(std::span<const uint8_t, 32> key, Bytes message, std::span<const uint8_t, 64> mark) {
    const ThreadMemory memory;
    return nemi_fdg_is_signed(bytes(key), bytes(message), bytes(mark));
}

std::array<uint8_t, 32> publicKeyOf(std::span<const uint8_t, 32> secret) {
    const ThreadMemory memory;
    return taken<32>(nemi_fdg_public_key(bytes(secret)));
}

std::array<uint8_t, 64> sign(std::span<const uint8_t, 32> secret, Bytes message) {
    const ThreadMemory memory;
    return taken<64>(nemi_fdg_sign(bytes(secret), bytes(message)));
}

bool sameBytes(Bytes a, Bytes b) {
    if (a.size() != b.size()) return false;
    unsigned other = 0;
    for (size_t i = 0; i < a.size(); ++i) other |= unsigned(a[i] ^ b[i]);
    return other == 0;
}

void wipe(void* data, size_t size) {
    auto* p = static_cast<volatile uint8_t*>(data);
    for (size_t i = 0; i < size; ++i) p[i] = 0;
}

} // namespace nemi::fledge
