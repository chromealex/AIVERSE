#ifndef __EMSCRIPTEN__
#include "PlainHttp.h"

#include <algorithm>
#include <utility>

namespace nemi::net {

namespace web = nemi::fledge::web;

bool parseUrl(const std::string& url, UrlParts& out) { return web::splitUrl(url, out); }

bool parseHttpResponse(const std::string& raw, pack::HttpReply& out, bool complete) {
    web::Response read;
    if (!web::readResponse(raw, complete, read)) return false;
    out.status = read.status;
    out.headers = std::move(read.headers);
    out.body = std::move(read.body);
    return true;
}

// ---------------------------------------------------------------- server

bool HttpServer::listen(uint16_t port, bool loopbackOnly) { return listener_.listen(port, loopbackOnly); }

void HttpServer::update(uint64_t now) {
    for (int k = 0; k < 64; ++k) {
        auto s = listener_.accept();
        if (!s) break;
        Conn c;
        c.s = std::move(s);
        c.since = now;
        conns_.push_back(std::move(c));
    }
    uint8_t buf[16384];
    for (auto& c : conns_) {
        if (!c.s) continue;
        if (!c.responded) {
            for (;;) {
                const int n = c.s->recv(buf, sizeof buf);
                if (n < 0) { c.s.reset(); break; }
                if (n == 0) break;
                c.in.append(reinterpret_cast<const char*>(buf), size_t(n));
                if (c.in.size() > maxBody + 65536) { c.s.reset(); break; }
            }
            if (!c.s) continue;
            if (const size_t end = web::headEnd(c.in)) {
                auto head = web::readRequest(std::string_view(c.in).substr(0, end - 4));
                const bool large = head.length > maxBody;
                if (large || c.in.size() >= end + head.length) {
                    pack::HttpReply res;
                    if (large) res.status = 413;
                    else {
                        pack::HttpCall req;
                        req.method = std::move(head.method);
                        req.url = std::move(head.path);
                        req.headers = std::move(head.headers);
                        req.body = c.in.substr(end, size_t(head.length));
                        res = handler_(req);
                    }
                    c.out = web::reply(res.status ? res.status : 200, res.headers, res.body);
                    c.responded = true;
                }
            }
        }
        if (c.responded && c.s && !c.out.empty()) {
            const int n = c.s->send(reinterpret_cast<const uint8_t*>(c.out.data()), c.out.size());
            if (n < 0) c.s.reset();
            else c.out.erase(0, size_t(n));
        }
        if (c.s && c.responded && c.out.empty()) c.s.reset();
        if (c.s && now - c.since > 30000) c.s.reset();   // slow or idle clients
    }
    conns_.erase(std::remove_if(conns_.begin(), conns_.end(), [](const Conn& c) { return !c.s; }), conns_.end());
}

// ---------------------------------------------------------------- client

void HttpClient::request(const pack::HttpCall& req, std::function<void(pack::HttpReply)> done) {
    auto j = std::make_unique<Job>();
    j->req = req;
    j->done = std::move(done);
    j->started = now_;
    UrlParts u;
    pack::HttpReply fail;
    if (!parseUrl(req.url, u) || u.scheme != "http") {
        fail.error = "unsupported url (plain http:// only): " + req.url;
        if (j->done) j->done(fail);
        return;
    }
    Address addr;
    if (!Address::resolve(u.host, u.port, addr, true)) {
        fail.error = "cannot resolve " + u.host;
        if (j->done) j->done(fail);
        return;
    }
    j->s = std::make_unique<TcpSocket>();
    if (!j->s->connect(addr)) {
        fail.error = "cannot connect to " + u.host;
        if (j->done) j->done(fail);
        return;
    }
    j->out = web::request(req.method, u, req.headers, req.body);
    jobs_.push_back(std::move(j));
}

void HttpClient::update(uint64_t now) {
    now_ = now;
    uint8_t buf[16384];
    std::vector<std::pair<std::function<void(pack::HttpReply)>, pack::HttpReply>> finished;
    for (auto& j : jobs_) {
        if (!j->started) j->started = now;
        pack::HttpReply r;
        bool done = false;
        if (!j->connected) {
            const int c = j->s->pollConnected();
            if (c < 0) { r.error = "connection failed"; done = true; }
            else if (c > 0) j->connected = true;
        }
        if (!done && j->connected && !j->out.empty()) {
            const int n = j->s->send(reinterpret_cast<const uint8_t*>(j->out.data()), j->out.size());
            if (n < 0) { r.error = "send failed"; done = true; }
            else j->out.erase(0, size_t(n));
        }
        if (!done && j->connected && j->out.empty()) {
            bool closed = false;
            for (;;) {
                const int n = j->s->recv(buf, sizeof buf);
                if (n < 0) { closed = true; break; }
                if (n == 0) break;
                j->in.append(reinterpret_cast<const char*>(buf), size_t(n));
            }
            if (parseHttpResponse(j->in, r, closed)) done = true;
            else if (closed) { r = pack::HttpReply{}; r.error = "connection closed"; done = true; }
        }
        if (!done && now - j->started > j->req.timeoutMs) { r = pack::HttpReply{}; r.timeout = true; r.error = "timeout"; done = true; }
        if (done) {
            j->s.reset();
            finished.push_back({std::move(j->done), std::move(r)});
        }
    }
    jobs_.erase(std::remove_if(jobs_.begin(), jobs_.end(), [](const std::unique_ptr<Job>& j) { return !j->s; }), jobs_.end());
    for (auto& [cb, r] : finished) if (cb) cb(std::move(r));
}

} // namespace nemi::net
#endif
