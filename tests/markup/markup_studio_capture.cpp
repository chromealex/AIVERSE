#include "apps/studio-native/StudioMarkupCapture.h"
#include <cstdlib>
#include <iostream>
using namespace aiverse::studio;
using aiverse::markup::FrameKey;
static unsigned count=0;
static void check(bool result) {
    if(!result){std::cerr<<"Studio MARKUP capture check "<<count+1<<" failed\n";std::abort();}
    ++count;
}
int main() {
    StudioCaptureSlot slot;
    check(!slot.busy());
    auto old=slot.acquire();check(bool(old)&&slot.busy());
    check(!slot.acquire());
    // Dropping the request's own lease is not a GPU cancellation.
    auto callback=old;old.reset();check(slot.busy()&&!slot.acquire());
    {StudioCaptureSlot::Complete finished{callback};}
    check(!slot.busy());
    auto next=slot.acquire();check(bool(next)&&slot.busy());
    {StudioCaptureSlot::Complete late{callback};}
    check(slot.busy());
    {StudioCaptureSlot::Complete finished{next};}
    check(!slot.busy());
    const FrameKey key{4,12,8,4};
    check(StudioMarkupFrame::validKey(key));
    check(!StudioMarkupFrame::validKey({4,0,8,4}));
    check(!StudioMarkupFrame::validKey({4,12,4096,4096}));
    check(!StudioMarkupFrame::validKey({4,12,0,4}));
    const std::vector<std::uint8_t> bytes(8*4*4,17);
    StudioMarkupReadback good(key,40);
    check(!good.ready()&&!good.take(4,40,true));
    good.finish(12,8,4,bytes);
    check(good.ready());
    auto frame=good.take(4,40,true);
    check(frame&&frame->key==key&&frame->tick==40&&frame->rgba==bytes);
    check(!good.take(4,40,true));
    StudioMarkupReadback staleSerial(key,40);staleSerial.finish(13,8,4,bytes);
    check(staleSerial.ready()&&!staleSerial.take(4,40,true));
    StudioMarkupReadback resize(key,40);resize.finish(12,4,8,bytes);
    check(resize.ready()&&!resize.take(4,40,true));
    StudioMarkupReadback malformed(key,40);malformed.finish(12,8,4,{});
    check(malformed.ready()&&!malformed.take(4,40,true));
    StudioMarkupReadback epoch(key,40);epoch.finish(12,8,4,bytes);
    check(!epoch.take(5,40,true));
    StudioMarkupReadback tick(key,40);tick.finish(12,8,4,bytes);
    check(!tick.take(4,41,true));
    StudioMarkupReadback resumed(key,40);resumed.finish(12,8,4,bytes);
    check(!resumed.take(4,40,false));
    StudioMarkupReadback duplicate(key,40);duplicate.finish(13,8,4,bytes);duplicate.finish(12,8,4,bytes);
    check(!duplicate.take(4,40,true));
    struct Owner {std::uint64_t world,entity;};
    const std::vector<Owner> owners{{1,(std::uint64_t(9)<<32)|7}};
    const auto alive=[](std::uint32_t i,std::uint32_t g){return i==7&&g==9;};
    check(studioMarkupOwnersCurrent(key,key,1,owners,alive));
    check(!studioMarkupOwnersCurrent({5,12,8,4},key,1,owners,alive));
    check(!studioMarkupOwnersCurrent({4,13,8,4},key,1,owners,alive));
    check(!studioMarkupOwnersCurrent({4,12,4,8},key,1,owners,alive));
    check(!studioMarkupOwnersCurrent(key,key,2,owners,alive));
    check(!studioMarkupOwnersCurrent(key,key,0,owners,alive));
    check(!studioMarkupOwnersCurrent(key,key,1,std::vector<Owner>{},alive));
    check(!studioMarkupOwnersCurrent(key,key,1,std::vector<Owner>{{1,(std::uint64_t(8)<<32)|7}},alive));
    check(!studioMarkupOwnersCurrent(key,key,1,std::vector<Owner>{{1,UINT32_MAX}},[](auto,auto){return true;}));
    check(!studioMarkupOwnersCurrent(key,key,1,std::vector<Owner>{owners[0],{2,owners[0].entity}},alive));
    std::cout<<"Studio MARKUP capture: "<<count<<" checks passed\n";
}
