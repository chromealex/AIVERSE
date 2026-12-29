#pragma once
// Shared metric validation for both baked and analytic surface graph routes: engine/fledge/relief_graph.fdg.
#include "MacroMaterial.h"
#include "graph/TextureGraph.h"

namespace nemi::render::macro {
// The two output images must have one physical chart and one exact scalar source. Other declared texture outputs remain in the existing
// editor bake workflow; the inline Model adapter only owns normal and height.
bool surfaceGraphMetric(const texture_graph::Program& program,texture_graph::MetricNormalSpec& out,std::string* error=nullptr);
inline bool surfaceGraphProfile(const texture_graph::Program& program,
        Json& out,std::string* error=nullptr){
    texture_graph::MetricNormalSpec metric;
    if(!surfaceGraphMetric(program,metric,error))return false;
    Json p=Json::parse(R"({"version":1,"mode":"normalHeight","maxDetail":2})");
    Json tile=Json::array();tile.push(Json::number(double(metric.tileU),18));tile.push(Json::number(double(metric.tileV),18));
    p.set("tileMetres",std::move(tile));p.set("maxDisplacementMetres",Json::number(double(metric.bound),18));
    out=std::move(p);return true;
}

} // namespace nemi::render::macro
