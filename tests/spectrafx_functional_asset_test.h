#pragma once
#include <cstring>
#include "engine/fx/fledge/EffectGraph.h"
#include "engine/fx/SpectraVolumeGraph.h"
namespace nemi::spectra::functional::tests {
inline bool edited(Json& graph,const char* action,const char* name,const Json& value,std::string& error){
    Json args=Json::object();args.set("node",Json::string("functional"));args.set(name,value);
    return fledge::editGraph(graph,action,args,error);
}
inline bool fieldOf(const Json& graph,const Json& overrides,SceneFunctionalAsset& out,Json* rest=nullptr){
    volume::PresentationGraph parts;std::vector<std::string> errors;
    if(!volume::compilePresentationGraph(graph,overrides,parts,errors)||!parts.functionalVolume)return false;
    out=parts.functionalAsset;if(rest)*rest=parts.particleGraph;return true;
}
template<class Check> void functionalAssetContracts(Check check){
    std::string error;
    for(const std::string name:{"fire","smoke","explosion","fog","cloud","magic"}){
        SceneFunctionalAsset a,b,c;Json doc,graph,again;
        check(makeFunctionalPreset(name,a));check(writeFunctionalAsset(a,doc,error));
        check(readFunctionalAsset(Json::parse(doc.dump()),b,error));
        check(writeFunctionalAsset(b,again,error)&&again==doc);
        check((graph=Json::object(),edited(graph,"newFunctional","asset",doc,error)));
        check(fieldOf(Json::parse(graph.dump()),Json::object(),c));
        check(writeFunctionalAsset(c,again,error)&&again==doc);
        Field x,y;check(x.compile(a.definition)&&y.compile(c.definition));
        for(float t:{.1f,.55f,1.2f,2.1f})for(float lod:{0.f,.5f,1.f,1.5f,2.f,2.5f,3.f})
          for(int z=-8;z<=8;++z)for(int py=0;py<=12;++py)for(int px=-8;px<=8;++px){
            Sample u,v;float3 pos{.2f*px,.2f*py,.2f*z};
            check(x.sample(pos,t,lod,u,Field::Detail::Filtered)&&y.sample(pos,t,lod,v,Field::Detail::Filtered));
            check(u.density==v.density&&u.scatteringDensity==v.scatteringDensity&&u.temperature==v.temperature&&
                  u.emission.x==v.emission.x&&u.emission.y==v.emission.y&&u.emission.z==v.emission.z&&
                  u.velocity.x==v.velocity.x&&u.velocity.y==v.velocity.y&&u.velocity.z==v.velocity.z);
        }
        const auto reject=[&](Json bad){check(!readFunctionalAsset(bad,b,error));check(writeFunctionalAsset(b,again,error)&&again==doc);};
        auto bad=doc;bad.set("version",Json::number(int64_t(2)));reject(bad);
        bad=doc;bad.find("asset")->set("filtered",Json::number(int64_t(1)));reject(bad);
        bad=doc;bad.find("asset")->set("unexpected",Json::fromBool(true));reject(bad);
        bad=doc;bad.find("asset")->find("definition")->set("globalMaskBits",Json::number(int64_t(65535)));reject(bad);
        bad=doc;bad.find("asset")->find("definition")->find("parts")->at(0).set("density",Json::numberText("1e+"));reject(bad);
        bad=doc;bad.find("asset")->find("definition")->find("parts")->at(0).set("shape",Json::string("unknown"));reject(bad);
        bad=doc;bad.find("asset")->membersMut().emplace_back("level",Json::number(int64_t(1)));reject(Json::parse(bad.dump(-1)));
        bad=graph;bad.find("nodes")->push(graph["nodes"][size_t(0)]);check(!fieldOf(bad,Json::object(),c));
        check(writeFunctionalAsset(c,again,error)&&again==doc);
    }
    SceneFunctionalAsset a,b;Json doc,again,graph;
    for(unsigned i=0;i<6;++i){Part p;p.shape=PartShape(i);p.seed=UINT32_MAX-i;p.noise=std::numeric_limits<float>::denorm_min();a.definition.parts[a.definition.count++]=p;}
    Mask m;m.shape=MaskShape::Box;m.invert=true;a.definition.masks[a.definition.maskCount++]=m;
    a.definition.parts[0].maskBits=1;a.filtered=true;a.level=2.5f;
    check(writeFunctionalAsset(a,doc,error)&&readFunctionalAsset(Json::parse(doc.dump()),b,error)&&writeFunctionalAsset(b,again,error)&&doc==again);
    check(b.definition.parts[0].seed==UINT32_MAX&&b.definition.parts[0].noise==std::numeric_limits<float>::denorm_min());
    check((graph=Json::object(),edited(graph,"newFunctional","asset",doc,error)));
    Json override=Json::object();override.set("density",Json::number(int64_t(1)));
    check(!fieldOf(graph,override,b));
    auto bad=doc;bad.find("asset")->find("definition")->find("parts")->at(0).set("seed",Json::numberText("4294967296"));check(!readFunctionalAsset(bad,b,error));
    bad=doc;bad.find("asset")->find("definition")->find("parts")->at(0).set("seed",Json::numberText("1.5"));check(!readFunctionalAsset(bad,b,error));
    bad=doc;auto* list=bad.find("asset")->find("definition")->find("parts");while(list->size()<=kMaxParts)list->push(Json::object());check(!readFunctionalAsset(bad,b,error));
    check(!makeFunctionalPreset("invalid",a));
    // What a document leaves out is what the struct begins with.
    SceneFunctionalAsset first,read;first.definition.count=first.definition.maskCount=1;
    const auto least=Json::parse(R"({"format":"aiverse.spectrafx.functional-volume","version":1,"asset":{"definition":{"parts":[{}],"masks":[{}]}}})");
    check(readFunctionalAsset(least,read,error)&&std::memcmp(static_cast<const void*>(&read),&first,sizeof first)==0);
    volume::Asset gas;const auto leastGas=Json::parse(R"({"format":"aiverse.spectrafx.volume","version":1,"simulation":{},"lights":[{}],"sources":[{}]})");
    const volume::Config box;const volume::Material look;const volume::Source source;const volume::AuthoredLight lamp;
    check(volume::readAsset(leastGas,gas,error)&&std::memcmp(static_cast<const void*>(&gas.simulation),&box,sizeof box)==0&&
          std::memcmp(static_cast<const void*>(&gas.material),&look,sizeof look)==0&&gas.sources.size()==1&&gas.lights.size()==1&&
          std::memcmp(static_cast<const void*>(&gas.sources[0]),&source,sizeof source)==0&&
          std::memcmp(static_cast<const void*>(&gas.lights[0]),&lamp,sizeof lamp)==0);
    // Studio applies a complete edited asset through the same graph compiler.
    check(makeFunctionalPreset("fire",a)&&writeFunctionalAsset(a,doc,error)&&(graph=Json::object(),edited(graph,"newFunctional","asset",doc,error)));
    const auto original=graph;
    auto props=graph["nodes"][size_t(0)]["properties"];
    props.find("asset")->find("definition")->find("parts")->at(0).set("density",Json::numberText("0.75"));
    check(edited(graph,"replaceFunctionalProperties","value",props,error));
    check(fieldOf(graph,Json::object(),b)&&b.definition.parts[0].density==.75f);
    check(graph["nodes"][size_t(0)]["position"]==original["nodes"][size_t(0)]["position"]);
    const auto committed=graph;
    props.find("asset")->find("definition")->set("globalMaskBits",Json::number(int64_t(65535)));
    check(!edited(graph,"replaceFunctionalProperties","value",props,error)&&graph==committed);
    check(!fledge::editGraph(graph,"replaceFunctionalProperties",Json::parse(R"({"node":"missing","value":{}})"),error)&&graph==committed);
    check(!edited(graph,"replaceFunctionalProperties","value",Json::array(),error)&&graph==committed);
    // Preserve independent gas/particle graph topology and metadata.
    Json other=Json::parse(R"({"version":2,"parameters":{},"nodes":[{"id":"functional","type":"Spawn","properties":{"burst":16}},{"id":"first","type":"Initialize","properties":{}},{"id":"out","type":"SpriteOutput","properties":{"texture":"builtin:soft"}}],"links":[{"from":"functional","to":"first"},{"from":"first","to":"out"}],"outputs":["out"],"metadata":{"name":"keep"}})");
    const auto originalOther=other;
    check(edited(other,"addFunctional","asset",doc,error)&&other["nodes"].size()==4&&other["outputs"].size()==2);
    check(other["nodes"][size_t(3)].getStr("id")=="functional_2");
    Json rest;SceneFunctionalAsset mixed;
    check(fieldOf(other,Json::object(),mixed,&rest)&&rest==originalOther);
    const auto replaced=[&](const Json& value){
        Json args=Json::object();args.set("node",Json::string("functional_2"));args.set("value",value);
        return fledge::editGraph(other,"replaceFunctionalProperties",args,error);
    };
    auto mixedProps=other["nodes"][size_t(3)]["properties"];
    mixedProps.find("asset")->set("level",Json::numberText("1.5"));
    check(replaced(mixedProps));
    check(fieldOf(other,Json::object(),mixed,&rest)&&rest==originalOther&&mixed.level==1.5f);
    const auto mixedGood=other;const auto goodRest=rest;
    check(!edited(other,"addFunctional","asset",doc,error)&&other==mixedGood);
    auto cross=other;cross.find("links")->push(Json::parse(R"({"from":"functional","to":"functional_2"})"));
    check(!fieldOf(cross,Json::object(),mixed,&rest)&&rest==goodRest&&mixed.level==1.5f);
    auto duplicate=other;duplicate.find("outputs")->push(Json::string("functional_2"));
    check(!fieldOf(duplicate,Json::object(),mixed,&rest)&&rest==goodRest);
    auto missing=other;missing.find("outputs")->eraseAt(1);
    check(!fieldOf(missing,Json::object(),mixed,&rest)&&rest==goodRest);
    auto multiple=other;auto extra=other["nodes"][size_t(3)];extra.set("id",Json::string("extra"));multiple.find("nodes")->push(extra);multiple.find("outputs")->push(Json::string("extra"));
    check(!fieldOf(multiple,Json::object(),mixed,&rest)&&rest==goodRest);
    mixedProps.find("asset")->set("level",Json::numberText("4"));
    check(!replaced(mixedProps)&&other==mixedGood);
}
}
