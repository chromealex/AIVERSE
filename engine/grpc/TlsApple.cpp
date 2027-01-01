// TLS of macOS and iOS: Secure Transport. Apple prefers Network.framework, which owns its own socket; Secure Transport still ships in the SDKs of
// macOS 15 and iOS 18 and is the only one that reads and writes memory. At most TLS 1.2. The calls are Fledge code (engine/system/fledge/tls_apple.fdg);
// here are the bytes on their way through a connection. NEMI_GRPC_APPLE_TLS builds the same for a played Secure Transport on another computer.
#if (defined(__APPLE__) && !defined(__EMSCRIPTEN__)) || defined(NEMI_GRPC_APPLE_TLS)
#include "Tls.h"
#include "engine/system/fledge/Glue.h"
#include <algorithm>
#include <array>

namespace nemi::grpc::detail {
namespace {
using namespace native;

class SecureTransportEngine final : public TlsEngine {
  public:
    ~SecureTransportEngine() override {
        const Memory memory;
        nemi_system_fdg_apple_tls_close(row());
    }
    bool init(const TlsConfig &cfg, const std::string &host, const std::vector<std::string> &alpn) {
        const Memory memory;
        return nemi_system_fdg_apple_tls_client(row(), given(host), given(cfg.caPem), cfg.verifyPeer, Names(alpn), into(error_));
    }

    void putCipher(const uint8_t *d, size_t n) override { in_.append(reinterpret_cast<const char *>(d), n); }
    void takeCipher(std::string &out) override {
        if (row_[4]) out.append(reinterpret_cast<const char *>(row_[2]), size_t(row_[4]));
        row_[4] = 0;
    }
    void writePlain(const uint8_t *d, size_t n) override { pending_.append(reinterpret_cast<const char *>(d), n); }
    void readPlain(std::string &out) override {
        out += plain_;
        plain_.clear();
    }

    State step() override {
        if (state() == State::Failed || state() == State::Closed) return state();
        if (begun_ && in_.empty() && pending_.empty()) return state(); // every step goes on until Apple waits for bytes
        begun_ = true;
        struct Room {
            explicit Room(std::string &to) : plain(to) {}
            std::string &plain;
            char bytes[16384];
        } room(plain_);
        const auto take = [](void *of, int32_t n) {
            auto &r = *static_cast<Room *>(of);
            r.plain.append(r.bytes, size_t(n));
        };
        const Memory memory;
        nemi_system_fdg_apple_tls_step(row(), in_.data(), size(in_), pending_.data(), size(pending_), room.bytes, {take, &room}, into(error_), into(alpn_));
        in_.erase(0, size_t(row_[9]));
        pending_.erase(0, size_t(row_[10]));
        return state();
    }
    std::string alpn() const override { return alpn_; }
    std::string error() const override { return error_; }

  private:
    static int32_t size(const std::string &s) { return int32_t(std::min(s.size(), size_t(1) << 30)); }
    fl_arr_long row() { return {row_.data(), int64_t(row_.size())}; }
    State state() const { return State(row_[7]); }

    std::array<int64_t, 16> row_{}; // tls_apple.fdg
    std::string alpn_, error_, in_, plain_, pending_;
    bool begun_ = false;
};

} // namespace

const char *tlsBackendName() { return "securetransport"; }
bool tlsAvailable() { return true; }

std::unique_ptr<TlsEngine> createTlsClient(const TlsConfig &cfg, const std::string &host,
                                           const std::vector<std::string> &alpn, std::string *error) {
    auto e = std::make_unique<SecureTransportEngine>();
    if (e->init(cfg, host, alpn)) return e;
    if (error) *error = e->error();
    return nullptr;
}

std::unique_ptr<TlsEngine> createTlsServer(const std::string &, const std::string &, const std::vector<std::string> &,
                                           std::string *error) {
    if (error) *error = "test TLS server is only implemented with OpenSSL";
    return nullptr;
}

} // namespace nemi::grpc::detail
#endif
