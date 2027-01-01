// Graphs of effects (engine/fledge/effect_graph.fdg): the effects and errors of a random generator's graphs, next to those of the C++ that
// was here before. A line of tests/data/effects/graphs.txt has a graph, its overrides and the effect or the errors, with tabs between them.
#include "engine/fx/fledge/EffectGraph.h"
#include "engine/fx/SpectraDataInterfaces.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <fstream>

using namespace nemi;

int main() {
    std::ifstream file(EFFECT_DATA "/graphs.txt", std::ios::binary);
    int graphs = 0, effects = 0, faults = 0;
    for (std::string line; std::getline(file, line); ++graphs) {
        const size_t a = line.find('\t'), b = line.find('\t', a + 1);
        std::string got;
        std::vector<std::string> errors;
        if (fledge::effectOfGraph(Json::parse(line.substr(0, a)), Json::parse(line.substr(a + 1, b - a - 1)), got, errors)) ++effects;
        for (const auto& error : errors) got += (got.empty() ? "" : "\\n") + error;
        if (got != line.substr(b + 1) && ++faults < 5) std::printf("line %d\n want %s\n got  %s\n", graphs + 1, line.c_str() + b + 1, got.c_str());
    }
    std::printf("%d graphs, %d effects\n", graphs, effects);
    NEMI_TEST_CHECK(faults == 0 && effects >= 30 && graphs > 2 * effects);

    NEMI_TEST_CHECK(fledge::graphName("fire-2", true) && !fledge::graphName("fire-2", false) && !fledge::graphName("../a", true));

    const Json nodes = fledge::graphNodes();
    NEMI_TEST_CHECK(nodes["nodes"].size() == 79 && nodes["nodes"][size_t(7)]["fields"].size() == 6);
    Json graph = nodes["newGraph"];
    std::string error;
    const auto edit = [&](const char* action, const char* args) { return fledge::editGraph(graph, action, Json::parse(args), error); };
    NEMI_TEST_CHECK(edit("add", R"({"type":"ParticleProgramModule"})") && graph["nodes"][size_t(3)].getStr("id") == "node1");
    NEMI_TEST_CHECK(edit("connect", R"({"from":"init","to":"node1"})") && edit("connect", R"({"from":"node1","to":"out"})"));
    NEMI_TEST_CHECK(edit("setProperty", R"({"node":"node1","property":"update.0.value","value":2})"));
    NEMI_TEST_CHECK(graph["nodes"][size_t(3)]["properties"]["update"][size_t(0)].getInt("value") == 2 && graph["links"].size() == 3);
    const Json before = graph;
    NEMI_TEST_CHECK(!edit("setProperty", R"({"node":"node1","property":"update.1","value":2})") && error.empty());
    NEMI_TEST_CHECK(!edit("connect", R"({"from":"node1","to":"init"})") && !error.empty() && graph == before);
    NEMI_TEST_CHECK(edit("addVolume", R"({"preset":"smoke"})") && graph["nodes"].size() == 10 && !edit("addVolume", "{}"));

    spectra::InstanceParameterTable inputs;
    spectra::DataInterfaceBindings bindings;
    std::vector<std::string> errors;
    NEMI_TEST_CHECK(spectra::loadInstanceParameterTable(Json::parse(R"({"wind":{"slot":3,"default":2,"max":25},"a":{"slot":0}})"), inputs, errors));
    NEMI_TEST_CHECK(inputs.size() == 2 && inputs["wind"].slot == 3 && inputs["wind"].initial == 2 && inputs["wind"].maximum == 25);
    NEMI_TEST_CHECK(spectra::loadDataInterfaceBindings(Json::parse(R"({"wind":{"provider":"air","channel":"up","scale":-0.5,"required":true}})"), inputs,
                                                       bindings, errors));
    const auto& wind = bindings["wind"];
    NEMI_TEST_CHECK(wind.provider == "air" && wind.channel == "up" && wind.scale == -0.5f && wind.fallback == 2 && wind.required);
    NEMI_TEST_CHECK(!spectra::loadDataInterfaceBindings(Json::parse(R"({"b":{}})"), inputs, bindings, errors) && bindings.size() == 1 && errors.size() == 1);
    std::puts("fledge_effect_graph: PASS");
}
