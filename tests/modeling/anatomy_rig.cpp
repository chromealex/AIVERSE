#include "tools/modeling/AnatomyRig.h"
#include "tests/AlwaysCheck.h"
#include <cmath>
#include <iostream>
using namespace aiverse;
using namespace aiverse::modeling;
using namespace aiverse::modeling::anatomy;
namespace aiverse::platform { bool readContentFile(const std::string&,std::string&) {return false;} }

int main() {
    vivid::HumanDNA dna;
    dna.anatomy.heightMeters=1.914f;
    dna.anatomy.shoulderWidth=.75f;
    View v;
    v.lod=1;
    auto doc=rigDocument(teachingBody(),v,dna,{90,90,60,1,30,0});
    auto model=build(doc).model;
    std::vector<mat4> rest,flex;
    worldMatrices(*model,evaluateRig(*model,doc["graph"],0),rest);
    worldMatrices(*model,evaluateRig(*model,doc["graph"],1),flex);
    auto point=[&](const auto& matrices,std::string id) {
        return matrices.at(model->findNode(id)).transformPoint({});
    };
    AIVERSE_TEST_CHECK(std::abs(point(rest,"heart").y-teachingBody().at("heart").center.y*1.914f/1.7194712f)<.0001f);
    for (std::string side:{".L",".R"}) {
        for (std::string id:{"humerus","arm","brachial","median","biceps"}) {
            auto before=point(rest,id+side)-point(rest,"shoulder"+side);
            auto after=point(flex,id+side)-point(flex,"shoulder"+side);
            AIVERSE_TEST_CHECK(std::abs(length(before)-length(after))<.0001f);
            AIVERSE_TEST_CHECK(std::abs(after.x)>.09f);
        }
        AIVERSE_TEST_CHECK(point(flex,"hand"+side).z>.265f);
        AIVERSE_TEST_CHECK(point(flex,"foot"+side).z<-.2f);
        AIVERSE_TEST_CHECK(point(flex,"lung"+side).y>point(rest,"lung"+side).y);
        auto i=model->findNode("biceps"+side);
        auto axis=[](const auto& m){return length(m.transformPoint({1,0,0})-m.transformPoint({}));};
        AIVERSE_TEST_CHECK(axis(flex.at(i))>axis(rest.at(i)));
    }
    auto frame=inspectRig(doc);
    AIVERSE_TEST_CHECK(frame["parts"].size()==125);
    bool rejected=false;
    try {(void)rigDocument(teachingBody(),v,dna,{190});} catch(const std::exception&){rejected=true;}
    AIVERSE_TEST_CHECK(rejected);
    std::cout<<"MotionWeave pose, VIVID proportions, breathing and bilateral bindings passed\n";
}
