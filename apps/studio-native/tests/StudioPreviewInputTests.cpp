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
    I click,other;
    I::Sample press;press.buttons=1;press.height=400;
    I::Sample release;release.height=400;
    AIVERSE_TEST_CHECK(!click.apply(c,{press}).pickSample);
    AIVERSE_TEST_CHECK(!other.apply(c,{release}).pickSample);
    const auto picked=click.apply(c,{release});
    AIVERSE_TEST_CHECK(picked.pickSample&&*picked.pickSample==0&&picked.camera==c);
    auto tiny=press;tiny.dx=2;
    const auto tap=click.apply(c,{press,tiny,release});
    AIVERSE_TEST_CHECK(tap.pickSample&&*tap.pickSample==2&&tap.camera==c);
    auto large=press;large.dx=8;
    AIVERSE_TEST_CHECK(!click.apply(c,{press,large,release}).pickSample);
    AIVERSE_TEST_CHECK(!click.apply(c,{press,clear,release}).pickSample);
    auto shift=press;shift.keys[size_t(I::Key::LeftShift)]=true;
    AIVERSE_TEST_CHECK(!click.apply(c,{shift,release}).pickSample);
    auto wheel=release;wheel.wheel=100;
    AIVERSE_TEST_CHECK(!click.apply(c,{press,release,wheel}).pickSample);
    I rebound,unmodified;
    auto keys=I::keyboardDefaults;
    keys[0]=I::Key::I;keys[6]=I::Key::G;
    const auto profile=I::keyboardProfile(keys);
    AIVERSE_TEST_CHECK(rebound.applyKeyboardProfile(profile));
    AIVERSE_TEST_CHECK(rebound.keyboardBindings()==keys);
    I::Sample keyboard;keyboard.seconds=.1;keyboard.keys[size_t(I::Key::I)]=true;
    AIVERSE_TEST_CHECK(rebound.apply(c,{keyboard}).camera.z<c.z);
    AIVERSE_TEST_CHECK(unmodified.apply(c,{keyboard}).camera==c);
    keyboard={};keyboard.keys[size_t(I::Key::G)]=true;
    AIVERSE_TEST_CHECK(rebound.apply(c,{keyboard}).focus);
    AIVERSE_TEST_CHECK(!unmodified.apply(c,{keyboard}).focus);
    keys[0]=keys[1];
    AIVERSE_TEST_CHECK(!rebound.applyKeyboardProfile(I::keyboardProfile(keys)));
    AIVERSE_TEST_CHECK(rebound.keyboardBindings()[0]==I::Key::I);
    auto invalid=profile;invalid.rebindings.push_back({"PreviewControls",1,{pi::Device::Keyboard,int(I::Key::X),0}});
    AIVERSE_TEST_CHECK(!rebound.applyKeyboardProfile(invalid));
    AIVERSE_TEST_CHECK(rebound.applyKeyboardProfile({}));
    AIVERSE_TEST_CHECK(rebound.keyboardBindings()==I::keyboardDefaults);
    std::cout<<"Preview InputFlow PASS\n";
}
