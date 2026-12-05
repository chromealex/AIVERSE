#pragma once
#include "engine/fx/SpectraFunctionalGraph.h"
#include "engine/fx/SpectraFunctionalPresets.h"
namespace aiverse::spectra::functional::tests {
template<class Check> void functionalAssetContracts(Check check){
    std::string error;
    for(const std::string name:{"fire","smoke","explosion","fog","cloud","magic"}){
        SceneFunctionalAsset a,b,c;Json doc,graph,again;
        check(presets::make(name,a));check(writeFunctionalAsset(a,doc,error));
        check(readFunctionalAsset(Json::parse(doc.dump()),b,error));
        check(writeFunctionalAsset(b,again,error)&&again==doc);
        check(writeFunctionalGraph(a,graph,error));
        check(compileFunctionalGraph(Json::parse(graph.dump()),Json::object(),c,error));
        check(writeFunctionalAsset(c,again,error)&&again==doc);
        Field x,y;check(x.compile(a.definition)&&y.compile(c.definition));
        for(float t:{.1f,.55f,1.2f,2.1f})for(float lod:{0.f,.5f,1.f,1.5f,2.f,2.5f,3.f})
          for(int z=-8;z<=8;++z)for(int py=0;py<=12;++py)for(int px=-8;px<=8;++px){
            Sample u,v;float3 pos{.2f*px,.2f*py,.2f*z};
            check(x.sampleFiltered(pos,t,lod,u)&&y.sampleFiltered(pos,t,lod,v));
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
        bad=graph;bad.find("nodes")->push(graph["nodes"][size_t(0)]);check(!compileFunctionalGraph(bad,Json::object(),c,error));
        check(writeFunctionalAsset(c,again,error)&&again==doc);
    }
    SceneFunctionalAsset a,b;Json doc,again,graph;
    for(unsigned i=0;i<6;++i){Part p;p.shape=PartShape(i);p.seed=UINT32_MAX-i;p.noise=std::numeric_limits<float>::denorm_min();a.definition.parts[a.definition.count++]=p;}
    Mask m;m.shape=MaskShape::Box;m.invert=true;a.definition.masks[a.definition.maskCount++]=m;
    a.definition.parts[0].maskBits=1;a.filtered=true;a.level=2.5f;
    check(writeFunctionalAsset(a,doc,error)&&readFunctionalAsset(Json::parse(doc.dump()),b,error)&&writeFunctionalAsset(b,again,error)&&doc==again);
    check(b.definition.parts[0].seed==UINT32_MAX&&b.definition.parts[0].noise==std::numeric_limits<float>::denorm_min());
    check(writeFunctionalGraph(a,graph,error));
    Json override=Json::object();override.set("density",Json::number(int64_t(1)));
    check(!compileFunctionalGraph(graph,override,b,error));
    auto bad=doc;bad.find("asset")->find("definition")->find("parts")->at(0).set("seed",Json::numberText("4294967296"));check(!readFunctionalAsset(bad,b,error));
    bad=doc;bad.find("asset")->find("definition")->find("parts")->at(0).set("seed",Json::numberText("1.5"));check(!readFunctionalAsset(bad,b,error));
    bad=doc;auto* list=bad.find("asset")->find("definition")->find("parts");while(list->size()<=kMaxParts)list->push(Json::object());check(!readFunctionalAsset(bad,b,error));
    check(!presets::make("invalid",a));
    // Studio applies a complete edited asset through the same graph compiler.
    check(presets::make("fire",a)&&writeFunctionalGraph(a,graph,error));
    const auto original=graph;
    auto props=graph["nodes"][size_t(0)]["properties"];
    props.find("asset")->find("definition")->find("parts")->at(0).set("density",Json::numberText("0.75"));
    check(replaceFunctionalProperties(graph,"functional",props,error));
    check(compileFunctionalGraph(graph,Json::object(),b,error)&&b.definition.parts[0].density==.75f);
    check(graph["nodes"][size_t(0)]["position"]==original["nodes"][size_t(0)]["position"]);
    const auto committed=graph;
    props.find("asset")->find("definition")->set("globalMaskBits",Json::number(int64_t(65535)));
    check(!replaceFunctionalProperties(graph,"functional",props,error)&&graph==committed);
    check(!replaceFunctionalProperties(graph,"missing",props,error)&&graph==committed);
    check(!replaceFunctionalProperties(graph,"functional",Json::array(),error)&&graph==committed);
    // Preserve independent gas/particle graph topology and metadata.
    Json other=Json::parse(R"({"version":2,"parameters":{},"nodes":[{"id":"functional","type":"Spawn","properties":{"burst":16}},{"id":"out","type":"SpriteOutput","properties":{"texture":"builtin:soft"}}],"links":[{"from":"functional","to":"out"}],"outputs":["out"],"metadata":{"name":"keep"}})");
    const auto originalOther=other;
    check(appendFunctionalGraph(other,a,error)&&other["nodes"].size()==3&&other["outputs"].size()==2);
    check(other["nodes"][size_t(2)].getStr("id")=="functional_2");
    Json rest;SceneFunctionalAsset mixed;
    check(splitFunctionalGraph(other,mixed,rest,error)&&rest==originalOther);
    auto mixedProps=other["nodes"][size_t(2)]["properties"];
    mixedProps.find("asset")->set("level",Json::numberText("1.5"));
    check(replaceFunctionalProperties(other,"functional_2",mixedProps,error));
    check(splitFunctionalGraph(other,mixed,rest,error)&&rest==originalOther&&mixed.level==1.5f);
    const auto mixedGood=other;const auto goodRest=rest;
    check(!appendFunctionalGraph(other,a,error)&&other==mixedGood);
    auto cross=other;cross.find("links")->push(Json::parse(R"({"from":"functional","to":"functional_2"})"));
    check(!splitFunctionalGraph(cross,mixed,rest,error)&&rest==goodRest&&mixed.level==1.5f);
    auto duplicate=other;duplicate.find("outputs")->push(Json::string("functional_2"));
    check(!splitFunctionalGraph(duplicate,mixed,rest,error)&&rest==goodRest);
    auto missing=other;missing.find("outputs")->eraseAt(1);
    check(!splitFunctionalGraph(missing,mixed,rest,error)&&rest==goodRest);
    auto multiple=other;auto extra=other["nodes"][size_t(2)];extra.set("id",Json::string("extra"));multiple.find("nodes")->push(extra);multiple.find("outputs")->push(Json::string("extra"));
    check(!splitFunctionalGraph(multiple,mixed,rest,error)&&rest==goodRest);
    mixedProps.find("asset")->set("level",Json::numberText("4"));
    check(!replaceFunctionalProperties(other,"functional_2",mixedProps,error)&&other==mixedGood);
}
}
