#include "apps/studio-native/StudioPreviewWebOwners.h"
#include "tests/TestCheck.h"
#include <iostream>
using namespace nemi::studio;
int main(){
    StudioPreviewWebOwners owners;
    const auto reject=[](auto fn){try{fn();}catch(const std::invalid_argument&){return true;}return false;};
    NEMI_TEST_CHECK(reject([&]{owners.allocate(0);}));
    const auto a=owners.allocate(10),b=owners.allocate(10),c=owners.allocate(20);
    NEMI_TEST_CHECK(a!=b&&b!=c);
    owners.bind(10,1,a);owners.bind(10,2,b);owners.bind(20,3,c);
    NEMI_TEST_CHECK(owners.require(10,1)==a&&owners.require(10,2)==b);
    NEMI_TEST_CHECK(reject([&]{owners.require(20,1);}));
    NEMI_TEST_CHECK(reject([&]{owners.require(0,3);}));
    NEMI_TEST_CHECK(reject([&]{owners.bind(20,4,a);}));
    NEMI_TEST_CHECK(reject([&]{owners.erase(20,1);}));
    for(auto id:owners.sessions(10))owners.erase(10,id);
    NEMI_TEST_CHECK(owners.sessions(10).empty()&&owners.require(20,3)==c);
    const auto reopened=owners.allocate(10);
    NEMI_TEST_CHECK(reopened!=a&&reopened!=b);
    owners.bind(10,5,reopened);
    NEMI_TEST_CHECK(reject([&]{owners.require(10,1);}));
    owners.clear();
    NEMI_TEST_CHECK(owners.sessions(10).empty()&&owners.sessions(20).empty());
    std::cout<<"Studio preview WebView owner PASS\n";
}
