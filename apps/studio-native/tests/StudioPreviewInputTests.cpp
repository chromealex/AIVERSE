#include "apps/studio-native/StudioPreviewInput.h"
#include "tests/TestCheck.h"
#include <iostream>
using namespace aiverse::studio;
int main(){
    using I=StudioPreviewInput;
    I a,b;I::Camera c{},plan=c;plan.ortho=true;
    I::Sample s;s.buttons=1;s.dx=20;s.dy=10;s.height=400;
    const auto orbit=a.apply(c,{s}).camera;
    AIVERSE_TEST_CHECK(orbit.yaw!=c.yaw&&orbit.pitch!=c.pitch&&orbit.x==c.x);
    const auto pan=b.apply(plan,{s}).camera;
    AIVERSE_TEST_CHECK(pan.yaw==plan.yaw&&pan.pitch==plan.pitch&&pan.x!=plan.x);
    s.keys[size_t(I::Key::LeftShift)]=true;
    const auto shifted=a.apply(c,{s}).camera;
    AIVERSE_TEST_CHECK(shifted.x!=c.x&&shifted.yaw==c.yaw);
    s.keys[size_t(I::Key::LeftShift)]=false;
    s.buttons=4;AIVERSE_TEST_CHECK(a.apply(c,{s}).camera.x!=c.x);
    s.buttons=2;AIVERSE_TEST_CHECK(a.apply(c,{s}).camera.yaw!=c.yaw);
    s={};s.wheel=100;AIVERSE_TEST_CHECK(a.apply(c,{s}).camera.distance>c.distance);
    AIVERSE_TEST_CHECK(b.apply(c,{}).camera==c);
    s={};s.seconds=.1;s.keys[size_t(I::Key::W)]=true;
    const auto fly=a.apply(c,{s}).camera;AIVERSE_TEST_CHECK(fly.z<c.z);
    s.keys[size_t(I::Key::LeftShift)]=true;AIVERSE_TEST_CHECK(a.apply(c,{s}).camera.z<fly.z);
    s={};s.keys[size_t(I::Key::F)]=true;AIVERSE_TEST_CHECK(a.apply(c,{s}).focus);
    AIVERSE_TEST_CHECK(!a.apply(c,{s}).focus);
    AIVERSE_TEST_CHECK(!b.apply(c,{}).focus);
    I::Sample clear;clear.cancel=true;AIVERSE_TEST_CHECK(a.apply(c,{clear}).camera==c);
    AIVERSE_TEST_CHECK(a.apply(c,{s}).focus);
    s={};s.dx=5000;bool rejected=false;
    try{a.apply(c,{s});}catch(const std::invalid_argument&){rejected=true;}
    AIVERSE_TEST_CHECK(rejected);
    std::cout<<"Preview InputFlow PASS\n";
}
