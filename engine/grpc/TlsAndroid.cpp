// The TLS of Android, javax.net.ssl.SSLEngine through JNI. The calls are Fledge code (engine/system/fledge/tls_java.fdg); here are the bytes on
// their way through a connection. NEMI_GRPC_JNI_TLS builds the same for the Java of a desktop, where it can be tried; it has not run on a phone.
#if defined(__ANDROID__) || defined(NEMI_GRPC_JNI_TLS)
#include "Tls.h"
#include "engine/system/fledge/Glue.h"
#include <algorithm>
#include <array>

namespace nemi::grpc {
namespace {
int64_t g_vm = 0;
}
void setAndroidJavaVM(void *vm) { g_vm = int64_t(reinterpret_cast<intptr_t>(vm)); }
} // namespace nemi::grpc

namespace nemi::grpc::detail {
namespace {
using namespace native;

int64_t javaVm() {
    if (!g_vm) {
        const Memory memory;
        g_vm = nemi_system_fdg_java_machine();
    }
    return g_vm;
}

class JavaEngine final : public TlsEngine {
  public:
    ~JavaEngine() override {
        const Memory memory;
        nemi_system_fdg_java_tls_close(row(), javaVm());
    }
    bool init(const TlsConfig &cfg, const std::string &host, const std::vector<std::string> &alpn) {
        const int64_t vm = javaVm();
        const Memory memory;
        return nemi_system_fdg_java_tls_client(row(), vm, given(host), given(cfg.caPem), cfg.verifyPeer, Names(alpn), into(error_));
    }

    void putCipher(const uint8_t *d, size_t n) override { in_.append(reinterpret_cast<const char *>(d), n); }
    void takeCipher(std::string &out) override { move(out_, out); }
    void writePlain(const uint8_t *d, size_t n) override { pending_.append(reinterpret_cast<const char *>(d), n); }
    void readPlain(std::string &out) override { move(plain_, out); }

    State step() override {
        if (state() == State::Failed || state() == State::Closed) return state();
        const int64_t vm = javaVm();
        const Memory memory;
        nemi_system_fdg_java_tls_step(row(), vm, in_.data(), size(in_), pending_.data(), size(pending_), onto(out_), onto(plain_), into(error_), into(alpn_));
        in_.erase(0, size_t(row_[7]));
        pending_.erase(0, size_t(row_[8]));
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
    State state() const { return State(row_[5]); }

    std::array<int64_t, 22> row_{}; // tls_java.fdg
    std::string alpn_, error_, in_, out_, plain_, pending_;
};

} // namespace

const char *tlsBackendName() { return "android-sslengine"; }
bool tlsAvailable() { return javaVm() != 0; }

std::unique_ptr<TlsEngine> createTlsClient(const TlsConfig &cfg, const std::string &host,
                                           const std::vector<std::string> &alpn, std::string *error) {
    auto e = std::make_unique<JavaEngine>();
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
