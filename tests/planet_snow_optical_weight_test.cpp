#include "engine/render/MacroSnowOpticalWeight.h"
#include "AlwaysCheck.h"
#include <cstdio>
#include <limits>
using namespace aiverse::render::macro;
int main(){
    const auto nan=std::numeric_limits<float>::quiet_NaN(),inf=std::numeric_limits<float>::infinity();
    AIVERSE_TEST_CHECK(snowCoatingOpticalWeight(nan,.01f)==0.f&&snowCoatingOpticalWeight(1.f,inf)==0.f);
    AIVERSE_TEST_CHECK(snowCoatingOpticalWeight(-1.f,.01f)==0.f&&snowCoatingOpticalWeight(1.f,-.01f)==0.f);
    AIVERSE_TEST_CHECK(snowOpticalByte(nan)==0&&snowOpticalByte(inf)==0&&snowOpticalByte(-1.f)==0&&snowOpticalByte(2.f)==255);
    float previous=0.f;uint8_t last=0;
    for(int i=0;i<=200000;++i){
        const float depth=float(i)/100000.f;
        const float coverage=std::min(depth/.02f,1.f),thickness=std::min(depth,.05f);
        const auto w=snowCoatingOpticalWeight(coverage,thickness);const auto q=snowOpticalByte(w);
        const double ref=double(coverage)*(1.-std::exp(-900.*double(thickness)));
        AIVERSE_TEST_CHECK(std::abs(double(w)-ref)<2e-7&&w>=previous&&w<=1.f&&q>=last);
        AIVERSE_TEST_CHECK(std::abs(float(q)/255.f-w)<=.5f/255.f+1e-7f);
        previous=w;last=q;
    }
    AIVERSE_TEST_CHECK(last==255&&snowOpticalByte(snowCoatingOpticalWeight(1.f,.001f))<255);
    uint64_t triplets=0;
    for(unsigned a=0;a<256;++a)for(unsigned b=0;b<256;++b)for(unsigned c=0;c<256;++c){
        const auto w=snowTriangleOpticalWeight(uint8_t(a),uint8_t(b),uint8_t(c));
        AIVERSE_TEST_CHECK(std::abs(double(w)-double(a+b+c)/765.)<4e-8);
        AIVERSE_TEST_CHECK(w==snowTriangleOpticalWeight(uint8_t(c),uint8_t(a),uint8_t(b)));
        const auto x=snowOpticalBlend(.2f,snowOpticalTintR,w);
        AIVERSE_TEST_CHECK(x>=.2f&&x<=snowOpticalTintR+1e-7f);++triplets;
    }
    AIVERSE_TEST_CHECK(snowOpticalBlend(.3f,snowOpticalTintB,0.f)==.3f);
    std::printf("Snow optical PASS: 200001 depth samples, %llu alpha triplets\n",(unsigned long long)triplets);
}
