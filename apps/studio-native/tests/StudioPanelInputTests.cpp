#include "apps/studio-native/StudioPanelInputHost.h"
#include "tests/TestCheck.h"
#include <iostream>
using namespace aiverse::studio;
namespace platform=aiverse::platform;
using I=StudioPanelInput;
static I::Sample at(double x,double y,unsigned buttons=0){I::Sample s;s.x=x;s.y=y;s.hasPointer=true;s.buttons=buttons;return s;}
static std::vector<std::string> kinds(const std::vector<I::Event>& events){
    std::vector<std::string> k;for(const auto& e:events)k.push_back(e.kind);return k;
}
int main(){
    using V=std::vector<std::string>;
    {   // Click without travel selects at the release point; nothing else fires.
        I in;
        auto e=in.apply({at(10,10),at(10,10,1),at(11,10,1),at(11,10)});
        AIVERSE_TEST_CHECK((kinds(e)==V{"select"}));
        AIVERSE_TEST_CHECK(e.back().x==11&&e.back().y==10);
    }
    {   // Travel beyond the threshold: dragStart at the press point, drags, dragEnd.
        I in;
        auto e=in.apply({at(10,10),at(10,10,1),at(13,10,1),at(20,10,1),at(30,15,1),at(30,15)});
        AIVERSE_TEST_CHECK((kinds(e)==V{"dragStart","drag","drag","dragEnd"}));
        AIVERSE_TEST_CHECK(e[0].x==10&&e[0].y==10&&e[1].x==20&&e[2].dx==10&&e[2].dy==5&&e[3].x==30);
    }
    {   // Escape and the secondary button cancel a drag; release then does nothing.
        I in;I::Sample esc=at(40,10,1);esc.keys[size_t(I::Key::Escape)]=true;
        auto e=in.apply({at(10,10,1),at(40,10,1),esc,at(40,10)});
        AIVERSE_TEST_CHECK((kinds(e)==V{"dragStart","drag","dragCancel"}));
        I right;auto r=right.apply({at(5,5,2),at(5,5)});
        AIVERSE_TEST_CHECK((kinds(r)==V{"cancel"}));
        I both;auto b=both.apply({at(0,0,1),at(10,0,1),at(10,0,3),at(10,0,1),at(10,0)});
        AIVERSE_TEST_CHECK((kinds(b)==V{"dragStart","drag","dragCancel"}));
    }
    {   // Middle button pans, wheel zooms about the pointer, plain motion hovers (coalesced).
        I in;
        auto e=in.apply({at(0,0,4),at(5,7,4),at(5,7)});
        AIVERSE_TEST_CHECK((kinds(e)==V{"pan"})&&e[0].dx==5&&e[0].dy==7);
        I::Sample wheel=at(5,7);wheel.wheel=120;
        auto z=in.apply({wheel});AIVERSE_TEST_CHECK((kinds(z)==V{"zoom"})&&z[0].amount==120&&z[0].x==5);
        auto h=in.apply({at(6,7),at(8,9)});AIVERSE_TEST_CHECK((kinds(h)==V{"hover"})&&h[0].x==8);
    }
    {   // Keyboard actions are edge-triggered; Shift is reported as a modifier.
        I in;I::Sample r=at(1,1);r.keys[size_t(I::Key::R)]=true;
        AIVERSE_TEST_CHECK((kinds(in.apply({r}))==V{"rotate"}));
        AIVERSE_TEST_CHECK(in.apply({r}).empty());
        I::Sample del;del.keys[size_t(I::Key::Backspace)]=true;
        AIVERSE_TEST_CHECK((kinds(in.apply({del}))==V{"delete"}));
        I::Sample shift=at(1,1,1);shift.keys[size_t(I::Key::LeftShift)]=true;
        I::Sample up=at(1,1);up.keys[size_t(I::Key::LeftShift)]=true;
        auto s=in.apply({shift,up});AIVERSE_TEST_CHECK(s.size()==1&&s[0].kind=="select"&&s[0].shift);
    }
    {   // Undo/Redo need Command (Ctrl or Cmd); Command+R is not Rotate.
        I in;I::Sample z;z.keys[size_t(I::Key::LeftSuper)]=true;z.keys[size_t(I::Key::Z)]=true;
        AIVERSE_TEST_CHECK((kinds(in.apply({z}))==V{"undo"}));
        I::Sample none;AIVERSE_TEST_CHECK(in.apply({none}).empty());
        I::Sample redo=z;redo.keys[size_t(I::Key::LeftShift)]=true;AIVERSE_TEST_CHECK((kinds(in.apply({redo}))==V{"redo"}));
        I::Sample y;y.keys[size_t(I::Key::LeftCtrl)]=true;y.keys[size_t(I::Key::Y)]=true;
        AIVERSE_TEST_CHECK((kinds(in.apply({none,y}))==V{"redo"}));
        I::Sample plainZ;plainZ.keys[size_t(I::Key::Z)]=true;AIVERSE_TEST_CHECK(in.apply({none,plainZ}).empty());
        I::Sample cmdR;cmdR.keys[size_t(I::Key::LeftCtrl)]=true;cmdR.keys[size_t(I::Key::R)]=true;
        AIVERSE_TEST_CHECK(in.apply({none,cmdR}).empty());
    }
    {   // Focus loss cancels a held drag and forgets the held button.
        I in;in.apply({at(0,0,1),at(10,0,1)});
        I::Sample lost;lost.cancel=true;
        auto e=in.apply({lost});AIVERSE_TEST_CHECK((kinds(e)==V{"dragCancel"}));
        AIVERSE_TEST_CHECK(in.apply({at(10,0)}).size()<=1);
        AIVERSE_TEST_CHECK(kinds(in.apply({at(10,0)})).empty());
    }
    {   // Rebinding: stable IDs, distinct keys, transactional apply, old key released.
        I in;auto keys=I::keyboardDefaults;keys[0]=I::Key::T;
        AIVERSE_TEST_CHECK(in.applyKeyboardProfile(I::keyboardProfile(keys)));
        AIVERSE_TEST_CHECK(in.keyboardBindings()[0]==I::Key::T);
        I::Sample r;r.keys[size_t(I::Key::R)]=true;AIVERSE_TEST_CHECK(in.apply({r}).empty());
        I::Sample t;t.keys[size_t(I::Key::T)]=true;AIVERSE_TEST_CHECK((kinds(in.apply({t}))==V{"rotate"}));
        auto dup=I::keyboardDefaults;dup[0]=I::Key::Escape;
        AIVERSE_TEST_CHECK(!in.applyKeyboardProfile(I::keyboardProfile(dup)));
        AIVERSE_TEST_CHECK(in.keyboardBindings()[0]==I::Key::T);
        auto shiftKey=I::keyboardDefaults;shiftKey[0]=I::Key::LeftShift;
        AIVERSE_TEST_CHECK(!in.applyKeyboardProfile(I::keyboardProfile(shiftKey)));
    }
    {   // Validation rejects out-of-range samples.
        I in;bool rejected=false;
        try{in.apply({at(1e9,0)});}catch(const std::invalid_argument&){rejected=true;}
        AIVERSE_TEST_CHECK(rejected);
    }
    {   // Host: JSON, per (view, panel, viewport) owners, focus, DOM codes, eviction.
        StudioPanelInputOwners host;
        auto request=[](const char* viewport,const char* samples){
            return aiverse::Json::parse(std::string(R"({"panel":"hospital-sdk","viewport":")")+viewport+R"(","samples":)"+samples+"}");
        };
        auto press=host.handle(1,true,request("plan",R"([{"cancel":false,"x":0,"y":0,"buttons":1},{"cancel":false,"x":12,"y":0,"buttons":1}])"));
        AIVERSE_TEST_CHECK(press["events"].size()==2&&press["events"][0].getStr("kind")=="dragStart");
        // Another viewport of the same panel is an independent owner.
        auto other=host.handle(1,true,request("site",R"([{"cancel":false,"x":0,"y":0,"buttons":0},{"cancel":false,"x":3,"y":0,"buttons":0}])"));
        AIVERSE_TEST_CHECK(other["events"].size()==1&&other["events"][0].getStr("kind")=="hover");
        auto blurred=host.handle(1,false,request("plan",R"([{"cancel":false,"x":20,"y":0,"buttons":1}])"));
        AIVERSE_TEST_CHECK(blurred["events"].size()==1&&blurred["events"][0].getStr("kind")=="dragCancel"&&!blurred.getBool("focused",true));
        auto key=host.handle(2,true,request("plan",R"([{"cancel":false,"keys":["KeyR","Unidentified"]}])"));
        AIVERSE_TEST_CHECK(key["events"].size()==1&&key["events"][0].getStr("kind")=="rotate");
        AIVERSE_TEST_CHECK(StudioPanelInputOwners::domKey("F11")==platform::Key::F11&&StudioPanelInputOwners::domCode(platform::Key::Num0)=="Digit0"&&StudioPanelInputOwners::domKey("Digit0")==platform::Key::Num0);
        bool rejected=false;
        try{host.handle(1,true,aiverse::Json::parse(R"({"panel":"","viewport":"x","samples":[]})"));}catch(const std::invalid_argument&){rejected=true;}
        AIVERSE_TEST_CHECK(rejected);
        auto keys=StudioPanelInput::keyboardDefaults;keys[0]=platform::Key::T;
        AIVERSE_TEST_CHECK(host.applyProfile(StudioPanelInput::keyboardProfile(keys)));
        auto t=host.handle(2,true,request("plan",R"([{"cancel":false,"keys":[]},{"cancel":false,"keys":["KeyT"]}])"));
        AIVERSE_TEST_CHECK(t["events"].size()==1&&t["events"][0].getStr("kind")=="rotate");
        for(int i=0;i<80;++i)host.handle(3,true,request(("v"+std::to_string(i)).c_str(),"[]"));
        AIVERSE_TEST_CHECK(host.size()==StudioPanelInputOwners::maxOwners);
        host.closeSender(3);AIVERSE_TEST_CHECK(host.size()<StudioPanelInputOwners::maxOwners);
    }
    std::cout<<"studio panel input: select, drag, cancel, pan, zoom, hover, keys, focus, rebinding, host owners\n";
}
