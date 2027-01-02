// Link with engine/data/Json.cpp and engine/core/Fixed.cpp.
// Compare with tests/fledge/modules/json_access_test.fdg.
#include "engine/data/Json.h"
#include <iostream>

using namespace nemi;
int main() {
    Json j = Json::parse(R"({"child":[{"a":1,"a":2},null],"ok":true})");
    Json other = Json::parse(R"({"amount":2.5,"word":"a\nb"})");
    const auto& child = j["child"][0];
    JsonAccessLog log;
    Json::setAccessLog(&log);
    JsonRows packed;
    packed.add(j);
    packed.add(other);
    if (!log.keys.empty() || !log.iterated.empty()) return 1;
    if (j["child"][0].getInt("a",9)!=1 || child.has("none")) return 2;
    if (child.members().size()!=2 || !j.getBool("ok",false)) return 3;
    Json::setAccessLog(nullptr);
    other.members();
    Json::setAccessLog(&log);
    if (other.getStr("resource","gold")!="gold" ||
        other.getFx("amount",Real::fromInt(5))!=Real::fromInt(5)/Real::fromInt(2)) return 4;
    try {
        Json::numberText("0").getInt("absent",3);
        Json bad = Json::parse(R"({"bad":1e4})");
        bad.getInt("bad");
        return 5;
    } catch (const JsonError&) {}
    Json::setAccessLog(nullptr);
    for (size_t i=0;i<packed.rows.size();++i) {
        const auto& s = packed.rows[i];
        std::cout << s.kind << ',' << s.from << ',' << s.to << ',' << s.count << ' ';
    }
    std::cout << '\n';
    for (auto& k:log.keys) std::cout << k.second << ' ';
    std::cout << '\n';
    for (auto& k:log.defaults) std::cout << k.key << '=' << k.def << ' ';
    std::cout << '\n';
    return !(log.iterated.size()==1 && log.iterated.front()==&child && log.keys.at(1).first==&child &&
             log.defaults.at(2).object==&other);
}
