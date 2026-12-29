// Niagara-style graph compiler v1: standalone, genre-independent CPU smoke.
#include "engine/fx/SpectraFX.h"
#include "engine/fx/SpectraAuthoring.h"
#include "engine/fx/ParticleSystem.h"
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace nemi;
static void check(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

int main() {
    check(std::string(spectra::kName)=="Nemi SpectraFX","public SpectraFX identity");
    const Json base = Json::parse(R"JSON({
      "version": 1,
      "parameters": {
        "size": 0.5,
        "fade": [[0, "#ffffffff"], [1, "#ffffff00"]]
      },
      "nodes": [
        {"id":"spawn", "type":"Spawn", "properties":{"burst":6,"size":{"$param":"size"}}},
        {"id":"initialize","type":"Initialize","properties":{"life":1,"speed":0}},
        {"id":"update","type":"Update","properties":{"color":{"$param":"fade"}}},
        {"id":"sprite","type":"SpriteOutput","properties":{"texture":"builtin:spark"}},
        {"id":"ribbon","type":"RibbonOutput","properties":{"trail":{"time":0.6,"width":[[0,1],[1,0]]}}}
      ],
      "links": [
        {"from":"spawn","to":"initialize"},
        {"from":"initialize","to":"update"},
        {"from":"update","to":"sprite"},
        {"from":"update","to":"ribbon"}
      ],
      "outputs": ["sprite", "ribbon"]
    })JSON");
    spectra::Effect effect;
    std::vector<std::string> errors;
    check(spectra::compileGraph(base,effect,errors), "valid graph compile");
    check(effect.emitters.size()==2, "two output branches must generate two emitters");
    check(effect.emitters[0].burst==6, "spawn overlay lost");
    check(effect.emitters[0].size.min==0.5f, "default parameter lost");
    check(effect.emitters[1].hidden && effect.emitters[1].trail.enabled,
          "RibbonOutput must enable hidden ribbon particles");
    spectra::Runtime ps;
    ps.setQuality(fx::FxQuality::High);
    check(ps.init(nullptr), "headless particle init");
    const int id=ps.define("graph_smoke",effect);
    check(id>=0,"compiled effect must be accepted by legacy backend");
    check(ps.play(id,{0,0,0}).valid(), "compiled graph should play");
    ps.update(0.1f);
    std::vector<fx::FxParticleInfo> particles;
    ps.snapshot(particles);
    check(!particles.empty(), "compiled effect should emit particles");

    // The editor's typed module inspector and native C++ consumers share
    // exactly the same field schema and value validation.
    const auto fields=[catalog=fledge::graphNodes()](const char* type) {
        for(const Json& n:catalog["nodes"].items())if(n.getStr("type")==type)return n["fields"].size();
        return size_t(0);
    };
    for(const char* type:{"Spawn","Initialize","Update","SpriteOutput","DataInterface"})check(fields(type)>0,"fields missing");
    check(fields("Unknown")==0,"unknown node has fields");
    Json typed=Json::parse(R"({"version":1,"nodes":[
        {"id":"spawn","type":"Spawn","properties":{"burst":4,"opaqueExtra":{"keep":true}}},
        {"id":"init","type":"Initialize","properties":{}},
        {"id":"out","type":"SpriteOutput","properties":{"texture":"builtin:smoke"}}]})");
    std::string fieldError;
    const auto set=[&](const char* node,const char* field,const char* value) {
        Json args=Json::object();
        args.set("node",Json::string(node));args.set("property",Json::string(field));args.set("value",Json::parse(value));
        return fledge::editGraph(typed,"setTypedField",args,fieldError);
    };
    const auto properties=[&]()->const Json& {return typed["nodes"][size_t(0)]["properties"];};
    check(set("spawn","burst","32"),"typed burst edit");
    check(properties().getInt("burst")==32,"edited burst lost");
    check(properties()["opaqueExtra"].getBool("keep"),"unknown module was discarded");
    const Json before=typed;
    check(!set("spawn","burst","-1"),"negative burst should be invalid");
    check(typed==before,"invalid typed edit mutated node");
    check(!set("spawn","burst","\"32\""),"wrong integer type accepted");
    check(!set("spawn","rate","4000"),"out-of-range emission rate accepted");
    check(fledge::editGraph(typed,"removeTypedField",Json::parse(R"({"node":"spawn","property":"burst"})"),fieldError),
          "remove typed field failed");
    check(!properties().has("burst") && properties().has("opaqueExtra"),"removing field dropped unrelated properties");
    check(set("init","direction","[0,1,0]"),"typed direction rejected");
    check(!set("init","direction","[0,1]"),"short direction vector accepted");
    check(set("init","shape","\"cone\""),"valid shape rejected");
    check(!set("init","shape","\"unknown\""),"unknown spawn shape accepted");
    check(set("out","blend","\"additive\""),"valid blend rejected");
    check(!set("out","blend","\"invalid\""),"invalid blend accepted");
    Json typedGraph=base;
    typedGraph.find("nodes")->at(0).set("properties",properties());
    // This branch also has explicit burst from another output; ensure schema
    // manipulations do not affect unrelated graph nodes during compilation.
    typedGraph.find("nodes")->at(0).set("properties",Json::parse(R"({"burst":32})"));
    check(spectra::compileGraph(typedGraph,effect,errors) && effect.emitters[0].burst==32,
          "typed module edit failed to compile into the CPU renderer");

    // Editor visual node coordinates must survive serialization but not alter compilation.
    Json placed=base;
    placed.find("nodes")->at(0).set("position",Json::parse("[125.5,-72]"));
    check(spectra::compileGraph(placed,effect,errors),"valid visual node coordinates rejected");
    check(effect.emitters.size()==2 && effect.emitters[0].burst==6,
          "node layout metadata changed compiled effect");
    Json wrongPosition=placed;
    wrongPosition.find("nodes")->at(0).set("position",Json::parse("[1]"));
    check(!spectra::compileGraph(wrongPosition,effect,errors),
          "invalid node layout metadata accepted");
    wrongPosition=placed;
    wrongPosition.find("nodes")->at(0).set("position",Json::parse("[1000001,0]"));
    check(!spectra::compileGraph(wrongPosition,effect,errors),
          "unbounded canvas coordinates accepted");

    // V2 Data Interface authoring uses the same strict schema as the runtime
    // and must not corrupt an unfinished graph or its non-binding nodes.
    {
        Json bindingsDraft=spectra::authoring::newGraphV2();
        bindingsDraft.set("instanceParameters",Json::parse(
            R"JSON({"wind_lift":{"slot":0,"default":2,"min":0,"max":25}})JSON"));
        std::string bindingError;
        const auto bind=[&](const char* action,const Json& value) {
            Json args=Json::object();
            args.set("node",Json::string("wind_lift"));args.set("value",value);
            return fledge::editGraph(bindingsDraft,action,args,bindingError);
        };
        const Json good=Json::parse(
            R"JSON({"provider":"weather","channel":"up","fallback":2})JSON");
        check(bind("setDataInterface",good),
              "valid data interface editor binding rejected");
        const Json unchanged=bindingsDraft;
        const Json bad=Json::parse(
            R"JSON({"provider":"../unsafe","channel":"up","fallback":2})JSON");
        check(!bind("setDataInterface",bad),
              "editor accepted unsafe provider name");
        check(bindingsDraft==unchanged,
              "invalid Data Interface edit mutated graph");
        check(bind("removeDataInterface",Json()),
              "remove valid Data Interface binding failed");
        check(!bindingsDraft["dataInterfaces"].has("wind_lift"),
              "removed binding remained in graph");
    }

    const Json override = Json::parse(R"JSON({"size":2})JSON");
    check(spectra::compileGraph(base,override,effect,errors), "override compile");
    check(effect.emitters[0].size.min==2.0f, "parameter override lost");

    Json invalid = base;
    invalid.set("version",Json::number(int64_t(2)));
    check(spectra::compileGraph(invalid,effect,errors), "supported graph v2 rejected");
    invalid.set("version",Json::number(int64_t(3)));
    check(!spectra::compileGraph(invalid,effect,errors), "invalid version accepted");
    invalid = base;
    invalid.set("outputs",Json::parse(R"JSON(["update"])JSON"));
    check(!spectra::compileGraph(invalid,effect,errors), "non-output accepted");
    invalid = base;
    invalid.set("links",Json::parse(R"JSON([
        {"from":"spawn","to":"initialize"},
        {"from":"initialize","to":"update"},
        {"from":"update","to":"sprite"},
        {"from":"update","to":"ribbon"},
        {"from":"sprite","to":"spawn"}])JSON"));
    check(!spectra::compileGraph(invalid,effect,errors), "invalid graph cycle accepted");
    invalid = base;
    invalid.set("parameters",Json::object());
    check(!spectra::compileGraph(invalid,effect,errors), "unbound parameter accepted");
    invalid = base;
    invalid.set("outputs",Json::parse(R"JSON(["sprite","sprite"])JSON"));
    check(!spectra::compileGraph(invalid,effect,errors), "duplicate outputs accepted");

    // Regression: shared sub-expressions are memoized. A chain where every
    // node references its predecessor twice used to be re-evaluated 2^N
    // times per $curve sample (N=18 x 64 samples took ~16 s on the UI
    // thread); it must now be linear and produce the same values.
    {
        const auto chain=[](int n) {
            Json graph=Json::parse(R"JSON({"version":2,"nodes":[
                {"id":"n0","type":"AgeNormalized"},
                {"id":"sp","type":"Spawn","properties":{"burst":1}},
                {"id":"init","type":"Initialize","properties":{"life":1,"speed":0,"size":1}},
                {"id":"out","type":"SpriteOutput","properties":{"texture":"builtin:soft"}}],
                "links":[{"from":"sp","to":"init"},{"from":"init","to":"out"}],"outputs":["out"]})JSON");
            Json& nodes=*graph.find("nodes");
            for(int i=1;i<=n;++i) {
                const std::string prev="n"+std::to_string(i-1);
                nodes.push(Json::parse("{\"id\":\"n"+std::to_string(i)+
                    "\",\"type\":\"Add\",\"properties\":{\"a\":{\"$node\":\""+prev+
                    "\"},\"b\":{\"$node\":\""+prev+"\"}}}"));
            }
            nodes.at(2).find("properties")->set("sizeOverLife",Json::parse("{\"$curve\":\"n"+std::to_string(n)+"\",\"samples\":64}"));
            return graph;
        };
        for(const int n:{19,30}) {
            const auto start=std::chrono::steady_clock::now();
            const bool ok=spectra::compileGraph(chain(n),effect,errors);
            const double seconds=std::chrono::duration<double>(
                std::chrono::steady_clock::now()-start).count();
            check(seconds<5.0,"shared value references are not re-evaluated exponentially");
            if(n==19) {
                check(ok && effect.emitters[0].sizeOverLife.size()==64,"memoized chain samples the curve");
                check(effect.emitters[0].sizeOverLife[63].k==float(1<<19),"memoized chain keeps exact values");
                check(effect.emitters[0].sizeOverLife[32].k>0,"memo distinguishes sampling ages");
            } else {
                check(!ok && !errors.empty() && errors.back().find("depth")!=std::string::npos,
                      "over-deep chain fails with a readable depth error");
            }
        }
    }

    // Regression: the shared JSON parser rejects pathological nesting with
    // an error instead of overflowing the stack (500k '[' used to segfault).
    {
        bool rejected=false;
        try { (void)Json::parse(std::string(500000,'[')); }
        catch(const JsonError& e) {
            rejected=std::string(e.what()).find("nesting")!=std::string::npos;
        }
        check(rejected,"deeply nested JSON rejected with a readable error");
        rejected=false;
        try { (void)Json::parse(std::string(100000,'{')); }
        catch(const JsonError&) { rejected=true; }
        check(rejected,"deeply nested JSON objects rejected");
        const int okDepth=Json::kMaxParseDepth;
        const Json deep=Json::parse(std::string(size_t(okDepth),'[')+std::string(size_t(okDepth),']'));
        check(deep.isArray(),"JSON at the nesting limit still parses");
        rejected=false;
        try { (void)Json::parse(std::string(size_t(okDepth+1),'[')+std::string(size_t(okDepth+1),']')); }
        catch(const JsonError&) { rejected=true; }
        check(rejected,"JSON one level past the nesting limit rejected");
    }

    std::cout<<"PASS vfx_graph_compiler_test (graph branching, CPU backend, parameters, validation)\n";
}
