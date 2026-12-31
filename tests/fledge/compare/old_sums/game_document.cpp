// Link engine/data/Json.cpp and engine/core/Fixed.cpp in each numeric mode.
// Shared cases in tests/fledge/modules/game_document_test.fdg.
#include "engine/data/Json.h"
#include <iostream>

using namespace nemi;
int main() {
    Json j = Json::parse(R"({"a":1.0,"a":2,"flag":false,"empty":null})");
    JsonAccessLog log;
    Json::setAccessLog(&log);
    std::cout << j.has("empty") << ' ' << j.has("absent") << ' '
              << j.getInt("a", 9) << ' ' << j.getBool("flag", true) << ' '
              << j.getStr("x", "z") << ' ' << q16(j.getFx("f", fromQ16(-5))) << ' '
              << j.members().size() << '\n';
    Json::setAccessLog(nullptr);
    for (auto& k : log.keys) std::cout << k.second << ' ';
    std::cout << log.iterated.size() << '\n';
    for (auto& d : log.defaults) std::cout << d.key << '=' << d.def << ' ';
    std::cout << '\n';
    j.set("a", Json::numberText("1.00"));
    std::cout << j.dump(-1) << '\n';
    j.erase("a");
    j.member("empty").push(Json::number(int64_t(-5)));
    j.member("empty").push(Json::number(-0.000005, 3));
    j.member("nested").set("k", Json::number(fromQ16(3)));
    j.member("empty").eraseAt(0);
    j.member("empty").eraseAt(7);
    std::cout << j.dump(-1) << '\n';
    std::cout << (j == Json::parse(j.dump(-1))) << ' '
              << (Json::parse("1") == Json::parse("1.0")) << ' '
              << (Json::parse(R"({"a":1,"b":2})") == Json::parse(R"({"b":2,"a":1})")) << '\n';
    for (const char* s : {"9223372036854775807","-9223372036854775808","9223372036854775808","-1.999999","1.999999",
                          "140737488355327.5","140737488355327.999999999","1e3","000000000000000000000077.5"}) {
        const Json v = Json::numberText(s);
        try { const auto n = v.integer(); std::cout << n; }
        catch (const JsonError& e) { std::cout << e.what(); }
        std::cout << '\n';
    }
    for (double n : {1.125, 1.375, -0.0, -0.005, 0.000012, 1e30})
        std::cout << Json::number(n,2).numberLiteral() << '\n';
    std::cout << Json::number(0.1, 17).numberLiteral() << '\n'
              << Json::number(-0.25, 99).numberLiteral() << '\n'
              << Json::number(3.0, -1).numberLiteral() << '\n'
              << Json::numberText("1e3").toDouble() << '\n';
}
