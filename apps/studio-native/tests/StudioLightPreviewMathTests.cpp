#include "apps/studio-native/StudioAuthoredLights.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <iostream>
using namespace nemi;
static studio::PreviewDayLighting day(const char* lighting) {
    editor::MapDoc doc;
    doc.data.extra=Json::object();
    doc.data.extra.set("lighting",Json::parse(lighting));
    return studio::previewDocumentDay(doc);
}
int main() {
    auto noon=day(R"({"time":0.5,"nightLevel":0.15})");
    auto night=day(R"({"time":0,"nightLevel":0.15})");
    NEMI_TEST_CHECK(noon.sun>night.sun && noon.ambient>night.ambient);
    NEMI_TEST_CHECK(night.night>.99f && noon.night<.01f);
    auto covered=day(R"({"time":0.5,"nightLevel":0.15,"clouds":0.9})");
    NEMI_TEST_CHECK(covered.sun<noon.sun && covered.clouds==.9f);
    auto storm=day(R"({"time":0.5,"nightLevel":0.15,"storm":1})");
    NEMI_TEST_CHECK(storm.sun<noon.sun && storm.clouds>.8f);
    auto invalid=day(R"({"time":"noon","nightLevel":-1,"clouds":9999999,"storm":2})");
    NEMI_TEST_CHECK(std::isfinite(invalid.sun)&&std::isfinite(invalid.ambient));
    NEMI_TEST_CHECK(invalid.ambient>=0 && invalid.ambient<=1);
    std::cout<<"Studio light preview math PASS\n";
}
