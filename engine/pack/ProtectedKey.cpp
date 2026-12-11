#include "ProtectedKey.h"

#include "third_party/monocypher/monocypher.h"

namespace aiverse::pack {

namespace {
// Fixed in-code secret. Not a secret from a determined reverse engineer (it is in the binary); its
// job is only to keep the scrambled key from being a usable constant that a scanner can lift whole.
constexpr uint8_t kScrambleSecret[32] = {
    0x9e, 0x37, 0x79, 0xb9, 0x7f, 0x4a, 0x7c, 0x15, 0xf3, 0x9c, 0xc0, 0x60, 0x5c, 0xed, 0xc8, 0x34,
    0x8d, 0x2e, 0x1b, 0x6a, 0x51, 0xa4, 0x00, 0xff, 0x62, 0x13, 0xd7, 0x29, 0x44, 0x8b, 0xe1, 0x05,
};
} // namespace

Key scrambleKey(const Key& k) {
    uint8_t stream[32];
    crypto_blake2b(stream, sizeof stream, kScrambleSecret, sizeof kScrambleSecret);
    Key out{};
    for (size_t i = 0; i < out.size(); ++i) out[i] = uint8_t(k[i] ^ stream[i]);
    return out;
}

const Key* protectedBuildKey() {
#ifdef AIVERSE_PROTECTED_KEY
    static const Key key = [] {
        const uint8_t scrambled[] = {AIVERSE_PROTECTED_KEY};
        static_assert(sizeof scrambled == 32, "AIVERSE_PROTECTED_KEY must be 32 bytes");
        Key s{};
        for (size_t i = 0; i < s.size(); ++i) s[i] = scrambled[i];
        return scrambleKey(s);   // XOR is symmetric: unscrambles
    }();
    return &key;
#else
    return nullptr;
#endif
}

} // namespace aiverse::pack
