// Pure functional presentation graph. Existing gas and particle compilers
// remain authoritative for their own domains.
#pragma once
#include "SpectraFunctionalAsset.h"
namespace aiverse::spectra::functional {
inline bool hasFunctionalGraph(const Json& graph){
    for(const auto& n:graph["nodes"].items())if(n.getStr("type")=="FunctionalVolumeOutput")return true;
    return false;
}
inline bool compileFunctionalGraph(const Json& graph,const Json& overrides,SceneFunctionalAsset& out,std::string& error){
    const auto fail=[&](const char* why){error=why;return false;};
    if(!asset_codec::uniqueObject(graph)||!graph["nodes"].isArray()||graph["nodes"].size()!=1||
       !graph["links"].isArray()||graph["links"].size()!=0||!graph["outputs"].isArray()||graph["outputs"].size()!=1||
       !overrides.isObject()||overrides.size()!=0)return fail("Functional graph requires one output node and no links or overrides");
    double version=0;if(!asset_codec::numeric(graph["version"],version)||version!=2)return fail("Expected Graph v2");
    for(const auto& item:graph.members()){
        const auto& k=item.first;
        if(k=="version"||k=="nodes"||k=="links"||k=="outputs"||k=="metadata"||k=="description")continue;
        if((k=="parameters"||k=="instanceParameters"||k=="dataInterfaces"||k=="functions"||k=="forceFields")&&
           (item.second.isObject()||item.second.isArray())&&!item.second.size())continue;
        return fail("Unsupported functional graph root property");
    }
    const auto& n=graph["nodes"][size_t(0)];const auto id=n.getStr("id");
    if(!asset_codec::uniqueObject(n)||id.empty()||id.size()>64||n.getStr("type")!="FunctionalVolumeOutput"||
       !graph["outputs"][size_t(0)].isString()||graph["outputs"][size_t(0)].str()!=id)return fail("Invalid functional output node");
    for(const auto& item:n.members())if(item.first!="id"&&item.first!="type"&&item.first!="properties"&&item.first!="position")return fail("Unsupported functional node property");
    if(n.has("position")){
        const auto& p=n["position"];if(!p.isArray()||p.size()!=2)return fail("Invalid node position");
        for(const auto& v:p.items()){double x;if(!asset_codec::numeric(v,x)||std::abs(x)>100000)return fail("Invalid node position");}
    }
    return readFunctionalAsset(n["properties"],out,error);
}
// A failed inspector edit must not mutate the last valid graph.
inline bool replaceFunctionalProperties(Json& graph,const std::string& id,const Json& properties,std::string& error){
    Json candidate=graph;
    auto* nodes=candidate.find("nodes");
    if(!nodes||!nodes->isArray()||nodes->size()!=1||nodes->at(0).getStr("id")!=id||
       nodes->at(0).getStr("type")!="FunctionalVolumeOutput"||!properties.isObject()){
        error="Select a functional output and provide asset properties";return false;
    }
    nodes->at(0).set("properties",properties);
    SceneFunctionalAsset asset;
    if(!compileFunctionalGraph(candidate,Json::object(),asset,error))return false;
    graph=std::move(candidate);return true;
}
inline bool writeFunctionalGraph(const SceneFunctionalAsset& asset,Json& out,std::string& error){
    Json props;if(!writeFunctionalAsset(asset,props,error))return false;
    Json graph=Json::object(),nodes=Json::array(),node=Json::object(),outputs=Json::array(),pos=Json::array();
    graph.set("version",Json::number(int64_t(2)));
    node.set("id",Json::string("functional"));node.set("type",Json::string("FunctionalVolumeOutput"));
    node.set("properties",std::move(props));pos.push(Json::number(int64_t(160)));pos.push(Json::number(int64_t(160)));node.set("position",std::move(pos));
    nodes.push(std::move(node));outputs.push(Json::string("functional"));graph.set("nodes",std::move(nodes));
    graph.set("links",Json::array());graph.set("outputs",std::move(outputs));out=std::move(graph);return true;
}
} // namespace aiverse::spectra::functional
