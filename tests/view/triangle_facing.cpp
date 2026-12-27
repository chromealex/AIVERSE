#include "engine/render/TriangleFacing.h"
#include "../AlwaysCheck.h"
#include <limits>
using namespace nemi;
int main(){
    const render::float3 a{0,0,0},b{1,0,0},c{0,0,1};
    const auto up=view::orientTriangleTo(a,b,c,{0,1,0});
    NEMI_TEST_CHECK(up.valid && up.flip);
    NEMI_TEST_CHECK(up.normal.y>0.99f);
    const auto down=view::orientTriangleTo(a,b,c,{0,-1,0});
    NEMI_TEST_CHECK(down.valid && !down.flip);
    NEMI_TEST_CHECK(down.normal.y<-.99f);
    const auto deg=view::orientTriangleTo(a,a,a,{0,1,0});
    NEMI_TEST_CHECK(!deg.valid && !deg.flip);
    const float nan=std::numeric_limits<float>::quiet_NaN();
    const float inf=std::numeric_limits<float>::infinity();
    NEMI_TEST_CHECK(!view::orientTriangleTo(a,b,c,{nan,1,0}).valid);
    NEMI_TEST_CHECK(!view::orientTriangleTo(a,b,c,{0,inf,0}).valid);
    NEMI_TEST_CHECK(!view::orientTriangleTo(a,b,c,{0,1,-inf}).valid);
    NEMI_TEST_CHECK(!view::orientTriangleTo(a,b,{nan,0,1},{0,1,0}).valid);
}
