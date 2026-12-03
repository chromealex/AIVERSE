#include "MacroSurfaceRayClusterIndices.h"
#include "../AlwaysCheck.h"
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
using namespace aiverse::render::macro;
int main(){
    std::mt19937 rng(17023);
    SurfaceRayClusterIndexLookup lookup;
    SurfaceRayClusterIndexMatch match;
    std::vector<SurfaceRayIndexTriangle> source;
    for(uint32_t i=0;i<maxSurfaceRayClusterSourceFaces;++i)source.push_back({3*i,3*i+1,3*i+2});
    AIVERSE_TEST_CHECK(lookup.build(source));
    uint64_t cases=0,faces=0;
    std::vector<uint32_t> order(source.size());std::iota(order.begin(),order.end(),0u);
    for(uint32_t n=1;n<=maxSurfaceRayClusterFaces;++n)for(uint32_t rep=0;rep<16;++rep){
        std::shuffle(order.begin(),order.end(),rng);
        std::vector<uint32_t> indices;
        for(uint32_t i=0;i<n;++i){const auto& t=source[order[i]];const auto shift=rng()%3u;for(uint32_t k=0;k<3;++k)indices.push_back(t[(k+shift)%3]);}
        AIVERSE_TEST_CHECK(lookup.match(indices,match)&&match.count==n);
        for(uint32_t i=0;i<n;++i)AIVERSE_TEST_CHECK(match.sourceFaces[i]==order[i]);
        ++cases;faces+=n;
        std::swap(indices[0],indices[1]);AIVERSE_TEST_CHECK(!lookup.match(indices,match)&&match.count==0);++cases;
        std::swap(indices[0],indices[1]);indices[2]=UINT32_MAX;AIVERSE_TEST_CHECK(!lookup.match(indices,match)&&match.count==0);++cases;
    }
    const std::array<uint32_t,6> duplicate{{0,1,2,1,2,0}};
    AIVERSE_TEST_CHECK(!lookup.match(duplicate,match)&&match.count==0);
    AIVERSE_TEST_CHECK(!lookup.match(std::span<const uint32_t>(duplicate.data(),2),match));
    std::vector<uint32_t> over(3u*(maxSurfaceRayClusterFaces+1));std::iota(over.begin(),over.end(),0u);
    AIVERSE_TEST_CHECK(!lookup.match(over,match));
    source[1]={1,2,0};AIVERSE_TEST_CHECK(!lookup.build(source)&&!lookup.match(duplicate,match));
    source[1]={3,3,5};AIVERSE_TEST_CHECK(!lookup.build(source));
    AIVERSE_TEST_CHECK(!lookup.build({}));
    std::cout<<"PASS cases="<<cases<<" matchedFaces="<<faces<<'\n';
}
