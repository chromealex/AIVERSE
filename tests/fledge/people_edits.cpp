// What somebody changes on a digital person by hand (people_edits.fdg) against the C++ before: files of weights, joints, ways and shapes that
// are spoilt in all places, lists of changes, steps back and forth. Texts of errors count too.
#include "engine/character/vivid/HumanCreatorWorkbench.h"
#include "engine/character/vivid/MorphAuthoring.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>

using namespace nemi;
using namespace nemi::vivid;
namespace {
struct Digest {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull; }
    void add(const std::string& s) { add(uint64_t(s.size())); for (const char c : s) add(uint64_t(uint8_t(c))); }
    void add(const Json& j) { add(j.dump()); }
};
struct Dice {
    std::mt19937_64 g;
    int in(int low, int high) { return low + int(g() % uint64_t(high - low + 1)); }
    template <class T, size_t N> const T& of(const T (&list)[N]) { return list[size_t(in(0, int(N) - 1))]; }
};
int failures = 0;
void check(const char* name, const Digest& d, uint64_t before, int good, int wrong) {
    std::printf("%s %s: 0x%016llx (%d good, %d wrong)\n", d.h == before ? "ok" : "DIFFERS", name, (unsigned long long)d.h, good, wrong);
    failures += d.h != before;
}

Json any(Dice& dice) {
    static const std::string long_name = "\"" + std::string(129, 'n') + "\"", just = "\"" + std::string(128, 'n') + "\"";
    static const char* const some[] = {"0", "1", "2", "7", "-1", "0.5", "0.05", "-0.25", "1.0000001", "4", "4.0001", "1e3", "-0.0", "1.5", "4294967295", "4294967296", "99999999999999999999",
                                       "true", "false", "null", "\"\"", "\"a\\nb\"", "\"a\\rb\"", "\"headBone\"", "\"jawOpen\"", "\"warm\"", "\"\\u00e9\\\"\"", "[]", "[1,2,3]",
                                       "[0,0,0]", "[0.1,-0.2,0.3]", "[1,\"a\",3]", "[0.1,0.2]", "[2,0,0]", "{}", "[{}]", "{\"a\":1,\"b\":2,\"c\":3}", "{\"skin.melanin\":0.5}", "[0.2,0.4,0.6]", long_name.c_str(), just.c_str()};
    return Json::parse(dice.of(some));
}
void change(Json& j, Dice& dice) {
    if (j.isObject() && j.size()) {
        std::vector<std::string> names;
        for (const auto& [name, value] : j.members()) names.push_back(name);
        const std::string name = names[size_t(dice.in(0, int(names.size()) - 1))];
        const int what = dice.in(0, 9);
        if (what < 6) {
            Json child = j[name];
            change(child, dice), j.set(name, child);
        } else if (what < 8) j.set(name, any(dice));
        else {
            Json less = Json::object();
            for (const auto& [n, v] : j.members()) if (n != name) less.set(n, v);
            j = less;
        }
    } else if (j.isArray() && j.size()) {
        const size_t at = size_t(dice.in(0, int(j.size()) - 1));
        const int what = dice.in(0, 9);
        if (what < 7) {
            Json child = j[at];
            change(child, dice), j.at(at) = child;
        } else if (what < 8) j.at(at) = any(dice);
        else j.push(Json(j[at])); // twice the same
    } else j = any(dice);
}

Json weights(Dice& dice) {
    Json list = Json::array();
    for (int n = dice.in(0, 6); n > 0; --n) {
        Json e = Json::object();
        e.set("vertex", Json::number(int64_t(dice.in(0, 40))));
        e.set("joint", Json::string("joint" + std::to_string(dice.in(0, 5))));
        e.set("weight", Json::number(dice.in(0, 1000003) / 1000003.0, dice.in(1, 12)));
        list.push(e);
    }
    Json j = Json::object();
    j.set("version", Json::number(int64_t(1))), j.set("edits", list);
    return j;
}
Json three(Dice& dice) {
    Json by = Json::array();
    for (int k = 0; k < 3; ++k) by.push(Json::number(dice.in(0, 3) ? dice.in(-1000003, 1000003) / 1000003.0 : 0.0, dice.in(1, 12)));
    return by;
}
Json joints(Dice& dice) {
    Json list = Json::array();
    for (int n = dice.in(0, 6); n > 0; --n) {
        Json e = Json::object();
        e.set("node", Json::string("joint" + std::to_string(dice.in(0, 9)))), e.set("translation", dice.in(0, 5) ? three(dice) : Json::parse("[0,0,0]"));
        list.push(e);
    }
    Json j = Json::object();
    j.set("version", Json::number(int64_t(1))), j.set("offsets", list);
    return j;
}
Json ways(Dice& dice) {
    Json list = Json::array();
    for (int n = dice.in(0, 6); n > 0; --n) {
        Json e = Json::object();
        e.set("channel", Json::string(dice.in(0, 30) ? std::string(channelName(Channel(dice.in(0, 51)))) : "nobody"));
        e.set("target", Json::string("shape" + std::to_string(dice.in(0, 9)))), e.set("gain", Json::number(dice.in(0, 4000) / 999.9, 9));
        list.push(e);
    }
    return list;
}

template <class Do> void tried(Digest& d, int& good, int& wrong, Do work) {
    try {
        work(), ++good;
    } catch (const std::exception& e) {
        d.add(std::string(e.what())), ++wrong;
        d.add(uint64_t(dynamic_cast<const JsonError*>(&e) ? 2 : dynamic_cast<const std::invalid_argument*>(&e) ? 1 : 0));
    }
}
} // namespace

int main() {
    const auto start = std::chrono::steady_clock::now();
    auto time = [&, last = start](const char* what) mutable -> void {
        const auto now = std::chrono::steady_clock::now();
        if (std::getenv("TIMES")) std::printf("  %s: %.1f ms\n", what, std::chrono::duration<double, std::milli>(now - last).count());
        last = std::chrono::steady_clock::now();
    };
    {
        Digest d;
        d.add(HumanCreatorWorkbench::schema());
        for (const char* name : {"", "a", "A-z_9", "a.b", "a b", "\xc3\xa9", "..", "x/y"}) d.add(uint64_t(validHumanCreatorName(name)));
        d.add(uint64_t(validHumanCreatorName(std::string(64, 'a')))), d.add(uint64_t(validHumanCreatorName(std::string(65, 'a'))));
        check("window", d, 0x6dd867adcad2a607ull, 1, 0);
    }
    {
        Digest d;
        int good = 0, wrong = 0;
        for (int seed = 0; seed < 30000; ++seed) {
            Dice dice{std::mt19937_64(uint64_t(seed))};
            Json j = seed % 2 ? weights(dice) : joints(dice);
            for (int k = dice.in(0, 3); k > 0; --k) change(j, dice);
            tried(d, good, wrong, [&] { d.add(seed % 2 ? SkinWeightAuthoring::fromJson(j).toJson() : RigAuthoring::fromJson(j).toJson()); });
        }
        check("files", d, 0x99f8bc7c26950219ull, good, wrong);
        time("files");
    }
    {
        Digest d;
        int good = 0, wrong = 0;
        for (int seed = 0; seed < 3000; ++seed) {
            Dice dice{std::mt19937_64(uint64_t(seed))};
            HumanCreatorWorkbench human;
            Json j = human.toDocument();
            j.set("rigCorrections", joints(dice)), j.set("skinWeights", weights(dice)), j.set("routes", ways(dice));
            for (int k = dice.in(0, 2); k > 0; --k) change(j, dice);
            std::string error;
            const bool ok = human.loadDocument(j, &error);
            (ok ? good : wrong)++;
            d.add(error), d.add(human.toDocument()), d.add(human.revision());
        }
        check("documents", d, 0xe0fde25c9b2313feull, good, wrong);
        time("documents");
    }
    {
        Digest d;
        int good = 0, wrong = 0;
        static const char* const keys[] = {"skin.melanin", "eyes.pupil", "groom.guideCount", "anatomy.jawWidth", "expressionRest.3", "expressionRest.51", "expressionRest.52", "expressionRest.",
                                           "rig.headBone", "displayName", "seed", "skin.nothing", "skin", "groom.color", "rig.optionalBones"};
        HumanCreatorWorkbench human;
        for (int seed = 0; seed < 12000; ++seed) {
            Dice dice{std::mt19937_64(uint64_t(seed))};
            if (seed % 400 == 0) human = {};
            Json j = Json::object();
            if (!dice.in(0, 5)) j.set("preset", Json::string(dice.in(0, 5) ? "warm" : "none"));
            if (!dice.in(0, 1)) {
                Json set = Json::object();
                for (int k = dice.in(0, 3); k > 0; --k) {
                    const char* key = dice.of(keys);
                    set.set(key, dice.in(0, 2) ? Json::number(dice.in(0, 100) / 100.0, 6) : any(dice));
                }
                j.set("set", set);
            }
            if (!dice.in(0, 2)) j.set("routes", ways(dice));
            if (!dice.in(0, 2)) j.set("rig", joints(dice)["offsets"]);
            if (!dice.in(0, 2)) {
                Json skin = weights(dice)["edits"];
                for (size_t k = 0; k < skin.size(); ++k) if (!dice.in(0, 4)) skin.at(k).set("erase", Json::fromBool(true));
                j.set("skin", skin);
            }
            for (int k = dice.in(0, 5) - 3; k > 0; --k) change(j, dice);
            tried(d, good, wrong, [&] { d.add(uint64_t(applyHumanCreatorEdit(human, j))); });
            for (int k = dice.in(0, 6); k > 0; --k) switch (dice.in(0, 5)) {
                case 0: d.add(uint64_t(human.undo())); break;
                case 1: d.add(uint64_t(human.redo())); break;
                case 2: d.add(uint64_t(human.rigUndo())); break;
                case 3: d.add(uint64_t(human.rigRedo())); break;
                case 4: d.add(uint64_t(human.skinUndo())); break;
                default: d.add(uint64_t(human.skinRedo()));
            }
            d.add(human.toDocument()), d.add(human.revision());
        }
        check("changes", d, 0xf8a81c9a7ed5928cull, good, wrong);
        time("changes");
    }
    {
        Digest d;
        int good = 0, wrong = 0;
        for (int seed = 0; seed < 600; ++seed) {
            Dice dice{std::mt19937_64(uint64_t(seed))};
            const uint32_t vertices = uint32_t(dice.in(4, 60));
            auto author = MorphAuthoring::fromCompiled(SparseMorphLibrary::compile(vertices, {}));
            for (int k = dice.in(1, 60); k > 0; --k) {
                const int what = dice.in(0, 11);
                const std::string name = "shape \"" + std::to_string(dice.in(0, 9));
                const size_t shape = size_t(dice.in(0, 5));
                const uint32_t vertex = uint32_t(dice.in(0, int(vertices)));
                const MorphVec3 by{float(dice.in(-100000, 100000)) / 77777.0f, float(dice.in(0, 2)) / 3.0f, float(dice.in(-9, 9)) * 1.3e-5f};
                if (what < 3) d.add(uint64_t(author.addTarget(name)));
                else if (what < 8) d.add(uint64_t(author.setPosition(shape, vertex, dice.in(0, 4) ? by : MorphVec3{})));
                else if (what < 9) d.add(uint64_t(author.removeTarget(shape)));
                else if (what < 11) d.add(uint64_t(author.undo()));
                else d.add(uint64_t(author.redo()));
            }
            tried(d, good, wrong, [&] { d.add(author.toJson(size_t(dice.in(0, 5) ? int(vertices) : dice.in(0, int(vertices) + 1)))); });
        }
        check("shapes", d, 0x1ea1732222a593dbull, good, wrong);
        time("shapes");
    }
    if (std::getenv("TIMES")) { // files as big as they come
        Json list = Json::array();
        for (int i = 0; i < 65536; ++i) {
            Json e = Json::object();
            e.set("vertex", Json::number(int64_t(i * 3))), e.set("joint", Json::string("clavicle_l")), e.set("weight", Json::number(i / 65536.0, 9));
            list.push(e);
        }
        Json j = Json::object();
        j.set("version", Json::number(int64_t(1))), j.set("edits", list);
        time("(made)");
        const auto read = SkinWeightAuthoring::fromJson(j);
        time("65536 weights read");
        const Json out = read.toJson();
        time("65536 weights written");
        std::printf("%zu\n", out["edits"].size());
    }
    return failures;
}
