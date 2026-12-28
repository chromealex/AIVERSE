#include "engine/view/GeometryBounds.h"
#include "../AlwaysCheck.h"
#include <cmath>
#include <limits>

using namespace nemi;

int main() {
    const render::float3 lo{-1.f,-2.f,-3.f},hi{1.f,2.f,3.f};
    const auto identity=view::transformAabb(lo,hi,render::mat4{});
    NEMI_TEST_CHECK(identity.valid);
    NEMI_TEST_CHECK(identity.min.x==-1.f && identity.max.z==3.f);

    const auto translation=render::mat4::translate({4.f,5.f,6.f});
    const auto shifted=view::transformAabb(lo,hi,translation);
    NEMI_TEST_CHECK(shifted.valid);
    NEMI_TEST_CHECK(shifted.min.x==3.f && shifted.max.x==5.f);
    NEMI_TEST_CHECK(shifted.min.y==3.f && shifted.max.z==9.f);

    const auto scaled=view::transformAabb(lo,hi,
        render::mat4::scale({2.f,.5f,-1.f}));
    NEMI_TEST_CHECK(scaled.valid);
    NEMI_TEST_CHECK(scaled.min.x==-2.f && scaled.max.x==2.f);
    NEMI_TEST_CHECK(scaled.min.y==-1.f && scaled.max.y==1.f);
    NEMI_TEST_CHECK(scaled.min.z==-3.f && scaled.max.z==3.f);

    const auto rotated=view::transformAabb({-1.f,0.f,-2.f},
        {1.f,0.f,2.f},render::mat4::rotateY(3.14159265f*.5f));
    NEMI_TEST_CHECK(rotated.valid);
    NEMI_TEST_CHECK(std::abs(rotated.min.x+2.f)<.001f);
    NEMI_TEST_CHECK(std::abs(rotated.max.x-2.f)<.001f);
    NEMI_TEST_CHECK(std::abs(rotated.min.z+1.f)<.001f);
    NEMI_TEST_CHECK(std::abs(rotated.max.z-1.f)<.001f);

    const float nan=std::numeric_limits<float>::quiet_NaN();
    NEMI_TEST_CHECK(!view::transformAabb({nan,0,0},hi,render::mat4{}).valid);
    NEMI_TEST_CHECK(!view::transformAabb(hi,lo,render::mat4{}).valid);
    const float inf=std::numeric_limits<float>::infinity();
    NEMI_TEST_CHECK(!view::transformAabb(lo,hi,
        render::mat4::translate({inf,0,0})).valid);
}
