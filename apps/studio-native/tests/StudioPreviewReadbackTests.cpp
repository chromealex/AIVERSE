#include "apps/studio-native/StudioPreviewReadback.h"
#include "tests/TestCheck.h"
#include <thread>
#include <iostream>
using namespace aiverse::studio;
int main(){
    StudioPreviewReadback r(16,16);
    AIVERSE_TEST_CHECK(!r.ready()&&!r.take());
    std::thread callback([&]{r.complete(16,16,std::vector<uint8_t>(1024,73));});
    callback.join();
    AIVERSE_TEST_CHECK(r.ready());
    r.complete(0,0,{});
    auto a=r.take();
    AIVERSE_TEST_CHECK(a&&a->width==16&&a->height==16&&a->rgba.size()==1024&&a->rgba[0]==73);
    r.complete(16,16,std::vector<uint8_t>(1024,99));
    AIVERSE_TEST_CHECK(!r.ready()&&!r.take());
    StudioPreviewReadback wrong(16,16);wrong.complete(16,15,std::vector<uint8_t>(960));
    AIVERSE_TEST_CHECK(wrong.ready()&&wrong.take()->rgba.empty());
    StudioPreviewReadback truncated(16,16);truncated.complete(16,16,std::vector<uint8_t>(1023));
    AIVERSE_TEST_CHECK(truncated.take()->rgba.empty());
    std::cout<<"Studio preview readback contract PASS\n";
}
