// Rules for moves of files in Studio and for import settings (apps/editor/fledge/AssetMoves.h). The random part was compared with the
// C++ before the move; its digest must not change with the platform.
#include "by_order.h"
#include "apps/editor/fledge/AssetMoves.h"
#include "engine/data/Json.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <initializer_list>
#include <stdexcept>

using namespace nemi;
using fledge::AssetMove;

namespace {

uint64_t state = 1;
int any(int count) {
    state = state * 6364136223846793005ull + 1442695040888963407ull;
    return int((state >> 33) % uint64_t(count));
}
std::string one(std::initializer_list<const char*> list) { return *(list.begin() + any(int(list.size()))); }

uint64_t digest = 14695981039346656037ull;
void add(const std::string& s) {
    for (const char c : s + "\n") digest = (digest ^ uint8_t(c)) * 1099511628211ull;
}
template <class F> bool say(F f) {
    try {
        add(f());
        return true;
    } catch (const std::runtime_error& e) {
        add(e.what());
        return false;
    }
}

std::string mark(char c) { return std::string(64, c); }
std::string slot() { return ".aiverse-cache/studio-asset-trash/" + std::string(any(20) ? 24 : 23, char('a' + any(4))) + (any(9) ? "/asset" : "/asset.meta"); }
std::string live() { return "content/" + one({"a", "a/b", "a/b/c", "m.glb", "a/m.glb", "a/b/x.gltf", "p.png", "d.x/p.png"}); }
std::string wild() {
    std::string s = any(4) ? "content" : one({"", ".aiverse-cache", "a"});
    for (int n = 1 + any(3); n > 0; --n) s += "/" + one({"a", "b", "m.glb", "p.png.meta", "..", ".", "", "a b", "e ", "q.", ".h", "x\\y", "C:", "t\x01"});
    return s;
}

} // namespace

int main() {
    // A model leaves its folder for the trash and another takes its place; then the folder moves.
    const std::string trash = ".aiverse-cache/studio-asset-trash/" + std::string(24, 'a') + "/asset", other = ".aiverse-cache/studio-asset-trash/" + std::string(24, 'b') + "/asset";
    std::vector<AssetMove> chain{{"content/a", "content/z", mark('a'), true, "", "", ""},
                                 {"content/z", "content/a", mark('a'), true, "", "", ""},
                                 {"content/a/m.glb", trash, mark('1'), false, "content/a", mark('a'), mark('b')},
                                 {other, "content/a/m.glb", mark('2'), false, "content/a", mark('b'), mark('c')}};
    NEMI_TEST_CHECK(!say([&] { return std::to_string(fledge::moveTimeline(chain).times()); })); // the second move brings the first state again
    chain.erase(chain.begin(), chain.begin() + 2);
    chain.push_back({"content/a", "content/z", mark('c'), true, "", "", ""});
    const auto line = fledge::moveTimeline(chain);
    NEMI_TEST_CHECK(line.times() == 4 && line.paths.size() == 4 && line.at(3, 3) == "d" + mark('c') && line.at(3, 2).empty());

    int good = 0;
    for (int run = 0; run < 4000; ++run) {
        const std::string path = wild();
        good += say([&] { fledge::checkContentPath(path, run % 2 != 0); return path; });
        good += say([&] { fledge::checkFileName(path.substr(path.find('/') + 1)); return path; });
        const std::string from = any(2) ? live() : slot(), to = any(2) ? slot() : any(5) ? live() : wild();
        good += say([&] { fledge::checkMove(from, to, run % 3 != 0); return from; });
        std::vector<AssetMove> moves;
        for (int n = any(5); n > 0; --n) {
            const char name = char('a' + any(3));
            moves.push_back({any(3) ? live() : slot(), any(3) ? live() : slot(), any(30) ? mark(name) : "x", any(4) == 0, "", "", ""});
        }
        good += say([&] {
            std::string out;
            const auto t = fledge::moveTimeline(moves);
            for (size_t i = 0; i < t.times(); ++i)
                for (size_t k = 0; k < t.paths.size(); ++k) out += t.paths[k] + "=" + t.at(i, k) + ";";
            return out;
        });
        good += say([&] { fledge::checkReplacements(moves); return std::string("replaced"); });
        const std::vector<std::string> files{live(), wild(), slot()};
        for (const std::string& s : fledge::followedFiles(files, moves)) add(s);
        for (AssetMove& m : moves) {
            m.from = live().substr(8);
            m.to = one({"z", "z/y", "a", "w"});
        }
        good += say([&] { return fledge::movedFile(files[size_t(any(2))], moves); });
        add(std::to_string(fledge::pathsNested(files) * 2 + fledge::pathsCross(files, std::vector<std::string>{live(), live()})));
        const std::string kind = one({"texture", "model", "audio", "data"}), key = one({"compression", "mipmaps", "maxSize", "vulkanFormat", "meshCompression", "generateLODs", "quality", "other"});
        JsonRows value;
        value.add(Json::parse(one({"\"auto\"", "\"none\"", "\"astc\"", "\"low\"", "true", "null", "0", "0.5", "64", "4096", "4097", "32768", "1e3", "256.5", "[]"})));
        good += say([&] { fledge::checkImportSetting(kind, key, value); return key; });
        add(fledge::importSettings(kind));
        add(fledge::importKind("a.b/c" + one({".PNG", ".glb", ".Wav", ".", "", "/.png", ".jpegs"})));
    }
    std::printf("moves of assets: %d allowed, %016llx\n", good, static_cast<unsigned long long>(digest));
    std::fflush(stdout);
    NEMI_TEST_CHECK(digest == BY_ORDER(0x85adf523a3e6bc0dull, 0x8967b9d6ccda55f4ull));
    return 0;
}
