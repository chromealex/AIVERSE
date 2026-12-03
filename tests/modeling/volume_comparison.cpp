#include "tools/modeling/VolumeComparison.h"
#include "tools/modeling/Segmentation.h"
#include "tools/modeling/MedicalImport.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
using namespace aiverse;
using namespace aiverse::modeling::imaging;
int main() {
    volume::Field f;
    f.layout.size={5,4,3};f.layout.axes.z.z=2_fx;
    f.bytes.resize(60);
    f.bytes[0]=42;
    auto other=f;
    Exam a{"2024-02-29",{}},b{"2025-02-28",{}};
    a.image.field=&f;b.image.field=&other;
    auto equal=compareExams(a,b,30,50);
    AIVERSE_TEST_CHECK(equal.changed==0 && equal.compared==60 && equal.peakAbsolute==0 && !equal.peakMm);
    other.bytes[33]=40;
    auto changed=compareExams(a,b,30,50);
    AIVERSE_TEST_CHECK(changed.baselineMm3==2 && changed.followupMm3==4 && changed.changed==1);
    AIVERSE_TEST_CHECK(changed.peakMm && changed.peakMm->x==3 && changed.peakMm->y==2 && changed.peakMm->z==2);
    AIVERSE_TEST_CHECK(changed.csv.find("2025-02-28,30,50,60,2,4,2")!=std::string::npos);
    AIVERSE_TEST_CHECK(importNifti(exportNifti(changed.delta)).sample(3,2,1)==40);
    b.image.registration=render::mat4::translate({1,0,0});
    auto partial=compareExams(a,b,30,50);
    AIVERSE_TEST_CHECK(partial.compared==48 && partial.coverage.sample(0,0,0)==0 && partial.delta.sample(4,2,1)==40);
    b.date="2025-02-29";
    bool rejected=false;
    try {(void)compareExams(a,b,30,50);} catch(const std::exception&) {rejected=true;}
    AIVERSE_TEST_CHECK(rejected);
    std::cout<<"Chronology, common support, size, localized change and quantitative export passed\n";
}
