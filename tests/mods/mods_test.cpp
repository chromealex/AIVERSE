// Player mods (engine/mods, docs/mods.md): signatures, manifest rules, trust, order, conflicts, overlay.
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>

#include "engine/mods/Mods.h"
#include "engine/pack/Sha256.h"
#include "engine/fledge/Secrets.h"

using namespace nemi;
using namespace nemi::mods;
namespace fs = std::filesystem;

static int g_fail = 0, g_checks = 0;
#define CHECK(c) do { ++g_checks; if (!(c)) { ++g_fail; std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static std::string hex(const uint8_t* p, size_t n) { return pack::toHex(p, n); }
static std::array<uint8_t, 32> unhex32(const char* h) {
    std::array<uint8_t, 32> r{};
    for (size_t i = 0; i < 32; ++i) { unsigned v; std::sscanf(h + 2 * i, "%2x", &v); r[i] = uint8_t(v); }
    return r;
}
static std::string b64(const uint8_t* p, size_t n) {
    static const char* t = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string o;
    for (size_t i = 0; i < n; i += 3) {
        uint32_t v = uint32_t(p[i]) << 16 | (i + 1 < n ? uint32_t(p[i + 1]) << 8 : 0) | (i + 2 < n ? p[i + 2] : 0);
        o += t[v >> 18 & 63]; o += t[v >> 12 & 63];
        o += i + 1 < n ? t[v >> 6 & 63] : '='; o += i + 2 < n ? t[v & 63] : '=';
    }
    return o;
}

// RFC 8032 Ed25519 signing for the tests (the engine only verifies; authors sign with tools/mods/nemi_mod.py).
struct TestKey { std::array<uint8_t, 32> seed, pub; };
static TestKey makeKey(const std::array<uint8_t, 32>& seed) {
    return {seed, fledge::publicKeyOf(seed)};
}
static std::array<uint8_t, 64> sign(const TestKey& k, const std::string& msg) { return fledge::sign(k.seed, fledge::bytesOf(msg)); }

static bool verified(const std::array<uint8_t, 32>& key, const std::string& msg, const std::array<uint8_t, 64>& mark) {
    return fledge::isSigned(key, fledge::bytesOf(msg), mark);
}
static std::string sha(const std::string& s) { auto d = pack::sha256(s.data(), s.size()); return hex(d.data(), d.size()); }
static void put(const fs::path& p, const std::string& s) { fs::create_directories(p.parent_path()); std::ofstream(p, std::ios::binary) << s; }

static std::string signedMessage(const std::string& game, const std::string& id, const std::string& version, const std::string& digest) {
    return "aiverse-mod-1\n" + game + "\n" + id + "\n" + version + "\n" + digest;
}

struct ModFiles { std::string id; std::vector<std::pair<std::string, std::string>> files; std::string extra; std::vector<std::string> perms; };
static std::string writeMod(const fs::path& root, const ModFiles& m, const TestKey* signer = nullptr, const char* game = "demo") {
    const fs::path dir = root / m.id;
    std::string files, perms;
    for (auto& [p, c] : m.files) { put(dir / p, c); files += std::string(files.empty() ? "" : ",") + "\"" + p + "\":\"" + sha(c) + "\""; }
    for (auto& p : m.perms) perms += std::string(perms.empty() ? "" : ",") + "\"" + p + "\"";
    const std::string manifest = std::string("{\"abi\":\"aiverse-game-mod-1\",\"id\":\"") + m.id + "\",\"version\":\"1.0.0\",\"game\":{\"id\":\"" + game +
                                 "\",\"version\":\">=1.0.0 <2.0.0\"},\"permissions\":[" + perms + "],\"files\":{" + files + "}" + m.extra + "}";
    put(dir / "mod.json", manifest);
    if (signer) {
        auto s = sign(*signer, signedMessage(game, m.id, "1.0.0", sha(manifest)));
        put(dir / "mod.sig", "{\"key\":\"" + b64(signer->pub.data(), 32) + "\",\"signature\":\"" + b64(s.data(), 64) + "\"}");
    }
    return manifest;
}

static const Json& mod(const ModSet& s, const std::string& id) {
    static const Json none;
    for (auto& m : s.report()["mods"].items()) if (m.getStr("id") == id) return m;
    return none;
}
static bool wrong(const ModSet& s, const std::string& id, const std::string& why) {
    return !mod(s, id).getBool("active", true) && mod(s, id).getStr("error").find(why) != std::string::npos;
}
static bool readDisk(const fs::path& path, std::string& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), {});
    return true;
}
static Policy with(Policy p, const char* key, bool on) {
    p.game.member("mods").set(key, Json::fromBool(on));
    return p;
}
static bool conflict(const ModSet& s, const std::string& kind, const std::string& target, const std::string& winner) {
    for (auto& c : s.report()["conflicts"].items())
        if (c.getStr("kind") == kind && c.getStr("target") == target && c.getStr("winner") == winner) return true;
    return false;
}

int main(int argc, char** argv) {
    // tools/mods/test_nemi_mod.py: nemi_mods_tests --resolve MODS_FOLDER GAME_JSON -> 0 when every mod there is
    // active and trusted (the engine accepts what the author tool signed).
    if (argc == 4 && std::string(argv[1]) == "--resolve") {
        std::string game;
        readDisk(argv[3], game);
        ModSet s = resolve({Json::parse(game), {}}, {argv[2]}, "");
        std::printf("%s\n", s.report().dump(2).c_str());
        const Json& mods = s.report()["mods"];
        bool ok = mods.size() != 0;
        for (auto& m : mods.items()) ok = ok && m.getBool("active", false) && m.getStr("trust") == "trusted";
        return ok ? 0 : 1;
    }
    // SHA-512 (FIPS 180-4 "abc") and RFC 8032 Ed25519 test vectors 1 and 2.
    auto d = fledge::sha512(fledge::bytesOf("abc"));
    CHECK(hex(d.data(), 64) == "ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f");
    auto big = std::string(1000, 'a');
    d = fledge::sha512(fledge::bytesOf(big));
    CHECK(hex(d.data(), 64).substr(0, 16) == "67ba5535a46e3f86");
    {
        auto k1 = makeKey(unhex32("9d61b19deffd5a60ba844af492ec2cc44449c5697b326919703bac031cae7f60"));
        CHECK(hex(k1.pub.data(), 32) == "d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a");
        auto s1 = sign(k1, "");
        CHECK(hex(s1.data(), 64) == "e5564300c360ac729086e2cc806e828a84877f1eb8e5d974d873e065224901555fb8821590a33bacc61e39701cf9b46bd25bf5f0595bbe24655141438e7a100b");
        CHECK(verified(k1.pub, "", s1));
        auto k2 = makeKey(unhex32("4ccd089b28ff96da9db6c346ec114e0f5b8a319f35aba624da8cf6ed4fb8a6fb"));
        auto s2 = sign(k2, std::string(1, char(0x72)));
        CHECK(hex(s2.data(), 64).substr(0, 32) == "92a009a9f0d4cab8720e820b5f642540");
        CHECK(verified(k2.pub, std::string(1, char(0x72)), s2));
        CHECK(!verified(k2.pub, std::string(1, char(0x73)), s2));
        CHECK(!verified(k1.pub, std::string(1, char(0x72)), s2));
        auto bad = s2; bad[63] ^= 0x10;   // S >= L or a different S
        CHECK(!verified(k2.pub, std::string(1, char(0x72)), bad));
    }
    // Policy from game.json.
    auto author = makeKey(unhex32("0101010101010101010101010101010101010101010101010101010101010101"));
    auto stranger = makeKey(unhex32("0202020202020202020202020202020202020202020202020202020202020202"));
    const std::string gameJson = std::string(R"({"id":"demo","version":"1.3.0","mods":{"enabled":true,"sandbox":["assets","data"],"authors":[{"name":"Studio","keys":[")") +
                                 b64(author.pub.data(), 32) + R"("]}]}})";
    const Policy policy{Json::parse(gameJson), {}};
    {
        const Json p = policy.state();
        CHECK(p.getBool("enabled", false) && p.getInt("trustedAuthors") == 1 && p["sandbox"].dump(-1) == R"(["assets","data"])" && p["allow"].size() == 4);
        CHECK(!wrongPolicy(Json::parse(R"({"enabled":true,"allow":["code"]})")).empty());
        CHECK(!wrongPolicy(Json::parse(R"({"enable":true})")).empty());
        CHECK(wrongPolicy(Json::parse(R"({"enabled":true,"trust":"mods-trust.json"})")).empty());
        const Policy damaged{Json::parse(R"({"id":"demo","mods":{"enabled":true,"allow":["code"]}})"), {}};
        CHECK(!damaged.state().getStr("warning").empty() && !damaged.state().getBool("enabled", true));
        const Policy fromFile{Json::parse(R"({"id":"demo","mods":{"enabled":true,"trust":"t.json"}})"),
                              "{\"schema\":3,\"authors\":[{\"github\":\"someone\",\"keys\":[\"" + b64(author.pub.data(), 32) + "\"]}]}"};
        CHECK(fromFile.state()["authorNames"].dump(-1) == R"(["someone"])");
    }
    // Resolution on disk.
    const fs::path root = fs::temp_directory_path() / ("nemi_mods_test_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::remove_all(root);
    const fs::path game = root / "game", mods = root / "mods";
    put(game / "rules.json", R"({"types":{"tank":{"hp":100,"speed":3}},"nativeModules":[{"id":"income","config":{"amount":5}}]})");
    put(game / "models/tank.glb", "base tank");
    put(game / "game.json", gameJson);
    writeMod(mods, {"alpha", {{"files/models/tank.glb", "alpha tank"}, {"patches/rules.json", R"({"types":{"tank":{"hp":150}}})"}}, "", {"assets", "data"}});
    writeMod(mods, {"beta", {{"patches/rules.json", R"({"types":{"tank":{"hp":90,"armor":2}}})"}, {"files/maps/new.json", "{\"name\":\"new\"}"}}, "", {"data"}});
    writeMod(mods, {"gamma", {{"logic/income.twin.lua", "function tick(s) s.v.x = 1 end"}, {"files/models/tank.glb", "gamma tank"}}, "", {"logic", "assets"}}, &author);
    writeMod(mods, {"delta", {{"logic/income.twin.lua", "function tick(s) end"}}, "", {"logic"}});                    // unsigned logic: refused
    writeMod(mods, {"eps", {{"files/a.png", "x"}}, ",\"requires\":{\"missing\":\">=1.0.0\"}", {"assets"}});        // missing requirement
    writeMod(mods, {"zeta", {{"files/b.png", "x"}}, ",\"conflicts\":[\"alpha\"]", {"assets"}});                     // declared conflict
    writeMod(mods, {"eta", {{"files/c.png", "x"}}, ",\"loadBefore\":[\"alpha\"]", {"assets"}}, &stranger);          // unknown key: sandboxed
    writeMod(mods, {"theta", {{"files/d.png", "x"}}, "", {"assets"}});
    put(mods / "theta/files/d.png", "tampered");                                                                       // digest mismatch
    writeMod(mods, {"iota", {{"files/e.png", "x"}}, "", {"assets"}}, nullptr, "other-game");                          // other game
    writeMod(mods, {"kappa", {{"files/f.png", "x"}}, "", {"assets"}}, &author);
    put(mods / "kappa/mod.sig", "{\"key\":\"" + b64(author.pub.data(), 32) + "\",\"signature\":\"" + std::string(86, 'A') + "==\"}");   // bad signature
    const std::string order = R"({"schema":1,"order":["gamma","beta","alpha"]})";
    ModSet set = resolve(policy, {mods.string()}, order);
    auto active = [&](const char* id) { return mod(set, id).getBool("active", false); };
    CHECK(active("alpha") && active("beta") && active("gamma") && active("eta"));
    CHECK(wrong(set, "delta", "only to signed mods"));
    CHECK(wrong(set, "eps", "missing"));
    CHECK(wrong(set, "zeta", "conflicts"));
    CHECK(wrong(set, "theta", "SHA-256"));
    CHECK(wrong(set, "iota", "other-game"));
    CHECK(wrong(set, "kappa", "mod.sig"));
    CHECK(mod(set, "gamma").getStr("trust") == "trusted" && mod(set, "gamma").getStr("signedBy") == "Studio");
    CHECK(mod(set, "eta").getStr("trust") == "sandboxed" && mod(set, "eta")["warnings"].size() != 0);
    // Order: gamma, beta, then eta before alpha (loadBefore), alpha.
    std::vector<std::string> ids;
    for (auto& m : set.report()["mods"].items()) if (m.getBool("active", false)) ids.push_back(m.getStr("id"));
    CHECK((ids == std::vector<std::string>{"gamma", "beta", "eta", "alpha"}));
    // Conflicts: alpha replaces gamma's tank model; alpha's hp patch overlaps beta's.
    CHECK(conflict(set, "file", "models/tank.glb", "alpha"));
    CHECK(conflict(set, "key", "rules.json#/types/tank/hp", "alpha"));
    CHECK(!set.setHash().empty());
    // Overlay reads.
    FileReader base = [&](const std::string& rel, std::string& out) { return readDisk(game / rel, out); };
    std::string out;
    CHECK(set.read("models/tank.glb", base, out) && out == "alpha tank");
    CHECK(set.read("rules.json", base, out));
    {
        Json r = Json::parse(out);
        CHECK(r["types"]["tank"].getInt("hp") == 150 && r["types"]["tank"].getInt("armor") == 2 && r["types"]["tank"].getInt("speed") == 3);
        CHECK(r["nativeModules"][size_t(0)].getStr("modTwin") == "function tick(s) s.v.x = 1 end");
    }
    CHECK(set.read("maps/new.json", base, out) && Json::parse(out).getStr("name") == "new");
    CHECK(!set.read("models/other.glb", base, out));
    CHECK(set.logic().count("income") == 1);
    Json report = set.report();
    CHECK(report.getInt("active") == 4 && report["conflicts"].size() >= 2);
    CHECK(report.dump().find(root.string()) == std::string::npos);   // the report names folders, not local paths
    // The player's order changes the winner and the identity; disabling removes the mod.
    std::string order2 = R"({"order":["alpha","beta","gamma"]})";
    ModSet set2 = resolve(policy, {mods.string()}, order2);
    CHECK(set2.read("models/tank.glb", base, out) && out == "gamma tank");
    CHECK(set2.setHash() != set.setHash());
    order2 = R"({"order":["alpha","beta","gamma"],"disabled":["gamma"]})";
    ModSet set3 = resolve(policy, {mods.string()}, order2);
    CHECK(!mod(set3, "gamma").getBool("active", true) && !mod(set3, "gamma").getBool("enabled", true) && set3.logic().empty());
    // Same input, same result.
    CHECK(resolve(policy, {mods.string()}, order).setHash() == set.setHash());
    // A game that does not accept mods, or only signed mods.
    const Policy off = with(policy, "enabled", false);
    CHECK(resolve(off, {mods.string()}, order).empty());
    Policy preview = off;
    preview.always = true;
    CHECK(resolve(preview, {mods.string()}, order).setHash() == set.setHash());
    ModSet so = resolve(with(policy, "allowUnsigned", false), {mods.string()}, order);
    CHECK(so.activeCount() == 1 && mod(so, "gamma").getBool("active", false));
    // Circular load order.
    const fs::path cyc = root / "cyc";
    writeMod(cyc, {"one", {{"files/1.png", "1"}}, ",\"loadAfter\":[\"two\"]", {"assets"}});
    writeMod(cyc, {"two", {{"files/2.png", "2"}}, ",\"loadAfter\":[\"one\"]", {"assets"}});
    ModSet c = resolve(policy, {cyc.string()}, "");
    CHECK(c.empty() && wrong(c, "one", "circular"));
    // Player order file.
    const Json clean = Json::parse(cleanOrder(R"({"order":["alpha","No good"],"disabled":["gamma"]})"));
    CHECK(clean["order"].dump(-1) == R"(["alpha"])" && clean["disabled"].dump(-1) == R"(["gamma"])");
    CHECK(Json::parse(cleanOrder("garbage"))["order"].size() == 0);
    // A new mod and the list of its files.
    const fs::path fresh = root / "fresh/omega";
    put(fresh / "mod.json", newManifest("omega", "Omega", "", policy.game));
    put(fresh / "files/ui/menu.lua", "-- menu");
    put(fresh / "patches/rules.json", "{}");
    put(fresh / "README.md", "about");
    const Json listed = listFiles(fresh.string());
    CHECK(listed.getInt("files") == 3 && listed["permissions"].dump(-1) == R"(["data","ui"])" && listed.getBool("changed", false));
    CHECK(!listFiles(fresh.string()).getBool("changed", true));
    CHECK(mod(resolve(with(policy, "enabled", true), {(root / "fresh").string()}, ""), "omega").getStr("error").find("only to signed") != std::string::npos);
    put(fresh / "files/ai.lua", "x");
    try { listFiles(fresh.string()); CHECK(false); } catch (const std::runtime_error&) { CHECK(true); }
    try { newManifest("No good", "", "", policy.game); CHECK(false); } catch (const std::runtime_error&) { CHECK(true); }
    fs::remove_all(root);
    std::printf("mods_test: %d checks, %d failed\n", g_checks, g_fail);
    return g_fail ? 1 : 0;
}
