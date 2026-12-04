#include "apps/studio-native/StudioSceneShortcutInput.h"
#include "tests/TestCheck.h"
using namespace aiverse::studio;
int main(){
    using I=StudioSceneShortcutInput;using A=I::Action;using K=I::Key;
    I input,other;I::Sample s;
    s.key=K::W;AIVERSE_TEST_CHECK(input.resolve(s)==A::Move);
    s.fly=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::None);
    s.fly=false;s.focusKey=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::None);
    s={};s.key=K::Delete;AIVERSE_TEST_CHECK(input.resolve(s)==A::Delete);
    s.repeat=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::None);
    s.repeat=false;s.captured=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::None);
    s={};s.key=K::D;s.command=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::Duplicate);
    s.shift=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::None);
    s={};s.key=K::V;AIVERSE_TEST_CHECK(input.resolve(s)==A::PivotOn);
    AIVERSE_TEST_CHECK(input.resolve(s)==A::None);
    s.down=false;s.ctrl=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::PivotOff);
    AIVERSE_TEST_CHECK(other.resolve(s)==A::None);
    s={};s.key=K::LeftBracket;s.brush=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::BrushSmaller);
    s.key=K::Escape;AIVERSE_TEST_CHECK(input.resolve(s)==A::BrushDisarm);
    s.captured=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::Cancel);
    s.repeat=true;AIVERSE_TEST_CHECK(input.resolve(s)==A::None);
    input.cancel();return 0;
}
