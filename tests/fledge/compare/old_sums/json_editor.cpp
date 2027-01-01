// Link Json.cpp, Fixed.cpp and apps/editor/fledge/HeardKeys.cpp against
// the two existing Fledge archives. Example from tests/fledge/editor_ops.cpp.
#include "apps/editor/fledge/HeardKeys.h"
#include <iostream>

using namespace nemi;
int main() {
    Json map = Json::object();
    Json rules = Json::parse(R"({"types":{"a":{"helth":5,"range":2,"speed":1},"b":{"speed":1}}})");
    JsonAccessLog log;
    Json::setAccessLog(&log);
    for (const auto& [name, type] : rules["types"].members()) {
        type.getInt("health", 1);
        type.getInt("speed", 1);
    }
    rules["types"].members()[0].second.getInt("range", 3);
    Json::setAccessLog(nullptr);
    fledge::HeardKeys h({&rules, &map},log);
    for (const auto& one : h.unread()) std::cout << one.path << ' ' << one.suggest << '\n';
    fledge::HeardKeys::Blocks blocks;
    h.addTo(blocks);
    auto page = fledge::formatKeys(blocks, "types.", "The speed and the range.");
    for (const auto& [path,key] : page.keys) std::cout << path << ' ' << key << '\n';
    for (const auto& key : page.unnamed) std::cout << key << '\n';
    auto raw = rules;
    auto dropped = fledge::HeardKeys({&rules},log).dropUsual(raw,log,[](const Json& value,const std::string& tag){
        return "i"+std::to_string(value.integer(-1)) == tag;
    },false);
    for (const auto& item : dropped) std::cout << item.path << ' ' << item.value.integer() << '\n';
    if (raw.dump(-500)!=raw.dump(-1) || Json::numberText("0").dump(2147483647)!="0") return 7;
    std::cout << raw.dump(-1) << '\n';
}
