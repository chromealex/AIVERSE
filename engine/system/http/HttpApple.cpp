// macOS and iOS: web requests and downloads into a file, which go on where they stopped. The calls of the system (NSURLSession) are Fledge
// (engine/platform/apple/fledge/apple/http.fdg); an answer comes here in parts, on a thread of the system.
#include "engine/pack/http/HttpRequest.h"

#include "engine/pack/Chunks.h"
#include "engine/platform/apple/fledge/AppleMemory.h"

#include <condition_variable>
#include <cstdio>
#include <memory>
#include <mutex>

namespace nemi::pack {
namespace {
constexpr int64_t kTimedOut = -1001;   // NSURLErrorTimedOut

// Who hears the answer of one request. `ended` comes once and last, then the object goes.
struct Listener {
    virtual ~Listener() = default;
    virtual bool redirects() { return true; }
    virtual bool accepts(int status, int64_t size) = 0;   // size -1: the server does not say
    virtual void header(std::string, std::string) {}
    virtual bool body(const char* bytes, size_t size) = 0;   // false: no more of it
    virtual void ended(int64_t error, std::string text) = 0;
};
Listener& listener(int64_t call) { return *reinterpret_cast<Listener*>(call); }

struct Host {   // struct NemiAppleHttp of apple/head.c
    bool (*redirects)(int64_t) = [](int64_t c) { return listener(c).redirects(); };
    bool (*accepts)(int64_t, int32_t, int64_t) = [](int64_t c, int32_t status, int64_t size) { return listener(c).accepts(status, size); };
    void (*header)(int64_t, const char*, int64_t, const char*, int64_t) = [](int64_t c, const char* name, int64_t n, const char* value, int64_t m) {
        listener(c).header({name, size_t(n)}, {value, size_t(m)});
    };
    bool (*body)(int64_t, const void*, int64_t) = [](int64_t c, const void* bytes, int64_t n) { return listener(c).body(static_cast<const char*>(bytes), size_t(n)); };
    void (*ended)(int64_t, int64_t, const char*, int64_t) = [](int64_t c, int64_t error, const char* text, int64_t n) {
        const std::unique_ptr<Listener> last(&listener(c));
        last->ended(error, {text, size_t(n)});
    };
};

fl_str given(const std::string& s) { return {s.data(), int64_t(s.size())}; }

struct Release { void operator()(void* task) const { nemi_apple_fdg_http_release(task); } };
using Task = std::unique_ptr<void, Release>;

// Without a task the address is none, and the listener is still the caller's.
Task send(Listener* to, const HttpCall& call, double seconds, bool alone) {
    static const Host host;
    static void* const everyone = nemi_apple_fdg_http_start(const_cast<Host*>(&host));
    static void* const common = nemi_apple_fdg_http_common(everyone);
    std::vector<fl_str> headers;
    for (const auto& [name, value] : call.headers) headers.push_back(given(name)), headers.push_back(given(value));
    return Task(nemi_apple_fdg_http_send(everyone, common, reinterpret_cast<int64_t>(to), given(call.url), given(call.method),
                                         {headers.data(), int64_t(headers.size())}, const_cast<char*>(call.body.data()), int64_t(call.body.size()), seconds, alone));
}

struct Reply final : Listener {
    HttpReply reply;
    std::function<void(HttpReply)> done;
    size_t limit;
    bool follows, bounded, exceeded = false;

    Reply(const HttpCall& call, std::function<void(HttpReply)> d)
        : done(std::move(d)), limit(call.maxReplyBytes), follows(!call.forbidRedirects), bounded(!follows || limit) {}
    bool redirects() override { return follows; }
    bool accepts(int status, int64_t size) override {
        exceeded = limit && size >= 0 && uint64_t(size) > limit;
        reply.status = status;
        return !exceeded;
    }
    void header(std::string name, std::string value) override { reply.headers.emplace_back(std::move(name), std::move(value)); }
    bool body(const char* bytes, size_t size) override {
        if (exceeded) return false;
        exceeded = limit && (reply.body.size() > limit || size > limit - reply.body.size());
        if (exceeded) reply.body.clear();
        else reply.body.append(bytes, size);
        return !exceeded;
    }
    void ended(int64_t error, std::string text) override {
        if (exceeded || error) {
            reply = {};
            reply.timeout = !exceeded && error == kTimedOut;
            reply.error = exceeded ? "response limit exceeded" : bounded || text.empty() ? "request failed" : std::move(text);
        }
        done(std::move(reply));
    }
};

// A file that grows by what the server still has of it
struct FileDownload final : Download {
    struct State {
        std::mutex m;
        std::condition_variable over;
        bool done = false, ok = false;
        uint64_t bytes = 0;
        std::string error;
    };
    struct Writer final : Listener {
        std::shared_ptr<State> state;
        std::string path;
        std::FILE* out = nullptr;
        int status = 0;
        bool written = true;
        Writer(std::shared_ptr<State> s, std::string p) : state(std::move(s)), path(std::move(p)) {}
        bool accepts(int s, int64_t) override {
            status = s;
            if (status != 200 && status != 206) return true;   // its text does not matter
            if (status == 200) { std::lock_guard lock(state->m); state->bytes = 0; }   // everything again
            out = std::fopen(path.c_str(), status == 206 ? "ab" : "wb");
            return written = out != nullptr;
        }
        bool body(const char* bytes, size_t size) override {
            if (!out) return written;
            written = std::fwrite(bytes, 1, size, out) == size;
            std::lock_guard lock(state->m);
            state->bytes += size;
            return written;
        }
        void ended(int64_t error, std::string text) override {
            if (out && std::fclose(out) != 0) written = false;
            std::lock_guard lock(state->m);
            if (!written) state->error = "cannot write " + path;
            else if (error) state->error = std::move(text);
            else if (status != 200 && status != 206 && status != 416) state->error = "HTTP " + std::to_string(status);   // 416: there was nothing left
            else state->ok = true;
            state->done = true;
            state->over.notify_all();
        }
    };
    std::shared_ptr<State> state = std::make_shared<State>();
    Task task;

    ~FileDownload() override {   // nothing writes into the file after it
        if (!task) return;
        const platform::apple::Memory memory;
        if (!done()) nemi_apple_fdg_http_cancel(task.get());
        std::unique_lock lock(state->m);
        state->over.wait(lock, [&] { return state->done; });
    }
    template <class T> T read(T State::*what) const { std::lock_guard lock(state->m); return (*state).*what; }
    bool done() const override { return read(&State::done); }
    bool ok() const override { return read(&State::ok); }
    uint64_t bytes() const override { return read(&State::bytes); }
    std::string error() const override { return read(&State::error); }
};
} // namespace

std::unique_ptr<Download> fetchHttp(const std::string& url, const std::string& destPath, std::string& error) {
    const platform::apple::Memory memory;
    auto download = std::make_unique<FileDownload>();
    uint64_t have = 0;
    if (std::FILE* f = std::fopen(destPath.c_str(), "rb")) { std::fseek(f, 0, SEEK_END); have = uint64_t(std::ftell(f)); std::fclose(f); }
    download->state->bytes = have;
    HttpCall call;
    call.url = url;
    if (have) call.headers = {{"Range", "bytes=" + std::to_string(have) + "-"}};
    auto writer = std::make_unique<FileDownload::Writer>(download->state, destPath);
    download->task = send(writer.get(), call, 60, false);
    if (!download->task) { error = "bad URL " + url; return nullptr; }
    writer.release();   // goes with its last call
    return download;
}

bool httpRequest(const HttpCall& call, std::function<void(HttpReply)> done) {
    const platform::apple::Memory memory;
    auto reply = std::make_unique<Reply>(call, std::move(done));
    const bool alone = reply->bounded;
    if (send(reply.get(), call, double(call.timeoutMs) / 1000, alone)) {
        reply.release();
        return true;
    }
    HttpReply r;
    r.error = "bad URL " + call.url;
    reply->done(std::move(r));
    return true;
}

void setAndroidJavaVm(void*) {}

} // namespace nemi::pack
