// The OpenSSL of the system, found while the program runs. Used on Linux and other POSIX systems that are not Apple or Android. The
// calls are Fledge code (engine/system/fledge/tls_openssl.fdg); here are the bytes on their way through a connection.
#if !defined(__EMSCRIPTEN__) && !defined(__APPLE__) && !defined(__ANDROID__) && !defined(_WIN32) && \
    !defined(NEMI_GRPC_JNI_TLS)
#include "Tls.h"
#include "engine/system/fledge/Glue.h"
#include <array>

namespace nemi::grpc::detail {
namespace {
using namespace native;

class OpenSslEngine final : public TlsEngine {
  public:
    ~OpenSslEngine() override {
        const Memory memory;
        nemi_system_fdg_ssl_close(row());
    }
    bool initClient(const TlsConfig &cfg, const std::string &host, const std::vector<std::string> &alpn) {
        const Memory memory;
        return nemi_system_fdg_ssl_client(row(), given(host), cfg.verifyPeer, given(cfg.caPem), Names(alpn), into(error_));
    }
    bool initServer(const std::string &certPem, const std::string &keyPem, const std::vector<std::string> &alpn) {
        const Memory memory;
        return nemi_system_fdg_ssl_server(row(), given(certPem), given(keyPem), Names(alpn), {kept_.data(), int64_t(kept_.size())}, into(error_));
    }

    void putCipher(const uint8_t *d, size_t n) override {
        const Memory memory;
        nemi_system_fdg_ssl_put(row(), const_cast<uint8_t *>(d), int32_t(n));
    }
    void takeCipher(std::string &out) override {
        const Memory memory;
        char room[kRoom];
        int n;
        do {
            n = nemi_system_fdg_ssl_take(row(), room, kRoom);
            out.append(room, size_t(n));
        } while (n == kRoom); // less is the rest
    }
    void writePlain(const uint8_t *d, size_t n) override { pendingPlain_.append(reinterpret_cast<const char *>(d), n); }
    void readPlain(std::string &out) override {
        out += plainIn_;
        plainIn_.clear();
    }

    State step() override {
        const Memory memory;
        if (state() == State::Handshaking) nemi_system_fdg_ssl_shake(row(), into(error_), into(alpn_));
        if (state() != State::Open) return state();
        size_t sent = 0;
        while (sent < pendingPlain_.size()) {
            const int n = nemi_system_fdg_ssl_write(row(), pendingPlain_.data() + sent, int64_t(pendingPlain_.size() - sent), into(error_));
            if (!n) break;
            sent += size_t(n);
        }
        pendingPlain_.erase(0, sent);
        char room[kRoom];
        while (const int n = nemi_system_fdg_ssl_read(row(), room, kRoom, into(error_))) plainIn_.append(room, size_t(n));
        return state();
    }
    std::string alpn() const override { return alpn_; }
    std::string error() const override { return error_; }

  private:
    static constexpr int kRoom = 16384;
    fl_arr_long row() { return {row_.data(), int64_t(row_.size())}; }
    State state() const { return State(row_[4]); }

    std::array<int64_t, 5> row_{}; // tls_openssl.fdg
    std::array<uint8_t, 256> kept_{};
    std::string pendingPlain_, plainIn_, alpn_, error_;
};

std::unique_ptr<TlsEngine> made(std::unique_ptr<OpenSslEngine> e, bool ok, std::string *error) {
    if (ok) return e;
    if (error) *error = e->error();
    return nullptr;
}

} // namespace

const char *tlsBackendName() { return "openssl"; }
bool tlsAvailable() {
    const Memory memory;
    return nemi_system_fdg_ssl_available();
}

std::unique_ptr<TlsEngine> createTlsClient(const TlsConfig &cfg, const std::string &host,
                                           const std::vector<std::string> &alpn, std::string *error) {
    auto e = std::make_unique<OpenSslEngine>();
    const bool ok = e->initClient(cfg, host, alpn);
    return made(std::move(e), ok, error);
}

std::unique_ptr<TlsEngine> createTlsServer(const std::string &certPem, const std::string &keyPem,
                                           const std::vector<std::string> &alpn, std::string *error) {
    auto e = std::make_unique<OpenSslEngine>();
    const bool ok = e->initServer(certPem, keyPem, alpn);
    return made(std::move(e), ok, error);
}

} // namespace nemi::grpc::detail
#endif
