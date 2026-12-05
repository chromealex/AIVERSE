#include "tools/modeling/Segmentation.h"
#include "tools/modeling/MedicalImport.h"
#include "tests/AlwaysCheck.h"
#include <algorithm>
#include <iostream>
using namespace aiverse;
using namespace aiverse::modeling::imaging;
int main() {
    volume::Field source;
    source.layout.size={7,7,7};
    source.layout.axes={{10_fx,20_fx,30_fx},{10_fx,21_fx,30_fx},{9_fx,20_fx,30_fx},{10_fx,20_fx,32_fx}};
    source.bytes.resize(343);
    for (int z=2;z<=4;++z) for (int y=2;y<=4;++y) for (int x=2;x<=4;++x)
        source.bytes[(z*7+y)*7+x]=90;
    Masks masks(source.layout,2);
    masks.threshold(0,source,89,91);
    auto cube=masks.layer(0);
    AIVERSE_TEST_CHECK(std::count(cube.bytes.begin(),cube.bytes.end(),1)==27);
    auto mesh=masks.surface(0);
    AIVERSE_TEST_CHECK(mesh.indices.size()==6*9*6);
    auto mm=voxelToMm(source.layout).transformPoint({3,3,3});
    masks.paint(0,{mm,1.1f,BrushPlane::Axial,true});
    auto cut=masks.layer(0);
    AIVERSE_TEST_CHECK(std::count(cut.bytes.begin(),cut.bytes.end(),1)==22);
    AIVERSE_TEST_CHECK(masks.undo() && masks.layer(0).bytes==cube.bytes);
    AIVERSE_TEST_CHECK(masks.redo() && masks.layer(0).bytes==cut.bytes);
    auto restored=importNifti(exportNifti(cut));
    AIVERSE_TEST_CHECK(restored.bytes==cut.bytes && restored.layout.axes.origin==source.layout.axes.origin);
    auto review=masks.review(1,restored);
    AIVERSE_TEST_CHECK(review.added==22 && !review.removed);
    masks.paint(1,{mm,2.1f});
    bool stale=false;
    try {masks.accept(1,restored,review.digest);} catch(const std::exception&) {stale=true;}
    AIVERSE_TEST_CHECK(stale && masks.undo());
    masks.accept(1,restored,review.digest);
    AIVERSE_TEST_CHECK(masks.layer(1).bytes==cut.bytes && !masks.redo());
    restored.layout.axes.origin.x+=1_fx;
    bool rejected=false;
    try {(void)masks.review(1,restored);} catch(const std::exception&) {rejected=true;}
    AIVERSE_TEST_CHECK(rejected);
    std::cout<<"Mask edit, history, surface, calibrated export and suggestion review passed\n";
}
