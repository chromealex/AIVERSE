// What is compiled in, the system and the exchange with the server; how a key lies and what an answer says: engine/fledge/key_lock.fdg.
#include "ProtectedKey.h"

#include "Pack.h"
#include "Sha256.h"   // toHex
#include "http/HttpRequest.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/Secrets.h"
#include "engine/core/Obfuscate.h"   // protected builds: no telltale strings / constants (Stage 6)

#include <atomic>
#if defined(__EMSCRIPTEN__)
#include <emscripten.h>
#endif
#include <cstdio>
#include <cstdlib>
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#elif defined(__APPLE__)
#include <sys/sysctl.h>
#include <sys/types.h>
#include <unistd.h>
#endif
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <memory>
#include <mutex>

namespace nemi::pack {

namespace {
using namespace fledge::detail;
// Memory of the caller that Fledge works in: no copy of a key is left there.
Items in(std::span<const uint8_t> b) { return items(b); }
template <size_t N> Items to(std::array<uint8_t, N>& a) { return items(std::span<uint8_t, N>(a)); }

// Fixed in-code secret. Not a secret from a determined reverse engineer (it is in the binary); its
// job is only to keep the scrambled key from being a usable constant that a scanner can lift whole.
// Bytes (little-endian words): 9e3779b97f4a7c15 f39cc0605cedc834 8d2e1b6a51a400ff 6213d729448be105. In a
// protected build the words are hidden (NEMI_OBF_U64), so the array is not a findable constant.
struct ScrambleSecret {
    uint8_t bytes[32];
    ScrambleSecret() {
        const uint64_t w[4] = {NEMI_OBF_U64(0x157c4a7fb9793799ull), NEMI_OBF_U64(0x34c8ed5c60c09cf3ull),
                               NEMI_OBF_U64(0xff00a4516a1b2e8dull), NEMI_OBF_U64(0x05e18b4429d71362ull)};
        for (int i = 0; i < 32; ++i) bytes[i] = uint8_t(w[i / 8] >> (8 * (i % 8)));
    }
    ~ScrambleSecret() { fledge::wipe(bytes, sizeof bytes); }
};
// msg = domain | tail (domains are NEMI_OBF strings: invisible to `strings` in a protected build).
std::string domainMessage(const std::string& domain, const uint8_t* tail, size_t size) {
    std::string msg = domain;
    msg.append(reinterpret_cast<const char*>(tail), size);
    return msg;
}
} // namespace

Key scrambleKey(const Key& k) {
    const ScrambleSecret secret;
    uint8_t stream[32];
    fledge::blake2b(stream, secret.bytes);
    Key out{};
    nemi_fdg_key_mix(to(out), in(k), in(stream));
    return out;
}

namespace {
Key layoutPad(const Key& share) {
    std::string msg = domainMessage(NEMI_OBF("aiverse-protect-layout-v1"), share.data(), share.size());
    const ScrambleSecret secret;
    Key pad{};
    fledge::blake2b(pad, fledge::bytesOf(msg), secret.bytes);
    wipeString(msg);
    return pad;
}
#if defined(NEMI_PROTECTED_KEY)
#if !defined(NEMI_PROTECT_SHARE) || !defined(NEMI_PROTECT_PERM)
#error "NEMI_PROTECTED_KEY needs NEMI_PROTECT_SHARE and NEMI_PROTECT_PERM (nemibuild sets all three)"
#endif
// Compiled-in key material, read through volatile so the bytes stay data the optimizer cannot fold.
const volatile uint8_t kStored[] = {NEMI_PROTECTED_KEY};
const volatile uint8_t kShare[] = {NEMI_PROTECT_SHARE};
const volatile uint8_t kPerm[] = {NEMI_PROTECT_PERM};
static_assert(sizeof kStored == 32 && sizeof kShare == 32 && sizeof kPerm == 32, "protected key layout must be 32 bytes each");
bool compiledKey(Key& out) {
    KeyLayout layout;
    Key stored{};
    for (size_t i = 0; i < 32; ++i) { stored[i] = kStored[i]; layout.share[i] = kShare[i]; layout.perm[i] = kPerm[i]; }
    if (!validKeyLayout(layout)) return false;
    out = unwrapBuildKey(stored, layout);
    wipeBytes(stored.data(), stored.size());
    return true;
}
#endif
} // namespace

KeyLayout randomKeyLayout() {
    KeyLayout l;
    l.share = randomKey();
    for (size_t i = 0; i < 32; ++i) l.perm[i] = uint8_t(i);
    for (int32_t left = 31; left > 0;) left = nemi_fdg_key_shuffle(to(l.perm), left, in(randomKey()));
    return l;
}

bool validKeyLayout(const KeyLayout& layout) { return nemi_fdg_key_is_order(in(layout.perm)); }

Key wrapBuildKey(const Key& k, const KeyLayout& layout) {
    const Key pad = layoutPad(layout.share);
    Key stored{};
    nemi_fdg_key_lock(to(stored), in(k), in(layout.share), in(layout.perm), in(pad));
    return stored;
}

Key unwrapBuildKey(const Key& stored, const KeyLayout& layout) {
    Key pad = layoutPad(layout.share);
    Key k{};
    nemi_fdg_key_unlock(to(k), in(stored), in(layout.share), in(layout.perm), in(pad));
    wipeBytes(pad.data(), pad.size());
    return k;
}

void maskWithLayout(uint8_t* data, size_t size, const KeyLayout& layout) {
    Key block{};
    for (size_t i = 0; i < size; ++i) {
        if (i % 32 == 0) {   // BLAKE2b-256(key = share, "aiverse-protect-mask-v1" | block index)
            std::string msg = NEMI_OBF("aiverse-protect-mask-v1");
            msg.push_back('\0');   // 24-byte domain field, as before
            const uint64_t n = i / 32;
            for (int b = 0; b < 8; ++b) msg.push_back(char(uint8_t(n >> (8 * b))));
            fledge::blake2b(block, fledge::bytesOf(msg), layout.share);
        }
        data[i] ^= block[i % 32];
    }
    wipeBytes(block.data(), block.size());
}

bool protectedBuildKey(Key& out) {
#if defined(NEMI_PROTECTED_KEY) && !defined(NEMI_PROTECT_SERVER_URL)
    return compiledKey(out);
#else
    (void)out;
    return false;
#endif
}

bool isProtectedBuild() {
#if defined(NEMI_PROTECTED_KEY)
    return true;
#else
    return false;
#endif
}

bool acceptProtectedPack(Pack& pack, std::string* why) {
    if (!isProtectedBuild()) return true;
    if (!pack.encrypted()) { if (why) *why = "this protected game refuses unencrypted content"; return false; }
#if defined(NEMI_PROTECT_CONTENT)
    const uint8_t expected[] = {NEMI_PROTECT_CONTENT};
    static_assert(sizeof expected == 32, "NEMI_PROTECT_CONTENT must be 32 bytes");
    if (!fledge::sameBytes(expected, pack.tocDigest())) {
        if (why) *why = "content does not belong to this build";
        return false;
    }
#endif
    pack.setVerifyReads(true);
    return true;
}

bool protectedAntiDebug() {
#if defined(NEMI_PROTECT_ANTIDEBUG) && defined(NEMI_PROTECTED_KEY)
    return NEMI_PROTECT_ANTIDEBUG != 0;
#else
    return false;
#endif
}

bool debuggerAttached() {
#if defined(_WIN32)
    BOOL remote = FALSE;
    return IsDebuggerPresent() || (CheckRemoteDebuggerPresent(GetCurrentProcess(), &remote) && remote);
#elif defined(__APPLE__)
    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid()};
    struct kinfo_proc info {};
    size_t size = sizeof info;
    if (sysctl(mib, 4, &info, &size, nullptr, 0) != 0) return false;
    return (info.kp_proc.p_flag & P_TRACED) != 0;
#elif defined(__linux__) && !defined(__EMSCRIPTEN__)   // Linux and Android
    std::FILE* f = std::fopen("/proc/self/status", "r");
    if (!f) return false;
    char line[256];
    bool traced = false;
    while (std::fgets(line, sizeof line, f)) {
        if (std::strncmp(line, "TracerPid:", 10) == 0) { traced = std::atoi(line + 10) != 0; break; }
    }
    std::fclose(f);
    return traced;
#else
    return false;
#endif
}

// ---- online ("server") key source ----------------------------------------------------------------
namespace {
void fail(std::string* error, const std::string& why) { if (error) *error = why; }
} // namespace

Key wrapServerKey(const Key& buildSecret, const BuildId& build, const GrantNonce& nonce, const Key& k) {
    std::string msg = domainMessage(NEMI_OBF("aiverse-protect-grant-v1"), build.data(), build.size());
    msg.append(reinterpret_cast<const char*>(nonce.data()), nonce.size());
    uint8_t pad[32];
    fledge::blake2b(pad, fledge::bytesOf(msg), buildSecret);
    Key out{};
    nemi_fdg_key_mix(to(out), in(k), in(pad));
    fledge::wipe(pad, sizeof pad);
    return out;
}

KeyCheck keyCheck(const Key& k) {
    std::string msg = domainMessage(NEMI_OBF("aiverse-protect-kcv-v1"), k.data(), k.size());
    uint8_t h[32];
    fledge::blake2b(h, fledge::bytesOf(msg));
    wipeString(msg);
    KeyCheck out{};
    std::memcpy(out.data(), h, out.size());
    return out;
}

bool fromHex(const std::string& hex, uint8_t* out, size_t size) {
    const ThreadMemory memory;
    return nemi_fdg_key_from_hex(given(hex), items(std::span(out, size)));
}

std::string grantJson(const BuildId& build, const ServerGrant& grant) {
    const ThreadMemory memory;
    return text(nemi_fdg_key_grant_text(in(build), in(grant.nonce), in(grant.wrapped)));
}

bool parseGrant(const std::string& body, const BuildId& build, ServerGrant& out, std::string* error) {
    ServerGrant g;
    const ThreadMemory memory;
    const auto why = text(nemi_fdg_key_read_grant(given(body), in(build), to(g.nonce), to(g.wrapped)));
    if (!why.empty()) return fail(error, why), false;
    out = g;
    return true;
}

bool validKeyServerUrl(const std::string& url) {
    const ThreadMemory memory;
    return nemi_fdg_key_is_server(given(url));
}

const ServerConfig* protectedServerConfig() {
#if defined(NEMI_PROTECT_SERVER_URL) && defined(NEMI_PROTECTED_KEY) && defined(NEMI_PROTECT_BUILD_ID) && defined(NEMI_PROTECT_KCV)
    static const ServerConfig config = [] {
        ServerConfig c;
        static const volatile uint8_t url[] = {NEMI_PROTECT_SERVER_URL};   // masked with the layout
        const uint8_t secret[] = {NEMI_PROTECTED_KEY};
        const uint8_t build[] = {NEMI_PROTECT_BUILD_ID};
        const uint8_t check[] = {NEMI_PROTECT_KCV};
        static_assert(sizeof secret == 32 && sizeof build == 16 && sizeof check == 8, "protected server settings");
        c.secretInLayout = true;
        std::memcpy(c.secret.data(), secret, 32);   // stays in the per-build layout until unlockGrant
        const uint8_t share[] = {NEMI_PROTECT_SHARE};
        const uint8_t perm[] = {NEMI_PROTECT_PERM};
        std::memcpy(c.layout.share.data(), share, 32);
        std::memcpy(c.layout.perm.data(), perm, 32);
        std::string u(sizeof url, '\0');
        for (size_t i = 0; i < sizeof url; ++i) u[i] = char(url[i]);
        maskWithLayout(reinterpret_cast<uint8_t*>(u.data()), u.size(), c.layout);
        c.url = std::move(u);
        std::memcpy(c.build.data(), build, 16);
        std::memcpy(c.check.data(), check, 8);
#ifdef NEMI_PROTECT_CACHE
        c.cache = NEMI_PROTECT_CACHE != 0;
#endif
        return c;
    }();
    return &config;
#else
    return nullptr;
#endif
}

namespace {
Key g_activatedKey{};    // the key XOR g_activatedMask
Key g_activatedMask{};
std::atomic<bool> g_activated{false};
std::mutex g_activatedMutex;
} // namespace

void setActivatedContentKey(const Key& key) {
    std::lock_guard<std::mutex> lock(g_activatedMutex);
    if (g_activated.load(std::memory_order_acquire)) return;   // set once
    g_activatedMask = randomKey();
    nemi_fdg_key_mix(to(g_activatedKey), in(key), in(g_activatedMask));
    g_activated.store(true, std::memory_order_release);
}

bool activatedContentKey(Key& out) {
    if (!g_activated.load(std::memory_order_acquire)) return false;
    nemi_fdg_key_mix(to(out), in(g_activatedKey), in(g_activatedMask));
    return true;
}

bool unlockGrant(const ServerConfig& config, const ServerGrant& grant, Key& out, std::string* error) {
    if (config.secretInLayout && !validKeyLayout(config.layout)) return fail(error, "corrupt key layout"), false;
    Key secret = config.secretInLayout ? unwrapBuildKey(config.secret, config.layout) : config.secret;
    Key k = wrapServerKey(secret, config.build, grant.nonce, grant.wrapped);
    wipeBytes(secret.data(), secret.size());
    if (keyCheck(k) != config.check) { wipeBytes(k.data(), k.size()); return fail(error, "key server grant does not match this build"), false; }
    out = k;
    wipeBytes(k.data(), k.size());
    return true;
}

#if defined(__EMSCRIPTEN__)
namespace {
// Web: platform/web/protect-activate.js (--pre-js) activates before main() and leaves the key server's
// reply in Module.aiverseGrant, or the reason in Module.aiverseGrantError. Both are read once and cleared.
EM_JS_DEPS(nemi_protect_grant, "$stringToNewUTF8,$UTF8ToString");
EM_JS(char*, nemi_take_grant, (int wantError), {
    var key = wantError ? "aiverseGrantError" : "aiverseGrant";
    var v = (typeof Module !== "undefined" && typeof Module[key] === "string") ? Module[key] : "";
    if (Module) Module[key] = undefined;
    return stringToNewUTF8(v);
});
EM_JS(void, nemi_forget_grant, (const char* build), {
    try { localStorage.removeItem("aiverse-grant-" + UTF8ToString(build)); } catch (e) {}
});
std::string takeGrant(bool error) {
    char* s = nemi_take_grant(error ? 1 : 0);
    std::string out = s ? s : "";
    std::free(s);
    return out;
}
} // namespace
#endif

void forgetWebGrant(const ServerConfig& config) {
#if defined(__EMSCRIPTEN__)
    nemi_forget_grant(toHex(config.build.data(), config.build.size()).c_str());
#else
    (void)config;
#endif
}

bool fetchServerGrant(const ServerConfig& config, const std::string& gameId, uint32_t timeoutMs,
                      ServerGrant& out, std::string* error) {
#if defined(__EMSCRIPTEN__)
    (void)gameId; (void)timeoutMs;
    const std::string body = takeGrant(false);
    if (body.empty()) {
        const std::string why = takeGrant(true);
        return fail(error, why.empty() ? "this web build was not activated (missing protect-activate.js)" : why), false;
    }
    return parseGrant(body, config.build, out, error);
#else
    struct Wait { std::mutex m; std::condition_variable cv; bool done = false; HttpReply reply; };
    auto wait = std::make_shared<Wait>();
    HttpCall call;
    call.method = "POST";
    call.url = config.url;
    call.headers = {{"Content-Type", "application/json"}, {"Accept", "application/json"}};
    {
        const ThreadMemory memory;
        call.body = text(nemi_fdg_key_request_text(in(config.build), given(gameId)));
    }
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
    std::string why;
    {
        const ThreadMemory memory;
        why = text(nemi_fdg_key_refusal(r.status, r.timeout, given(r.error)));
    }
    if (!why.empty()) return fail(error, why), false;
    return parseGrant(r.body, config.build, out, error);
#endif
}

} // namespace nemi::pack
