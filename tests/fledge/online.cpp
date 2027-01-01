// The client of the online service (engine/net/online/Online.h, engine/fledge/online.fdg) against a server of the test's own, which answers
// anything: every request, every answer and what the client keeps give the sum that the C++ of before gave.
#include <cstdio>
#include <random>
#include <string>
#include <vector>
#include "engine/net/online/Online.h"

using namespace nemi;
using namespace nemi::online;

namespace {
std::mt19937_64 numbers;
uint64_t sum = 1469598103934665603ull;

int below(int n) { return int(numbers() % uint64_t(n)); }

void say(const std::string& s) {
    for (const unsigned char c : s) sum = (sum ^ c) * 1099511628211ull;
    sum = (sum ^ 10) * 1099511628211ull;
}

template <class... T> void row(const T&... x) {
    const auto put = [](const auto& v) {
        if constexpr (std::is_arithmetic_v<std::decay_t<decltype(v)>>) say(std::to_string(v));
        else say(v);
    };
    (put(x), ...);
}

std::string word() {
    static const std::vector<std::string> some{"", "duel", "a/b c", "\xd0\x96\xd0\xb0", "x\"y\\z\n", "slot-1.2:3_", "?&%", "p1", "r1", "float"};
    if (below(3)) return some[size_t(below(int(some.size())))];
    std::string s;
    for (int i = below(12); i > 0; --i) s += char(below(256));
    return s;
}

std::string value(int deep);

std::string object(const std::vector<const char*>& names, int deep) {
    std::string s;
    for (const char* n : names)
        if (below(5)) s += (s.empty() ? "\"" : ",\"") + std::string(n) + "\":" + value(deep + 1);
    return "{" + s + "}";
}

std::string value(int deep) {
    static const std::vector<std::string> odd{"0", "-3", "1e2", "99999999999999999999", "9223372036854775807", "-9223372036854775808", "4294967296", "3.75", "2147483648", "5000"};
    static const std::vector<std::string> known{"cancelled", "waiting", "matched", "float", "r1", "r2", "p1", "AAECAw==", "AAEC*", "tok", "\\u0416 \\\"x\\\""};
    switch (below(deep > 2 ? 6 : 8)) {
    case 0: return odd[size_t(below(int(odd.size())))];
    case 1: return below(2) ? "true" : "false";
    case 2: return "null";
    case 3: return std::to_string(below(100000));
    case 4:
    case 5: return "\"" + known[size_t(below(int(known.size())))] + "\"";
    case 6: {
        std::string s;
        for (int i = below(5); i > 0; --i) s += (s.empty() ? "" : ",") + object({"account", "display", "leader", "ready"}, deep + 1);
        return "[" + s + "]";
    }
    default: return object({"room", "queue", "request", "state"}, deep);
    }
}

std::string body() {
    switch (below(20)) {
    case 0: return "";
    case 1: return "{\"a\":";
    case 2: return value(0);
    default:
        return object({"request", "queue", "state", "match", "server", "ticket", "slot", "team", "waitedSec", "inQueue", "players", "party", "leader", "code", "maxSize", "voice",
                       "listing", "members", "account", "name", "display", "token", "guest", "expires", "revision", "format", "build", "label", "sha256", "updated", "size",
                       "numericMode", "data", "detail", "room", "relay", "expiresInSec"}, 0);
    }
}

void told(const Reply& r) { row(r.status, r.code, r.detail, r.data.dump(-1)); }

void ask(OnlineClient& c) {
    const Done done = below(8) ? Done(told) : Done();
    const auto a = word(), b = word();
    const auto n = int64_t(numbers());
    switch (below(31)) {
    case 0: return c.signInGuest(a, done);
    case 1: return c.registerAccount(a, b, done);
    case 2: return c.login(a, b, done);
    case 3: return c.logout(done);
    case 4: return c.me(done);
    case 5: return c.listSaves(done);
    case 6:
        return c.loadSave(a, [](const Reply& r, const CloudSave& s) {
            told(r);
            row(s.slot, s.revision, s.data, int(s.numericMode), s.format, s.build, s.label, s.sha256, s.updated, s.size);
        });
    case 7: return c.storeSave({a, n, b, NumericMode(below(2)), uint32_t(n), a, b, "", 0, 0}, done);
    case 8: return c.deleteSave(a, n, done);
    case 9: return c.leaderboard(a, below(200) - 20, done);
    case 10: return c.submitScore(a, n, b, done);
    case 11: return c.joinQueue(a, b, done);
    case 12: return c.cancelMatch(done);
    case 13: return c.rating(a, done);
    case 14: return c.createParty(a, done);
    case 15: return c.joinParty(a, b, done);
    case 16: return c.setPartyListing(a, done);
    case 17: return c.browseRooms(a, b, done);
    case 18: return c.enterRoom(a, b, done);
    case 19: return c.setPartyReady(a, done);
    case 20: return c.leaveParty(done);
    case 21: return c.kickFromParty(a, done);
    case 22: return c.promoteInParty(a, done);
    case 23: return c.newPartyCode(done);
    case 24:
        return c.partyVoiceTicket([](const Reply& r, const VoiceTicket& t) {
            told(r);
            row(t.party, t.room, t.relay, t.ticket, t.expiresInSec);
        });
    case 25:
        return c.metaTransport()({a, b, a, Json::parse(value(0))}, [](const meta::ServiceReply& r) { row(int(r.result.code), r.result.detail, r.data.dump(-1)); });
    case 26: {
        std::string save{0x41, 0x56, 0x53, 0x35};
        if (below(4)) save = {0x35, 0x53, 0x56, 0x41}, save += char(below(20));
        const auto rest = size_t(below(14) + 6);
        save += std::string(3, '\0') + std::string(rest, char(below(3)));
        const auto s = cloudSaveFromSimulation(a, save, b);
        if (s) row(s->format, int(s->numericMode));
        for (int i = 0; i < 4; ++i) {
            std::string why;
            row(saveReadable(NumericMode(i & 1), NumericMode(i >> 1), &why), why);
        }
        return;
    }
    case 27: return c.refreshParty(done);
    default: return c.pollMatch(done);
    }
}

void kept(const OnlineClient& c) {
    const auto& m = c.match();
    const auto& p = c.party();
    row(c.session().toJson().dump(-1), m.request, m.queue, m.state, m.match, m.server, m.ticket, m.slot, m.team, m.waitedSec, m.inQueue, m.players.dump(-1), bool(c.matchTicket()));
    row(p.party, p.leader, p.code, p.listingRoom, p.listingQueue, p.maxSize, p.voice, p.request, p.requestQueue, p.requestState);
    for (const auto& x : p.members) row(x.account, x.display, x.leader, x.ready);
}
} // namespace

int main() {
    for (int round = 0; round < 150; ++round) {
        numbers.seed(uint64_t(round));
        std::vector<std::function<void(pack::HttpReply)>> open;
        OnlineClient c("https://play.example//", [&](const pack::HttpCall& q, std::function<void(pack::HttpReply)> done) {
            row(q.method, q.url, q.timeoutMs, q.forbidRedirects, q.maxReplyBytes, q.body);
            for (const auto& [name, x] : q.headers) row(name, x);
            open.push_back(std::move(done));
        });
        c.onSession = [](const Session& s) { say("session " + s.toJson().dump(-1)); };
        for (int step = 0; step < 120; ++step) {
            ask(c);
            while (!open.empty() && below(3)) {
                const auto i = open.begin() + below(int(open.size()));
                const auto done = std::move(*i);
                open.erase(i);
                static const std::vector<int> states{200, 200, 200, 200, 201, 204, 0, 400, 401, 409, 500, 503, 299, 302};
                pack::HttpReply r;
                r.status = states[size_t(below(int(states.size())))];
                r.body = body();
                r.timeout = !below(3);
                if (below(2)) r.error = "no way";
                done(std::move(r));
            }
            c.pump();
            kept(c);
        }
    }
    std::printf("online: %016llx\n", static_cast<unsigned long long>(sum));
    return sum != 0x9d0ce62f7c89bdb5ull;
}
