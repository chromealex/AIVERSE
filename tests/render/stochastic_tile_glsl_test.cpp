// GLSL ES 3.00 / GLSL 3.30 compile of every fragment that uses the shared
// stochastic tiling kernel: every variant of the ground of large worlds
// (land.fdg) and the game terrain splat tiers. MSL twins are
// compiled by the Metal fixture (stochastic_tile_frame) and the Mac job.
#include "glslang/Public/ShaderLang.h"
#include "glslang/Public/ResourceLimits.h"
#include "engine/gfx/ColorSpace.h"
#include "engine/view/game/GameTerrainProgram.h"
#include "tests/render/LandVariants.h"
#include <cstdio>
#include <string>

static bool compile(const std::string& label,const std::string& body,bool es) {
    const std::string src=(es?"#version 300 es\nprecision highp float;\nprecision highp int;\n":"#version 330 core\n")+body;
    glslang::TShader sh(EShLangFragment);
    const char* s=src.c_str();
    sh.setStrings(&s,1);
    const bool ok=sh.parse(GetDefaultResources(),es?300:330,es?EEsProfile:ECoreProfile,false,true,EShMsgDefault);
    std::printf("%s: %s\n%s",label.c_str(),ok?"OK":"FAILED",ok?"":sh.getInfoLog());
    return ok;
}

int main() {
    glslang::InitializeProcess();
    bool ok=true;
    const std::string color=nemi::gfx::colorShaderPrefix(false,false);
    for(const auto& [name,variant]:nemi::test::landVariants())
        ok=compile(name,color+nemi::render::landTexts(variant).fragment,true)&&ok;
    for(int es=0;es<2;++es)for(int tier=1;tier<3;++tier)for(int detail=0;detail<2;++detail)for(int atlas=0;atlas<2;++atlas) {
        if(atlas&&detail)continue; // OpenGL has one or the other
        ok=compile("game terrain es="+std::to_string(es)+" tier="+std::to_string(tier)+" detail="+std::to_string(detail)+
                   " atlas="+std::to_string(atlas),color+nemi::game::terrainProgram({.tier=tier,.detail=detail!=0,.sharedUnits=detail!=0,.normalAtlas=atlas!=0}).fragment,es!=0)&&ok;
    }
    glslang::FinalizeProcess();
    std::puts(ok?"PASS":"FAIL");
    return ok?0:1;
}
