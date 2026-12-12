#include "ProtectedKey.h"

#include "Sha256.h"   // toHex
#include "http/HttpRequest.h"
#include "third_party/monocypher/monocypher.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <memory>
#include <mutex>
#include <cctype>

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
#if defined(AIVERSE_PROTECTED_KEY) && !defined(AIVERSE_PROTECT_SERVER_URL)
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

// ---- online ("server") key source ----------------------------------------------------------------
namespace {
constexpr char kGrantDomain[] = "aiverse-protect-grant-v1";
constexpr char kCheckDomain[] = "aiverse-protect-kcv-v1";

// Value of a top-level string field "name":"..." in a small JSON object (no escapes needed: hex only).
bool jsonString(const std::string& body, const char* name, std::string& out) {
    const std::string key = std::string("\"") + name + "\"";
    size_t at = body.find(key);
    if (at == std::string::npos) return false;
    at = body.find_first_not_of(" \t\r\n", at + key.size());
    if (at == std::string::npos || body[at] != ':') return false;
    at = body.find_first_not_of(" \t\r\n", at + 1);
    if (at == std::string::npos || body[at] != '"') return false;
    const size_t end = body.find('"', at + 1);
    if (end == std::string::npos) return false;
    out = body.substr(at + 1, end - at - 1);
    return true;
}
void fail(std::string* error, const std::string& why) { if (error) *error = why; }
} // namespace

Key wrapServerKey(const Key& buildSecret, const BuildId& build, const GrantNonce& nonce, const Key& k) {
    uint8_t msg[sizeof kGrantDomain - 1 + 16 + 24];
    std::memcpy(msg, kGrantDomain, sizeof kGrantDomain - 1);
    std::memcpy(msg + sizeof kGrantDomain - 1, build.data(), build.size());
    std::memcpy(msg + sizeof kGrantDomain - 1 + 16, nonce.data(), nonce.size());
    uint8_t pad[32];
    crypto_blake2b_keyed(pad, sizeof pad, buildSecret.data(), buildSecret.size(), msg, sizeof msg);
    Key out{};
    for (size_t i = 0; i < out.size(); ++i) out[i] = uint8_t(k[i] ^ pad[i]);
    crypto_wipe(pad, sizeof pad);
    return out;
}

KeyCheck keyCheck(const Key& k) {
    uint8_t msg[sizeof kCheckDomain - 1 + 32];
    std::memcpy(msg, kCheckDomain, sizeof kCheckDomain - 1);
    std::memcpy(msg + sizeof kCheckDomain - 1, k.data(), k.size());
    uint8_t h[32];
    crypto_blake2b(h, sizeof h, msg, sizeof msg);
    crypto_wipe(msg, sizeof msg);
    KeyCheck out{};
    std::memcpy(out.data(), h, out.size());
    return out;
}

bool fromHex(const std::string& hex, uint8_t* out, size_t size) {
    if (hex.size() != size * 2) return false;
    auto nib = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (size_t i = 0; i < size; ++i) {
        const int hi = nib(hex[2 * i]), lo = nib(hex[2 * i + 1]);
        if (hi < 0 || lo < 0) return false;
        out[i] = uint8_t(hi << 4 | lo);
    }
    return true;
}

std::string grantJson(const BuildId& build, const ServerGrant& grant) {
    return "{\"schema\":1,\"build\":\"" + toHex(build.data(), build.size()) + "\",\"nonce\":\"" +
           toHex(grant.nonce.data(), grant.nonce.size()) + "\",\"wrapped\":\"" +
           toHex(grant.wrapped.data(), grant.wrapped.size()) + "\"}";
}

bool parseGrant(const std::string& body, const BuildId& build, ServerGrant& out, std::string* error) {
    std::string nonce, wrapped, forBuild;
    if (!jsonString(body, "nonce", nonce) || !jsonString(body, "wrapped", wrapped))
        return fail(error, "key server reply has no nonce/wrapped"), false;
    if (jsonString(body, "build", forBuild) && forBuild != toHex(build.data(), build.size()))
        return fail(error, "key server answered for another build"), false;
    ServerGrant g;
    if (!fromHex(nonce, g.nonce.data(), g.nonce.size()) || !fromHex(wrapped, g.wrapped.data(), g.wrapped.size()))
        return fail(error, "key server reply is malformed"), false;
    out = g;
    return true;
}

bool validKeyServerUrl(const std::string& url) {
    if (url.size() > 2048) return false;
    for (unsigned char c : url) if (c <= ' ' || c >= 0x7f || c == '"' || c == '\'' || c == '\\' || c == '<' || c == '>') return false;
    if (url.rfind("https://", 0) == 0) return url.size() > 8 && url[8] != '/';
    for (const char* local : {"http://localhost", "http://127.0.0.1"}) {
        const size_t n = std::strlen(local);
        if (url.rfind(local, 0) == 0 && (url.size() == n || url[n] == ':' || url[n] == '/')) return true;
    }
    return false;
}

const ServerConfig* protectedServerConfig() {
#if defined(AIVERSE_PROTECT_SERVER_URL) && defined(AIVERSE_PROTECTED_KEY) && defined(AIVERSE_PROTECT_BUILD_ID) && defined(AIVERSE_PROTECT_KCV)
    static const ServerConfig config = [] {
        ServerConfig c;
        const uint8_t url[] = {AIVERSE_PROTECT_SERVER_URL};
        const uint8_t secret[] = {AIVERSE_PROTECTED_KEY};
        const uint8_t build[] = {AIVERSE_PROTECT_BUILD_ID};
        const uint8_t check[] = {AIVERSE_PROTECT_KCV};
        static_assert(sizeof secret == 32 && sizeof build == 16 && sizeof check == 8, "protected server settings");
        c.url.assign(reinterpret_cast<const char*>(url), sizeof url);
        Key s{};
        std::memcpy(s.data(), secret, 32);
        c.secret = scrambleKey(s);
        std::memcpy(c.build.data(), build, 16);
        std::memcpy(c.check.data(), check, 8);
#ifdef AIVERSE_PROTECT_CACHE
        c.cache = AIVERSE_PROTECT_CACHE != 0;
#endif
        return c;
    }();
    return &config;
#else
    return nullptr;
#endif
}

namespace {
Key g_activatedKey{};
std::atomic<bool> g_activated{false};
std::mutex g_activatedMutex;
} // namespace

void setActivatedContentKey(const Key& key) {
    std::lock_guard<std::mutex> lock(g_activatedMutex);
    if (g_activated.load(std::memory_order_acquire)) return;   // set once: readers may hold the pointer
    g_activatedKey = key;
    g_activated.store(true, std::memory_order_release);
}

const Key* activatedContentKey() {
    return g_activated.load(std::memory_order_acquire) ? &g_activatedKey : nullptr;
}

bool unlockGrant(const ServerConfig& config, const ServerGrant& grant, Key& out, std::string* error) {
    const Key k = wrapServerKey(config.secret, config.build, grant.nonce, grant.wrapped);
    if (keyCheck(k) != config.check) return fail(error, "key server grant does not match this build"), false;
    out = k;
    return true;
}

bool fetchServerGrant(const ServerConfig& config, const std::string& gameId, uint32_t timeoutMs,
                      ServerGrant& out, std::string* error) {
#if defined(__EMSCRIPTEN__)
    (void)config; (void)gameId; (void)timeoutMs; (void)out;
    return fail(error, "online key is not supported in web builds yet"), false;
#else
    struct Wait { std::mutex m; std::condition_variable cv; bool done = false; HttpReply reply; };
    auto wait = std::make_shared<Wait>();
    HttpCall call;
    call.method = "POST";
    call.url = config.url;
    call.headers = {{"Content-Type", "application/json"}, {"Accept", "application/json"}};
    std::string game;
    for (char c : gameId) if (std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '_' || c == '-') game += c;
    call.body = "{\"schema\":1,\"build\":\"" + toHex(config.build.data(), config.build.size()) + "\",\"game\":\"" + game + "\"}";
    call.timeoutMs = timeoutMs;
    call.forbidRedirects = true;
    call.maxReplyBytes = 4096;
    const bool started = httpRequest(call, [wait](HttpReply r) {
        std::lock_guard<std::mutex> lock(wait->m);
        wait->reply = std::move(r);
        wait->done = true;
        wait->cv.notify_all();
    });
    if (!started) return fail(error, "this build has no HTTP stack"), false;
    std::unique_lock<std::mutex> lock(wait->m);
    if (!wait->cv.wait_for(lock, std::chrono::milliseconds(timeoutMs + 2000), [&] { return wait->done; }))
        return fail(error, "key server did not answer in time"), false;
    const HttpReply& r = wait->reply;
    if (r.status == 0) return fail(error, r.timeout ? "key server did not answer in time" : "no connection to the key server" + (r.error.empty() ? std::string() : ": " + r.error)), false;
    if (r.status != 200) return fail(error, "key server refused activation (HTTP " + std::to_string(r.status) + ")"), false;
    return parseGrant(r.body, config.build, out, error);
#endif
}

} // namespace aiverse::pack
