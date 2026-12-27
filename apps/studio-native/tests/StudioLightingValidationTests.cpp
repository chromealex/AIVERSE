#include "apps/studio-native/StudioLightingValidation.h"
#include "tests/TestCheck.h"
#include <limits>
#include <iostream>
using namespace nemi::studio;
int main() {
    NEMI_TEST_CHECK(validLightingScalar("time",0)); NEMI_TEST_CHECK(validLightingScalar("time",1));
    NEMI_TEST_CHECK(!validLightingScalar("time",1.000001)); NEMI_TEST_CHECK(!validLightingScalar("storm",-0.01));
    NEMI_TEST_CHECK(!validLightingScalar("arbitrary",0.5));
    NEMI_TEST_CHECK(validLightingScalar("sunVsmPageJobs",0)&&validLightingScalar("sunVsmPageJobs",32));
    NEMI_TEST_CHECK(!validLightingScalar("sunVsmPageJobs",32.1)&&!validLightingScalar("sunVsmPageJobs",2.5)&&!validLightingScalar("sunVsmPageJobs",-1));
    NEMI_TEST_CHECK(validLightingScalar("dayLength",86400));
    NEMI_TEST_CHECK(!validLightingScalar("dayLength",100000001));
    NEMI_TEST_CHECK(!validLightingScalar("clouds",std::numeric_limits<double>::quiet_NaN()));
    NEMI_TEST_CHECK(validLightScalar("x",-1000000)); NEMI_TEST_CHECK(!validLightScalar("z",1000001));
    NEMI_TEST_CHECK(validLightScalar("radius",0.1)); NEMI_TEST_CHECK(!validLightScalar("radius",0));
    NEMI_TEST_CHECK(!validLightScalar("intensity",std::numeric_limits<double>::infinity()));
    NEMI_TEST_CHECK(validLightText("name","My lamp"));
    NEMI_TEST_CHECK(validLightText("bake","mixed")); NEMI_TEST_CHECK(!validLightText("bake","unknown"));
    NEMI_TEST_CHECK(validLightText("type","point")); NEMI_TEST_CHECK(!validLightText("type","directional"));
    NEMI_TEST_CHECK(validLightBoolean("nightOnly")); NEMI_TEST_CHECK(!validLightBoolean("remove"));
    std::cout << "Studio lighting validation PASS\n";
}
