#include "apps/studio-native/StudioSceneEditInput.h"
#include "tests/TestCheck.h"
#include <string>
using namespace aiverse::studio;
int main(){
    using I=StudioSceneEditInput;using P=I::Phase;
    I input,other;
    AIVERSE_TEST_CHECK(input.sample(2,0,0,false,false,false,false).phase==P::Idle);
    auto a=input.sample(0,10,10,false,false,false,false);
    AIVERSE_TEST_CHECK(a.phase==P::Begin&&a.edit);
    AIVERSE_TEST_CHECK(other.sample(2,10,10,false,false,false,false).phase==P::Idle);
    a=input.sample(1,12,10,false,false,false,false);AIVERSE_TEST_CHECK(a.phase==P::Update&&!a.drag);
    a=input.sample(2,12,10,false,true,false,false);AIVERSE_TEST_CHECK(a.phase==P::End&&a.click&&std::string(a.selectionMode())=="add");
    input.sample(0,10,10,false,false,false,false);
    a=input.sample(1,20,10,false,false,false,true);AIVERSE_TEST_CHECK(a.drag&&a.invert);
    a=input.sample(2,10,10,false,false,true,false);AIVERSE_TEST_CHECK(a.drag&&!a.click&&std::string(a.selectionMode())=="toggle");
    a=input.sample(0,0,0,true,false,false,false);AIVERSE_TEST_CHECK(a.phase==P::Begin&&!a.edit);
    a=input.sample(2,0,0,false,false,false,false);AIVERSE_TEST_CHECK(!a.click);
    input.sample(0,0,0,false,false,false,false);input.cancel();
    AIVERSE_TEST_CHECK(input.sample(2,0,0,false,false,false,false).phase==P::Idle);
    AIVERSE_TEST_CHECK(input.sample(0,0,0,false,false,false,false).phase==P::Begin);
    return 0;
}
