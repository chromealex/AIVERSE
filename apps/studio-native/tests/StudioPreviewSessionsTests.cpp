#include "apps/studio-native/StudioPreviewSessions.h"
#include "apps/studio-native/StudioPreviewDelivery.h"
#include "tests/TestCheck.h"
#include <iostream>
using namespace aiverse::studio;

int main(){
    StudioPreviewSessions p;
    StudioSceneDocument doc{"project","map","history",1,1};
    StudioPreviewSessions::Camera a,b;
    b.x=15;b.yaw=90;
    auto one=p.open(1,doc,a),two=p.open(2,doc,b);
    auto rejected=[](auto fn){try{fn();}catch(const std::invalid_argument&){return true;}return false;};
    AIVERSE_TEST_CHECK(rejected([&]{p.close(2,one);}));
    AIVERSE_TEST_CHECK(rejected([&]{p.begin(2,one,100,100);}));
    AIVERSE_TEST_CHECK(rejected([&]{p.begin(1,one,2048,2048);}));
    auto f=p.begin(1,one,1024,768),g=p.begin(2,two,1024,768);
    AIVERSE_TEST_CHECK(f&&g&&f->camera==a&&g->camera==b);
    AIVERSE_TEST_CHECK(p.hasSession(one)&&p.isCurrent(f->ticket)&&p.isCurrent(g->ticket));
    AIVERSE_TEST_CHECK(!p.begin(1,one,100,100));
    auto three=p.open(1,doc,a);
    AIVERSE_TEST_CHECK(!p.begin(1,three,100,100));
    a.x=2;p.update(1,one,doc,a);
    AIVERSE_TEST_CHECK(!p.isCurrent(f->ticket)&&p.hasSession(one)&&p.inFlightCount()==2);
    AIVERSE_TEST_CHECK(!p.finish(f->ticket));
    AIVERSE_TEST_CHECK(p.finish(g->ticket));
    AIVERSE_TEST_CHECK(!p.finish(g->ticket));
    auto fresh=p.begin(1,one,100,100);
    AIVERSE_TEST_CHECK(fresh&&fresh->camera==a);
    doc.revision=2;p.update(1,one,doc,a);
    AIVERSE_TEST_CHECK(!p.finish(fresh->ticket));
    auto newer=p.begin(1,one,100,100);
    AIVERSE_TEST_CHECK(newer&&newer->document.revision==2);
    p.closeOwner(1);
    AIVERSE_TEST_CHECK(p.sessionCount()==1&&p.inFlightCount()==1);
    AIVERSE_TEST_CHECK(!p.hasSession(one)&&!p.isCurrent(newer->ticket));
    AIVERSE_TEST_CHECK(!p.finish(newer->ticket));
    auto last=p.begin(2,two,100,100);
    AIVERSE_TEST_CHECK(last&&last->camera==b&&last->document.revision==1);
    p.closeProject("project");
    AIVERSE_TEST_CHECK(!p.finish(last->ticket)&&p.sessionCount()==0&&p.inFlightCount()==0);
    for(size_t i=0;i<p.maxSessions;++i)p.open(3,doc,a);
    AIVERSE_TEST_CHECK(rejected([&]{p.open(3,doc,a);}));
    p.closeOwner(3);
    a.pitch=90;AIVERSE_TEST_CHECK(rejected([&]{p.open(3,doc,a);}));
    {
        StudioPreviewSessions sessions;
        struct Output {StudioPreviewSessions::Frame frame;int pixels;};
        StudioPreviewDelivery<Output> delivery;
        a.pitch=35;
        const auto first=sessions.open(10,doc,a),second=sessions.open(20,doc,b);
        auto x=sessions.begin(10,first,64,64),y=sessions.begin(20,second,64,64);
        AIVERSE_TEST_CHECK(x&&y&&sessions.finish(x->ticket)&&sessions.finish(y->ticket));
        AIVERSE_TEST_CHECK(delivery.publish(sessions,{*x,1})&&delivery.publish(sessions,{*y,2}));
        AIVERSE_TEST_CHECK(!delivery.publish(sessions,{*x,3})&&delivery.pending(first));
        AIVERSE_TEST_CHECK(delivery.take(sessions,30).empty()&&delivery.size()==2);
        auto own=delivery.take(sessions,10);
        AIVERSE_TEST_CHECK(own.size()==1&&own.front().pixels==1&&delivery.size()==1);
        sessions.update(20,second,doc,a);
        AIVERSE_TEST_CHECK(delivery.take(sessions,20).empty()&&!delivery.pending(second));
        AIVERSE_TEST_CHECK(!delivery.publish(sessions,{*y,2}));
        auto z=sessions.begin(10,first,64,64);
        AIVERSE_TEST_CHECK(z&&sessions.finish(z->ticket)&&delivery.publish(sessions,{*z,4}));
        sessions.closeOwner(10);delivery.prune(sessions);
        AIVERSE_TEST_CHECK(delivery.size()==0);
        std::vector<StudioPreviewSessions::Id> ids{second};
        for(size_t i=1;i<sessions.maxSessions;++i)ids.push_back(sessions.open(20,doc,a));
        for(auto id:ids){
            auto frame=sessions.begin(20,id,64,64);
            AIVERSE_TEST_CHECK(frame&&sessions.finish(frame->ticket)&&delivery.publish(sessions,{*frame,5}));
        }
        AIVERSE_TEST_CHECK(delivery.size()==sessions.maxSessions);
        AIVERSE_TEST_CHECK(delivery.take(sessions,20).size()==sessions.maxSessions&&delivery.size()==0);
    }
    std::cout<<"Studio preview session ownership and frame retirement PASS\n";
}
