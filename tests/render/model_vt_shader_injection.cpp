// A material with a virtual texture reads its colour from the atlas and the table of pages, in the slots that the renderer gives.
#include "ModelVariants.h"
#include "tests/AlwaysCheck.h"
using namespace nemi;
using namespace nemi::render;
int main() {
    for(const auto pages:{ModelVariant::Pages::One,ModelVariant::Pages::Levels})for(const bool alpha:{false,true})for(const int slot:{13,14}) {
        ModelVariant v;v.normalMap=true;v.mask=alpha;v.alphaR8=alpha;v.atlasSlot=slot;
        const auto plain=test::chosen(v);
        v.pages=pages;
        const auto s=test::chosen(v);
        const auto a=std::to_string(slot),b=std::to_string(slot+1);
        NEMI_TEST_CHECK(test::has(s.fragment,"sampler2DArray tex"+a+";")&&test::has(s.fragment,"sampler2DArray tex"+b+";")&&test::has(s.fragment,"uniform U6 {"));
        NEMI_TEST_CHECK(test::has(s.metal,"[[texture("+a+")]]")&&test::has(s.metal,"[[texture("+b+")]]")&&test::has(s.metal,"[[buffer(7)]]"));
        NEMI_TEST_CHECK(test::has(s.fragment," = colour_at(")!=(pages==ModelVariant::Pages::Levels)&&test::has(s.fragment," = along_pixel(")==(pages==ModelVariant::Pages::Levels));
        for(const char* number:{"tex41","tex42","texture(41)","texture(42)"})NEMI_TEST_CHECK(!test::has(s.fragment,number)&&!test::has(s.metal,number));
        NEMI_TEST_CHECK(!test::has(plain.fragment,"sampler2DArray")&&!test::has(plain.metal,"[[texture("+a+")]]"));
    }
    return 0;
}
