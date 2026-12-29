// HTTP(S) of the web build: the browser's fetch through Fledge (engine/platform/web/fledge). No threads: answers arrive on the main loop. A
// chunk lands in the in-memory file system, persistence across sessions comes from the browser's HTTP cache.
#include "engine/pack/Chunks.h"
#include "engine/pack/http/HttpRequest.h"
#include "engine/platform/web/fledge/Web.h"

#include <cstdint>
#include <cstdio>
#include <limits>
#include <memory>
#include <string>

namespace nemi::pack {
namespace {
class WebDownload final : public Download {
public:
    WebDownload(const std::string& url, std::string dest) {
        web::Question ask;
        ask.url = url;
        request_.start(ask, [this, dest = std::move(dest)](web::Answer a) { finish(a, dest); });
    }
    bool done() const override { return finished_; }
    bool ok() const override { return finished_ && error_.empty(); }
    uint64_t bytes() const override { return request_.bytes(); }
    std::string error() const override { return error_; }

private:
    void finish(const web::Answer& a, const std::string& dest) {
        finished_ = true;
        if (a.status < 200 || a.status > 299) { error_ = "HTTP " + std::to_string(a.status); return; }
        std::FILE* out = std::fopen(dest.c_str(), "wb");
        const bool good = out && std::fwrite(a.body.data(), 1, a.body.size(), out) == a.body.size();
        if (out) std::fclose(out);
        if (!good) error_ = "cannot write " + dest;
    }
    web::Request request_;
    std::string error_;
    bool finished_ = false;
};
} // namespace

std::unique_ptr<Download> fetchHttp(const std::string& url, const std::string& destPath, std::string&) {
    return std::make_unique<WebDownload>(url, destPath);
}

void setAndroidJavaVm(void*) {}

// A request that asks for limits goes without the cookies and the store of the browser.
bool httpRequest(const HttpCall& call, std::function<void(HttpReply)> done) {
    const bool strict = call.forbidRedirects || call.maxReplyBytes;
    if (strict && (!call.maxReplyBytes || call.maxReplyBytes > std::numeric_limits<unsigned>::max())) return false;
    if (call.body.size() > size_t(std::numeric_limits<int32_t>::max())) return false;
    web::Question ask;
    ask.url = call.url;
    ask.method = call.method;
    for (const auto& [name, value] : call.headers) { ask.heads.push_back(name); ask.heads.push_back(value); }
    ask.body = call.body;
    ask.limit = double(call.maxReplyBytes);
    ask.timeMs = call.timeoutMs;
    ask.strict = strict;
    ask.stay = call.forbidRedirects;
    auto request = std::make_shared<web::Request>();   // lives in its own `done`
    request->start(ask, [request, strict, done = std::move(done)](web::Answer a) {
        HttpReply reply;
        reply.status = a.status;
        reply.timeout = a.late || (!strict && !a.status);   // without limits a lost connection counts as one that took too long
        if (!a.status) reply.error = strict ? "constrained browser request refused or unavailable" : "network error (CORS, offline or timeout)";
        parseHeaderBlock(a.heads, reply.headers);
        reply.body = std::move(a.body);
        done(std::move(reply));
    });
    return true;
}

} // namespace nemi::pack
