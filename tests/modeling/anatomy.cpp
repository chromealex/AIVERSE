#include "tools/modeling/Anatomy.h"
#include "tests/AlwaysCheck.h"
#include <cmath>
#include <iostream>
using namespace aiverse::modeling::anatomy;

namespace aiverse::platform { bool readContentFile(const std::string&,std::string&) {return false;} }

int main() {
    auto c=teachingBody();
    AIVERSE_TEST_CHECK(c.layers.size()==9 && c.parts.size()==125);
    for (auto& l:c.layers)
        AIVERSE_TEST_CHECK(c.index("en",l.ru)["structures"].size()>0);
    auto en=c.index("en","СЕРДЦЕ"), ru=c.index("ru","HEART");
    AIVERSE_TEST_CHECK(en["structures"][0].getStr("name")=="Heart");
    AIVERSE_TEST_CHECK(ru["structures"][0].getStr("name")=="Сердце");
    const auto id=ru["structures"][0].getStr("id");
    AIVERSE_TEST_CHECK(c.at(id).related[0]=="aorta");
    View v;
    v.hiddenLayers.insert("organ");
    size_t triangles=0;
    for (int lod:{0,1}) {
        v.lod=lod;
        if (lod) v.isolate=id;
        auto result=inspect(document(c,v));
        bool seen=false;
        for (auto& part:result["parts"].items()) {
            if (part.getStr("node")!=id) {
                if (lod) AIVERSE_TEST_CHECK(part["alpha"].toDouble()==0);
                continue;
            }
            seen=true;
            AIVERSE_TEST_CHECK((part["alpha"].toDouble()>0)==bool(lod));
            AIVERSE_TEST_CHECK(std::abs(part["size"][1].toDouble()-.115)<.012);
            if (lod) AIVERSE_TEST_CHECK(part["triangles"].size()<triangles);
            triangles=part["triangles"].size();
        }
        AIVERSE_TEST_CHECK(seen);
    }
    v.lod=0;
    auto detailed=inspect(document(c,v));
    for(auto& part:detailed["parts"].items()) if(part.getStr("node")==id)
        AIVERSE_TEST_CHECK(part["triangles"].size()>9*25000);
    AIVERSE_TEST_CHECK(referenceSurfaces().size()>4000000);
    auto rejects=[](const Catalog& catalog) {
        try {catalog.validate();} catch(const std::exception&) {return true;}
        return false;
    };
    auto broken=c;
    broken.parts[0].related.push_back("missing");
    AIVERSE_TEST_CHECK(rejects(broken));
    c.parts.push_back(c.parts.back());
    AIVERSE_TEST_CHECK(rejects(c));
    std::cout<<"Anatomy localization, links, hidden measurements and LOD identity passed\n";
}
