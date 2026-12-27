#include "apps/studio-native/StudioShaderGraphValidation.h"
#include "tests/TestCheck.h"
#include <iostream>
#include <string>
using namespace nemi::studio;
int main() {
 NEMI_TEST_CHECK(validStudioShaderGraphName("mat_tint-1"));
 NEMI_TEST_CHECK(validStudioShaderGraphName("A"));
 NEMI_TEST_CHECK(!validStudioShaderGraphName("../secret"));
 NEMI_TEST_CHECK(!validStudioShaderGraphName("foo/bar"));
 NEMI_TEST_CHECK(!validStudioShaderGraphName("foo.bar"));
 NEMI_TEST_CHECK(!validStudioShaderGraphName(""));
 NEMI_TEST_CHECK(!validStudioShaderGraphName(std::string(65,'z')));
 NEMI_TEST_CHECK(!validStudioShaderGraphName("name space"));
 std::cout<<"Studio Shader Graph name validation PASS\n";
}
