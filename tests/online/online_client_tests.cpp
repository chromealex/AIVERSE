// The online backend client (engine/net/online/Online.h) against a running reference server (tools/online/server.py),
// started by tests/online/online_backend_test.py with a real battle server behind its matchmaker.
//   aiverse_online_tests --url http://127.0.0.1:PORT --authority TOKEN --server-key-file F --queue duel
//   aiverse_online_tests --unit       (no server: save header and mode rules only)
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <iterator>
#include <thread>
#include <vector>

#include "engine/meta/Client.h"
#include "engine/net/PlainHttp.h"
#include "engine/net/online/Online.h"
#include "engine/net/online/OnlineLua.h"

extern "C" {
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
}

using namespace aiverse;

static int failures = 0;
#define CHECK(c) do { if (!(c)) { ++failures; std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

namespace {

uint64_t nowMs() {
    return uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
}

// Plain-HTTP transport over the engine's own sockets (loopback test server; games use platformTransport()).
struct Http {
    net::HttpClient client;
    online::Transport transport() {
        return [this](const pack::HttpCall& c, std::function<void(pack::HttpReply)> done) { client.request(c, std::move(done)); };
    }
};

template <class Pred> bool pumpUntil(Http& http, std::initializer_list<online::OnlineClient*> clients, Pred done, int ms = 20000) {
    const uint64_t end = nowMs() + uint64_t(ms);
    while (nowMs() < end) {
        http.client.update(nowMs());
        for (auto* c : clients) c->pump();
        if (done()) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    return false;
}

// Waits for one request of `c` and returns its reply.
online::Reply wait(Http& http, online::OnlineClient& c, const std::function<void(online::Done)>& start) {
    online::Reply out;
    bool got = false;
    start([&](const online::Reply& r) { out = r; got = true; });
    if (!pumpUntil(http, {&c}, [&] { return got; })) { out.status = 0; out.code = "timeout"; }
    return out;
}

std::string fakeSave(uint32_t version, NumericMode mode, const std::string& tail) {
    std::string b;
    auto put = [&](uint64_t v, int n) { for (int i = 0; i < n; ++i) b.push_back(char((v >> (8 * i)) & 0xFF)); };
    put(0x56535452, 4); put(version, 4); put(7, 8); put(20, 4);
    if (version >= 15) put(uint8_t(mode), 1);
    return b + tail;
}

void unit() {
    using online::saveReadable;
    CHECK(saveReadable(NumericMode::Deterministic, NumericMode::Deterministic));
    CHECK(saveReadable(NumericMode::Float, NumericMode::Float));
    CHECK(saveReadable(NumericMode::Deterministic, NumericMode::Float));          // float builds convert Q47.16 exactly
    std::string why;
    CHECK(!saveReadable(NumericMode::Float, NumericMode::Deterministic, &why) && why.find("float") != std::string::npos);
    auto h = online::inspectSimulationSave(fakeSave(15, NumericMode::Float, "x"));
    CHECK(h && h->version == 15 && h->numericMode == NumericMode::Float);
    h = online::inspectSimulationSave(fakeSave(11, NumericMode::Float, "x"));
    CHECK(h && h->version == 11 && h->numericMode == NumericMode::Deterministic);   // before v15: always deterministic
    CHECK(!online::inspectSimulationSave("not a save state at all"));
    auto s = online::cloudSaveFromSimulation("a", fakeSave(15, kNumericMode, "state"), "b1", "label");
    CHECK(s && s->format == 15 && s->numericMode == kNumericMode && s->build == "b1");
    auto sess = online::Session::fromJson(online::Session{"u_1", "", "Guest", "tok", true, 9}.toJson());
    CHECK(sess.account == "u_1" && sess.token == "tok" && sess.guest && sess.expires == 9);
    CHECK(online::OnlineClient::newDeviceSecret().size() == 43 && online::OnlineClient::newDeviceSecret() != online::OnlineClient::newDeviceSecret());
}

std::string arg(int argc, char** argv, const char* name, const char* def = "") {
    for (int i = 1; i + 1 < argc; ++i) if (!std::strcmp(argv[i], name)) return argv[i + 1];
    return def;
}

std::string readFile(const std::string& path) {
    std::ifstream f(path);
    std::string s;
    std::getline(f, s);
    return s;
}

void endToEnd(const std::string& url, const std::string& authority, const std::string& keyFile, const std::string& queue) {
    Http http;
    online::OnlineClient a(url, http.transport()), b(url, http.transport()), c(url, http.transport());
    int sessionEvents = 0;
    a.onSession = [&](const online::Session&) { ++sessionEvents; };

    // --- accounts: guest by device secret, same device -> same account
    const std::string deviceA = online::OnlineClient::newDeviceSecret();
    auto r = wait(http, a, [&](online::Done d) { a.signInGuest(deviceA, d); });
    CHECK(r.ok() && a.signedIn() && a.session().guest && !r.data.has("token") && sessionEvents == 1);
    const std::string accountA = a.session().account;
    online::OnlineClient again(url, http.transport());
    r = wait(http, again, [&](online::Done d) { again.signInGuest(deviceA, d); });
    CHECK(r.ok() && again.session().account == accountA);
    r = wait(http, a, [&](online::Done d) { a.signInGuest("short", d); });
    CHECK(r.status == 400 && r.code == "invalid");

    // --- cloud saves: revision CAS and the numeric-mode mark
    auto save = *online::cloudSaveFromSimulation("slot1", fakeSave(15, kNumericMode, std::string(3000, 'q')), "build-1", "Chapter 1");
    r = wait(http, a, [&](online::Done d) { a.storeSave(save, d); });
    CHECK(r.ok() && r.data.getInt("revision") == 1 && r.data.getStr("numericMode") == numericModeName(kNumericMode));
    online::CloudSave loaded;
    bool got = false;
    a.loadSave("slot1", [&](const online::Reply& rr, const online::CloudSave& s) { r = rr; loaded = s; got = true; });
    CHECK(pumpUntil(http, {&a}, [&] { return got; }));
    CHECK(r.ok() && r.code.empty() && loaded.data == save.data && loaded.revision == 1 && loaded.format == 15 && loaded.label == "Chapter 1");
    r = wait(http, a, [&](online::Done d) { a.storeSave(save, d); });   // still revision 0: another device won
    CHECK(r.status == 409 && r.code == "conflict" && r.data["current"].getInt("revision") == 1);
    save.revision = 1;
    r = wait(http, a, [&](online::Done d) { a.storeSave(save, d); });
    CHECK(r.ok() && r.data.getInt("revision") == 2);
    // A save written by the other numeric mode: a float build reads deterministic saves, a deterministic build refuses float ones.
    auto other = save;
    other.slot = "other-mode";
    other.revision = 0;
    other.numericMode = kNumericMode == NumericMode::Float ? NumericMode::Deterministic : NumericMode::Float;
    r = wait(http, a, [&](online::Done d) { a.storeSave(other, d); });
    CHECK(r.ok());
    got = false;
    a.loadSave("other-mode", [&](const online::Reply& rr, const online::CloudSave& s) { r = rr; loaded = s; got = true; });
    CHECK(pumpUntil(http, {&a}, [&] { return got; }));
    if (kDeterministicSimulation) CHECK(r.ok() && r.code == "numeric_mode" && loaded.data.empty() && loaded.numericMode == NumericMode::Float);
    else CHECK(r.ok() && r.code.empty() && loaded.data == other.data);
    r = wait(http, a, [&](online::Done d) { a.listSaves(d); });
    CHECK(r.ok() && r.data["saves"].size() == 2);
    r = wait(http, a, [&](online::Done d) { a.deleteSave("other-mode", 1, d); });
    CHECK(r.ok());

    // --- link the guest to a name; log in elsewhere with it
    const std::string name = "alex" + std::to_string(nowMs() % 100000);
    r = wait(http, a, [&](online::Done d) { a.registerAccount(name, "correct horse battery", d); });
    CHECK(r.ok() && a.session().account == accountA && !a.session().guest && a.session().name == name);
    r = wait(http, c, [&](online::Done d) { c.login(name, "wrong password!", d); });
    CHECK(r.status == 401 && r.code == "credentials" && !c.signedIn());
    r = wait(http, c, [&](online::Done d) { c.login(name, "correct horse battery", d); });
    CHECK(r.ok() && c.session().account == accountA);
    r = wait(http, c, [&](online::Done d) { c.listSaves(d); });
    CHECK(r.ok() && r.data["saves"].size() == 1);             // the guest's saves stayed with the account
    r = wait(http, again, [&](online::Done d) { again.signInGuest(deviceA, d); });
    CHECK(r.ok() && again.session().account != accountA);      // the device secret stopped being a credential
    r = wait(http, c, [&](online::Done d) { c.logout(d); });
    CHECK(r.ok() && !c.signedIn());

    // --- matchmaking: lockstep queue, same compatibility key, real allocation and tickets
    r = wait(http, b, [&](online::Done d) { b.signInGuest(online::OnlineClient::newDeviceSecret(), d); });
    CHECK(r.ok());
    const std::string compat = net::compatibilityKey("1.0.0", 3, "duel");   // "|numeric:float" in a float build
    r = wait(http, c, [&](online::Done d) { c.signInGuest(online::OnlineClient::newDeviceSecret(), d); });
    r = wait(http, c, [&](online::Done d) { c.joinQueue(queue, "1.0.0|protocol:3|map:duel|numeric:float", d); });
    CHECK(r.status == 422 && r.code == "numeric_mode");       // lockstep never runs float builds
    r = wait(http, c, [&](online::Done d) { c.joinQueue(queue, "0.9.0|protocol:3|map:duel", d); });
    CHECK(r.ok() && c.match().state == "waiting");             // another build: never grouped with a / b
    if (kDeterministicSimulation) {
        r = wait(http, a, [&](online::Done d) { a.joinQueue(queue, compat, d); });
        CHECK(r.ok() && a.match().state == "waiting");
        r = wait(http, b, [&](online::Done d) { b.joinQueue(queue, compat, d); });
        CHECK(r.ok() && b.match().state == "matched");
        r = wait(http, a, [&](online::Done d) { a.pollMatch(d); });
        CHECK(r.ok() && a.match().state == "matched" && a.match().match == b.match().match && a.match().slot != b.match().slot);
        r = wait(http, c, [&](online::Done d) { c.pollMatch(d); });
        CHECK(r.ok() && c.match().state == "waiting");
        const net::Key key = *net::keyFromHex(readFile(keyFile));
        for (auto* p : {&a, &b}) {
            auto t = p->matchTicket();
            CHECK(t && t->server == p->match().server && !t->server.empty());
            auto claims = t ? net::openTicket(key, t->sealed, net::unixMs()) : std::nullopt;
            CHECK(claims && std::to_string(claims->matchId) == p->match().match && claims->playerId == p->session().account &&
                  claims->slot == p->match().slot && claims->compatHash == net::compatibilityHash(compat));
        }
        // A game server reports the result (authority credential): team Elo, then the queue's leaderboard.
        const int winner = a.match().team;
        pack::HttpCall call;
        call.method = "POST";
        call.url = url + "/v1/match/" + a.match().match + "/result";
        call.headers = {{"Authorization", "Bearer " + authority}, {"Content-Type", "application/json"}};
        call.body = "{\"winner\":" + std::to_string(winner) + "}";
        pack::HttpReply hr;
        bool done = false;
        http.client.request(call, [&](pack::HttpReply x) { hr = std::move(x); done = true; });
        CHECK(pumpUntil(http, {}, [&] { return done; }));
        CHECK(hr.status == 200);
        r = wait(http, a, [&](online::Done d) { a.rating(queue, d); });
        CHECK(r.ok() && r.data.getInt("rating") == 1516 && r.data.getInt("games") == 1);
        r = wait(http, b, [&](online::Done d) { b.leaderboard("rating", 10, d); });
        CHECK(r.ok() && r.data["entries"].size() == 2 && r.data["entries"][size_t(0)].getStr("account") == accountA &&
              r.data["entries"][size_t(0)].getInt("score") == 1516 && r.data["me"].getInt("score") == 1484);
        // Client scores are refused unless the board allows them.
        r = wait(http, b, [&](online::Done d) { b.submitScore("rating", 99999, "cheat-1", d); });
        CHECK(r.status == 403 && r.code == "denied");
        r = wait(http, b, [&](online::Done d) { b.submitScore("arcade", 4200, "run-1", d); });
        CHECK(r.ok());
    }
    r = wait(http, c, [&](online::Done d) { c.cancelMatch(d); });
    CHECK(r.ok() && c.match().state == "cancelled");

    // --- the meta service through the same session (meta::Client over RemoteBackend)
    meta::RemoteBackend backend(b.metaTransport());
    meta::Client metaClient(backend);
    CHECK(metaClient.begin(meta::requests::view()));
    CHECK(pumpUntil(http, {&b}, [&] { backend.pump(); metaClient.pump(); return !metaClient.pending(); }));
    const auto view = metaClient.reply();
    CHECK(bool(view.result) && view.data["boards"].has("arcade"));
    std::printf("online client end to end: %s\n", failures ? "FAILED" : "ok");
}


// The `online` Lua table over OnlineHost (what game UI scripts call), against the same server.
void luaScenario(const std::string& url, const std::string& storage) {
    Http http;
    online::OnlineHostConfig cfg;
    cfg.url = url; cfg.gameId = "org.aiverse.online-test"; cfg.appVersion = "1.0.0"; cfg.protocol = 3; cfg.map = "duel";
    cfg.storageDir = storage;
    std::vector<std::string> events;
    auto alive = std::make_shared<bool>(true);
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    {
        online::OnlineHost host(cfg, http.transport());
        host.emit = [&](const char*, const Json& e) { events.push_back(e.getStr("event")); };
        host.matchSavePath = [&](const std::string& slot) { return storage + "/" + slot + ".match"; };
        online::openOnlineLua(L, host, alive);
        { std::ofstream f(storage + "/m1.match", std::ios::binary); f << "match bytes"; }
        const char* script = R"LUA(
            results = {}
            assert(online.available() and online.account() == nil)
            assert(online.compatKey() == "1.0.0|protocol:3|map:duel" or online.compatKey():find("|numeric:float", 1, true))
            online.signIn(function(r)
                results.signIn = r.ok and r.guest and r.token == nil
                local a = online.account()
                results.account = a and a.account and a.token == nil
                online.save("slot", "hello cloud", {label = "L1"}, function(s1)
                    results.save1 = s1.ok and s1.revision == 1
                    online.save("slot", "hello again", function(s2)          -- the remembered revision: no conflict
                        results.save2 = s2.ok and s2.revision == 2
                        online.load("slot", function(l)
                            results.load = l.ok and l.data == "hello again" and l.revision == 2
                            online.uploadMatch("m1", function(u)
                                results.upload = u.ok and u.slot == "match-m1"
                                online.downloadMatch("m1", function(d)
                                    results.download = d.ok
                                    online.leaderboard("rating", 5, function(b)
                                        results.board = b.ok and type(b.entries) == "table"
                                        online.queue("duel", {autoJoin = false}, function(q)
                                            results.queue = q.ok and online.match().state == "waiting"
                                            online.cancel(function(c) results.cancel = c.ok and online.match().state == "cancelled"; done = true end)
                                        end)
                                    end)
                                end)
                            end)
                        end)
                    end)
                end)
            end)
        )LUA";
        if (luaL_dostring(L, script) != LUA_OK) { std::fprintf(stderr, "lua: %s\n", lua_tostring(L, -1)); ++failures; }
        const uint64_t end = nowMs() + 20000;
        auto finished = [&] { lua_getglobal(L, "done"); const bool d = lua_toboolean(L, -1); lua_pop(L, 1); return d; };
        while (!finished() && nowMs() < end) { http.client.update(nowMs()); host.update(0.016); std::this_thread::sleep_for(std::chrono::milliseconds(2)); }
        CHECK(finished());
        for (const char* k : {"signIn", "account", "save1", "save2", "load", "upload", "download", "board", "queue", "cancel"}) {
            lua_getglobal(L, "results"); lua_getfield(L, -1, k);
            const bool ok = lua_toboolean(L, -1);
            lua_pop(L, 2);
            if (!ok) { ++failures; std::fprintf(stderr, "FAIL lua step %s\n", k); }
        }
        CHECK(!events.empty() && events[0] == "session");
        std::ifstream back(storage + "/m1.match", std::ios::binary);
        std::string bytes((std::istreambuf_iterator<char>(back)), std::istreambuf_iterator<char>());
        CHECK(bytes == "match bytes");
        // The session and the device secret persist (owner-only files): a new host is signed in at once.
        online::OnlineHost again(cfg, http.transport());
        CHECK(again.client().signedIn() && again.client().session().account == host.client().session().account);
        CHECK(again.deviceSecret() == host.deviceSecret());
        cfg.url += "/other";
        online::OnlineHost elsewhere(cfg, http.transport());
        CHECK(!elsewhere.client().signedIn());                 // a token is never sent to another server
        *alive = false;
    }
    lua_close(L);
    // game.json "online" block
    Json game = Json::parse(R"({"id":"g","version":"2.1","online":{"url":"https://play.example.com","protocol":4,"map":"m"}})");
    auto c = online::onlineConfigFromManifest(game, "/tmp/x");
    CHECK(c && c->url == "https://play.example.com" && c->protocol == 4 && c->appVersion == "2.1" && c->autoJoin);
    CHECK(!online::onlineConfigFromManifest(Json::parse(R"({"id":"g"})"), ""));
    bool threw = false;
    try { online::onlineConfigFromManifest(Json::parse(R"({"online":{"url":"http://play.example.com"}})"), ""); } catch (const std::exception&) { threw = true; }
    CHECK(threw);                                          // plain http only for localhost
    std::printf("online lua: %s\n", failures ? "FAILED" : "ok");
}

} // namespace

int main(int argc, char** argv) {
    unit();
    if (argc > 1 && std::strcmp(argv[1], "--unit") == 0) {
        std::printf("online client unit checks: %s\n", failures ? "FAILED" : "ok");
        return failures ? 1 : 0;
    }
    endToEnd(arg(argc, argv, "--url"), arg(argc, argv, "--authority"), arg(argc, argv, "--server-key-file"), arg(argc, argv, "--queue", "duel"));
    if (!arg(argc, argv, "--storage").empty()) luaScenario(arg(argc, argv, "--url"), arg(argc, argv, "--storage"));
    return failures ? 1 : 0;
}
