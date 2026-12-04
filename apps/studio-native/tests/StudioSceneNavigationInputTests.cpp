#include "apps/studio-native/StudioSceneNavigationInput.h"
#include "tests/TestCheck.h"
#include <iostream>
using namespace aiverse::studio;
int main(){
    using I=StudioSceneNavigationInput;
    I input;
    I::Sample s;s.buttons=1;s.dx=20;s.dy=-4;
    AIVERSE_TEST_CHECK(!input.resolve(s).handled());
    s.alt=true;AIVERSE_TEST_CHECK(input.resolve(s).orbit.x==20);
    s.command=true;AIVERSE_TEST_CHECK(input.resolve(s).pan.x==20&&!input.resolve(s).orbit.actuated());
    s={};s.buttons=2;s.dx=20;s.dy=10;
    AIVERSE_TEST_CHECK(input.resolve(s).look.x==20);
    s.alt=true;AIVERSE_TEST_CHECK(std::abs(input.resolve(s).zoom-18)<.01f);
    s={};s.buttons=4;s.dx=20;AIVERSE_TEST_CHECK(input.resolve(s).pan.x==20);
    s={};s.buttons=1;s.hand=true;s.dx=10;AIVERSE_TEST_CHECK(input.resolve(s).pan.x==10);
    s.hand=false;s.globe=true;AIVERSE_TEST_CHECK(input.resolve(s).orbit.x==10);
    s={};s.wheel=3;AIVERSE_TEST_CHECK(input.resolve(s).zoom==3);
    s={};s.step=1;s.keys[size_t(I::Key::W)]=true;AIVERSE_TEST_CHECK(!input.resolve(s).handled());
    s.buttons=2;AIVERSE_TEST_CHECK(input.resolve(s).move.z==1);
    s.shift=true;AIVERSE_TEST_CHECK(input.resolve(s).move.z==3);
    s={};s.step=1;s.keys[size_t(I::Key::Up)]=true;AIVERSE_TEST_CHECK(input.resolve(s).move.z==1);
    s={};s.keys[size_t(I::Key::F)]=true;AIVERSE_TEST_CHECK(input.resolve(s).focus);
    s.shift=true;AIVERSE_TEST_CHECK(input.resolve(s).frameAll&&!input.resolve(s).focus);
    s={};s.keys[size_t(I::Key::Home)]=true;AIVERSE_TEST_CHECK(input.resolve(s).reset);
    AIVERSE_TEST_CHECK(!input.resolve({}).handled());
    s={};s.webWheel=true;s.wheel=-100;s.buttons=2;
    const auto speed=input.resolve(s);
    AIVERSE_TEST_CHECK(speed.speedChanged&&speed.zoom==0&&input.flySpeed()>1);
    s.buttons=0;const auto wheel=input.resolve(s);
    AIVERSE_TEST_CHECK(wheel.zoom>0&&!wheel.speedChanged);
    s={};s.webTick=true;s.elapsedMs=33;s.buttons=2;s.keys[size_t(I::Key::W)]=true;
    AIVERSE_TEST_CHECK(input.resolve(s).move.z>1);
    s.alt=true;AIVERSE_TEST_CHECK(!input.resolve(s).move.actuated());
    s={};s.webWheel=true;s.ctrl=true;s.wheel=8192;AIVERSE_TEST_CHECK(input.resolve(s).zoom==-1000);
    input.cancelMotion();
    AIVERSE_TEST_CHECK(!input.resolve({}).handled());
    I remapped,isolated;
    auto keys=I::keyboardDefaults;keys[0]=I::Key::I;keys[6]=I::Key::G;
    AIVERSE_TEST_CHECK(remapped.applyKeyboardBindings(keys));
    AIVERSE_TEST_CHECK(remapped.keyboardBindings()==keys);
    s={};s.step=1;s.buttons=2;s.keys[size_t(I::Key::I)]=true;
    AIVERSE_TEST_CHECK(remapped.resolve(s).move.z==1&&!isolated.resolve(s).handled());
    s.buttons=0;AIVERSE_TEST_CHECK(!remapped.resolve(s).handled());
    s={};s.keys[size_t(I::Key::G)]=true;
    AIVERSE_TEST_CHECK(remapped.resolve(s).focus&&!isolated.resolve(s).focus);
    s.shift=true;AIVERSE_TEST_CHECK(remapped.resolve(s).frameAll);
    keys[0]=keys[1];AIVERSE_TEST_CHECK(!remapped.applyKeyboardBindings(keys));
    AIVERSE_TEST_CHECK(remapped.keyboardBindings()[0]==I::Key::I);
    AIVERSE_TEST_CHECK(remapped.applyKeyboardBindings(I::keyboardDefaults));
    AIVERSE_TEST_CHECK(remapped.keyboardBindings()==I::keyboardDefaults);
    std::cout<<"Scene navigation InputFlow PASS\n";
}
