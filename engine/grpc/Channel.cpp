// The course of the calls is Fledge (engine/fledge/grpc_calls.fdg); here are their texts, the callbacks, the transport and the shared gate.
#include "Transport.h"
#include "engine/fledge/HeldObject.h"
#include <algorithm>
#include <chrono>
#include <exception>
#include <utility>

namespace nemi::grpc {
namespace detail {

// CallEvent and CallEnd of grpc_calls.fdg: they go through as numbers.
enum CallEvent { CallEvent_NOTHING, CallEvent_HEADERS, CallEvent_MESSAGE, CallEvent_GOOD, CallEvent_BAD };
enum CallEnd { CallEnd_SERVER, CallEnd_LATE, CallEnd_TWICE, CallEnd_EMPTY, CallEnd_CANCELLED, CallEnd_WAITED, CallEnd_OWN };

struct CallCore : StreamSink {
    struct Event {
        CallEvent kind;
        Metadata headers;
        std::string payload;
        Status status;
    };

    Channel *channel = nullptr;
    uint64_t id = 0;
    MethodInfo method{};
    CallOptions options;
    bool unary = false;
    bool done = false;

    std::string request; // unary
    std::vector<std::string> outbox;
    bool halfClose = false;
    bool halfCloseSent = false;
    std::string response;
    // Final status. Messages that arrived before the close are still delivered first, unless the
    // client cancelled / hit the deadline / failed to parse (suppress).
    Status final;
    bool suppress = false;
    bool finishDelivered = false;

    std::function<void(const Status &, std::string)> unaryDone;
    RawStreamHandlers handlers;
    std::unique_ptr<TransportStream> ts;
    std::vector<Event> events; // from `heard` on
    size_t heard = 0;

    void onHeaders(Metadata h) override { events.push_back({CallEvent_HEADERS, std::move(h), {}, {}}); }
    void onMessage(std::string p) override { events.push_back({CallEvent_MESSAGE, {}, std::move(p), {}}); }
    void onClose(Status s) override { events.push_back({s.ok() ? CallEvent_GOOD : CallEvent_BAD, {}, {}, std::move(s)}); }
    CallEvent next() {
        if (heard == events.size()) {
            events.clear();
            heard = 0;
            return CallEvent_NOTHING;
        }
        return events[heard++].kind;
    }
    Event &last() { return events[heard - 1]; }
};

struct ChannelRules {
    std::vector<std::shared_ptr<CallCore>> calls; // as the rules have them
    std::vector<std::function<void()>> ready;     // deferred user callbacks
    std::vector<std::function<void()>> later;     // what a callback asked for while the rules ran
    bool busy = false;
    std::exception_ptr thrown; // by a callback: not through the code of Fledge
    std::unique_ptr<fledge::HeldObject<fl_fn_CallOp_long_long_long__long>> object;

    void tell(CallOp op, int64_t x = 0, int64_t y = 0, int64_t z = 0) {
        busy = true;
        object->call(op, x, y, z);
        busy = false;
        while (!later.empty()) {
            auto todo = std::exchange(later, {});
            for (auto &f : todo)
                f();
        }
        if (thrown)
            std::rethrow_exception(std::exchange(thrown, nullptr));
    }
    // For a call that has not ended.
    void tell(CallOp op, const std::shared_ptr<CallCore> &c) {
        const auto it = std::find(calls.begin(), calls.end(), c);
        if (it != calls.end())
            tell(op, it - calls.begin());
    }
};

} // namespace detail

using detail::CallCore;
using namespace detail;

void Call::cancel() {
    auto c = core_.lock();
    if (!c || c->done || !c->channel)
        return;
    c->ts.reset(); // cancels on the wire (RST_STREAM / WebSocket close / connection close)
    auto &rules = *c->channel->rules_;
    if (rules.busy)
        rules.later.push_back([&rules, c] { if (!c->done) rules.tell(CallOp_CANCEL, c); });
    else
        rules.tell(CallOp_CANCEL, c);
}

bool Call::active() const {
    auto c = core_.lock();
    return c && !c->done;
}

uint64_t Call::id() const {
    auto c = core_.lock();
    return c ? c->id : 0;
}

Channel::Channel(ChannelConfig config) : config_(std::move(config)), rules_(std::make_unique<detail::ChannelRules>()) {
    Target t;
    if (parseTarget(config_.target, t)) {
        pathPrefix_ = t.pathPrefix;
#ifdef __EMSCRIPTEN__
        // Browsers expose neither raw HTTP/2 frames nor trailers to scripts: gRPC-Web only.
        transport_ = detail::makeGrpcWebTransport(config_, t);
#else
        transport_ = config_.protocol == Protocol::GrpcWeb ? detail::makeGrpcWebTransport(config_, t)
                                                           : detail::makeHttp2Transport(config_, t);
#endif
    }
    rules_->object = std::make_unique<fledge::HeldObject<fl_fn_CallOp_long_long_long__long>>(4096, [&] {
        const auto asked = [](void *self, CallAsk what, int64_t x, int64_t y) {
            const fledge::detail::InMemory outside(nullptr);
            return static_cast<Channel *>(self)->ask(what, x, y);
        };
        return nemi_fdg_grpc_calls({asked, this}, config_.retry.maxAttempts);
    });
}

Channel::~Channel() {
    for (auto &c : rules_->calls) {
        c->ts.reset();
        c->channel = nullptr;
        c->done = true;
    }
    rules_->tell(CallOp_LEAVE);
}

uint64_t Channel::now() const {
    if (config_.nowMs)
        return config_.nowMs();
    using namespace std::chrono;
    return uint64_t(duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
}

std::string Channel::lastTransportError() const {
    return transport_ ? transport_->lastError() : "invalid target '" + config_.target + "'";
}

size_t Channel::activeCalls() const {
    return size_t(std::count_if(rules_->calls.begin(), rules_->calls.end(), [](const auto &c) { return !c->done; }));
}

void Channel::add(const std::shared_ptr<CallCore> &c, const MethodInfo &m, CallOptions options) {
    c->channel = this;
    c->id = nextId_++;
    c->method = m;
    c->options = std::move(options);
    const auto enter = [this, c, t = int64_t(now())] {
        rules_->calls.push_back(c);
        const int kind = c->unary ? 1 | (c->options.retry ? 2 : 0) | (config_.gate && c->options.throttle ? 4 : 0) : 0;
        rules_->tell(CallOp_ADD, t, c->options.timeoutMs, kind);
        if (!transport_)
            end(c, {StatusCode::InvalidArgument, "invalid target '" + config_.target + "'", {}});
    };
    if (rules_->busy)
        rules_->later.push_back(enter);
    else
        enter();
}

Call Channel::unary(const MethodInfo &m, std::string request, CallOptions options,
                    std::function<void(const Status &, std::string)> done) {
    auto c = std::make_shared<CallCore>();
    c->unary = true;
    c->request = std::move(request);
    c->unaryDone = std::move(done);
    add(c, m, std::move(options));
    return Call(c);
}

std::shared_ptr<CallCore> Channel::stream(const MethodInfo &m, CallOptions options, RawStreamHandlers handlers) {
    auto c = std::make_shared<CallCore>();
    c->handlers = std::move(handlers);
    add(c, m, std::move(options));
    return c;
}

bool Channel::streamWrite(const std::shared_ptr<CallCore> &c, std::string message) {
    if (!c || c->done || c->halfClose || c->channel != this)
        return false;
    c->outbox.push_back(std::move(message));
    return true;
}

void Channel::streamWritesDone(const std::shared_ptr<CallCore> &c) {
    if (c && !c->done && c->channel == this)
        c->halfClose = true;
}

void Channel::cancelAll() {
    auto calls = rules_->calls;
    for (auto &c : calls)
        Call(c).cancel();
}

Metadata Channel::requestHeaders(const CallCore &c, uint64_t left) const {
    Metadata md;
    for (const auto &[k, v] : c.options.metadata) {
        const std::string key = detail::ownHeader(k);
        if (!key.empty())
            md.emplace_back(key, detail::wireValue(key, v));
    }
    if (config_.authToken) {
        const std::string token = config_.authToken();
        if (!token.empty())
            md.emplace_back("authorization", "Bearer " + token);
    }
    if (left)
        md.emplace_back("grpc-timeout", encodeTimeout(left));
    return md;
}

void Channel::start(CallCore &c, uint64_t left) {
    c.response.clear();
    c.events.clear();
    c.heard = 0;
    detail::StreamRequest req;
    req.path = pathPrefix_ + c.method.path;
    req.headers = requestHeaders(c, left);
    req.unary = c.unary;
    c.ts = transport_->open(req, &c);
    if (c.unary && c.ts) {
        c.ts->send(c.request);
        c.ts->halfClose();
    }
}

void Channel::write(CallCore &c) {
    if (!c.ts)
        return;
    for (auto &m : c.outbox)
        c.ts->send(m);
    c.outbox.clear();
    if (c.halfClose && !c.halfCloseSent) {
        c.ts->halfClose();
        c.halfCloseSent = true;
    }
}

// The owner of a stream hears its headers and messages after the rules ran, in the order of the calls.
void Channel::hand(const std::shared_ptr<CallCore> &c) {
    CallCore::Event &e = c->last();
    std::weak_ptr<CallCore> w = c;
    if (e.kind == CallEvent_HEADERS) {
        rules_->ready.push_back([w, h = std::move(e.headers)] {
            auto cc = w.lock();
            if (cc && !cc->suppress && !cc->finishDelivered && cc->handlers.onHeaders)
                cc->handlers.onHeaders(h);
        });
        return;
    }
    rules_->ready.push_back([this, w, p = std::move(e.payload)]() mutable {
        auto cc = w.lock();
        if (!cc || cc->suppress || cc->finishDelivered || !cc->handlers.onMessage)
            return;
        if (!cc->handlers.onMessage(std::move(p)))
            end(cc, {StatusCode::Internal, "failed to parse response message", {}});
    });
}

void Channel::finish(const std::shared_ptr<CallCore> &c, int why) {
    c->done = true;
    c->ts.reset();
    c->outbox.clear();
    c->suppress = c->suppress || why == CallEnd_LATE || why == CallEnd_CANCELLED || why == CallEnd_WAITED;
    switch (why) {
    case CallEnd_SERVER: c->final = std::move(c->last().status); break;
    case CallEnd_LATE: c->final = {StatusCode::DeadlineExceeded, "deadline exceeded", {}}; break;
    case CallEnd_TWICE: c->final = {StatusCode::Internal, "unary call returned more than one message", {}}; break;
    case CallEnd_EMPTY: c->final = {StatusCode::Internal, "unary call finished without a response message", std::move(c->last().status.trailers)}; break;
    case CallEnd_CANCELLED: c->final = {StatusCode::Cancelled, "cancelled by the client", {}}; break;
    case CallEnd_WAITED: c->final = {StatusCode::Cancelled, "RPC cancelled before completion", {}}; break;
    default: break; // end() has said it
    }
    rules_->ready.push_back([c] {
        if (c->finishDelivered)
            return;
        c->finishDelivered = true;
        if (c->unary) {
            auto done = std::move(c->unaryDone);
            if (done)
                done(c->final, c->final.ok() ? std::move(c->response) : std::string());
        } else {
            auto fin = std::move(c->handlers.onFinish);
            if (fin)
                fin(c->final);
        }
    });
}

// The channel itself ends a call.
void Channel::end(const std::shared_ptr<CallCore> &c, Status s) {
    c->suppress = true;
    if (c->finishDelivered)
        return;
    c->final = std::move(s); // also when the close was already queued: this is reported instead
    if (!c->done)
        rules_->tell(CallOp_END, c);
}

// After how many ms an answer means that the call is sent again, -1: never.
static int64_t again(const RetryPolicy &rp, const CallCore::Event &e, int attempts) {
    const StatusCode code = e.status.ok() ? StatusCode::Internal : e.status.code; // a good end without a message
    if (std::find(rp.retryOn.begin(), rp.retryOn.end(), code) == rp.retryOn.end())
        return -1;
    return detail::retryAfter(rp, attempts, findMetadata(e.status.trailers, "grpc-retry-pushback-ms"));
}

int64_t Channel::ask(int what, int64_t x, int64_t y) {
    auto &calls = rules_->calls;
    switch (CallAsk(what)) {
    case CallAsk_JOIN: {
        const uint64_t place = config_.gate->nextTicket_++;
        config_.gate->waiting_.insert(place);
        return int64_t(place);
    }
    case CallAsk_MAY: {
        const CallGate &g = *config_.gate;
        return g.running_ < g.limit_ && !g.waiting_.empty() && *g.waiting_.begin() == uint64_t(x);
    }
    case CallAsk_ENTER:
        config_.gate->waiting_.erase(uint64_t(x));
        ++config_.gate->running_;
        return 0;
    case CallAsk_QUIT:
        config_.gate->waiting_.erase(uint64_t(x));
        config_.gate->running_ -= int(y);
        return 0;
    case CallAsk_START:
        try {
            start(*calls[size_t(x)], uint64_t(y));
        } catch (...) {
            rules_->thrown = std::current_exception();
        }
        return 0;
    case CallAsk_WRITE: write(*calls[size_t(x)]); return 0;
    case CallAsk_WIRE:
        if (transport_)
            transport_->poll(uint64_t(x));
        return 0;
    case CallAsk_NEXT: return calls[size_t(x)]->next();
    case CallAsk_KEEP: calls[size_t(x)]->response = std::move(calls[size_t(x)]->last().payload); return 0;
    case CallAsk_HAND: hand(calls[size_t(x)]); return 0;
    case CallAsk_AGAIN: return again(config_.retry, calls[size_t(x)]->last(), int(y));
    case CallAsk_STOP:
        calls[size_t(x)]->ts.reset();
        calls[size_t(x)]->events.clear();
        calls[size_t(x)]->heard = 0;
        return 0;
    case CallAsk_FINISH: finish(calls[size_t(x)], int(y)); return 0;
    case CallAsk_FORGET: calls.erase(calls.begin() + ptrdiff_t(x)); return 0;
    }
    return 0;
}

void Channel::poll() {
    if (polling_)
        return; // re-entrant poll from a callback: ignored
    polling_ = true;
    rules_->tell(CallOp_POLL, int64_t(now()));
    // Run user callbacks; they may start/cancel calls (which only queue more work).
    auto &ready = rules_->ready;
    for (size_t i = 0; i < ready.size(); ++i) {
        auto fn = std::move(ready[i]);
        fn();
    }
    ready.clear();
    rules_->tell(CallOp_SWEEP);
    polling_ = false;
}

} // namespace nemi::grpc
