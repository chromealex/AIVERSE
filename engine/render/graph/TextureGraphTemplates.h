// Reusable CPU texture authoring templates, not pre-baked assets.
#pragma once
#include "TextureGraph.h"
namespace aiverse::render::texture_graph {
inline Json templates(){
    struct Recipe {const char* name;const char* pattern;double metallic,lo,hi,strength;};
    const Recipe recipes[]={{"metal","metal",1,.2,.65,1},{"stone","noise",0,.55,.95,3},{"wood","wood",0,.4,.8,2},{"brick","brick",0,.6,.95,4},{"earth","noise",0,.7,1,2},{"fabric","checker",0,.65,.95,1},{"ceramic_tiles","tiles",0,.15,.6,1},{"metal_panels","panels",1,.25,.8,2},{"sci_fi_hex","hex",.7,.25,.75,2},{"scales","scales",0,.4,.85,3},{"rubber","solid",0,.7,.9,.5},{"dotted_surface","dots",0,.45,.9,1},{"striped_surface","stripes",0,.3,.7,1}};
    Json out=Json::array();
    for(const auto& recipe:recipes){
        auto g=Json::parse(R"({"version":1,"size":256,"nodes":[{"id":"color","op":"pattern","inputs":[],"properties":{}},{"id":"height","op":"fbm","inputs":[],"properties":{"period":16,"seed":1,"octaves":4}},{"id":"normal","op":"normal","inputs":["height"],"properties":{}},{"id":"rough","op":"remap","inputs":["height"],"properties":{}},{"id":"metal","op":"constant","inputs":[],"properties":{}},{"id":"packed","op":"metallicRoughness","inputs":["rough","metal"]},{"id":"ao","op":"constant","inputs":[],"properties":{"value":1}}],"outputs":{"color":"color","height":"height","normal":"normal","roughness":"rough","metallic":"metal","metallicRoughness":"packed","ao":"ao"}})");
        auto& nodes=g.member("nodes");nodes.at(0).member("properties").set("pattern",Json::string(recipe.pattern));
        nodes.at(2).member("properties").set("strength",Json::number(recipe.strength));
        nodes.at(3).member("properties").set("low",Json::number(recipe.lo));nodes.at(3).member("properties").set("high",Json::number(recipe.hi));
        nodes.at(4).member("properties").set("value",Json::number(recipe.metallic));
        // Brick relief tracks the mortar mask; other patterns use independent microrelief.
        if(std::string(recipe.name)=="brick"){nodes.at(1).set("op",Json::string("patternMask"));nodes.at(1).set("properties",Json::parse(R"({"pattern":"brick","scale":8,"seed":1})"));nodes.at(0).member("properties").set("scale",Json::number(int64_t(8)));nodes.push(Json::parse(R"({"id":"brickRelief","op":"invert","inputs":["height"]})"));nodes.at(2).set("inputs",Json::parse(R"(["brickRelief"])"));g.member("outputs").set("height",Json::string("brickRelief"));}
        compile(g);Json row=Json::object();row.set("name",Json::string(recipe.name));row.set("graph",g);out.push(row);
    }
    // Starter graphs are ordinary editable Texture Graph documents. Each
    // layer uses the SAME physical signed height bound, not a second solver.
    struct MacroLayerRecipe {const char* op;double u,v,width,jitter,density,amplitude;const char* axis;};
    struct MacroRecipe {const char* name;double u,v,bound;std::vector<MacroLayerRecipe> layers;};
    const MacroRecipe macroRecipes[]={
        {"macro_leaf",.004,.004,.00008,{{"macroCells",.00025,.00025,.22,.85,1,.000025,"u"},{"macroVeins",.001,.002,.22,.4,1,.00004,"v"},{"macroPores",.000125,.000125,.4,.7,.75,-.00001,"u"}}},
        {"macro_grass",.002,.008,.00006,{{"macroFibres",.000125,.002,.4,.45,1,.000035,"v"},{"macroPores",.00025,.0005,.35,.75,.7,-.000012,"v"}}},
        {"macro_bark",.04,.04,.003,{{"macroFlakes",.005,.01,.46,.85,.85,.0014,"v"},{"macroCracks",.004,.01,.14,.8,1,-.0012,"v"},{"macroFibres",.00125,.01,.4,.5,.9,.00025,"v"}}},
        {"macro_wood",.008,.008,.00025,{{"macroFibres",.004,.00025,.38,.55,1,.00012,"u"},{"macroPores",.001,.0005,.42,.8,.8,-.00008,"u"}}},
        {"macro_sand",.008,.008,.00035,{{"macroGrains",.0005,.0005,.43,.85,.95,.0003,"u"},{"macroPores",.001,.001,.34,.7,.6,-.00004,"u"}}},
        {"macro_stone",.016,.016,.001,{{"macroFlakes",.002,.002,.46,.9,.95,.0007,"u"},{"macroCracks",.004,.004,.12,.9,1,-.0002,"u"}}},
        {"macro_brushed_metal",.004,.004,.00002,{{"macroScratches",.001,.000125,.35,.8,.8,-.000012,"u"}}},
        {"macro_fabric",.008,.008,.0004,{{"macroFibres",.004,.0005,.42,.1,1,.00017,"u"},{"macroFibres",.0005,.004,.42,.1,1,.00017,"v"}}},
        // Metric tile and relief envelope in metres. Keep each layer periodic
        // and the sum of absolute amplitudes within the profile bound.
        // Overlap independent periods to break up the regular cell lattice.
        {"macro_concrete",.032,.032,.0012,{
            {"macroGrains",.032/23,.032/21,.48,2,.52,.00026,"u"},
            {"macroPores",.032/13,.032/15,.31,2,.26,-.00045,"u"},
            {"macroFlakes",.032/37,.032/41,.48,2,.88,.00012,"u"},
            {"macroPores",.032/61,.032/59,.44,2,.68,-.00008,"u"},
            {"macroGrains",.0005,.0005,.45,2,.61,.00007,"u"}}},
        {"macro_brick",.024,.012,.001,{
            {"macroFlakes",.024/17,.012/13,.48,2,.68,.00027,"u"},
            {"macroPores",.024/31,.012/19,.42,2,.55,-.00017,"u"},
            {"macroCracks",.006,.003,.12,.98,.53,-.00019,"u"},
            {"macroGrains",.024/41,.012/29,.49,2,.73,.00008,"u"},
            {"macroPores",.024/57,.012/37,.43,2,.64,-.00009,"u"}}},
        {"macro_asphalt",.064,.064,.003,{
            {"macroFlakes",.064/11,.064/13,.49,2,.95,.00085,"u"},
            {"macroGrains",.064/19,.064/17,.48,2,.54,.00068,"u"},
            {"macroPores",.064/29,.064/31,.44,2,.68,-.00044,"u"},
            {"macroFlakes",.064/47,.064/43,.47,2,.72,.00036,"u"},
            {"macroGrains",.001,.001,.46,2,.63,.00028,"u"}}},
        {"macro_plaster",.012,.012,.0005,{
            {"macroPores",.012/23,.012/19,.49,2,.87,-.00007,"u"},
            {"macroPores",.012/37,.012/41,.43,2,.5,-.000047,"u"},
            {"macroGrains",.012/49,.012/53,.48,2,.69,.000045,"u"},
            {"macroScratches",.003,.012/31,.41,.95,.19,-.000019,"u"}}},
        {"macro_leather",.008,.008,.00032,{
            {"macroCells",.008/11,.0008,.49,1,1,.000083,"u"},
            {"macroCracks",.008/7,.008/5,.21,1,.75,-.000052,"u"},
            {"macroPores",.008/37,.008/43,.32,2,.38,-.000025,"u"},
            {"macroCells",.008/31,.008/29,.48,1,.84,.000012,"u"}}},
        {"macro_cork",.016,.016,.0009,{
            {"macroCells",.016/17,.016/23,.48,1,.94,.000089,"u"},
            {"macroPores",.004,.016/19,.42,2,.34,-.00035,"u"},
            {"macroFlakes",.016/41,.016/43,.49,2,.72,.000081,"u"},
            {"macroPores",.016/27,.016/51,.39,2,.59,-.000095,"u"}}},
        {"macro_paper",.004,.004,.00005,{
            {"macroScratches",.004/13,.004/61,.45,1,.35,.000008,"u"},
            {"macroScratches",.004/53,.004/17,.42,1,.22,.000005,"v"},
            {"macroPores",.004/47,.004/43,.46,2,.81,-.000014,"u"},
            {"macroFlakes",.004/59,.004/57,.49,2,1,.000012,"u"}}},
        {"macro_rubber",.004,.004,.00012,{
            {"macroPores",.004/29,.004/31,.48,2,.36,-.000008,"u"},
            {"macroGrains",.004/41,.004/47,.48,2,.74,.000008,"u"},
            {"macroPores",.004/53,.004/51,.4,2,.38,-.000006,"u"},
            {"macroScratches",.001,.000125,.23,.94,.13,-.000009,"u"}}}
    };
    for(const auto& recipe:macroRecipes){
        Json g=Json::object(),nodes=Json::array(),outputs=Json::object();
        g.set("version",Json::number(int64_t(1)));g.set("size",Json::number(int64_t(256)));
        auto node=[&](std::string id,const char* op,Json props,std::initializer_list<std::string> input){
            Json q=Json::object(),ins=Json::array();for(const auto& v:input)ins.push(Json::string(v));
            q.set("id",Json::string(id));q.set("op",Json::string(op));q.set("inputs",std::move(ins));q.set("properties",std::move(props));nodes.push(std::move(q));
        };
        std::string accumulated;
        for(size_t i=0;i<recipe.layers.size();++i){
            const auto& layer=recipe.layers[i];const auto key=std::to_string(i);
            Json p=Json::object();
            for(auto [k,v]:std::initializer_list<std::pair<const char*,double>>{
                {"tileMetresU",recipe.u},{"tileMetresV",recipe.v},{"featureMetresU",layer.u},{"featureMetresV",layer.v},
                {"width",layer.width},{"jitter",layer.jitter},{"density",layer.density}})
                p.set(k,Json::number(v,12));
            p.set("seed",Json::number(int64_t(i+1)));p.set("axis",Json::string(layer.axis));
            node("structure"+key,layer.op,std::move(p),{});
            Json h=Json::object();h.set("amplitudeMetres",Json::number(layer.amplitude,12));h.set("reliefBoundMetres",Json::number(recipe.bound,12));
            node("height"+key,"macroHeight",std::move(h),{"structure"+key});
            if(accumulated.empty())accumulated="height"+key;
            else{
                node("layer"+key,"macroLayer",Json::object(),{accumulated,"height"+key});
                accumulated="layer"+key;
            }
        }
        Json normal=Json::object();
        normal.set("normalMetric",Json::string("physical"));
        normal.set("tileMetresU",Json::number(recipe.u,12));normal.set("tileMetresV",Json::number(recipe.v,12));
        normal.set("reliefBoundMetres",Json::number(recipe.bound,12));
        node("normal","normal",std::move(normal),{accumulated});
        outputs.set("height",Json::string(accumulated));outputs.set("normal",Json::string("normal"));
        g.set("nodes",std::move(nodes));g.set("outputs",std::move(outputs));
        compile(g);Json row=Json::object();row.set("name",Json::string(recipe.name));row.set("graph",std::move(g));out.push(std::move(row));
    }
    {
        const auto g=Json::parse(R"({"version":1,"size":256,"nodes":[
          {"id":"u","op":"gradient","inputs":[],"properties":{"axis":"x"}},
          {"id":"v","op":"gradient","inputs":[],"properties":{"axis":"y"}},
          {"id":"zenith","op":"hdrConstant","inputs":[],"properties":{"radiance":[0.35,0.7,1.5]}},
          {"id":"ground","op":"hdrConstant","inputs":[],"properties":{"radiance":[0.06,0.04,0.025]}},
          {"id":"sky","op":"hdrBlend","inputs":["zenith","ground","v"]},
          {"id":"distance","op":"formula","inputs":["u","v"],"properties":{"expression":"a 0.5 - a 0.5 - * b 0.5 - b 0.5 - * +"}},
          {"id":"outside","op":"threshold","inputs":["distance"],"properties":{"threshold":0.0008}},
          {"id":"disc","op":"invert","inputs":["outside"]},
          {"id":"dark","op":"hdrConstant","inputs":[],"properties":{"radiance":[0,0,0]}},
          {"id":"light","op":"hdrConstant","inputs":[],"properties":{"radiance":[35,25,14]}},
          {"id":"key","op":"hdrBlend","inputs":["dark","light","disc"]},
          {"id":"environment","op":"hdrAdd","inputs":["sky","key"]},
          {"id":"display","op":"hdrToneMap","inputs":["environment"],"properties":{"mapping":"reinhard","ev":0}}
        ],"outputs":{"radiance":"environment","color":"display"}})");
        compile(g);Json row=Json::object();row.set("name",Json::string("hdr_studio_environment"));row.set("graph",g);out.push(row);
    }
    return out;
}
} // namespace aiverse::render::texture_graph
