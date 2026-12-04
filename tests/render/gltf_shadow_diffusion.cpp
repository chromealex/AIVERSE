#include "engine/render/Model.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

static float importedRadius(const std::string& extras) {
    const std::string source = R"({"asset":{"version":"2.0"},"buffers":[{"byteLength":36,"uri":"mesh.bin"}],
        "bufferViews":[{"buffer":0,"byteLength":36}],
        "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3","min":[0,0,0],"max":[1,1,0]}],
        "meshes":[{"primitives":[{"attributes":{"POSITION":0},"material":0}]}],
        "nodes":[{"mesh":0}],"scenes":[{"nodes":[0]}],"materials":[{"extras":)" + extras + "}]}";
    auto model = aiverse::render::loadGltf("sample.gltf", source, [](const std::string& path, std::string& out) {
        if (path != "mesh.bin") return false;
        const float data[] = {0,0,0, 1,0,0, 0,1,0};
        out.assign(reinterpret_cast<const char*>(data), sizeof(data));
        return true;
    }, nullptr);
    return model->materials.at(0).shadowDiffusion;
}

int main() {
    AIVERSE_TEST_CHECK(importedRadius("{}") == 0);
    AIVERSE_TEST_CHECK(importedRadius(R"({"aiverseShadowDiffusion":0})") == 0);
    AIVERSE_TEST_CHECK(importedRadius(R"({"aiverseShadowDiffusion":1})") == 1);
    AIVERSE_TEST_CHECK(std::abs(importedRadius(R"({"aiverseShadowDiffusion":0.112})") - .112f) < .0001f);
    for (const auto* value : {"-0.1", "1.1", "true", "null", R"("0.1")"}) {
        bool rejected = false;
        try { importedRadius(std::string(R"({"aiverseShadowDiffusion":)") + value + "}"); }
        catch (const std::exception& e) { rejected = std::string(e.what()).find("aiverseShadowDiffusion") != std::string::npos; }
        AIVERSE_TEST_CHECK(rejected);
    }
    std::cout << "glTF receiver diffusion PASS\n";
}
