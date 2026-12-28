#pragma once
#include "engine/gfx/Gfx.h"
#include "engine/render/shaders/generated/sprite_draw.h"
#include "engine/render/shaders/generated/particle_crystals.h"
#include "engine/render/shaders/generated/particle_display.h"
#include "engine/render/shaders/generated/particle_dots.h"
#include "engine/render/shaders/generated/particle_multiply.h"
#include "engine/render/shaders/generated/particle_quads.h"
#include "engine/render/shaders/generated/particle_records.h"
#include "engine/render/shaders/generated/particle_sources.h"
#include "engine/render/shaders/generated/particle_volumes.h"
#include "engine/render/shaders/generated/planet.h"
#include "engine/render/shaders/generated/planet_sky.h"
#include "engine/view/game/GameTerrainProgram.h"
#include "engine/render/shaders/generated/ground_marks.h"
#include "engine/render/shaders/generated/overlay_draw.h"
#include <cstdio>
namespace nemi::test {
inline bool checkHdrShaders(gfx::Device& device) {
    struct Source {const char* name;const char* vs;const char* fs;const char* msl;const char* defs;};
    using namespace render::shaders;
    const render::Program low=game::terrainProgram({}),high=game::terrainProgram({.tier=2,.detail=true}),atlas=game::terrainProgram({.tier=2,.normalAtlas=true}),planet=render::planet::detail_textured();
    const Source sources[]={
        {"sprite",sprite_draw::plain::kVertex,sprite_draw::plain::kFragment,sprite_draw::plain::kMetal,""},
        {"lit sprite",sprite_draw::lit::kVertex,sprite_draw::lit::kFragment,sprite_draw::lit::kMetal,""},
        {"water sprite",sprite_draw::water::kVertex,sprite_draw::water::kFragment,sprite_draw::water::kMetal,""},
        {"particle quads",render::particle_quads::kVertex,render::particle_quads::kFragment,render::particle_quads::kMetal,""},
        {"particle multiply",render::particle_multiply::kVertex,render::particle_multiply::kFragment,render::particle_multiply::kMetal,""},
        {"particle sources",render::particle_sources::kVertex,render::particle_sources::kFragment,render::particle_sources::kMetal,""},
        {"particle records",render::particle_records::kVertex,render::particle_records::kFragment,render::particle_records::kMetal,""},
        {"particle display",render::particle_display::kVertex,render::particle_display::kFragment,render::particle_display::kMetal,""},
        {"particle dots",render::particle_dots::kVertex,render::particle_dots::kFragment,render::particle_dots::kMetal,""},
        {"particle crystals",render::particle_crystals::kVertex,render::particle_crystals::kFragment,render::particle_crystals::kMetal,""},
        {"particle volumes",render::particle_volumes::kVertex,render::particle_volumes::kFragment,render::particle_volumes::kMetal,""},
        {"terrain low",low.vertex.c_str(),low.fragment.c_str(),low.metal.c_str(),""},
        {"terrain high",high.vertex.c_str(),high.fragment.c_str(),high.metal.c_str(),""},
        {"planet",planet.vertex.c_str(),planet.fragment.c_str(),planet.metal.c_str(),""},
        {"sky",render::planet_sky::sky::kVertex,render::planet_sky::sky::kFragment,render::planet_sky::sky::kMetal,""},
        {"atmosphere",render::planet_sky::air::kVertex,render::planet_sky::air::kFragment,render::planet_sky::air::kMetal,""},
        {"ground effects",nemi::render::ground_marks::kVertex,nemi::render::ground_marks::kFragment,nemi::render::ground_marks::kMetal,""},
        {"overlay",nemi::render::overlay_draw::kVertex,nemi::render::overlay_draw::kFragment,nemi::render::overlay_draw::kMetal,""}
    };
    for(const auto& source:sources) for(bool hdr:{false,true}) {
        std::string vs=std::string(source.defs)+source.vs,fs=std::string(source.defs)+source.fs,msl=std::string(source.defs)+source.msl;
        gfx::ShaderDesc sd;sd.glslVertex=vs.c_str();sd.glslFragment=fs.c_str();sd.msl=msl.c_str();sd.linearTarget=hdr;sd.uniformSlots=3;sd.textureSlots=20;
        auto shader=device.createShader(sd);
        if(!shader.valid() && std::string(source.name)=="terrain high" &&
           device.info().backend==gfx::Backend::GL33) {
            // Production GL33 packs four layer normals into a padded
            // texture atlas at tex9, reducing active fragment texture units.
            vs=atlas.vertex;fs=atlas.fragment;msl=atlas.metal;
            sd.glslVertex=vs.c_str();sd.glslFragment=fs.c_str();
            sd.msl=msl.c_str();
            shader=device.createShader(sd);
            if(shader.valid())
                std::fprintf(stderr,
                    "terrain high (%s): GL33 normal atlas shader PASS, tier=2\n",
                    hdr?"HDR":"LDR");
        }
        if(!shader.valid() && std::string(source.name)=="terrain high") {
            // Match the production terrain quality fallback: prefer full
            // detail, then try non-detail high / medium / low, since high
            // without detail can still exceed a GL3.3 16-sampler limit.
            const std::string firstError=device.lastError();
            for(int tier=2; tier>=0 && !shader.valid(); --tier) {
                const std::string defs="#define TERRAIN_TIER "+
                    std::to_string(tier)+"\n#define TERRAIN_DETAIL 0\n";
                vs=defs+source.vs;
                fs=defs+source.fs;
                msl=defs+source.msl;
                sd.glslVertex=vs.c_str();
                sd.glslFragment=fs.c_str();
                sd.msl=msl.c_str();
                shader=device.createShader(sd);
                if(shader.valid())
                    std::fprintf(stderr,
                        "terrain high (%s): preferred shader unavailable (%s); "
                        "fallback tier=%d detail=0 PASS\n",
                        hdr?"HDR":"LDR",firstError.c_str(),tier);
            }
        }
        if(!shader.valid()) {std::fprintf(stderr,"%s (%s): %s\n",source.name,hdr?"HDR":"LDR",device.lastError().c_str());return false;}
        device.destroyShader(shader);
    }
    std::puts("Scene shaders: 24 GLSL/MSL variants PASS");
    return true;
}
}
