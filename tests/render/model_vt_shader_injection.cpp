// The VT base-colour injection must find its anchors in the real model
// shaders (it silently produced no VT pipeline after the base fetch moved
// to the parallax-shifted opticalUv).
#include "engine/render/ModelVirtualTextureSampling.h"
#include "engine/render/ModelShaders.h"
#include "tests/AlwaysCheck.h"
#include <string>
using namespace nemi::render;
int main() {
    for(bool trilinear:{false,true}) {
        std::string fs=shaders::kModelFS, msl=shaders::kModelMSL;
        NEMI_TEST_CHECK(injectModelVirtualTextureSampling(fs,msl,13,14,false,trilinear));
        NEMI_TEST_CHECK(fs.find("vec4 tb = texture(tex1, opticalUv);")==std::string::npos);
        NEMI_TEST_CHECK(msl.find("float4 tb = tex1.sample(s1, opticalUv);")==std::string::npos);
        NEMI_TEST_CHECK(fs.find("opticalUv")!=std::string::npos && msl.find("[[texture(14)]]")!=std::string::npos);
        std::string glOnly=shaders::kModelFS,metalOnly=shaders::kModelMSL;
        NEMI_TEST_CHECK(injectModelVirtualTextureGlsl(glOnly,13,14,false,trilinear));
        NEMI_TEST_CHECK(injectModelVirtualTextureMsl(metalOnly,13,14,false,trilinear));
        NEMI_TEST_CHECK(glOnly==fs && metalOnly==msl);
        std::string invalidGl=shaders::kModelFS,invalidMetal;
        const auto before=invalidGl;
        NEMI_TEST_CHECK(!injectModelVirtualTextureSampling(invalidGl,invalidMetal,13,14,false,trilinear));
        NEMI_TEST_CHECK(invalidGl==before && invalidMetal.empty());
        NEMI_TEST_CHECK(!injectModelVirtualTextureGlsl(invalidGl,15,16,false,trilinear));
        NEMI_TEST_CHECK(invalidGl==before);
    }
    return 0;
}
