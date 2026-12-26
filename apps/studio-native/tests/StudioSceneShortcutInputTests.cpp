#include "apps/studio-native/StudioSceneShortcutInput.h"
#include "tests/TestCheck.h"
using namespace nemi::studio;
int main(){
    using I=StudioSceneShortcutInput;using A=I::Action;using K=I::Key;
    I input,other;I::Sample s;
    s.key=K::W;NEMI_TEST_CHECK(input.resolve(s)==A::Move);
    s.fly=true;NEMI_TEST_CHECK(input.resolve(s)==A::None);
    s.fly=false;s.focusKey=true;NEMI_TEST_CHECK(input.resolve(s)==A::None);
    s={};s.key=K::Delete;NEMI_TEST_CHECK(input.resolve(s)==A::Delete);
    s.repeat=true;NEMI_TEST_CHECK(input.resolve(s)==A::None);
    s.repeat=false;s.captured=true;NEMI_TEST_CHECK(input.resolve(s)==A::None);
    s={};s.key=K::D;s.command=true;NEMI_TEST_CHECK(input.resolve(s)==A::Duplicate);
    s.shift=true;NEMI_TEST_CHECK(input.resolve(s)==A::None);
    s={};s.key=K::V;NEMI_TEST_CHECK(input.resolve(s)==A::PivotOn);
    NEMI_TEST_CHECK(input.resolve(s)==A::None);
    s.down=false;s.ctrl=true;NEMI_TEST_CHECK(input.resolve(s)==A::PivotOff);
    NEMI_TEST_CHECK(other.resolve(s)==A::None);
    s={};s.key=K::LeftBracket;s.brush=true;NEMI_TEST_CHECK(input.resolve(s)==A::BrushSmaller);
    s.key=K::Escape;NEMI_TEST_CHECK(input.resolve(s)==A::BrushDisarm);
    s.captured=true;NEMI_TEST_CHECK(input.resolve(s)==A::Cancel);
    s.repeat=true;NEMI_TEST_CHECK(input.resolve(s)==A::None);
    input.cancel();return 0;
}
