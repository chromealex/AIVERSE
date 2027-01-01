// The TLS of macOS and iOS (engine/grpc/TlsApple.cpp) over a Secure Transport that played_securetransport.cpp plays with OpenSSL, against a server of OpenSSL in
// the same process: the handshake, the choice of a protocol, bytes of all sizes in pieces of all sizes both ways, certificates and names that must be
// refused, and an error of every function.
#include "engine/grpc/Tls.h"
#include "engine/system/fledge/Glue.h"
#include "tests/grpc/TestCertificate.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" bool played_tls_here();
extern "C" void played_tls_fail(int which, int at, int code);
extern "C" int played_tls_living();

using namespace nemi;
using namespace nemi::grpc::detail;
using namespace nemi::native;

namespace {

int g_bad = 0;
bool g_say = false;
uint64_t g_sum = 0xcbf29ce484222325ull;
uint32_t g_random;

void check(bool ok, const char* what, int round) {
    if (!ok) std::printf("round %d: %s\n", round, what), ++g_bad;
}
void add(const std::string& s) {
    for (const char c : s) g_sum = (g_sum ^ uint8_t(c)) * 0x100000001b3ull;
}
uint32_t chance(uint32_t n) {
    g_random = g_random * 1664525u + 1013904223u;
    return (g_random >> 8) % n;
}

struct Server {
    int64_t row[5] = {};
    uint8_t kept[256] = {};
    std::string alpn, error, got;
    fl_arr_long cells() { return {row, 5}; }
    explicit Server(const std::vector<std::string>& protocols) {
        const Memory memory;
        if (!nemi_system_fdg_ssl_server(cells(), given(std::string(grpc::test::kCert)), given(std::string(grpc::test::kKey)), Names(protocols), {kept, 256}, into(error)))
            std::printf("server: %s\n", error.c_str());
    }
    ~Server() {
        const Memory memory;
        nemi_system_fdg_ssl_close(cells());
    }
    void put(std::string& s) {
        const Memory memory;
        nemi_system_fdg_ssl_put(cells(), s.data(), int(s.size()));
        s.clear();
    }
    void step() {
        const Memory memory;
        if (row[4] == 0) nemi_system_fdg_ssl_shake(cells(), into(error), into(alpn));
        char room[4096];
        if (row[4] == 1) while (const int n = nemi_system_fdg_ssl_read(cells(), room, sizeof room, into(error))) got.append(room, size_t(n));
    }
    void write(const std::string& s) {
        const Memory memory;
        size_t at = 0;
        while (at < s.size()) {
            const int n = nemi_system_fdg_ssl_write(cells(), const_cast<char*>(s.data()) + at, int64_t(s.size() - at), into(error));
            if (!n) break;
            at += size_t(n);
        }
    }
    void take(std::string& out) {
        const Memory memory;
        char room[4096];
        while (const int n = nemi_system_fdg_ssl_take(cells(), room, sizeof room)) out.append(room, size_t(n));
    }
};

std::string text(size_t n) {
    std::string s(n, 0);
    for (char& c : s) c = char(chance(256));
    return s;
}

void run(int round) {
    g_random = uint32_t(round) * 7919u + 17u;
    const int kind = int(chance(8));   // 0: no own certificate, 1: another name, 2: not a certificate, 3: no check, others: right
    const std::vector<std::string> ways[] = {{}, {"h2"}, {"http/1.1"}, {"h2", "http/1.1"}};
    const auto &mine = ways[chance(4)], &theirs = ways[chance(4)];
    Server server(theirs);
    // an error of Apple: when the connection is made, in the handshake, while writing, while reading, in the question for the certificate
    const int broken = chance(3) == 0 ? 1 + int(chance(5)) : 0, at = broken == 1 || broken == 5 ? 1 : 1 + int(chance(broken == 2 ? 2 : 6));
    const int codes[] = {-9807, -9808, -9843, -9806, -9805, -9816, -50};
    played_tls_fail(broken, at, codes[chance(7)]);
    grpc::TlsConfig cfg;
    if (kind != 0) cfg.caPem = kind == 2 ? (chance(2) ? "nothing here" : "-----BEGIN CERTIFICATE-----\nAAAA\n-----END CERTIFICATE-----\n") : std::string(grpc::test::kCert);
    cfg.verifyPeer = kind != 3;
    std::string error;
    auto client = createTlsClient(cfg, kind == 1 ? "example.com" : "localhost", mine, &error);
    if (g_say) std::printf("%d kind %d client %d '%s'\n", round, kind, client != nullptr, error.c_str());
    check((client != nullptr) == (kind != 2 && broken != 1), "made", round);
    add(error);
    if (!client) return;
    std::string toServer, toClient, sentUp, sentDown, gotDown;
    // small pieces and many at once
    const uint32_t piece = chance(3) == 0 ? 1 + chance(40) : 1 + chance(60000);
    TlsEngine::State state = TlsEngine::State::Handshaking;
    for (int turn = 0; turn < 400000 && state != TlsEngine::State::Failed && state != TlsEngine::State::Closed; ++turn) {
        state = client->step();
        client->takeCipher(toServer);
        client->readPlain(gotDown);
        server.put(toServer);
        server.step();
        const bool open = state == TlsEngine::State::Open && server.row[4] == 1;
        if (open && sentUp.size() < 200000 && turn % 3 == 0) {
            const std::string s = text(chance(4) == 0 ? chance(70000) : chance(300));
            client->writePlain(reinterpret_cast<const uint8_t*>(s.data()), s.size());
            sentUp += s;
            for (uint32_t i = chance(4) == 0 ? 100 : 1; i > 0; --i) {   // many small records at once
                const std::string t = text(chance(4) == 0 && i == 1 ? chance(70000) : chance(300));
                server.write(t);
                sentDown += t;
            }
        }
        server.take(toClient);
        const size_t n = std::min(toClient.size(), size_t(piece));
        client->putCipher(reinterpret_cast<const uint8_t*>(toClient.data()), n);
        toClient.erase(0, n);
        if (sentUp.size() >= 200000 && toClient.empty() && server.got.size() == sentUp.size() && gotDown.size() == sentDown.size()) break;
    }
    if (g_say) std::printf("  state %d server %ld alpn '%s' '%s' up %zu %d down %zu of %zu %d '%s'\n", int(state), long(server.row[4]), client->alpn().c_str(), server.alpn.c_str(), sentUp.size(),
                           server.got == sentUp, gotDown.size(), sentDown.size(), gotDown == sentDown, client->error().c_str());
    add(client->error() + client->alpn() + std::to_string(int(state)));
    if (broken) {
        check(state == TlsEngine::State::Failed || state == TlsEngine::State::Closed || kind == 3 || (broken == 5 && kind == 0), "broken", round);
        return;
    }
    if (kind < 2) {
        check(state == TlsEngine::State::Failed && client->error().find("certificate") != std::string::npos, "refused", round);
        return;
    }
    if (state == TlsEngine::State::Open) {
        check(server.got == sentUp && !sentUp.empty() && gotDown == sentDown, "bytes", round);
        check(client->alpn() == server.alpn, "protocol", round);
    } else {
        check(!mine.empty() && !theirs.empty() && mine.size() + theirs.size() == 2 && mine != theirs, "open", round);
    }
}

} // namespace

int main(int argc, char** argv) {
    g_say = argc > 1;
    if (!nemi_system_fdg_ssl_available() || !played_tls_here()) {
        std::printf("no OpenSSL 3 here: skipped\n");
        return 0;
    }
    for (int round = 0; round < (argc > 1 ? std::atoi(argv[1]) : 60); ++round) run(round);
    check(played_tls_living() == 0, "everything given back", -1);
    const uint64_t wanted = 0xc77a8effcd933294ull;
    if (argc > 1 || g_sum != wanted) std::printf("0x%016llx\n", static_cast<unsigned long long>(g_sum));
    if (argc < 2) check(g_sum == wanted, "other answers than the C++ gave", -1);
    return g_bad != 0;
}
