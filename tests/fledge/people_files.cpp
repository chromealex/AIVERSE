// The files of an imported person (people_files.fdg): what is taken, what is refused and what is written are the same as in the C++ before.
#include "engine/character/vivid/HumanImport.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>

using namespace nemi;
using namespace nemi::vivid;
namespace {
struct Dice {
    uint64_t s = 5;
    uint32_t next(uint32_t n) {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t(s >> 33) % n;
    }
};
uint64_t hash = 14695981039346656037ull;
void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) hash = (hash ^ static_cast<const unsigned char*>(data)[i]) * 1099511628211ull;
}
void add(const std::string& t) { add(t.c_str(), t.size() + 1); }

const char* const kValues[] = {"0", "1", "0.5", "-1", "2.5", "4", "5", "\"\"", "\"a.glb\"", "\"../a\"", "\"/a\"", "\"a:b\"", "\"f\"", "\"jawOpen\"", "\"skin\"", "null", "true",
                               "[]", "{}", "[1,2,3]", "[1,2]", "[0.5,-3,10]", "[0,0,11]", "4294967296", "\"two\\nlines\""};
// Changes, removes or adds one value anywhere.
void change(Json& j, Dice& dice) {
    if (j.isArray() && j.size() > 0 && dice.next(4) != 0) return change(j.at(dice.next(uint32_t(j.size()))), dice);
    if (j.isObject() && j.size() > 0) {
        const uint32_t k = dice.next(uint32_t(j.members().size()));
        const std::string key = j.members()[k].first;
        if (dice.next(3) != 0 && (j[key].isArray() || j[key].isObject())) return change(j.member(key), dice);
        if (dice.next(25) == 0) j.set("other", Json::string("x"));
        if (dice.next(6) == 0) {
            Json less = Json::object();
            for (const auto& [name, value] : j.members())
                if (name != key) less.set(name, value);
            j = less;
            return;
        }
        j.set(key, Json::parse(kValues[dice.next(std::size(kValues))]));
        return;
    }
    j = Json::parse(kValues[dice.next(std::size(kValues))]);
}
const char* const kManifest = R"({"version":1,"model":"a/b.glb","dna":"dna.json","morphs":"m.json","appearance":"look.json","authoredHair":true,"scalpColliderMesh":"Scalp",
"facialLods":[{"mesh":"f1","sourceMesh":"f","mapping":"m1.json"},{"mesh":"f2","sourceMesh":"f","mapping":"m2.json"}],
"routes":[{"channel":"jawOpen","target":"jaw","gain":0.75},{"channel":"mouthSmileLeft","target":"smile"},{"channel":"browInnerUp","target":"brow","gain":1.2345678}],
"materials":{"Skin":"skin","Eye":"iris","Lash":"eyelash","Aaa":"teeth"}})";
const char* const kMorphs = R"({"version":1,"vertices":5,"targets":[{"name":"jaw","deltas":[{"vertex":0,"position":[0,1,0.123456789]},{"vertex":3,"normal":[1,0,0],"tangent":[0.1,0.2,0.3]}]},
{"deltas":[{"vertex":4,"position":[0.5,-3,10]},{"vertex":1,"position":[1,1,1],"normal":[0,1,0]}],"name":"smile"},{"name":"still","deltas":[]}]})";
} // namespace

int main(int argc, char**) {
    Dice dice;
    int good = 0, shapes = 0;
    for (int round = 0; round < 20000; ++round) {
        Json j = Json::parse(kManifest);
        for (uint32_t n = dice.next(3); n > 0; --n) change(j, dice);
        try {
            add(HumanImportManifest::fromJson(j).toJson().dump(-1));
            ++good;
        } catch (const std::exception&) {
            add("wrong");
        }
    }
    for (int round = 0; round < 20000; ++round) {
        Json j = Json::parse(kMorphs);
        for (uint32_t n = dice.next(3); n > 0; --n) change(j, dice);
        try {
            const SparseMorphLibrary all = parseHumanMorphs(j, 5);
            for (size_t i = 0; i < all.targets(); ++i) add(std::string(all.targetName(i)));
            add(all.gpuDeltas().data(), all.gpuDeltas().size_bytes());
            add(all.gpuRanges().data(), all.gpuRanges().size_bytes());
            ++shapes;
        } catch (const std::exception&) {
            add("wrong");
        }
    }
    std::printf("people_files: %d and %d of 20000 good, %016llx\n", good, shapes, (unsigned long long)hash);
    if (argc > 1) {
        const auto time = [](const char* name, int n, const std::function<void()>& f) {
            const auto from = std::chrono::steady_clock::now();
            for (int i = 0; i < n; ++i) f();
            std::printf("  %s %.2f us\n", name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
        };
        const Json j = Json::parse(kManifest);
        const HumanImportManifest m = HumanImportManifest::fromJson(j);
        time("check", 5000, [&] { m.validate(); });
        time("read", 5000, [&] { (void)HumanImportManifest::fromJson(j); });
        time("write", 5000, [&] { (void)m.toJson(); });
        std::string big = R"({"version":1,"vertices":50000,"targets":[)";
        for (int t = 0; t < 20; ++t) {
            big += std::string(t ? "," : "") + R"({"name":"t)" + std::to_string(t) + R"(","deltas":[)";
            for (int i = 0; i < 5000; ++i)
                big += std::string(i ? "," : "") + R"({"vertex":)" + std::to_string(i * 7) + R"(,"position":[0.)" + std::to_string(1000 + i) + R"(,-0.25,0.0312],"normal":[0,0.5,0.125]})";
            big += "]}";
        }
        big += "]}";
        time("100000 offsets of shapes", 3, [&] { (void)parseHumanMorphs(Json::parse(big), 50000); });
    }
    return hash == 0x05427ac8778684b7ull || argc > 1 ? 0 : 1;
}
