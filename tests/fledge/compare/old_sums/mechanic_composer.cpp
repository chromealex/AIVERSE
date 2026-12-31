// Link the original MechanicComposer.cpp, Json.cpp, Fixed.cpp and the
// existing engine Fledge archive. See mechanic_composer_test.fdg.
#include "engine/playtest/MechanicComposer.h"
#include <iostream>

using namespace nemi;
using namespace nemi::playtest;
int main() {
    for (const char* text : {
        R"({"type":"a","effect":"slow","type":"b","notes":["ignored"],"percent":1.234567,"count":1000})",
        R"({"count":1.999999})", R"({"count":1001})", R"({"count":-1})", R"({"effect":2})",
        R"({"amount":-1})", R"({"speed":1})", "null"}) {
        try {
            std::cout << mechanicPartJson(mechanicPartFrom(Json::parse(text))).dump(-1) << '\n';
        } catch (const std::exception& e) { std::cout << e.what() << '\n'; }
    }
    for (const auto* input : {
        R"([{"path":[]}])",
        R"([{"at":"ignored","path":["x","a"],"before":1,"after":2},{"path":["x","a"],"before":2,"after":3}])",
        R"([{"path":["x","a"],"before":1,"after":2},{"path":["x","b"],"before":1,"after":3}])",
        R"([{"path":["n"],"after":{"value":true}},{"path":["x","a"],"before":1}])",
        R"([{"path":["",4,"key"],"after":42}])"}) {
        Json rules = Json::parse(R"({"x":{"a":1,"b":1.0}})");
        try {
            auto changes = mechanicChangesFrom(Json::parse(input));
            std::cout << mechanicChangesJson(changes).dump(-1) << '\n';
            applyMechanic(rules,changes);
            std::cout << rules.dump(-1) << '\n';
            applyMechanic(rules,changes,true);
        } catch (const std::exception& e) { std::cout << e.what() << '\n'; }
        std::cout << rules.dump(-1) << '\n';
    }
}
