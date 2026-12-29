// Content packs (engine/pack, contents by engine/fledge/pack_file.fdg): what is written comes back, damaged files are refused,
// and the bytes are those that the C++ writer gave.
#include "engine/pack/PackWriter.h"
#include "engine/pack/Sha256.h"
#include <algorithm>
#include <cstdio>
#include <map>
#include <random>
using namespace nemi::pack;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (ok) return;
    if (++failures < 20) std::fprintf(stderr, "FAIL: %s\n", what);
}

static std::mt19937_64 rng;
static size_t any(size_t n) { return size_t(rng() % n); }

static std::string someName() {
    static const char* parts[] = {"a", "B", "b", "Data", "data", "ui", "x.png", "y.OGG", "tex", "m.lua", ".", "", "снег", "a b"};
    std::string s;
    for (size_t i = 0, n = 1 + any(4); i < n; ++i) {
        const std::string part = parts[any(std::size(parts))];   // on its own: compilers differ in which side of a + comes first
        s += (i ? any(6) ? "/" : "\\" : "") + part;
    }
    return s + std::to_string(any(30));
}

static std::string someBytes() {
    std::string s(any(4) ? any(5000) : any(70), '\0');
    const size_t letters = 1 + any(3) * any(127);
    for (char& c : s) c = char(any(letters));
    return s;
}

static std::string somePattern() {
    std::string s = someName();
    for (char& c : s)
        if (!any(4)) c = any(3) ? '*' : '?';
    return s;
}

static void damaged(const std::string& good, const Key& key) {
    for (int k = 0; k < 6; ++k) {
        std::string bad = good;
        if (any(2)) bad.resize(any(bad.size()));
        else bad[any(kHeaderSize)] ^= char(1 << any(8));
        std::string error, data;
        const auto pack = Pack::open(memorySource(bad), &key, &error);
        check(pack || !error.empty(), "a refused pack has a reason");
        for (size_t i = 0; pack && i < pack->size(); ++i) (void)pack->read(pack->entry(i), data, true);
    }
}

static void round(Sha256& all) {
    PackWriter writer;
    std::map<std::string, std::string> files;
    for (size_t i = 0, n = any(25); i < n; ++i) {
        const std::string path = someName();
        std::string data = !files.empty() && !any(4) ? files.begin()->second : someBytes();
        const bool fresh = !normalizePath(path).empty() && !files.count(normalizePath(path));
        check(writer.addData(path, data) == fresh, "a path is there once");
        if (fresh) files[normalizePath(path)] = std::move(data);
    }
    WriteOptions how;
    how.level = 1 + int(any(9));
    how.compress = any(5) != 0;
    for (size_t k = any(3); k--;) how.levelRules.push_back({somePattern(), int(any(6))});
    how.encrypt = any(3) == 0;
    for (uint8_t& b : how.key) b = uint8_t(any(256));
    SplitOptions split;
    split.chunkSize = 6000 + any(9000);
    split.fillBase = any(2);
    split.baseSize = split.fillBase ? 3000 + any(9000) : 0;
    for (size_t k = any(4); k--;) split.priority.push_back(somePattern());

    std::string base, error;
    std::vector<std::string> chunks;
    WriteStats stats;
    check(writer.writeSplit(base, chunks, how, split, &stats, nullptr, &error), "a pack is written");
    all.update(base.data(), base.size());
    for (const std::string& c : chunks) all.update(c.data(), c.size());
    const std::string report = sizeReport(stats, 5);
    all.update(report.data(), report.size());

    const auto pack = Pack::open(memorySource(base), &how.key, &error);
    check(pack && pack->size() == files.size() && pack->chunks().size() == chunks.size(), "the pack opens");
    if (!pack) return;
    for (size_t i = 0; i < chunks.size(); ++i) {
        check(!pack->attachChunk(i + 1, memorySource(chunks[i] + "x")), "a chunk of another size is refused");
        check(pack->attachChunk(i + 1, memorySource(chunks[i])), "a chunk is attached");
    }
    for (const auto& [path, data] : files) {
        std::string got;
        check(pack->read(path, got, true) && got == data, "a file comes back");
    }
    if (how.encrypt) check(!Pack::open(memorySource(base)), "a sealed pack needs its key");
    damaged(base, how.key);
}

int main() {
    Sha256 all;
    for (unsigned i = 0; i < 400; ++i) {
        rng.seed(i);
        round(all);
    }
    const auto digest = all.finish();
    const std::string hex = toHex(digest.data(), digest.size());
    if (hex != "2c9aa7d18e4fb40b3efe2f2deec93799c619425faee41f3e477d8d3427b21736") {
        ++failures;
        std::fprintf(stderr, "FAIL: other bytes than before: %s\n", hex.c_str());
    }
    check(globMatch("*.lua", "a/b.lua") && globMatch("a*c?", "abbcd") && !globMatch("a?", "a") && globMatch("*", "*a"), "patterns");
    IgnoreRules rules;
    rules.add(" build/ \r");
    rules.add("/data/*.txt");
    check(rules.ignored("x/build", true) && !rules.ignored("x/build", false) && rules.ignored("data/a.txt", false) &&
          !rules.ignored("b/a.txt", false) && rules.ignored("a/.git", true) && rules.ignored("a.rpak", false), "rules of what to leave out");
    check(formatBytes(12) == "12 B" && formatBytes(1536) == "1.5 KB" && formatBytes(3221225472ull) == "3.00 GB", "sizes in words");
    return failures ? 1 : 0;
}
