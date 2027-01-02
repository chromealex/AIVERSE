// Build with Json.cpp, JsonCompose.cpp and Fixed.cpp from pre-port 75108add46.
#include "engine/data/JsonCompose.h"
#include <cassert>
#include <iostream>
using namespace nemi;

int main() {
    std::map<std::string,std::string> files{
        {"g/r", R"({"include":["a/a","b"],"types":{"a":{"extends":"base"},"b":{"extends":"base"}}})"},
        {"g/a/a", R"({"include":"../lib","cards":[{"id":"one"}]})"},
        {"g/lib", R"({"types":{"base":{"abstract":true,"move":{"speed":2}}}})"},
        {"g/b", " // keep original\n{\"cards\":[{\"id\":\"two\"}]}"}
    };
    JsonReadText read=[&](auto& key, auto& out) {
        if (!files.count(key)) return false;
        out=files.at(key);
        return true;
    };
    JsonOrigin source;
    auto doc=composeJson("g/./r",read,&source);
    assert(source.files==std::vector<std::string>({"g/r","g/a/a","g/lib","g/b"}));
    assert(source.files==composedFiles("g/r",read));
    assert(source.text.at(3)==files["g/b"] && needsExtends(doc));
    auto result=resolveExtends(doc);
    assert(!needsExtends(result) && result==readComposedJson("g/r",read));
    result.find("types")->find("a")->find("move")->set("speed",Json::parse("9"));
    assert(result["types"]["b"]["move"]["speed"]==Json::parse("2"));
    assert(doc["types"]["base"]["move"]["speed"]==Json::parse("2"));
    doc.find("cards")->push(Json::parse(R"({"id":"three"})"));
    auto parts=splitComposed(doc,source);
    assert(parts.size()==4 && parts.at(3).first=="g/b");
    assert(parts.at(3).second==Json::parse(R"({"cards":[{"id":"two"},{"id":"three"}]})"));
    assert(parts.at(1).second["include"]==Json::parse("\"../lib\""));
    auto blank=splitComposed(doc,{});
    assert(blank.size()==1 && blank[0].first.empty() && blank[0].second==doc);
    std::cout << result.dump(-1) << "\n";
    for (auto bad:{R"({"include":"missing"})",R"({"include":"../bad"})",
                   R"({"include":"r"})",R"({"cards":[{"id":"one"}]})",
                   R"({"types":{"other":{"extends":"other"}}})"}) {
        files["g/b"]=bad;
        try { readComposedJson("g/r",read); assert(false); }
        catch (const JsonError& e) { std::cout<<e.what()<<"\n"; }
    }
}
