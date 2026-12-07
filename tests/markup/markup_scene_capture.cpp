#include "apps/studio-native/StudioSceneMarkupCapture.h"
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace aiverse::studio;
static unsigned count=0;
static void check(bool result) {
    if(!result){std::cerr<<"Scene MARKUP check "<<count+1<<" failed\n";std::abort();}
    ++count;
}
int main() {
    const StudioSceneDocument doc{"project","map","history",5,9};
    const SceneMarkupCamera cam{{1,2,3},{4,5,6},1.f,.1f,100.f,false};
    const std::vector<std::uint8_t> rgba(8*4*4,17);
    check(cam.valid());
    SceneMarkupReadback r(doc,8,4);
    check(!r.ready()&&!r.take(doc));
    auto other=doc;++other.revision;
    check(!r.begin(other,12,8,4,cam));
    check(!r.begin(doc,0,8,4,cam));
    check(!r.begin(doc,12,4,8,cam));
    auto bad=cam;bad.eye[0]=std::numeric_limits<float>::quiet_NaN();
    check(!r.begin(doc,12,8,4,bad));
    check(r.begin(doc,12,8,4,cam));
    check(!r.begin(doc,13,8,4,cam));
    r.finish(8,4,rgba);
    check(r.ready());
    auto f=r.take(doc);
    check(f&&f->document==doc&&f->image.key==aiverse::markup::FrameKey{5,12,8,4});
    check(f&&f->camera.eye==cam.eye&&f->image.rgba==rgba);
    check(!r.take(doc));
    SceneMarkupReadback stale(doc,8,4);
    check(stale.begin(doc,12,8,4,cam));stale.finish(8,4,rgba);
    check(!stale.take(other));
    SceneMarkupReadback failed(doc,8,4);
    check(failed.begin(doc,12,8,4,cam));failed.finish(8,4,{});
    check(failed.ready()&&!failed.take(doc));
    SceneMarkupReadback unsubmitted(doc,8,4);unsubmitted.finish(8,4,rgba);
    check(unsubmitted.ready()&&!unsubmitted.take(doc));
    SceneMarkupReadback oversized(doc,4096,4096);
    check(!oversized.begin(doc,12,4096,4096,cam));
    std::cout<<"Scene MARKUP capture: "<<count<<" checks passed\n";
}
