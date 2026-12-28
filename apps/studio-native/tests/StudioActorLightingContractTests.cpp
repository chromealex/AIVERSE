#include "apps/studio-native/StudioActorLightingContract.h"
#include "tests/TestCheck.h"
#include <iostream>
using namespace nemi::studio;
int main() {
    NEMI_TEST_CHECK(validActorLightingChange("studio.lightingSet","time",.5,true,false,{},false));
    NEMI_TEST_CHECK(!validActorLightingChange("studio.lightingSet","time",1.5,true,false,{},false));
    NEMI_TEST_CHECK(!validActorLightingChange("studio.lightingSet","name",.5,true,false,{},false));
    NEMI_TEST_CHECK(validActorLightingChange("studio.lightUpdate","name",0,false,true,"Sun",false));
    NEMI_TEST_CHECK(validActorLightingChange("studio.lightUpdate","nightOnly",0,false,false,{},true));
    NEMI_TEST_CHECK(!validActorLightingChange("studio.lightUpdate","deleteAll",0,false,false,{},true));
    NEMI_TEST_CHECK(!validActorLightingChange("someArbitraryOp","x",0,true,false,{},false));
    std::cout << "Studio actor lighting authorization PASS\n";
}
