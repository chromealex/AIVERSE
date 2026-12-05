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
// Split a single independent functional output from a presentation graph.
// Cross-domain links are not interpreted as simulation coupling.
inline bool splitFunctionalGraph(const Json& graph,SceneFunctionalAsset& asset,Json& remainder,std::string& error){
    const auto fail=[&](const char* why){error=why;return false;};
    double version=0;
    if(!asset_codec::uniqueObject(graph)||!asset_codec::numeric(graph["version"],version)||version!=2||
       !graph["nodes"].isArray()||graph["nodes"].size()>256||!graph["links"].isArray()||graph["links"].size()>512||
       !graph["outputs"].isArray()||graph["outputs"].size()>16)return fail("Invalid presentation graph envelope");
    std::set<std::string> ids,outputs;
    Json functionalNode,restNodes=Json::array(),restOutputs=Json::array();
    std::string id;
    for(const auto& n:graph["nodes"].items()){
        const auto key=n.getStr("id");
        if(!asset_codec::uniqueObject(n)||key.empty()||key.size()>64||!ids.insert(key).second)return fail("Invalid or duplicate node ID");
        if(n.getStr("type")=="FunctionalVolumeOutput"){
            if(!id.empty())return fail("Only one functional output per presentation graph");
            id=key;functionalNode=n;
        }else restNodes.push(n);
    }
    if(id.empty())return fail("Missing functional output");
    for(const auto& o:graph["outputs"].items()){
        if(!o.isString()||!ids.count(o.str())||!outputs.insert(o.str()).second)return fail("Invalid or duplicate graph output");
        if(o.str()!=id)restOutputs.push(o);
    }
    if(!outputs.count(id))return fail("Functional output must be published");
    for(const auto& link:graph["links"].items()){
        if(!asset_codec::uniqueObject(link)||!ids.count(link.getStr("from"))||!ids.count(link.getStr("to")))return fail("Invalid graph link");
        if(link.getStr("from")==id||link.getStr("to")==id)return fail("Functional output has no execution or data ports");
    }
    SceneFunctionalAsset candidate;
    if(restNodes.size()==0){
        if(!compileFunctionalGraph(graph,Json::object(),candidate,error))return false;
    }else{
        Json pure=Json::object(),nodes=Json::array(),published=Json::array();
        nodes.push(functionalNode);published.push(Json::string(id));
        pure.set("version",Json::number(int64_t(2)));pure.set("nodes",std::move(nodes));
        pure.set("links",Json::array());pure.set("outputs",std::move(published));
        if(!compileFunctionalGraph(pure,Json::object(),candidate,error))return false;
        if(!restOutputs.size())return fail("Other branches require their own output");
    }
    Json rest=graph;rest.set("nodes",std::move(restNodes));rest.set("outputs",std::move(restOutputs));
    asset=std::move(candidate);remainder=std::move(rest);error.clear();return true;
}
// A failed inspector edit must not mutate the last valid graph. Mixed
// presentation owners also compile the remainder before publishing.
inline bool replaceFunctionalProperties(Json& graph,const std::string& id,const Json& properties,std::string& error){
    Json candidate=graph;
    auto* nodes=candidate.find("nodes");Json* found=nullptr;
    if(nodes&&nodes->isArray())for(auto& n:nodes->itemsMut())
        if(n.getStr("id")==id&&n.getStr("type")=="FunctionalVolumeOutput"){found=&n;break;}
    if(!found||!properties.isObject()){error="Select a functional output and provide asset properties";return false;}
    found->set("properties",properties);
    SceneFunctionalAsset asset;Json rest;
    if(!splitFunctionalGraph(candidate,asset,rest,error))return false;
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
// Append a separate functional branch without modifying existing node IDs,
// properties, links or metadata. Full presentation validation is by caller.
inline bool appendFunctionalGraph(Json& graph,const SceneFunctionalAsset& asset,std::string& error){
    if(!graph.isObject()||!graph["nodes"].isArray()||graph["nodes"].size()>=256||
       !graph["links"].isArray()||graph["links"].size()>512||!graph["outputs"].isArray()||
       graph["outputs"].size()>=16||hasFunctionalGraph(graph)){error="Cannot append functional branch";return false;}
    Json pure;if(!writeFunctionalGraph(asset,pure,error))return false;
    Json candidate=graph;
    auto node=pure["nodes"][size_t(0)];std::set<std::string> used;
    for(const auto& n:graph["nodes"].items())used.insert(n.getStr("id"));
    std::string id="functional";for(unsigned i=2;used.count(id);++i)id="functional_"+std::to_string(i);
    node.set("id",Json::string(id));candidate.find("nodes")->push(std::move(node));candidate.find("outputs")->push(Json::string(id));
    SceneFunctionalAsset checked;Json rest;if(!splitFunctionalGraph(candidate,checked,rest,error))return false;
    graph=std::move(candidate);return true;
}
} // namespace aiverse::spectra::functional
