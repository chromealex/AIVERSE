#include "engine/game/Strategic.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
using namespace aiverse;
using namespace aiverse::strategic;
int main(){
    const auto rules=Json::parse(R"({"types":{"unit":{"health":{"max":100}}}})");
    const auto def=Json::parse(R"({"players":[{"name":"A"},{"name":"B"},{"name":"Human"}],
      "provinces":[{"id":"a","owner":1,"adj":["b"]},{"id":"b","owner":2,"adj":["c"]},{"id":"c","owner":3}],
      "armies":[{"id":1,"owner":1,"at":"a","units":{"unit":4}},{"id":2,"owner":2,"at":"b","units":{"unit":4}}],
      "diplomacy":{"schema":1,"aiPlayers":[1,2],"pairs":[{"a":1,"b":2,"relation":500},{"a":2,"b":3,"relation":1000}]}})");
    auto g=StrategicGame::create(def,rules);
    AIVERSE_TEST_CHECK(g.mayEnterProvince(1,1));
    AIVERSE_TEST_CHECK(g.endTurn(1)&&g.endTurn(2)&&g.endTurn(3)&&g.turn()==2);
    const auto save=g.toJson();const auto& pairs=save["diplomacy"]["pairs"];
    AIVERSE_TEST_CHECK(pairs[0].getInt("nonAggression")==2&&!pairs[1].has("nonAggression"));
    AIVERSE_TEST_CHECK(!g.mayEnterProvince(1,1)&&!g.move(1,1,1)&&g.battles().empty());
    // Text exported by the native owner must keep integers beyond JS safe integer range.
    auto wideDef=def;wideDef.set("seed",Json::number(int64_t(9007199254740993LL)));
    const auto wide=StrategicGame::create(wideDef,rules);
    const auto wideText=wide.toJson().dump(2);
    AIVERSE_TEST_CHECK(Json::parse(wideText).getInt("seed")==9007199254740993LL);
    AIVERSE_TEST_CHECK(StrategicGame::fromJson(Json::parse(wideText),rules).checksum()==wide.checksum());
    auto restored=StrategicGame::fromJson(save,rules);
    AIVERSE_TEST_CHECK(restored.checksum()==g.checksum()&&!restored.mayEnterProvince(1,1));
    auto legacy=def;legacy.erase("diplomacy");
    auto old=StrategicGame::create(legacy,rules);
    AIVERSE_TEST_CHECK(old.mayEnterProvince(1,1)&&!old.toJson().has("diplomacy"));
    auto war=def;auto& pair=war.member("diplomacy").member("pairs").at(0);
    pair.set("war",Json::number(int64_t(0)));
    auto peaceful=StrategicGame::create(war,rules);
    AIVERSE_TEST_CHECK(peaceful.endTurn(1)&&peaceful.endTurn(2)&&peaceful.endTurn(3));
    const auto p=peaceful.toJson()["diplomacy"]["pairs"][0];
    AIVERSE_TEST_CHECK(!p.has("war")&&p.getInt("peace")==2&&p.getInt("truceUntil")==12);
    AIVERSE_TEST_CHECK(!peaceful.mayEnterProvince(1,1));
    std::cout<<"PASS strategic campaign treaty round, movement fence, human exclusion and save roundtrip\n";
}
