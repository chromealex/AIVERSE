#include <nemilib/modeling/Inspector.h>
#include "tests/AlwaysCheck.h"
#include "libraries/modeling/FledgeMesh.h"
#include <limits>
#include <cmath>
#include <iostream>
using namespace nemi;
using namespace nemi::modeling;
namespace nemi::platform {
bool readContentFile(const std::string&,std::string&) { return false; }
}
int main(int argc,char** argv) {
    NEMI_TEST_CHECK(argc==2);
    for (float v : {-0.f, 0.1f, std::nextafter(1.f, 2.f), std::numeric_limits<float>::min(), std::numeric_limits<float>::max()}) {
        const float decoded = float(Json::parse(same(v).dump(-1)).toDouble());
        NEMI_TEST_CHECK(decoded == v && std::signbit(decoded) == std::signbit(v));
    }
    auto doc=Json::parse(R"({"version":1,"nodes":[{"id":"cube","geometry":{"kind":"box"}},
        {"id":"sphere","geometry":{"kind":"sphere","radius":1,"segments":64,"rings":32}},
        {"id":"open","geometry":{"kind":"mesh","vertices":[[0,0,0],[1,0,0],[0,1,0]],"indices":[0,1,2]}}]})");
    auto model=build(doc).model;
    auto s=Json::parse(R"({"planes":[{"normal":[0,0,1],"offset":0}],"marks":[
      {"kind":"angle","anchors":[{"node":"cube","local":[1,0,0]},{"node":"cube","local":[0,0,0]},{"node":"cube","local":[0,1,0]}]},
      {"kind":"surface","anchors":[{"node":"cube","face":0,"weights":[1,0,0]},{"node":"cube","face":2,"weights":[1,0,0]}]},
      {"kind":"diameter","anchors":[{"node":"sphere","local":[0,0,0]},{"node":"sphere","local":[0,1,0]}]},
      {"kind":"region","anchors":[{"node":"cube","local":[1,0,0]},{"node":"cube","local":[0,0,0]},{"node":"cube","local":[0,1,0]}]}
    ]})");
    auto f=inspectModel(*model,s);
    auto& cube=f["parts"][0];auto& sphere=f["parts"][1];auto& open=f["parts"][2];
    NEMI_TEST_CHECK(cube.getBool("closed") && cube["area"].toDouble()==6 && std::abs(cube["volume"].toDouble()-1)<1e-6);
    NEMI_TEST_CHECK(cube["contour"].size()==48 && cube["caps"].size()>0);
    NEMI_TEST_CHECK(sphere.getBool("closed") && std::abs(sphere["area"].toDouble()-12.56637)<.04);
    NEMI_TEST_CHECK(std::abs(sphere["volume"].toDouble()-4.18879)<.02);
    NEMI_TEST_CHECK(!open.getBool("closed") && open["volume"].isNull() && open["caps"].size()==0);
    NEMI_TEST_CHECK(std::abs(f["marks"][0]["value"].toDouble()-90)<.001);
    NEMI_TEST_CHECK(f["marks"][1]["value"].toDouble()>=1 && f["marks"][2]["value"].toDouble()==2);
    NEMI_TEST_CHECK(f["marks"][3]["value"].toDouble()==.5);
    auto box=inspectModel(*model,Json::parse(R"({"box":[[-0.1,-0.2,-0.3],[0.1,0.2,0.3]],"isolate":"cube"})"));
    NEMI_TEST_CHECK(box["planes"].size()==24 && box["parts"][1]["alpha"].toDouble()==0);
    NEMI_TEST_CHECK(box["parts"][0]["caps"].size()>0);
    for (size_t i=0;i<box["parts"][0]["caps"].size();++i)
        NEMI_TEST_CHECK(std::abs(box["parts"][0]["caps"][i].toDouble())<=.1*(1+i%3)+1e-6);
    auto demo=Json::parseFile(argv[1]);
    demo.member("inspector").member("marks").push(Json::parse(R"({"kind":"point","anchors":[{"node":"Core","face":0,"weights":[0.3,0.3,0.4]}]})"));
    auto reopened=Json::parse(demo.dump(-1));
    auto asset=build(reopened).model;
    auto a=inspectModel(*asset,reopened["inspector"]);
    auto b=inspectModel(*asset,reopened["inspector"],Json::parse(R"({"clip":"Slide","time":1})"));
    for (int i:{0,1,2}) NEMI_TEST_CHECK(std::abs(b["marks"][i]["points"][0][0].toDouble()-a["marks"][i]["points"][0][0].toDouble()-.16)<1e-5);
    NEMI_TEST_CHECK(std::abs(b["marks"][1]["value"].toDouble()-.42)<1e-5);
    for (auto key:{"contour","caps"}) {
        auto& data=b["parts"][1][key];
        NEMI_TEST_CHECK(data.size()>0);
        for(size_t i=0;i<data.size();i+=3) NEMI_TEST_CHECK(std::abs(data[i].toDouble()-.09)<1e-5);
    }
    NEMI_TEST_CHECK(a["parts"][0]["alpha"].toDouble()<.3 && inspectModel(*asset,Json{})["parts"][0]["alpha"].toDouble()==1);
    for (auto bad:{R"({"planes":[{"normal":[0,0,0]}]})",R"({"marks":[{"kind":"point","anchors":[{"node":"Core","face":99,"weights":[1,0,0]}]}]})",R"({"opacity":{"Core":2}})"}) {
        bool rejected=false;
        try { inspectModel(*asset,Json::parse(bad)); } catch(const std::exception&) {rejected=true;}
        NEMI_TEST_CHECK(rejected);
    }
    std::cout<<"Inspector dimensions, topology, clipping, shell restoration and pose anchors passed\n";
}
