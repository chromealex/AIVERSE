// Authorable map data must be validated before it creates canonical ECS state.
#include "nemilib/world/WorldProcessesAuthoring.h"
#include "tests/AlwaysCheck.h"
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>

using namespace nemi;
namespace ar=nemi::lib::worldprocess::authoring;
int main(){
    NEMI_TEST_CHECK(ar::supports("EchoZone") &&
                      ar::supports("FractureMember") &&
                      ar::supports("AetherGasCell"));
    NEMI_TEST_CHECK(!ar::supports("AetherDuct")); // requires stable link mapping
    auto zone=ar::defaults("EchoZone");
    auto member=ar::defaults("FractureMember");
    auto gas=ar::defaults("AetherGasCell");
    NEMI_TEST_CHECK(ar::validate("EchoZone",zone));
    NEMI_TEST_CHECK(ar::validate("FractureMember",member));
    NEMI_TEST_CHECK(ar::validate("AetherGasCell",gas));
    std::string error;
    NEMI_TEST_CHECK(ar::edit("EchoZone","enabled",Json::fromBool(false),zone,&error));
    NEMI_TEST_CHECK(ar::edit("FractureMember","anchored",Json::fromBool(true),member,&error));
    NEMI_TEST_CHECK(ar::edit("AetherGasCell","smoke",Json::number(int64_t(250)),gas,&error));
    NEMI_TEST_CHECK(ar::edit("AetherGasCell","oxygen",Json::number(int64_t(500)),gas,&error));
    NEMI_TEST_CHECK(!ar::edit("AetherGasCell","sampledTick",Json::number(int64_t(1)),gas,&error));
    NEMI_TEST_CHECK(!ar::edit("FractureMember","detached",Json::fromBool(true),member,&error));
    NEMI_TEST_CHECK(!ar::edit("AetherGasCell","smoke",Json::number(int64_t(-1)),gas,&error));
    NEMI_TEST_CHECK(!ar::edit("AetherGasCell","smoke",Json::number(int64_t(1000000001)),gas,&error));
    NEMI_TEST_CHECK(!ar::edit("AetherGasCell","smoke",Json::numberText("2.5"),gas,&error));
    NEMI_TEST_CHECK(!ar::edit("AetherGasCell","smoke",Json::numberText("1e3"),gas,&error));
    NEMI_TEST_CHECK(!ar::edit("AetherGasCell","smoke",Json::string("2"),gas,&error));
    NEMI_TEST_CHECK(gas["smoke"].integer()==250);
    auto invalid=gas;
    invalid.set("unknown",Json::fromBool(true));
    NEMI_TEST_CHECK(!ar::validate("AetherGasCell",invalid,&error));
    invalid=gas;invalid.erase("oxygen");
    NEMI_TEST_CHECK(!ar::validate("AetherGasCell",invalid,&error));
    World w;
    const Entity a=w.create(),b=w.create(),c=w.create();
    NEMI_TEST_CHECK(ar::apply(w,a,"EchoZone",zone,&error));
    NEMI_TEST_CHECK(ar::apply(w,b,"FractureMember",member,&error));
    NEMI_TEST_CHECK(ar::apply(w,c,"AetherGasCell",gas,&error));
    NEMI_TEST_CHECK(!w.get<echo::AcousticZone>(a).enabled);
    const auto structural=w.get<fracture::Member>(b);
    NEMI_TEST_CHECK(structural.anchored&&!structural.broken&&!structural.detached);
    const auto& state=w.get<aether::GasCell>(c);
    NEMI_TEST_CHECK(state.smoke==250&&state.toxin==0&&state.oxygen==500&&
                      state.sampledTick==std::numeric_limits<uint32_t>::max());
    NEMI_TEST_CHECK(!ar::apply(w,a,"EchoZone",zone,&error)); // no duplicate owner
    NEMI_TEST_CHECK(!ar::apply(w,a,"AetherGasCell",invalid,&error));
    NEMI_TEST_CHECK(!w.has<aether::GasCell>(a));
    w.destroy(b);
    NEMI_TEST_CHECK(!ar::apply(w,b,"FractureMember",member,&error));
    World snapshot=w;
    w.get<aether::GasCell>(c).oxygen=1;
    NEMI_TEST_CHECK(snapshot.get<aether::GasCell>(c).oxygen==500);
    std::cout<<"PASS authored world-process component validation, ECS apply and no runtime state injection\n";
}
