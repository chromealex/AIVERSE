// Web requests and downloads into a file, which go on where they stopped, with what the system has: Java's HttpURLConnection on Android, WinHTTP on Windows,
// libcurl on Linux, which is looked for while the program runs. The calls are Fledge (engine/system/fledge/http_*.fdg); here are the threads and the file.
#include "engine/pack/http/HttpRequest.h"
#include "engine/pack/http/ThreadDownload.h"

#include "engine/system/fledge/Glue.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>

namespace nemi::pack {
namespace {
constexpr int kRefused = 11, kLate = 256;   // http_java.fdg

#ifdef __ANDROID__
#define NEMI_HTTP_JAVA 1
#elif !defined(_WIN32) && !defined(NEMI_HTTP_JAVA)
#define NEMI_HTTP_CURL 1
#endif

#ifdef NEMI_HTTP_CURL
int64_t handle() {
    static const int64_t curl = [] {
        const native::Memory memory;
        return nemi_system_fdg_curl_open();
    }();
    return curl;
}
constexpr const char* kMissing = "HTTP downloads need libcurl (libcurl4), which was not found";

// What curl calls while a request runs
template <class T> struct Heard {
    T& to;
    std::string head;
    bool began = false, wanted = false;
    bool begin() {
        if (!began) began = true, wanted = to.began(std::atoi(head.c_str() + std::min(head.find(' '), head.size())));
        return wanted;
    }
    static size_t line(char* text, size_t size, size_t n, void* self) {
        auto& h = *static_cast<Heard*>(self);
        if (std::string_view(text, size * n).starts_with("HTTP/")) h.head.clear();   // another answer after a redirect
        h.head.append(text, size * n);
        return size * n;
    }
    static size_t part(char* bytes, size_t size, size_t n, void* self) {
        auto& h = *static_cast<Heard*>(self);
        return h.begin() && h.to.took(bytes, size * n) ? size * n : 0;
    }
};
#elif defined(NEMI_HTTP_JAVA)
int64_t g_vm = 0;
int64_t handle() { return g_vm; }
constexpr const char* kMissing = "HTTP downloads: JavaVM not set";
#else
int64_t handle() { return 1; }
constexpr const char* kMissing = "";
#endif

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

template <class T> int send(T& to, const HttpCall& call, int connect, int read, bool alone, std::string& why) {
    std::vector<fl_str> headers;
    for (const auto& [name, value] : call.headers) headers.push_back(native::given(name)), headers.push_back(native::given(value));
    const auto request = [&](auto function, auto... more) {
        const native::Memory memory;
        return function(native::given(call.url), native::given(call.method), fl_arr_str{headers.data(), int64_t(headers.size())}, const_cast<char*>(call.body.data()),
                        int32_t(call.body.size()), connect, read, !call.forbidRedirects, alone, more..., native::into(why));
    };
    const fl_fn_str_str__void header{[](void* t, fl_str name, fl_str value) { of<T>(t).header(name, value); }, &to};
#ifdef NEMI_HTTP_CURL
    using Curl = Heard<T>;
    Curl heard{to, {}};
    const int at = request([](auto... all) { return nemi_system_fdg_curl_http(handle(), all...); }, reinterpret_cast<void*>(&Curl::line), reinterpret_cast<void*>(&Curl::part),
                           static_cast<void*>(&heard));
    if (!at && heard.begin()) {
        const native::Memory memory;
        nemi_system_fdg_http_headers(native::given(heard.head), header);
    }
    return at;
#else
    const auto began = [](void* t, int32_t status) { return of<T>(t).began(status); };
    const auto took = [](void* t, void* bytes, int32_t n) { return of<T>(t).took(static_cast<const char*>(bytes), size_t(n)); };
    return request([](auto... all) {
#ifdef NEMI_HTTP_JAVA
        return nemi_system_fdg_java_http(g_vm, all...);
#else
        return nemi_system_fdg_windows_http(all...);
#endif
    }, fl_fn_int__bool{began, &to}, header, fl_fn_ptr_int__bool{took, &to});
#endif
}
} // namespace

#ifdef NEMI_HTTP_JAVA
void setAndroidJavaVm(void* vm) { g_vm = int64_t(reinterpret_cast<intptr_t>(vm)); }
#else
void setAndroidJavaVm(void*) {}
#endif

std::unique_ptr<Download> fetchHttp(const std::string& url, const std::string& destPath, std::string& error) {
    if (!handle()) { error = kMissing; return nullptr; }
    auto dl = std::make_unique<ThreadDownload>();
    dl->run([url, destPath](ThreadDownload& d) {
        std::error_code ec;
        const auto size = std::filesystem::file_size(destPath, ec);
        File file{d, destPath, ec ? 0 : uint64_t(size)};
        HttpCall call;
        call.url = url;
        if (file.have) call.headers = {{"Range", "bytes=" + std::to_string(file.have) + "-"}};
        std::string why;
        const int at = send(file, call, 20000, 60000, false, why);
        if (file.out && std::fclose(file.out) != 0 && !file.over && !at) file.fail("cannot write " + destPath);
        if (file.over) return;
        if (at) d.fail(why);
        else d.succeed();
    });
    return dl;
}

bool httpRequest(const HttpCall& call, std::function<void(HttpReply)> done) {
    if (!handle()) return false;
    std::thread([call, done = std::move(done)]() {
        Reply r{{}, call.maxReplyBytes};
        std::string why;
        const int at = send(r, call, int(call.timeoutMs), int(call.timeoutMs), true, why);
        if (at == kRefused) r.reply.status = 0, r.reply.body.clear(), r.reply.error = "response limit exceeded";
        else if (at) r.reply = {}, r.reply.timeout = at & kLate, r.reply.error = why;
        done(std::move(r.reply));
    }).detach();
    return true;
}

} // namespace nemi::pack
