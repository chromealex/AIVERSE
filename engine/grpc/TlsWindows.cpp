// The TLS of Windows (SChannel). The calls are Fledge code (engine/system/fledge/tls_schannel.fdg); here are the bytes on their way through a
// connection. Checked under Wine, not on real Windows.
#if defined(_WIN32) && !defined(__EMSCRIPTEN__)
#include "Tls.h"
#include "engine/system/fledge/Glue.h"
#include <algorithm>
#include <array>

namespace nemi::grpc::detail {
namespace {
using namespace native;

class SchannelEngine final : public TlsEngine {
  public:
    ~SchannelEngine() override {
        const Memory memory;
        nemi_system_fdg_schannel_close(row());
    }
    bool init(const TlsConfig &cfg, const std::string &host, const std::vector<std::string> &alpn) {
        const Memory memory;
        host_ = host;
        offered_ = alpn;
        return nemi_system_fdg_schannel_client(row(), cfg.verifyPeer, given(cfg.caPem), into(error_));
    }

    void putCipher(const uint8_t *d, size_t n) override { in_.append(reinterpret_cast<const char *>(d), n); }
    void takeCipher(std::string &out) override { move(out_, out); }
    void writePlain(const uint8_t *d, size_t n) override { pending_.append(reinterpret_cast<const char *>(d), n); }
    void readPlain(std::string &out) override { move(plain_, out); }

    State step() override {
        const Memory memory;
        if (state() == State::Handshaking)
            in_.erase(0, size_t(nemi_system_fdg_schannel_shake(row(), given(host_), Names(offered_), in_.data(), size(in_), onto(out_), into(error_), into(alpn_))));
        if (state() == State::Open && !pending_.empty())
            pending_.erase(0, size_t(nemi_system_fdg_schannel_write(row(), pending_.data(), size(pending_), onto(out_), into(error_))));
        if (state() == State::Open && !in_.empty())
            in_.erase(0, size_t(nemi_system_fdg_schannel_read(row(), given(host_), in_.data(), size(in_), onto(plain_), onto(out_), into(error_), into(alpn_))));
        return state();
    }
    std::string alpn() const override { return alpn_; }
    std::string error() const override { return error_; }

  private:
    static void move(std::string &from, std::string &to) {
        to += from;
        from.clear();
    }
    static int32_t size(const std::string &s) { return int32_t(std::min(s.size(), size_t(1) << 30)); }
    static fl_fn_ptr_int__void onto(std::string &out) {
        return {[](void *to, void *data, int32_t n) { static_cast<std::string *>(to)->append(static_cast<const char *>(data), size_t(n)); }, &out};
    }
    fl_arr_long row() { return {row_.data(), int64_t(row_.size())}; }
    State state() const { return State(row_[10]); }

    std::array<int64_t, 12> row_{}; // tls_schannel.fdg
    std::string host_, alpn_, error_, in_, out_, plain_, pending_;
    std::vector<std::string> offered_;
};

} // namespace

const char *tlsBackendName() { return "schannel"; }
bool tlsAvailable() { return true; }

std::unique_ptr<TlsEngine> createTlsClient(const TlsConfig &cfg, const std::string &host,
                                           const std::vector<std::string> &alpn, std::string *error) {
    auto e = std::make_unique<SchannelEngine>();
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
