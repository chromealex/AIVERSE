// Descriptions of particle effects over fx_read.fdg and fx_write.fdg: what is read is written again as the C++ before them wrote it.
#include "engine/fx/fledge/EffectFile.h"
#include "tests/TestCheck.h"
#include <cstdio>

using namespace nemi;

static const char* const kEffect = R"json({"emitters": [
{"texture": "fx/fire \"a\".png", "frames": [4, 3], "fps": 12.5, "blend": "alpha", "align": "velocity", "rate": {"curve": [[0, 5], [1, 0.25]], "curveMin": 2},
 "duration": 2.0005, "loop": true, "life": [1.2, 0.3], "speed": [[0.5, -3], [0, 4]], "size": 0.0625, "direction": [0, 0, 0], "spread": 35.5, "shape": "donut",
 "gravity": [0, -4, 0.1], "color": [[0.3, "#FF802040"], [0, [1, 0.5, 0.2501]]], "bursts": [[0.2, 10], {"time": 0.5, "count": [8, 4], "cycles": 0, "interval": 0.3}],
 "startColor": ["#ff8040", "#ffd080"], "space": "local", "colorBySpeed": {"speed": [0, 5], "color": "#010203"}, "noise": {"strength": [[0, 1], [1, 0]], "octaves": 3},
 "collision": {"bounce": 0.25, "planes": [{"point": [0, 1, 0], "normal": [0, 3, 4]}], "staticSdf": {"spacing": 0.5, "dimension": 3,
 "samples": [1,2,3,4,5,6,7,8,9,1,2,3,4,5,6,7,8,9,1,2,3,4,5,6,7,8,-9.5]}},
 "subEmitters": [{"on": "birth", "effect": "sparks", "chance": 0.5, "inherit": ["color", "size"]}], "trail": {"mode": "ribbon", "width": 0.5, "blend": "multiply"},
 "light": {"color": "#ffc080", "max": 3}, "velocityOverLife": {"orbital": [0, 90, 0], "space": "world"}, "speedLimitAxes": {"y": 5}, "lifeBySpeed": {"factor": [[0, 1], [1, 0.3]]},
 "row": "random", "flip": [0.5, 0], "sprites": ["a", "b"], "trigger": {"volumes": [{"radius": 2}], "inside": "kill"}},
{"burst": 3, "sizeY": 2, "arcMode": "spread", "force": {"x": [-1, 1], "space": "local"}, "startColor": {"gradient": "#ffffff", "overTime": true}, "hidden": true}],
"model": {"source": "a.glb", "duration": 1.5, "materials": [{"color": "#ff0000", "uvSpeed": [1, -0.5], "textures": ["x"]}]},
"forceFields": [{"shape": "cylinder", "length": 4, "rotation": 90, "rotationAttraction": 0.5}]})json";

static const char* const kFaults = R"json({"emitters": [{"rate": 1, "size": -1, "colour": 1, "blend": "add", "life": {"curve": []}, "trigger": {}, "row": 256, "ringBuffer": true,
"subEmitters": [{"effect": ""}, 1], "collision": {"staticSdf": {"dimension": 40}}, "graphInputs": ["age"], "frames": [20, 20]}, 7], "forceFields": 1, "x": 0})json";

static uint32_t digest(const std::string& text) {
    uint32_t hash = 2166136261u;
    for (const char c : text) hash = (hash ^ uint8_t(c)) * 16777619u;
    return hash;
}

int main() {
    std::vector<std::string> errors;
    std::vector<fledge::EffectLink> links;
    fx::EffectDef effect;
    NEMI_TEST_CHECK(fledge::readEffect(kEffect, "a", effect, errors, links) && errors.empty() && links.size() == 2 && !links[0].compiled);
    const std::string written = fledge::writeEffect(effect, true);
    std::printf("%08x\n", digest(written));
    NEMI_TEST_CHECK(digest(written) == 0x967caf01u);

    fx::EffectDef again;
    NEMI_TEST_CHECK(fledge::readEffect(written, "a", again, errors, links) && errors.empty() && fledge::writeEffect(again, true) == written);
    effect.emitters[0].collision.staticSdf.dimension = 64;
    NEMI_TEST_CHECK(fledge::writeEffect(effect, false).find("staticSdf") == std::string::npos);

    fx::EffectDef wrong;
    NEMI_TEST_CHECK(fledge::readEffect(kFaults, "a", wrong, errors, links) && links[0].compiled && !links[0].inputs);
    std::string all;
    for (const std::string& e : errors) all += e + "\n";
    std::printf("%s%08x\n", all.c_str(), digest(all));
    NEMI_TEST_CHECK(digest(all) == 0xd2b50281u);
    NEMI_TEST_CHECK(!fledge::readEffect("{\"emitters\": [], }", "a", wrong, errors, links));
}
