#include "tools/modeling/VolumeRegistration.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
using namespace aiverse::modeling::imaging;
using namespace aiverse::render;
int main() {
    float3 shift{2,-6,3};
    std::vector<Correspondence> pairs;
    for (float3 p:std::array<float3,4>{{{1,1,2},{5,2,4},{1,-3,6},{2,4,1}}}) pairs.push_back({p,p+shift});
    auto translation=fitLandmarks(pairs,true);
    AIVERSE_TEST_CHECK(length(translation.movingToReference.transformPoint({})-shift)<1e-5f);
    for (float angle:{0.f,37.f,180.f}) {
        auto expected=manual(shift,{0,0,angle},{3,1,2}).movingToReference;
        for (auto& p:pairs) p.referenceMm=expected.transformPoint(p.movingMm);
        auto fit=fitLandmarks(pairs);
        AIVERSE_TEST_CHECK(fit.maximumMm<1e-4f && fit.residualMm.size()==4);
        AIVERSE_TEST_CHECK(length(fit.movingToReference.transformPoint({})-expected.transformPoint({}))<1e-4f);
    }
    pairs[0].referenceMm.z+=1;
    auto noisy=fitLandmarks(pairs);
    AIVERSE_TEST_CHECK(noisy.rmsMm>0 && noisy.rmsMm<=noisy.maximumMm);
    bool failed=false;
    try {std::vector<Correspondence> line(3); (void)fitLandmarks(line);} catch(const std::exception&){failed=true;}
    AIVERSE_TEST_CHECK(failed);
    std::cout<<"Translation, rotation, pivot, residuals and ambiguous registration passed\n";
}
