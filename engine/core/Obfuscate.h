#pragma once
// Protected build: hide marked string literals and constants in the compiled binary
// (docs/protected-build.md, "Native code obfuscation").
//
//   std::string s = NEMI_OBF("license-check");      // not visible to `strings`, decrypted on use
//   uint32_t k = NEMI_OBF_U32(0x5eed1234u);         // the constant is not in the code as is
//
// Active only when NEMI_OBFUSCATE is defined (nemibuild sets it, with a per-build NEMI_OBF_SEED, for
// the engine's protection code and the project's native modules of a protected Release build). Otherwise the
// macros are the plain literal / constant: Debug builds and ordinary builds pay nothing.
//
// Each literal is XOR-encrypted at compile time with a keystream from the build seed, its line and a counter, so
// the same text looks different in every build and at every use. Decryption reads the key through a volatile so
// the optimizer cannot fold it back into a plain literal. This is obfuscation, not encryption: it defeats
// `strings`, grep and signature scans of the binary (what automated / AI-assisted unpacking starts from), not a
// person stepping through the code.
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace nemi::obf {

constexpr uint64_t mix(uint64_t x) {   // splitmix64 finalizer
    x += 0x9e3779b97f4a7c15ull;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ull;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebull;
    return x ^ (x >> 31);
}
constexpr uint8_t streamByte(uint64_t key, size_t i) { return uint8_t(mix(key + i * 0x632be59bd9b4e019ull) >> 24); }

template <size_t N, uint64_t Key>
class String {
public:
    consteval explicit String(const char (&s)[N]) {
        for (size_t i = 0; i < N; ++i) data_[i] = char(uint8_t(s[i]) ^ streamByte(Key, i));
    }
    std::string str() const {
        volatile uint64_t key = Key;   // runtime read: no constant folding back to the literal
        const uint64_t k = key;
        std::string out(N - 1, '\0');
        for (size_t i = 0; i + 1 < N; ++i) out[i] = char(uint8_t(data_[i]) ^ streamByte(k, i));
        return out;
    }
    operator std::string() const { return str(); }

private:
    std::array<char, N> data_{};
};

template <uint64_t Key, typename T>
inline T reveal(T hidden) {
    volatile uint64_t key = Key;
    return T(hidden ^ T(mix(key)));
}

} // namespace nemi::obf

#if defined(NEMI_OBFUSCATE)
#ifndef NEMI_OBF_SEED
#error "NEMI_OBFUSCATE needs NEMI_OBF_SEED (nemibuild sets both)"
#endif
#define NEMI_OBF_KEY_ (::nemi::obf::mix(uint64_t(NEMI_OBF_SEED) ^ (uint64_t(__LINE__) << 32) ^ uint64_t(__COUNTER__)))
// One literal: an encrypted constant, decrypted into a std::string on use.
#define NEMI_OBF(literal) ([]() {                                                              \
        constexpr uint64_t k_ = NEMI_OBF_KEY_;                                                  \
        static constexpr ::nemi::obf::String<sizeof(literal), k_> s_{literal};                  \
        return s_.str();                                                                           \
    }())
#define NEMI_OBF_U32(value) ([]() {                                                            \
        constexpr uint64_t k_ = NEMI_OBF_KEY_;                                                  \
        constexpr uint32_t h_ = uint32_t(value) ^ uint32_t(::nemi::obf::mix(k_));               \
        return ::nemi::obf::reveal<k_, uint32_t>(h_);                                           \
    }())
#define NEMI_OBF_U64(value) ([]() {                                                            \
        constexpr uint64_t k_ = NEMI_OBF_KEY_;                                                  \
        constexpr uint64_t h_ = uint64_t(value) ^ ::nemi::obf::mix(k_);                         \
        return ::nemi::obf::reveal<k_, uint64_t>(h_);                                           \
    }())
#else
#define NEMI_OBF(literal) std::string(literal)
#define NEMI_OBF_U32(value) uint32_t(value)
#define NEMI_OBF_U64(value) uint64_t(value)
#endif
