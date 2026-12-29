// The C++ side of Web.h: objects of C++ for the handles of the Fledge library.
#include "Web.h"

#include "generated/nemi_web_fdg.h"

#include <cstdio>
#include <utility>

namespace nemi::web {
namespace {
fl_str text(std::string_view s) { return {s.data(), int64_t(s.size())}; }

Socket& socket(int64_t id) { return *reinterpret_cast<Socket*>(uintptr_t(id)); }

void* socketEars() {
    static void* const ears = [] {
        hearErrors();
        void* all = nemi_web_fdg_socket_ears(
            {[](void*, int64_t id, SocketNews what) {
                 if (what == SocketNews_OPEN) socket(id).opened();
                 else if (what == SocketNews_DATA) socket(id).message();
                 else socket(id).closed();
             }, nullptr},
            {[](void*, int64_t id, int32_t size) -> void* { return socket(id).room(size_t(size)); }, nullptr});
        nemi_web_fdg_keep();
        return all;
    }();
    return ears;
}
} // namespace

void hearErrors() {
    static const bool once = (nemi_web_fdg_on_error([](void*, const char* json) { std::fprintf(stderr, "[web] %s\n", json); }, nullptr), true);
    (void)once;
}
void breathe() { (void)nemi_web_fdg_breathe(); }

bool Socket::connect(const std::string& url, const std::string& protocol) {
    close();
    socket_ = nemi_web_fdg_socket_open(socketEars(), int64_t(reinterpret_cast<uintptr_t>(this)), text(url), text(protocol));
    return socket_ != nullptr;
}
void Socket::send(const void* data, size_t size) {
    if (socket_) nemi_web_fdg_socket_send(socket_, const_cast<void*>(data), int32_t(size));
}
void Socket::close(std::string_view reason) {
    if (void* gone = std::exchange(socket_, nullptr)) nemi_web_fdg_socket_close(gone, text(reason));
}

struct Ears {
    static Request& request(int64_t id) { return *reinterpret_cast<Request*>(uintptr_t(id)); }
    static void* room(void*, int64_t id, int32_t size) {
        Request& r = request(id);
        r.answer_.body.resize(size_t(size));
        return r.answer_.body.data();
    }
    static void progress(void*, int64_t id, double bytes) { request(id).got_ = uint64_t(bytes); }
    static void done(void*, int64_t id, int32_t status, bool late, fl_str heads) {
        Request& r = request(id);
        Answer a = std::move(r.answer_);
        if (!status) a.body.clear();
        a.status = status;
        a.late = late;
        a.heads.assign(heads.ptr, size_t(heads.len));
        const auto done = std::move(r.done_);
        done(std::move(a));   // the request may be gone after this
    }
    static void* all() {
        static void* const ears = [] {
            hearErrors();
            void* made = nemi_web_fdg_request_ears({room, nullptr}, {progress, nullptr}, {done, nullptr});
            nemi_web_fdg_keep();
            return made;
        }();
        return ears;
    }
};

void Request::start(const Question& q, std::function<void(Answer)> done) {
    drop();
    done_ = std::move(done);
    std::vector<fl_str> heads;
    for (const auto& s : q.heads) heads.push_back(text(s));
    call_ = nemi_web_fdg_request(Ears::all(), int64_t(reinterpret_cast<uintptr_t>(this)), text(q.url), text(q.method),
                                 {heads.data(), int64_t(heads.size())}, const_cast<char*>(q.body.data()), int32_t(q.body.size()), q.limit,
                                 int32_t(q.timeMs), q.strict, q.stay);
}
void Request::drop() {
    if (void* gone = std::exchange(call_, nullptr)) nemi_web_fdg_request_drop(gone);
    done_ = nullptr;
    got_ = 0;
}

} // namespace nemi::web
