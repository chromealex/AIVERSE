// Models from a few numbers (engine/fledge/Generators.h). The recorded results are those of the C++ that it took the place
// of, built by Clang; there GCC gave other fences and trees, as the order of random numbers was left to the compiler.
#include "engine/fledge/Generators.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const std::string& what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what.c_str());
        ++failures;
    }
}

// The text without its numbers, and the sum of these: the last digit can differ, as sine and cosine do between systems.
struct Sum {
    uint32_t text = 2166136261u;
    double numbers = 0;
};
static Sum sum(const std::string& s) {
    Sum out;
    for (size_t i = 0; i < s.size();) {
        if (s[i] == '-' || (s[i] >= '0' && s[i] <= '9' && (i == 0 || s[i - 1] < 'a' || s[i - 1] > 'z'))) {
            char* end = nullptr;
            out.numbers += std::abs(std::strtod(s.c_str() + i, &end));
            i = size_t(end - s.c_str());
            out.text = (out.text ^ '0') * 16777619u;
        } else {
            out.text = (out.text ^ uint8_t(s[i++])) * 16777619u;
        }
    }
    return out;
}

constexpr float kFree = std::numeric_limits<float>::quiet_NaN();
enum Kind { Building, Room, Stairs, Fence, Tree, Bush, Rock };

// Without a style the seed chooses it.
static std::string make(Kind kind, uint64_t seed, float style = kFree, std::vector<FlatPoint> way = {}) {
    const size_t counts[] = {13, 8, 7, 5, 9, 5, 6}, styles[] = {4, 0, 4, 3, 1, 2, 1};
    std::vector<float> given(counts[kind], kFree);
    if (style == style) given[styles[kind]] = style;
    const auto settled = generatorSettings(kind, seed, true, given);
    check(settled.failure.empty() && settled.values.size() == given.size(), "settings: " + settled.failure);
    return generateModel(kind, seed, settled.values, way);
}

static void recorded(const std::string& what, const std::string& made, uint32_t text, double numbers) {
    const Sum s = sum(made);
    const bool ok = s.text == text && std::abs(s.numbers - numbers) < .02;
    if (!ok) std::fprintf(stderr, "%s: 0x%08xu, %.5f\n", what.c_str(), s.text, s.numbers);
    check(ok, what);
}

static void settings() {
    const auto drawn = generatorSettings(Rock, 5, true, std::vector<float>(6, kFree));
    std::vector<float> given(6, kFree);
    given[0] = 2;
    const auto some = generatorSettings(Rock, 5, true, given);
    check(some.values[0] == 2 && some.values[3] == drawn.values[3] && some.values[2] == drawn.values[2], "what is given changes nothing else");
    const auto usual = generatorSettings(Rock, 5, false, std::vector<float>(6, kFree));
    check(usual.values == std::vector<float>({1, 0, .06f, 4, 2, 28}), "the usual values");
    given[0] = -1;
    check(generatorSettings(Rock, 5, true, given).failure == "rock size outside [0.050000, 30.000000]", "a value outside its limits");
    check(!generatorSettings(Rock, 5, true, {}).failure.empty() && !generatorSettings(9, 5, true, given).failure.empty(), "wrong lists are refused");
    check(generateModel(9, 1, given).empty() && generateModel(Rock, 1, {}).empty(), "nothing is made from wrong lists");
    check(generatorVariant(77, 0) == 77 && generatorVariant(77, 1) != generatorVariant(77, 2) && generatorVariant(77, 3) <= 0x7fffffff, "seeds of variants");
    const std::string kinds = generatorKinds();
    size_t at = 0;
    for (const char* name : {"building", "room", "stairs", "fence", "tree", "bush", "rock"}) {
        at = kinds.find("{\"id\":\"" + std::string(name) + "\"", at);
        check(at != std::string::npos, std::string("the kinds have ") + name);
    }
}

int main() {
    recorded("building 0", make(Building, 7, 0), 0xb5de1697u, 2487.26147);
    recorded("building 1", make(Building, 8, 1), 0x143bb531u, 1161.66292);
    recorded("building 2", make(Building, 9, 2), 0xe077dbd9u, 1176.49633);
    recorded("building 3", make(Building, 10, 3), 0xff83c347u, 4846.42989);
    recorded("room 0", make(Room, 7, kFree), 0xf547bdfbu, 400.91658);
    recorded("stairs 0", make(Stairs, 7, 0), 0xb97b4d90u, 286.59839);
    recorded("stairs 1", make(Stairs, 8, 1), 0xeb66e5b4u, 570.54972);
    recorded("stairs 2", make(Stairs, 9, 2), 0x7cf04513u, 199.93977);
    recorded("stairs 3", make(Stairs, 10, 3), 0xc1a80606u, 403.96093);
    recorded("fence 0", make(Fence, 7, 0), 0xa8268412u, 753.74715);
    recorded("fence 1", make(Fence, 8, 1), 0x8a1bb6ccu, 89.43768);
    recorded("fence 2", make(Fence, 9, 2), 0x0aa17c3cu, 519.99735);
    recorded("fence 3", make(Fence, 10, 3), 0x8402cb64u, 676.89653);
    recorded("tree 0", make(Tree, 7, 0), 0x3ddb2f6fu, 7060.63599);
    recorded("tree 1", make(Tree, 8, 1), 0x6a6ca06fu, 3701374.63664);
    recorded("tree 2", make(Tree, 9, 2), 0x7a49ad53u, 1963445.40396);
    recorded("tree 3", make(Tree, 10, 3), 0x2d18e580u, 14315.62569);
    recorded("bush 0", make(Bush, 7, 0), 0xa5863a0bu, 180.30008);
    recorded("bush 1", make(Bush, 8, 1), 0x27c2ed92u, 2096729.93113);
    recorded("rock 0", make(Rock, 7, 0), 0xaa78a55fu, 924446.88438);
    recorded("rock 1", make(Rock, 8, 1), 0x82680e51u, 641861.46961);
    recorded("rock 2", make(Rock, 9, 2), 0xaa78a55fu, 359006.16058);
    recorded("rock 3", make(Rock, 10, 3), 0xaf9dd518u, 3123630.64472);
    recorded("fence along a path", make(Fence, 5, 0, {{0, 0}, {6, 0}, {6, 4}}), 0x434660dcu, 1072.76874);
    check(make(Tree, 11) == make(Tree, 11) && make(Tree, 11) != make(Tree, 12), "the seed decides");
    settings();
    std::printf("generators: %s\n", failures ? "FAILED" : "OK");
    return failures ? 1 : 0;
}
