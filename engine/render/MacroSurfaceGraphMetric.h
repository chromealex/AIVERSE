#pragma once
// Shared metric validation for both baked and analytic surface graph routes.
#include "MacroMaterial.h"
#include "graph/TextureGraph.h"
#include <limits>
#include <string_view>

namespace aiverse::render::macro {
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

} // namespace aiverse::render::macro
