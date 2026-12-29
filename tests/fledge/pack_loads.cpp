// Fetching of pack chunks, keys of protected builds, folders that go into a pack (chunk_loads.fdg, key_lock.fdg, pack_folder.fdg): the results of the C++
// that they took the place of, for random input.
#include "engine/pack/Chunks.h"
#include "engine/pack/Packages.h"
#include "engine/pack/PackWriter.h"
#include "engine/pack/ProtectedKey.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
using namespace nemi::pack;
namespace fs = std::filesystem;

namespace {
uint64_t state = 88172645463325252ull, digest = 14695981039346656037ull;
int bad = 0;
fs::path root;

int64_t R(int64_t a, int64_t b) {
    state ^= state << 13, state ^= state >> 7, state ^= state << 17;
    return a + int64_t(state % uint64_t(b - a + 1));
}
void add(uint64_t v) { digest = (digest ^ v) * 1099511628211ull; }
void add(const uint8_t* p, size_t n) { for (size_t i = 0; i < n; ++i) add(p[i]); }
void add(std::string s) {
    const std::string here = root.string();
    for (size_t at; (at = s.find(here)) != std::string::npos;) s.replace(at, here.size(), "@");
    for (char& c : s) add(uint64_t(uint8_t(c == '\\' ? c = '/' : c)));
    add(s.size());
}
void check(const char* name, uint64_t want) {
    if (digest != want) std::printf("%s: 0x%016llxull\n", name, static_cast<unsigned long long>(digest)), ++bad;
    digest = 14695981039346656037ull;
}
template <size_t N> std::array<uint8_t, N> bytes() {
    std::array<uint8_t, N> out;
    for (auto& b : out) b = uint8_t(R(0, 255));
    return out;
}
std::string some(const std::vector<std::string>& parts, int64_t most) {
    std::string s;
    for (int64_t n = R(0, most); n > 0; --n) s += parts[size_t(R(0, int64_t(parts.size()) - 1))];
    return s;
}
void write(const fs::path& path, const std::string& text) {
    fs::create_directories(path.parent_path());
    std::ofstream(path, std::ios::binary) << text;
}

// A transfer that takes some rounds, and then all came, half came, wrong bytes came or it failed.
struct Played final : Download {
    std::string from, to;
    int rounds = 0, how = 0;
    mutable int asked = 0;
    bool done() const override {
        if (++asked <= rounds) return false;
        if (asked != rounds + 1 || how == 3) return true;
        std::error_code ec;
        fs::remove(to, ec);
        if (how == 4) return true;   // it is gone
        std::ifstream f(from, std::ios::binary);
        std::string all((std::istreambuf_iterator<char>(f)), {});
        if (how == 1) all.resize(all.size() / 2);
        if (how == 2) all[all.size() / 2] ^= 1;
        if (how == 5) all += "more";
        std::ofstream(to, std::ios::binary) << all;
        return true;
    }
    bool ok() const override { return how != 3; }
    uint64_t bytes() const override { return uint64_t(asked) * 1000; }
    std::string error() const override { return "played"; }
};

void loads() {
    PackWriter w;
    w.addData("start.json", "{}");
    for (int i = 0; i < 12; ++i) {
        std::string s(size_t(R(9000, 90000)), '\0');
        for (char& c : s) c = char(R(0, 255));
        w.addData("m/" + std::to_string(i) + ".ogg", s);
    }
    SplitOptions split;
    split.chunkSize = 100000;
    split.base = {"start.json"};
    SplitResult made;
    if (!w.writeSplitFiles((root / "app/content.rpak").string(), (root / "cdn").string(), {}, split, nullptr, &made)) ++bad;
    add(made.chunks.size());
    size_t ready = 0, failed = 0;
    for (int n = 0; n < 150; ++n) {
        auto pack = Pack::openFile((root / "app/content.rpak").string());
        ChunkManager m;
        const fs::path cache = root / ("cache" + std::to_string(n % 5));
        if (R(0, 3)) fs::remove_all(cache);
        if (R(0, 15)) m.setCacheDir(cache.string());
        std::vector<std::string> sources;
        for (int64_t k = R(R(0, 9) ? 1 : 0, 4); k > 0; --k) {
            const int64_t kind = R(0, 9);
            sources.push_back(kind < 6 ? "Played://" + std::to_string(R(0, 5)) + "/" : kind == 6 ? "no://{file}" : kind == 7 ? (root / "cdn").string() : kind == 8 ? "file://" + (root / "cdn").string() + "/{file}" : "none://x/{hash}/{file}?a={hash}");
        }
        m.setSources(sources);
        m.setMaxParallel(int(R(0, 4)));
        m.setVerifyBytesPerPoll(uint64_t(R(1, 200000)));
        m.registerScheme("played", [](const std::string& url, const std::string& to, std::string& error) -> std::unique_ptr<Download> {
            if (!R(0, 5)) return error = "refused " + url, nullptr;
            auto d = std::make_unique<Played>();
            d->from = (root / "cdn" / url.substr(url.rfind('/') + 1)).string(), d->to = to;
            d->how = url[9] - '0', d->rounds = int(R(0, 3));
            if (R(0, 1)) d->how = 0;
            return d;
        });
        m.registerScheme("no", [](const std::string&, const std::string&, std::string& error) -> std::unique_ptr<Download> { return error = "never", nullptr; });
        m.addPack(*pack);
        for (int round = 0; round < 40; ++round) {
            if (!R(0, 9)) m.requestAll();
            else if (!R(0, 3)) m.request(*pack, size_t(R(0, int64_t(made.chunks.size()) + 1)));
            m.poll();
            const auto p = m.progress();
            add(p.chunks), add(p.ready), add(p.active), add(p.failed), add(p.bytesTotal), add(p.bytesReady), add(p.busy);
            for (const auto& v : m.chunks()) add(v.index), add(v.bytes), add(std::string(statusName(v.status))), add(v.error), add(uint64_t(m.status(*v.pack, v.index)));
        }
        ready += m.progress().ready, failed += m.progress().failed;
        for (const auto& s : sources) add(m.url(s, *pack, 1));
        for (size_t i = 0; i < pack->size(); ++i) add(pack->ready(pack->entry(i)));
    }
    if (ready < 100 || failed < 50) std::printf("loads: %zu ready, %zu failed\n", ready, failed), ++bad;
    check("loads", 0x58debeb6ca0a226bull);
}

void keys() {
    KeyLayout layout;
    for (int n = 0; n < 300; ++n) {
        layout.share = bytes<32>();
        for (size_t i = 0; i < 32; ++i) layout.perm[i] = uint8_t(i);
        for (size_t i = 31; i > 0; --i) std::swap(layout.perm[i], layout.perm[size_t(R(0, int64_t(i)))]);
        const Key k = bytes<32>(), stored = wrapBuildKey(k, layout);
        if (unwrapBuildKey(stored, layout) != k) ++bad;
        add(stored.data(), 32), add(scrambleKey(k).data(), 32), add(keyCheck(k).data(), 8);
        std::string text(size_t(R(0, 90)), 'x');
        maskWithLayout(reinterpret_cast<uint8_t*>(text.data()), text.size(), layout);
        add(text.size()), add(reinterpret_cast<const uint8_t*>(text.data()), text.size());
        if (R(0, 1)) layout.perm[size_t(R(0, 31))] = uint8_t(R(0, 40));
        add(validKeyLayout(layout));
        const BuildId build = bytes<16>();
        const ServerGrant grant{bytes<24>(), bytes<32>()};
        add(wrapServerKey(k, build, grant.nonce, grant.wrapped).data(), 32);
        std::string json = grantJson(build, grant);
        add(json);
        for (int64_t c = R(0, 2); c > 0; --c) json[size_t(R(0, int64_t(json.size()) - 1))] = "\"a: F,0\n"[R(0, 7)];
        if (!R(0, 5)) json.resize(size_t(R(0, int64_t(json.size()))));
        if (!R(0, 5)) json = "{ \"wrapped\" :\t\"" + toHex(grant.wrapped.data(), 32) + "\", \"nonce\":\n\"" + toHex(grant.nonce.data(), R(0, 3) ? 24 : 23) + "\"}";
        ServerGrant got;
        std::string why;
        add(parseGrant(json, build, got, &why)), add(why), add(got.nonce.data(), 24), add(got.wrapped.data(), 32);
        const std::string digits = some({"0", "a", "F", "9", "f", "A", "g", "@", "`"}, R(0, 1) ? 8 : 4);
        uint8_t pair[2]{};
        if (fromHex(digits, pair, 2)) add(pair, 2);
        else add(7);
        add(validKeyServerUrl(some({"https://", "http://localhost", "http://127.0.0.1", "/", ":", "a", ".b", "\"", " ", "é"}, 4)));
    }
    for (int n = 0; n < 50; ++n)
        if (!validKeyLayout(randomKeyLayout())) std::printf("a layout is no order\n"), ++bad;
    check("keys", 0xdf371e35e06600f8ull);
}

void folders() {
    const std::vector<std::string> names = {"a", "B", ".x", "b.png", "old", "c~", "d.tmp", "w x", "e.lua", "\xd1\x81"};
    size_t files = 0;
    write(root / "linked/inside", "1");
    for (int n = 0; n < 60; ++n) {
        const fs::path dir = root / "tree";
        fs::remove_all(dir);
        fs::create_directories(dir);
        for (int64_t k = R(0, 40); k > 0; --k) {
            fs::path p = dir;
            for (int64_t d = R(1, 4); d > 0; --d) p /= names[size_t(R(0, int64_t(names.size()) - 1))];
            std::error_code ec;
            fs::create_directories(p.parent_path(), ec);
#ifndef _WIN32
            if (!ec && !R(0, 6)) { fs::create_directory_symlink(root / "linked", p, ec); continue; }
#endif
            if (!ec && !fs::exists(p, ec)) std::ofstream(p) << "1";
        }
        std::error_code ec;
        if (R(0, 1) && !fs::exists(dir / ".rpakignore", ec)) write(dir / ".rpakignore", some({"# no\n", "old/\n", "*.lua\r\n", "/a/B\n", "\n", " b* ", "\\w x\n"}, 4));
        IgnoreRules rules;
        if (!R(0, 2)) rules.add("B/");
        rules.loadFile((dir / ".rpakignore").string());
        for (const auto& p : rules.patterns()) add(p);
        PackWriter w;
        std::string error;
        const std::string from = (R(0, 9) ? dir : dir / "a").string(), prefix = R(0, 1) ? "x" : "";
        const bool links = R(0, 1) != 0;
        add(uint64_t(w.addDirectory(from, prefix, IgnoreRules{}, &error, links)));
        for (const auto& p : w.paths()) add(p), ++files;
    }
#ifndef _WIN32
    // A linked file has the name of the link (the C++ gave it the place of what it leads to).
    fs::remove_all(root / "tree");
    fs::create_directories(root / "tree");
    fs::create_symlink(root / "linked/inside", root / "tree/link");
    PackWriter with, without;
    std::string bytes;
    if (with.addDirectory((root / "tree").string(), "x", {}) != 1 || !with.readInput("x/link", bytes) || bytes != "1") std::printf("a linked file is not there\n"), ++bad;
    if (without.addDirectory((root / "tree").string(), "x", {}, nullptr, false) != 0) std::printf("a linked file is there\n"), ++bad;
#endif
    if (files < 200) std::printf("folders: only %zu files\n", files), ++bad;
    check("folders", 0x2f5a09feaf8f76b1ull);
    for (int n = 0; n < 60; ++n) {
        const fs::path home = root / "home";
        fs::remove_all(home);
        fs::create_directories(home);
        for (int64_t k = R(0, 6); k > 0; --k) {
            std::string version = some({"1.", "2.", "10.", "0.", "x"}, 2);
            if (R(0, 1)) version = std::to_string(R(0, 2)), version += "." + std::to_string(R(0, 11)) + ".";
            version += std::to_string(R(0, 9) ? R(0, 12) : 1000001);
            const fs::path at = home / "pkg" / version;
            if (R(0, 4)) write(at / "aiverse.package.json", "{}");
            else fs::create_directories(at);
        }
        add(cachedPackageDir(R(0, 9) ? "pkg" : "other", home).string());
    }
    check("packages", 0x3f873c3282f0a05aull);
}
} // namespace

int main() {
    root = fs::temp_directory_path() / ("nemi_pack_loads_" + std::to_string(uint64_t(fs::file_time_type::clock::now().time_since_epoch().count())));
    fs::create_directories(root);
    loads();
    keys();
    folders();
    fs::remove_all(root);
    std::printf(bad ? "pack_loads: %d differences\n" : "pack_loads: ok\n", bad);
    return bad != 0;
}
