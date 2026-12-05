#include "tools/modeling/Vital.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
using namespace aiverse;
using namespace aiverse::modeling::anatomy;
namespace aiverse::platform { bool readContentFile(const std::string&,std::string&) {return false;} }

int main() {
    auto cues=Vital::example();
    Vital first(cues),second(Json::parse(cues.dump(-1)));
    series::Recording archive;
    AIVERSE_TEST_CHECK(archive.restore(first.motion().encode()));
    AIVERSE_TEST_CHECK(archive.encode()==second.motion().encode());
    for (int t=3600;t>=0;t-=25) {
        auto frame=second.sample(t).report();
        AIVERSE_TEST_CHECK(frame.dump(-1)==first.sample(t).report().dump(-1));
        AIVERSE_TEST_CHECK(frame["face"].size()==52);
    }
    using C=vivid::Channel;
    AIVERSE_TEST_CHECK(first.sample(750).face.value(C::EyeBlinkLeft)==.5f);
    AIVERSE_TEST_CHECK(first.sample(800).face.value(C::EyeBlinkRight)==1);
    AIVERSE_TEST_CHECK(first.sample(900).face.value(C::MouthSmileLeft)>.5f);
    AIVERSE_TEST_CHECK(first.sample(900).face.value(C::EyeLookOutLeft)>.4f);
    auto peak=first.sample(1500);
    AIVERSE_TEST_CHECK(peak.posture.breath==1 && peak.face.value(C::JawOpen)>0);
    AIVERSE_TEST_CHECK(peak.posture.tremorDegrees==2 && first.sample(1600).posture.tremorDegrees==-2);
    AIVERSE_TEST_CHECK(peak.dna.skin.melaninColor[0]>first.sample(2600).dna.skin.melaninColor[0]);
    AIVERSE_TEST_CHECK(first.sample(2600).fatigue>.8f && first.sample(3600).fatigue==0);
    for (auto bad:{R"([{"ms":0},{"ms":0}])",R"([{"ms":0},{"ms":1,"emotion":"missing"}])",
                   R"([{"ms":0},{"ms":2,"lidMm":11}])"}) {
        bool failed=false;
        try {Vital invalid(Json::parse(bad));} catch(const std::exception&){failed=true;}
        AIVERSE_TEST_CHECK(failed);
    }
    std::cout<<"VITAL timed responses, random seek and recording replay passed\n";
}
