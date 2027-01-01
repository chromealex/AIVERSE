// Hashes, hidden bytes and signatures (engine/fledge/Secrets.h) against the examples of RFC 7693, RFC 8032, FIPS 180 and
// the draft of XChaCha20-Poly1305, and random sizes against digests recorded with Monocypher 4.0.2.
#include "engine/fledge/Secrets.h"
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <vector>

using namespace nemi::fledge;
using List = std::vector<uint8_t>;

namespace {
int failed = 0;
void check(bool ok, const char* what) {
    if (!ok) { ++failed; std::printf("FAIL %s\n", what); }
}
List bytes(std::string_view hex) {
    List out;
    const auto digit = [](char c) { return c <= '9' ? c - '0' : c - 'a' + 10; };
    for (size_t i = 0; i + 1 < hex.size(); i += 2) out.push_back(uint8_t(digit(hex[i]) << 4 | digit(hex[i + 1])));
    return out;
}
template <class Row> List list(const Row& row) { return {row.begin(), row.end()}; }
template <size_t N> std::array<uint8_t, N> fixed(std::string_view hex) {
    const List from = bytes(hex);
    std::array<uint8_t, N> out{};
    if (from.size() == N) std::memcpy(out.data(), from.data(), N);
    return out;
}

void known() {
    std::array<uint8_t, 64> hash{};
    blake2b(hash, bytesOf("abc"));
    check(list(hash) == bytes("ba80a53f981c4d0d6a2797b69f12f6e94c212f14685ac4b74b12bb6fdbffa2d17d87c5392aab792dc252d5de4533cc9518d38aa8dbf1925ab92386edd4009923"), "BLAKE2b of abc");
    check(list(sha512(bytesOf("abc"))) == bytes("ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f"), "SHA-512 of abc");

    const List plain = [] { const auto t = bytesOf("Ladies and Gentlemen of the class of '99: If I could offer you only one tip for the future, sunscreen would be it."); return List(t.begin(), t.end()); }();
    const List key = bytes("808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9f"), once = bytes("404142434445464748494a4b4c4d4e4f5051525354555657"), extra = bytes("50515253c0c1c2c3c4c5c6c7");
    List sealed(plain.size() + kSealMark);
    seal(sealed, key, once, extra, plain);
    check(sealed == bytes("bd6d179d3e83d43b9576579493c0e939572a1700252bfaccbed2902c21396cbb731c7f1b0b4aa6440bf3a82f4eda7e39ae64c6708c54c216cb96b72e1213b4522f8c9ba40db5d945b11b69b982c1bb9e3f3fac2bc369488f76b2383565d3fff921f9664c97637da9768812f615c68b13b52ec0875924c1c7987947deafd8780acf49"), "XChaCha20-Poly1305 of the draft");

    const auto secret = fixed<32>("c5aa8df43f9f837bedb7442f31dcb7b166d38535076f094b85ce3a2e0b4458f7");
    const auto pub = publicKeyOf(secret);
    check(list(pub) == bytes("fc51cd8e6218a1a38da47ed00230f0580816ed13ba3303ac5deb911548908025"), "public key of RFC 8032");
    const List message = bytes("af82");
    auto mark = sign(secret, message);
    check(list(mark) == bytes("6291d657deec24024827e69c3abe01a30ce548a284743a445e3680d7db5ac3ac18ff9b538d16f290ae67f760984dc6594a7c15e9716ed28dc027beceea1ec40a"), "signature of RFC 8032");
    check(isSigned(pub, message, mark), "a signature holds");
    check(!isSigned(pub, bytes("af83"), mark), "not for another message");
    mark[40] ^= 1;
    check(!isSigned(pub, message, mark), "not after a change");
}

uint64_t manySizes() {
    std::mt19937_64 numbers(7);
    const auto some = [&](size_t n) { List out(n); for (auto& b : out) b = uint8_t(numbers()); return out; };
    uint64_t digest = 1469598103934665603ull;
    const auto add = [&](const List& row) { for (uint8_t b : row) digest = (digest ^ b) * 1099511628211ull; };
    for (size_t i = 0; i < 1500; ++i) {
        const size_t size = i % 300 ? i % 299 : 5000 + i;
        const List plain = some(size), key = some(32), once = some(24), extra = some(i % 37), word = some(i % 65);
        List hash(1 + i % 64), sealed(size + kSealMark), open(size);
        blake2b(hash, plain, word);
        add(hash);
        seal(sealed, key, once, extra, plain);
        add(sealed);
        check(unseal(open, key, once, extra, sealed) && open == plain, "what was sealed opens");
        sealed[numbers() % sealed.size()] ^= uint8_t(1u << numbers() % 8);
        check(!unseal(open, key, once, extra, sealed), "what was changed does not open");
    }
    return digest;
}
} // namespace

int main() {
    known();
    const uint64_t digest = manySizes();
    if (digest != 0x4d85645ef4dd69b9ull) { ++failed; std::printf("FAIL random sizes: 0x%016llx\n", static_cast<unsigned long long>(digest)); }
    std::printf("fledge_secrets: %d failed\n", failed);
    return failed != 0;
}
