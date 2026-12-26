#include "apps/studio-native/StudioPreviewAssetAudit.h"
#include "tests/TestCheck.h"
#include <iostream>

using namespace nemi::studio;
struct Texture{bool resident;bool valid()const{return resident;}};
struct Image{Texture tex;};
int main(){
    StudioPreviewAssetAudit audit;
    const std::vector<Image> images{{{true}},{{false}}};
    audit.texture("material",-1,images);
    audit.texture("material",0,images);
    NEMI_TEST_CHECK(audit.error().empty());
    audit.texture("material",1,images);
    NEMI_TEST_CHECK(audit.error()=="material: Referenced texture is not GPU resident");
    audit.fail("model","rejected");
    NEMI_TEST_CHECK(audit.error()=="material: Referenced texture is not GPU resident");
    audit.begin();audit.texture("material",2,images);
    NEMI_TEST_CHECK(!audit.error().empty());
    audit.begin();audit.texture("material",-2,images);
    NEMI_TEST_CHECK(!audit.error().empty());
    audit.begin();audit.fail("model","rejected");
    NEMI_TEST_CHECK(audit.error()=="model: rejected");
    audit.begin();NEMI_TEST_CHECK(audit.error().empty());
    std::cout<<"Studio preview asset audit PASS\n";
}
