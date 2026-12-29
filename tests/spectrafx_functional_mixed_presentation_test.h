#pragma once
#include "engine/fx/SpectraAuthoring.h"
#include "engine/fx/SpectraFunctionalPresets.h"
#include "engine/fx/SpectraSceneVolumeWorld.h"
namespace nemi::spectra::functional::tests {
template<class Check> void mixedPresentationContracts(Check check){
    SceneFunctionalAsset asset;std::string error;std::vector<std::string> errors;
    check(presets::make("fire",asset));
    Json graph;check(writeFunctionalGraph(asset,graph,error));
    volume::PresentationGraph compiled;
    check(volume::compilePresentationGraph(graph,Json::object(),compiled,errors)&&compiled.functionalVolume&&!compiled.volume&&!compiled.particles);
    check(fledge::editGraph(graph,"addVolume",Json::parse(R"({"preset":"smoke"})"),error));
    check(volume::compilePresentationGraph(graph,Json::object(),compiled,errors)&&compiled.functionalVolume&&compiled.volume&&!compiled.particles);
    auto particleGraph=authoring::newGraphV2();
    check(appendFunctionalGraph(particleGraph,asset,error));
    check(volume::compilePresentationGraph(particleGraph,Json::object(),compiled,errors)&&compiled.functionalVolume&&compiled.particles&&!compiled.volume);
    check(fledge::editGraph(particleGraph,"addVolume",Json::parse(R"({"preset":"smoke"})"),error));
    check(volume::compilePresentationGraph(particleGraph,Json::object(),compiled,errors)&&compiled.functionalVolume&&compiled.particles&&compiled.volume);
    check(!hasFunctionalGraph(compiled.particleGraph)&&!volume::hasVolume(compiled.particleGraph));
    const auto good=particleGraph;auto bad=good;
    Json edge=Json::object();edge.set("from",Json::string("spawn"));edge.set("to",Json::string("functional"));bad.find("links")->push(edge);
    check(!volume::compilePresentationGraph(bad,Json::object(),compiled,errors)&&compiled.functionalVolume&&compiled.volume&&compiled.particles);
    // Capacity and isolation contract; no native allocation is performed here.
    volume::VolumeViewRenderers views;
    auto* primary=views.acquire(0);check(primary&&views.acquire(0)==primary);
    auto* first=views.acquire(1);check(first&&first!=primary&&views.acquire(1)==first);
    for(uint64_t i=2;i<=4;++i)check(views.acquire(i)!=nullptr);
    check(views.acquire(5)==nullptr&&views.allocatedBytes()==0);
    views.retain({2,3,4});check(views.acquire(5)!=nullptr);views.shutdown();
    check(views.allocatedBytes()==0&&views.acquire(0)==primary);
}
}
