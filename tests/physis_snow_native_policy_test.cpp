#include "engine/physis/PhysisSnowNativeLoad.h"
#include "engine/render/TerraWeaveSnowVisualPolicy.h"
#include <array>
#include "AlwaysCheck.h"
#include <cstdio>
#include <limits>
using namespace aiverse::physis;
using namespace aiverse::terraweave;
static uint64_t random64(uint64_t& r){r^=r<<13;r^=r>>7;r^=r<<17;return r;}
int main(){
    uint64_t load=0;
    for(uint32_t hz:{20u,60u,240u,1000u}){
        AIVERSE_TEST_CHECK(nativeSnowLoadFromImpulse(120000000/hz,hz,load)&&load==120000);
    }
    AIVERSE_TEST_CHECK(!nativeSnowLoadFromImpulse(UINT64_MAX,60,load));
    AIVERSE_TEST_CHECK(!nativeSnowLoadFromImpulse(1,0,load));
    std::array<NativeSnowBinLoad,3> clipped{{{100,2,0},{300,10,0},{600,4,0}}};
    uint64_t covered=0;
    AIVERSE_TEST_CHECK(allocateNativeSnowArea(clipped,30,covered)&&covered==16);
    AIVERSE_TEST_CHECK(clipped[0].coveredAreaCm2==2&&clipped[1].coveredAreaCm2==10&&clipped[2].coveredAreaCm2==4);
    AIVERSE_TEST_CHECK(!allocateNativeSnowArea(clipped,2,covered));
    uint64_t rng=0x791247cc1ull,clippedCases=0,binsChecked=0;
    for(int k=0;k<100000;++k){
        const size_t count=1+size_t(random64(rng)%32);
        std::vector<NativeSnowBinLoad> bins(count);
        uint64_t capacity=0;
        for(auto& b:bins){
            b.normalLoadMilliN=1+random64(rng)%1000000000ull;
            b.binAreaCm2=1+random64(rng)%1000000000ull;
            capacity+=b.binAreaCm2;
        }
        auto duplicate=bins;
        const auto requested=uint64_t(count)+random64(rng)%(snowMaxAreaCm2-count+1);
        uint64_t actual=0,again=0;
        AIVERSE_TEST_CHECK(allocateNativeSnowArea(bins,requested,actual));
        AIVERSE_TEST_CHECK(allocateNativeSnowArea(duplicate,requested,again)&&again==actual);
        AIVERSE_TEST_CHECK(actual==std::min(capacity,requested));
        uint64_t sum=0;
        for(size_t i=0;i<count;++i){
            const auto& b=bins[i];
            AIVERSE_TEST_CHECK(b.coveredAreaCm2>=1&&b.coveredAreaCm2<=b.binAreaCm2);
            AIVERSE_TEST_CHECK(b.coveredAreaCm2==duplicate[i].coveredAreaCm2);
            sum+=b.coveredAreaCm2;++binsChecked;
        }
        AIVERSE_TEST_CHECK(sum==actual);clippedCases+=actual<requested;
    }
    AIVERSE_TEST_CHECK(clippedCases&&clippedCases<100000);
    const std::array<uint16_t,4> sample{0,1,6,0};
    std::vector<uint8_t> buckets;
    AIVERSE_TEST_CHECK(snowTerrainBuckets(sample,2,buckets)&&buckets==std::vector<uint8_t>({1,2}));
    AIVERSE_TEST_CHECK(snowTriangleBucket(0,0,0)==0&&snowTriangleBucket(20000,20000,20000)==5);
    auto old=buckets;
    AIVERSE_TEST_CHECK(!snowTerrainBuckets(sample,3,buckets)&&buckets==old);
    AIVERSE_TEST_CHECK(!snowTerrainBuckets(sample,1,buckets)&&buckets==old);
    uint64_t triangles=0;
    for(int k=0;k<4000;++k){
        const uint32_t n=2+uint32_t(random64(rng)%32);
        std::vector<uint16_t> heights(size_t(n)*n);
        for(auto& h:heights)h=uint16_t(random64(rng)%12);
        AIVERSE_TEST_CHECK(snowTerrainBuckets(heights,n,buckets));
        AIVERSE_TEST_CHECK(buckets.size()==size_t(n-1)*(n-1)*2);
        size_t i=0;
        for(uint32_t y=0;y+1<n;++y)for(uint32_t x=0;x+1<n;++x){
            const size_t a=size_t(y)*n+x,b=a+1,d=a+n,c=d+1;
            const auto expect=[](uint32_t sum){return sum?std::clamp((sum+1)/3,1u,5u):0u;};
            AIVERSE_TEST_CHECK(buckets[i++]==expect(uint32_t(heights[a])+heights[c]+heights[b]));
            AIVERSE_TEST_CHECK(buckets[i++]==expect(uint32_t(heights[a])+heights[d]+heights[c]));
        }
        triangles+=i;
    }
    AIVERSE_TEST_CHECK(!snowBuriesGrass(.25f,0,false)&&snowBuriesGrass(.25f,30,false));
    AIVERSE_TEST_CHECK(!snowBuriesGrass(.25f,30,true)&&snowBuriesGrass(.25f,51,true));
    AIVERSE_TEST_CHECK(!snowBuriesGrass(std::numeric_limits<float>::quiet_NaN(),20000,false));
    AIVERSE_TEST_CHECK(!snowBuriesGrass(.25f,-1,false));
    std::printf("Snow native policy PASS: 100000 area allocations, %llu bins, %llu clipped; %llu triangle buckets; load units and grass burial\n",(unsigned long long)binsChecked,(unsigned long long)clippedCases,(unsigned long long)triangles);
}
