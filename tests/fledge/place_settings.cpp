// The settings of a place that its server reads from the scene (PlaceSettings.h): what is not said, what is, and which key is at fault.
#include "engine/fledge/PlaceSettings.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <string>

using namespace nemi;
namespace place = fledge::place;

namespace {
std::string fault(const char* text) {
    const Json scene = Json::parse(text);
    try {
        (void)place::settings(scene);
        (void)place::delivery(scene, 60);
    } catch (const JsonError& e) { return e.what(); }
    return {};
}
} // namespace

int main() {
    const std::vector<float> plain{200, -40, .8f, .8f, .8f, 2, 3, 20, 4000, 6, 1.2f, 1.1f, 400, 18, 0, 0, 1, 0, 0, 1, 0};
    for (const char* text : {"{}", "{\"bodies\":[1,{}]}", "{\"place\":null}", "{\"place\":{}}", "{\"place\":{\"spawnBox\":7}}"}) NEMI_TEST_CHECK(place::settings(Json::parse(text)) == plain);
    const auto all = place::settings(Json::parse(R"({"place":{"relevance":50.5,"killY":-3,"bodyPredictionRadius":25,"spawns":[[1,2,3],[-1000,0.1,1e2]],
        "spawnBox":{"size":[0.05,1,10],"perSecond":0,"burst":1.5,"maxPerPlayer":9.9,"maxBodies":65000},
        "push":{"lagCompensationMs":250,"speed":50,"radius":0.11,"reach":0,"maxMass":100000,"cooldownTicks":1.9},
        "movers":[{"body":"door \"a\"","offset":[0,3,0]},{"body":"b","offset":[1,0,0],"period":0.5}]}})"));
    const std::vector<float> want{50.5f, -3, .05f, 1, 10, 0, 1.5f, 9, 65000, 50, .11f, 0, 100000, 1, 250, 25, 2, 2, 1, 2, 3, -1000, .1f, 100, 0, 3, 0, 8, 1, 0, 0, .5f};
    NEMI_TEST_CHECK(all == want);

    const std::array<int, 3> none{-1, -1, -1}, some{30, -1, 512};
    NEMI_TEST_CHECK(place::delivery(Json::parse("{\"place\":{}}"), 60) == none);
    NEMI_TEST_CHECK(place::delivery(Json::parse("{\"network\":{\"maxSnapshotBytes\":512,\"snapshotRate\":120}}"), 30) == some);

    const char* faults[][2] = {
        {"{\"place\":[]}", "place: \"place\" must be an object"},
        {"{\"place\":{\"relevance\":\"9\"}}", "place: relevance must be a number in [1.000000, 10000.000000]"},
        {"{\"place\":{\"bodyPredictionRadius\":2.5}}", "place: bodyPredictionRadius must be an integer in [0, 25]"},
        {"{\"place\":{\"spawns\":[]}}", "place: spawns must be an array of 1..256 points"},
        {"{\"place\":{\"spawns\":[[0,1,0],[0,1]]}}", "place: spawns[1] must be an array of three numbers"},
        {"{\"place\":{\"spawns\":[[0,1001,0]]}}", "place: spawns[0] out of range"},
        {"{\"place\":{\"spawnBox\":{\"size\":[0.04,1,1]}}}", "place: spawnBox.size must be 0.05..10"},
        {"{\"place\":{\"push\":null}}", "place: place.push must be an object"},
        {"{\"place\":{\"push\":{\"radius\":0}}}", "place: radius must be a number in [0.100000, 10.000000]"},
        {"{\"place\":{\"movers\":{}}}", "place: movers must be an array of at most 256 objects"},
        {"{\"place\":{\"movers\":[{}]}}", "place: movers[0].body must name a kinematic body"},
        {"{\"place\":{\"movers\":[{\"body\":\"a\"}]}}", "place: movers[0].offset must be an array of three numbers"},
        {"{\"network\":3}", "place: network must be an object"},
        {"{\"network\":{\"snapshotRate\":0}}", "place: network.snapshotRate must be an integer in [1, 120]"},
        {"{\"network\":{\"speed\":1}}", "place: unknown network property"},
    };
    for (const auto& [text, said] : faults) {
        const auto got = fault(text);
        if (got != said) std::fprintf(stderr, "%s\n  %s\n  %s\n", text, got.c_str(), said);
        NEMI_TEST_CHECK(got == said);
    }
    std::puts("ok");
}
