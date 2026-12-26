#include "engine/render/GiTextureBudget.h"
#include "engine/render/GiPresentationPolicy.h"
#include "engine/render/LumaWeaveLights.h"
#include "tests/AlwaysCheck.h"
using namespace nemi::render;
int main() {
    NEMI_TEST_CHECK(giDynamicColorPassAllowed(false,false));
    NEMI_TEST_CHECK(giDynamicColorPassAllowed(true,false));
    NEMI_TEST_CHECK(giDynamicColorPassAllowed(true,true));
    NEMI_TEST_CHECK(!giDynamicColorPassAllowed(false,true));
    NEMI_TEST_CHECK(giFragmentTextureSlotsRequired(false,false,false)==14);
    NEMI_TEST_CHECK(giFragmentTextureSlotsRequired(true,false,false)==15);
    NEMI_TEST_CHECK(giFragmentTextureSlotsRequired(true,true,false)==16);
    NEMI_TEST_CHECK(giFragmentTextureSlotsRequired(true,true,true)==17);
    NEMI_TEST_CHECK(!giFragmentTextureBudgetAllows(16,true,true,true));
    NEMI_TEST_CHECK(giFragmentTextureBudgetAllows(17,true,true,true));
    NEMI_TEST_CHECK(!giFragmentTextureBudgetAllows(16,false,true,false));
    NEMI_TEST_CHECK(!giFragmentTextureBudgetAllows(16,true,false,true));
    LumaLight direct;
    direct.key=1234;
    NEMI_TEST_CHECK(lumaValidLight(direct));
    NEMI_TEST_CHECK(!direct.contributesToGi);
    direct.contributesToGi=true;
    NEMI_TEST_CHECK(direct.contributesToGi);
}
