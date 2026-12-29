// Android: web requests and downloads into a file, which go on where they stopped, through Java's HttpURLConnection (the TLS of the system). The calls
// are Fledge (engine/system/fledge/http_java.fdg); here are the threads, which attach themselves to the JavaVM that the platform layer hands over.
#include "engine/pack/http/HttpRequest.h"
#include "engine/pack/http/ThreadDownload.h"

#include "engine/system/fledge/Glue.h"

#include <cstdio>

namespace nemi::pack {
namespace {
int64_t g_vm = 0;

// http_java.fdg
constexpr int kStream = 9, kReading = 10, kRefused = 11, kLate = 256;
std::string failure(int at) {
    constexpr const char* steps[] = {"", "cannot attach to the JavaVM", "URL", "openConnection", "redirect policy", "setRequestMethod", "connect", "send", "HTTP request", "getInputStream", "read"};
    at &= kLate - 1;
    return at == 1 ? steps[at] : std::string(steps[at]) + " failed";
}

template <class T> T& of(void* self) { return *static_cast<T*>(self); }

struct Reply {
    HttpReply reply;
    size_t limit;
    void header(const fl_str& name, const fl_str& value) { reply.headers.emplace_back(native::text(name), native::text(value)); }
    bool began(int status) { return reply.status = status, true; }
    bool took(const char* bytes, size_t n) {
        if (limit && n > limit - reply.body.size()) return false;
        reply.body.append(bytes, n);
        return true;
    }
};

struct File {
    ThreadDownload& download;
    const std::string& path;
    uint64_t have;
    std::FILE* out = nullptr;
    bool over = false;   // it is known how the download ended
    void header(const fl_str&, const fl_str&) {}
    bool fail(const std::string& why) { return download.fail(why), over = true, false; }
    bool began(int status) {
        if (status == 416) return download.succeed(), over = true, false;   // there was nothing left
        if (status != 200 && status != 206) return fail("HTTP " + std::to_string(status));
        if (status == 200) have = 0;   // everything again
        out = std::fopen(path.c_str(), have ? "ab" : "wb");
        if (!out) return fail("cannot write " + path);
        download.bytes_ = have;
        return true;
    }
    bool took(const char* bytes, size_t n) {
        if (std::fwrite(bytes, 1, n, out) != n) return fail("cannot write " + path);
        download.bytes_ += n;
        return true;
    }
};

template <class T> int send(T& to, const HttpCall& call, int connect, int read, bool alone) {
    std::vector<fl_str> headers;
    for (const auto& [name, value] : call.headers) headers.push_back(native::given(name)), headers.push_back(native::given(value));
    const native::Memory memory;
    return nemi_system_fdg_java_http(g_vm, native::given(call.url), native::given(call.method), {headers.data(), int64_t(headers.size())}, const_cast<char*>(call.body.data()),
                                     int32_t(call.body.size()), connect, read, !call.forbidRedirects, alone, {[](void* t, int32_t status) { return of<T>(t).began(status); }, &to},
                                     {[](void* t, fl_str name, fl_str value) { of<T>(t).header(name, value); }, &to},
                                     {[](void* t, void* bytes, int32_t n) { return of<T>(t).took(static_cast<const char*>(bytes), size_t(n)); }, &to});
}
} // namespace

void setAndroidJavaVm(void* vm) { g_vm = int64_t(reinterpret_cast<intptr_t>(vm)); }

std::unique_ptr<Download> fetchHttp(const std::string& url, const std::string& destPath, std::string& error) {
    if (!g_vm) { error = "HTTP downloads: JavaVM not set"; return nullptr; }
    auto dl = std::make_unique<ThreadDownload>();
    dl->run([url, destPath](ThreadDownload& d) {
        File file{d, destPath, 0};
        if (std::FILE* f = std::fopen(destPath.c_str(), "rb")) { std::fseek(f, 0, SEEK_END); file.have = uint64_t(std::ftell(f)); std::fclose(f); }
        HttpCall call;
        call.url = url;
        if (file.have) call.headers = {{"Range", "bytes=" + std::to_string(file.have) + "-"}};
        const int at = send(file, call, 20000, 60000, false);
        if (file.out && std::fclose(file.out) != 0 && !file.over && !at) file.fail("cannot write " + destPath);
        if (file.over) return;
        if (at) d.fail(failure(at));
        else d.succeed();
    });
    return dl;
}

bool httpRequest(const HttpCall& call, std::function<void(HttpReply)> done) {
    if (!g_vm) return false;
    std::thread([call, done = std::move(done)]() {
        Reply r{{}, call.maxReplyBytes};
        const int at = send(r, call, int(call.timeoutMs), int(call.timeoutMs), true), step = at & (kLate - 1);
        if (step == kReading || step == kRefused) r.reply.status = 0, r.reply.body.clear(), r.reply.error = "response limit exceeded";
        else if (step && step != kStream) r.reply = {}, r.reply.timeout = at & kLate, r.reply.error = failure(at);   // no stream: an answer without a body
        done(std::move(r.reply));
    }).detach();
    return true;
}

} // namespace nemi::pack
