#include "tools/modeling/AnatomyAtlas.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
using namespace aiverse;
using namespace aiverse::modeling::anatomy;
namespace aiverse::platform { bool readContentFile(const std::string&,std::string&) {return false;} }

int main() {
    auto req=Json::parse(R"({"document":{"version":1,"language":"ru","progress":{"lesson":"arm"}},"render":false})");
    for (auto id:{"humerus.R","biceps.R","distal.R","humerus.R","heart","distal.R"}) {
        req.set("submit",Json::string(id));
        auto result=atlasPreview(req);
        req.set("document",Json::parse(result["document"].dump(-1)));
    }
    req.erase("submit");
    req.member("document").member("progress").set("score",Json::number(int64_t(3)));
    auto report=atlasPreview(req);
    AIVERSE_TEST_CHECK(report["lesson"].getInt("score")==2 && !report["lesson"]["review"][1].getBool("correct"));
    auto view=atlasPreview(Json::parse(R"({"document":{"version":1,"selected":"kidney.L","isolate":true,"lod":0,
                          "planes":[{"normal":[0,0,1],"offset":-0.011}]}})"));
    render::CameraXrFrame frame;
    for (int i=0;i<2;++i) {
        auto& eye=frame.eyes[i];
        eye.width=1024;eye.height=1024;eye.position={i?.032f:-.032f,1.28f,1};
        eye.orientation={0,0,0,1};eye.targetAssetKey=i+1;
    }
    auto select=[&](float x){return atlasXr(frame,render::Camera{},view["frame"],{x,1.13f,1},{0,0,-1});};
    auto hit=select(.073f);
    AIVERSE_TEST_CHECK(hit.structure=="kidney.L" && std::abs(hit.point.z+.011f)<.001f);
    AIVERSE_TEST_CHECK(hit.eyes[0].targetAssetKey!=hit.eyes[1].targetAssetKey);
    AIVERSE_TEST_CHECK(select(.236f).structure.empty());
    frame.eyes[1].targetAssetKey=1;
    bool rejected=false;
    try {(void)select(0);} catch(const std::exception&){rejected=true;}
    AIVERSE_TEST_CHECK(rejected);
    std::cout<<"Reopened exam, score recomputation and synthetic stereo rays passed. No hardware submission.\n";
}
