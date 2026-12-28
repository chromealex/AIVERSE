#include "engine/view/game/GameTerrainProgram.h"
#include "tests/AlwaysCheck.h"
#include <string>

int main() {
    // Where the engine binds the boxes of probes; the compilation of GLSL and MSL is a separate gate.
    const auto has=[](const std::string& text,const char* what){return text.find(what)!=std::string::npos;};
    for(int tier=0;tier<3;++tier)for(bool detail:{false,true}) {
        const auto on=nemi::game::terrainProgram({.tier=tier,.detail=detail,.bounce=true}),off=nemi::game::terrainProgram({.tier=tier,.detail=detail});
        NEMI_TEST_CHECK(has(on.fragment,"uniform highp sampler2D tex21;")&&has(on.fragment,"uniform U6"));
        NEMI_TEST_CHECK(has(on.metal,"[[buffer(7)]]")&&has(on.metal,"[[texture(21)]]"));
        NEMI_TEST_CHECK(!has(off.fragment,"tex21")&&!has(off.metal,"[[texture(21)]]"));
        // Each has the light made before and the shadows of hills.
        for(const auto* one:{&on,&off})NEMI_TEST_CHECK(has(one->fragment,"tex18")&&has(one->fragment,"tex19")&&has(one->fragment,"tex20"));
    }
    const auto compact=nemi::game::terrainProgram({.bounce=true,.compact=true});
    NEMI_TEST_CHECK(has(compact.fragment,"uniform highp sampler2D tex8;")&&has(compact.fragment,"uniform U6"));
    for(const char* unit:{"tex16","tex17","tex18","tex19","tex20","tex21"})NEMI_TEST_CHECK(!has(compact.fragment,unit)); // WebGL has 16
}
