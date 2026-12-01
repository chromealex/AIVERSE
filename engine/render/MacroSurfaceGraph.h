#pragma once
// Adapter over the existing typed Texture Graph. The authored graph remains
// in the asset; the Model owns only its normal/height images and ordinary
// MACRO profile. Never evaluate this graph inside a draw or the ECS tick.
#include "MacroMaterial.h"
#include "graph/TextureGraph.h"
#include <limits>
#include <string_view>

namespace aiverse::render::macro {
inline constexpr uint32_t maxSurfaceGraphCharts=16;
inline constexpr size_t maxSurfaceGraphTexels=1024u*1024u; // paired charts count once

// The two output images must have one physical chart and one exact scalar
// source. Other declared texture outputs remain in the existing editor
// bake workflow; the inline Model adapter only owns normal and height.
inline bool surfaceGraphMetric(const texture_graph::Program& program,
        texture_graph::MetricNormalSpec& out,std::string* error=nullptr){
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    using namespace texture_graph;
    if(program.size<8||program.size>int(maxNormalTileSide)||program.nodes.empty()||
       program.nodes.size()>64||program.order.size()!=program.nodes.size())
        return fail("MACRO surface graph requires a bounded 8..512 chart");
    const auto height=program.outputs.find("height"),normal=program.outputs.find("normal");
    if(height==program.outputs.end()||normal==program.outputs.end()||
       height->second>=program.nodes.size()||normal->second>=program.nodes.size())
        return fail("MACRO surface graph requires height and normal outputs");
    const auto& n=program.nodes[normal->second];
    if(!n.info||std::string_view(n.info->id)!="normal"||n.inputs.size()!=1||
       n.inputs[0]!=height->second||!program.nodes[height->second].info||
       program.nodes[height->second].info->output!=Kind::Scalar)
        return fail("MACRO physical normal must consume the exact height output");
    try{
        const auto metric=metricNormalSpec(n.parameters);
        if(!metric.physical)return fail("MACRO surface graph requires normalMetric=physical");
        std::vector<uint8_t> needed(program.nodes.size());needed[height->second]=1;
        for(auto it=program.order.rbegin();it!=program.order.rend();++it){
            if(*it>=program.nodes.size())return fail("invalid MACRO graph order");
            if(!needed[*it])continue;
            const auto& node=program.nodes[*it];
            if(!node.info)return fail("invalid MACRO graph node");
            const std::string_view id=node.info->id;
            if(macroMorphId(id)>=0){
                const auto spec=macroMorphSpec(id,node.parameters);
                if(spec.tileU!=metric.tileU||spec.tileV!=metric.tileV)
                    return fail("MACRO morphology and normal require identical tile metres");
            }
            if(id=="macroHeight"&&macroHeightSpec(node.parameters).bound!=metric.bound)
                return fail("MACRO signed layers require the same relief bound");
            for(auto dep:node.inputs){
                if(dep>=needed.size())return fail("invalid MACRO dependency");
                needed[dep]=1;
            }
        }
        out=metric;if(error)error->clear();return true;
    }catch(const std::exception& e){if(error)*error=e.what();return false;}
}
inline bool surfaceGraphProfile(const texture_graph::Program& program,
        Json& out,std::string* error=nullptr){
    texture_graph::MetricNormalSpec metric;
    if(!surfaceGraphMetric(program,metric,error))return false;
    Json p=Json::parse(R"({"version":1,"mode":"normalHeight","maxDetail":2})");
    Json tile=Json::array();tile.push(Json::number(double(metric.tileU),18));tile.push(Json::number(double(metric.tileV),18));
    p.set("tileMetres",std::move(tile));p.set("maxDisplacementMetres",Json::number(double(metric.bound),18));
    out=std::move(p);return true;
}

// The material explicitly requests that the graph supply BOTH images.
// Reject existing authored normal/height bindings instead of replacing
// them implicitly. Alpha Mask can use ordinary normal-map shading; its
// analytical depth and thin-transmission parity are not enabled here.
inline bool prepareMacroSurfaceGraph(Model& model,Material& material,
        const Json& authored,MaterialProfile profile,std::string* error=nullptr){
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(model.uploadPrepared||model.vb.valid()||model.ib.valid()||
       material.normalTex>=0||material.macroDerivedHeightTex>=0||
       material.shading!=ShadingModel::Pbr||material.shaderGraph||material.transparent||
       (material.alpha!=AlphaMode::Opaque&&material.alpha!=AlphaMode::Mask)||
       profile.mode!=MaterialMode::NormalHeight||!validMaterialProfile(profile))
        return fail("MACRO surface graph needs an unpublished ordinary PBR material without a competing normal or height source");
    try{
        // No filesystem or GPU resolver in embedded asset graphs. External
        // image references use the existing editor bake-set workflow.
        const auto program=texture_graph::compile(authored);
        texture_graph::MetricNormalSpec metric;
        if(!surfaceGraphMetric(program,metric,error))return false;
        if(profile.tileMetresU!=metric.tileU||profile.tileMetresV!=metric.tileV||
           profile.maxDisplacementMetres!=metric.bound)
            return fail("MACRO material and surface graph metric/bound mismatch");
        size_t used=0;uint32_t charts=0;
        for(const auto& image:model.images){
            if(image.tex.valid())return fail("MACRO surface graph requires unuploaded Model images");
            if(image.name.starts_with("#macro-surface/height/")){
                ++charts;
                if(image.width>0&&image.height>0){
                    const uint64_t count=uint64_t(image.width)*uint64_t(image.height);
                    if(count>maxSurfaceGraphTexels-used)return fail("MACRO surface graph model budget exceeded");
                    used+=size_t(count);
                }
            }
        }
        const size_t count=size_t(program.size)*program.size;
        if(charts>=maxSurfaceGraphCharts||count>maxSurfaceGraphTexels-used||
           model.images.size()>size_t(std::numeric_limits<int>::max())-2)
            return fail("MACRO surface graph model budget exceeded");
        auto images=texture_graph::evaluateMany(program,{program.outputs.at("height"),program.outputs.at("normal")});
        if(images.size()!=2||images[0].rgba.size()!=count*4||images[1].rgba.size()!=count*4)
            return fail("MACRO surface graph output extent mismatch");
        const int base=int(model.images.size());
        for(auto& image:images){
            image.repeat=true;image.nearest=false;image.preserveAlphaCoverage=false;
        }
        images[0].name="#macro-surface/height/"+std::to_string(base);
        images[1].name="#macro-surface/normal/"+std::to_string(base);
        // Reserve before publication. No texture ownership transfer or
        // graph evaluation occurs after material bindings become visible.
        model.images.reserve(model.images.size()+2);
        model.images.push_back(std::move(images[0]));
        model.images.push_back(std::move(images[1]));
        profile.heightTex=base;
        material.normalTex=base+1;material.normalScale=1.f;material.macro=profile;
        model.markMaterialChanged();
        if(error)error->clear();return true;
    }catch(const std::exception& e){if(error)*error=e.what();return false;}
}
} // namespace aiverse::render::macro
