// Deterministic numerical oracle; no ECS or runtime needed.
#include "engine/physis/PhysisSnowpack.h"
#include "AlwaysCheck.h"
#include <cstdio>
#include <array>
using namespace nemi;
using namespace nemi::physis;
static SnowColumn hour(unsigned hz) {
    SnowpackConfig c; c.tickRate=hz; c.compactMmPerHour=c.driftMmPerHour=0;
    SnowColumn a; SnowpackLayer l;
    NEMI_TEST_CHECK(validSnowpackConfig(c));
    for(unsigned t=0;t<3600u*hz;++t){
        auto old=a.swe;
        (void)advanceSnowColumn(a,l,{1_fx,Real::fromInt(-5),{}},c);
        NEMI_TEST_CHECK(a.swe==old+l.snowfallAccepted-l.meltedSWE);
        NEMI_TEST_CHECK(validSnowLayer(a.swe,l,c));
    }
    NEMI_TEST_CHECK(q16(a.swe)==8*kQ16One/1000);
    NEMI_TEST_CHECK(l.snowfallCarry==int64_t(8*kQ16One%1000)*3600*hz);
    return a;
}
int main(){
    auto a=hour(20), b=hour(60); NEMI_TEST_CHECK(a==b);
    SnowpackConfig c; c.tickRate=1;c.snowfallMmPerHour=0;c.compactMmPerHour=100000;c.meltMmPerHourPerC=100000;c.driftMmPerHour=0;
    SnowColumn p{Real::fromRatio(1,10),{}}; p.depth=snowDepthFor(p.swe,c.freshDensityPermille);
    SnowpackLayer l;l.depth=p.depth;auto prior=p;
    for(int t=0;t<10;++t)(void)advanceSnowColumn(p,l,{{},Real::fromInt(-5),{}},c);
    NEMI_TEST_CHECK(p.swe==prior.swe && p.depth<prior.depth);
    auto mass=p.swe;(void)advanceSnowColumn(p,l,{{},80_fx,{}},c);
    NEMI_TEST_CHECK(p.swe==Real{}&&p.depth==Real{}&&l.meltedSWE==mass);
    c.snowfallMmPerHour=c.driftMmPerHour=100000;c.compactMmPerHour=2500;c.meltMmPerHourPerC=8000;
    // A row of 32 columns in changing wind: water, depth, taken, refused and melted of each.
    std::array<Real,160> row{};std::array<int64_t,128> rest{};std::array<Real,224> air{};std::array<Real,32> freezing{};std::array<uint8_t,32> live;
    live.fill(1);row[0]=snowpackMaxSWE;row[1]=snowDepthFor(snowpackMaxSWE,c.freshDensityPermille);
    uint32_t rng=42;auto random=[&](){rng=rng*1664525u+1013904223u;return rng;};
    uint64_t rejected=0,moved=0;
    const auto total=[&](size_t what){Real sum{};for(size_t i=0;i<32;++i)sum+=row[5*i+what];return sum;};
    for(int t=0;t<5000;++t){
        for(size_t i=0;i<32;++i){
            air[7*i]=Real::fromInt(int(random()%25)-15);
            air[7*i+3]=Real::fromInt(int(random()%59)-29);
            air[7*i+6]=Real::fromRatio(random()%1001,1000);
        }
        const auto old=row;const Real before=total(0);
        NEMI_TEST_CHECK(fledge::tickSnow<Real>(row,rest,live,air,freezing,32,snowRules(c)));
        NEMI_TEST_CHECK(fledge::soundSnow<Real>(row,rest,live,snowRules(c)));
        NEMI_TEST_CHECK(total(0)==before+total(2)-total(4));
        for(size_t i=0;i<32;++i){rejected+=uint64_t(q16(row[5*i+3]));moved+=uint64_t(q16(fxAbs(row[5*i]-old[5*i]-row[5*i+2]+row[5*i+4])));}
    }
    NEMI_TEST_CHECK(moved>0&&rejected>0);
    std::printf("Snow column PASS: 20/60 Hz hour equality, SWE raw=%lld depth raw=%lld; 160000 randomized columns, exact conservation; drift=%llu rejected=%llu\n",(long long)q16(a.swe),(long long)q16(a.depth),(unsigned long long)moved,(unsigned long long)rejected);
}
