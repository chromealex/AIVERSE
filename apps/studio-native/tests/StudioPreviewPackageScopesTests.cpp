#include "apps/studio-native/StudioPreviewPackageScopes.h"
#include "tests/TestCheck.h"
#include <iostream>
using namespace nemi::studio;
int main(){
    StudioPreviewPackageScopes policy;
    StudioPreviewWebOwners owners;
    const auto reject=[](auto fn){try{fn();}catch(const std::invalid_argument&){return true;}return false;};
    using Grant=StudioPreviewPackageScopes::Grant;
    const std::string project="/approved/project";
    const Grant grant{"test-sdk",project,{"maps/a.json","maps/rooms/b.json"},false};
    NEMI_TEST_CHECK(!policy.restricted(1));
    NEMI_TEST_CHECK(reject([&]{policy.authorize(1,grant);}));
    policy.reserve(1);
    NEMI_TEST_CHECK(policy.restricted(1));
    NEMI_TEST_CHECK(reject([&]{policy.check(1,project,"open");}));
    for(const auto* path:{"../a.json","maps/../a.json","maps//a.json","/maps/a.json","maps/a.txt","other/a.json"}){
        Grant bad=grant;bad.maps={path};
        NEMI_TEST_CHECK(reject([&]{policy.authorize(1,bad);}));
    }
    policy.authorize(1,grant);
    policy.check(1,project,"open");
    policy.check(1,project,"input");
    policy.checkOpen(1,project,"maps/a.json",false,owners);
    NEMI_TEST_CHECK(reject([&]{policy.checkOpen(1,project,"",false,owners);}));
    NEMI_TEST_CHECK(reject([&]{policy.checkOpen(1,project,"maps/private.json",false,owners);}));
    NEMI_TEST_CHECK(reject([&]{policy.checkOpen(1,project,"maps/a.json",true,owners);}));
    NEMI_TEST_CHECK(reject([&]{policy.check(1,"/another/project","submit");}));
    NEMI_TEST_CHECK(reject([&]{policy.check(1,project,"pick");}));
    NEMI_TEST_CHECK(reject([&]{policy.check(1,project,"studio.op");}));
    NEMI_TEST_CHECK(reject([&]{policy.authorize(1,grant);}));
    policy.reserve(2);auto withPick=grant;withPick.picking=true;policy.authorize(2,withPick);
    policy.check(2,project,"pick");
    owners.bind(1,100,owners.allocate(1));
    owners.bind(2,200,owners.allocate(2));
    NEMI_TEST_CHECK(reject([&]{policy.checkOpen(1,project,"maps/a.json",false,owners);}));
    NEMI_TEST_CHECK(reject([&]{policy.checkOpen(2,project,"maps/a.json",false,owners);}));
    NEMI_TEST_CHECK(reject([&]{owners.require(2,100);}));
    owners.erase(1,100);policy.revoke(1);
    NEMI_TEST_CHECK(policy.restricted(1)&&reject([&]{policy.check(1,project,"open");}));
    policy.checkOpen(2,project,"maps/rooms/b.json",false,owners);
    policy.revokeAll();owners.clear();
    NEMI_TEST_CHECK(policy.restricted(2)&&reject([&]{policy.check(2,project,"poll");}));
    policy.forgetDestroyed(1);
    NEMI_TEST_CHECK(!policy.restricted(1)&&policy.restricted(2));
    std::cout<<"Studio preview package scopes PASS\n";
}
