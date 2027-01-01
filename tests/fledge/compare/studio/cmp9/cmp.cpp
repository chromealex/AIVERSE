#include "apps/editor/fledge/EditorOps.h"
#include "engine/platform/Platform.h"
#include "engine/data/Json.h"
#include <iostream>
#include <random>
#include <cmath>
#include <array>
#include <functional>
using namespace nemi;
enum class StudioSceneKey { Other, A, D, E, F, Q, R, S, V, W, Left, Right, Up, Down, Home, Delete, Escape, BracketLeft, BracketRight, B, C, G, H, I, J, K, L, M, N, O, P, T, U, X, Y, Z };
struct StudioSceneMods{bool a,b,c,d;};
static bool finite(std::initializer_list<double> v){for(double x:v)if(!std::isfinite(x))return false;return true;}
struct f3{float x,y,z;};struct Cam{f3 target{1,2,3};float distance=4,yaw=5,pitch=6;bool ortho=false;float fov=1;};
struct StudioSceneNavigationInput{struct Sample{unsigned buttons=0;bool alt=0,command=0,ctrl=0,shift=0,globe=0,hand=0,webWheel=0,webTick=0;float dx=0,dy=0,wheel=0,elapsedMs=0;std::array<bool,size_t(platform::Key::Count)> keys{};};};
struct Host{std::string log;bool projectLoading_=false,pickingArea_=true,pickingRoad_=false,areaOrigin_=true;std::string scenePickerToken_="t",transformDragScope_,hoverId_;
 template<class... A> void rec(const char* n,A... a){log+=n;((log+=" "+num(double(a))),...);log+=";";}static std::string num(double x){char b[40];snprintf(b,40,"%a",x);return b;}
 struct Nav{Host& h;float flySpeed(){return 1;}bool touchActive(){return false;}};Nav sceneNavigation_{*this};struct Ed{bool held(){return false;}}sceneEditInput_;
 struct Prev{Host& h;bool caveGlobeRequested(){return false;}void setOrientation(float a,float b){h.rec("orient",a,b);}void setFieldOfView(float a){h.rec("fov",a);}void setOrthographic(bool a){h.rec("ortho",a);}void tweenCamera(f3 p,float d,float y,float q){h.rec("tween",p.x,p.y,p.z,d,y,q);}Cam cameraState(){return {};}};
 struct Ptr{Prev p;Prev* operator->(){return &p;}};Ptr preview_{{*this}};template<class F>auto onScene(F f){return f();}
 int tool(){return 0;}bool sceneKey(StudioSceneKey k,bool d,StudioSceneMods m,unsigned b,bool r,bool e){rec("key",int(k),d,m.a,m.b,m.c,m.d,b,r,e);return true;}
 void sceneMouse(int p,int b,double x,double y,double dx,double dy,double w,double h,StudioSceneMods m){rec("mouse",p,b,x,y,dx,dy,w,h,m.a,m.b,m.c,m.d);}
 void applySceneNavigation(const StudioSceneNavigationInput::Sample& s){rec("nav",s.buttons,s.alt,s.command,s.ctrl,s.shift,s.hand,s.webWheel,s.webTick,s.dx,s.dy,s.wheel,s.elapsedMs);for(size_t i=0;i<s.keys.size();++i)if(s.keys[i])rec("k",i);}
 void orbit(double a,double b){rec("orbit",a,b);}void look(double a,double b){rec("look",a,b);}void pan(double a,double b){rec("pan",a,b);}void zoom(double a){rec("zoom",a);}void moveCamera(double a,double b,double c){rec("move",a,b,c);}
 void focusSelection(){}void resetView(){}void frameAll(){}void updateAreaPick(int p,double x,double y,double w,double h){rec("area",p,x,y,w,h);}bool moveBegin(double x,double y,double w,double h){rec("mb",x,y,w,h);return true;}void moveUpdate(double x,double y,double w,double h,bool i){rec("mu",x,y,w,h,i);}void moveEnd(){rec("me");}
 void roadPick(double,double,double,double,bool){}void select(double x,double y,double w,double h,const char*){rec("select",x,y,w,h);}bool placeAsset(const std::string&,double x,double y,double w,double h){rec("place",x,y,w,h);return true;}
 Json was(const Json& input){const std::string kind=input.getStr("kind");Json result=Json::object();
    auto delta = [&](const char* a, const char* b, double limit, const char* what) {
        const double x = input[a].toDouble(), y = input[b].toDouble();
        if (!input[a].isNumber() || !input[b].isNumber() || !finite({x, y}) || std::abs(x) > limit || std::abs(y) > limit)
            throw std::runtime_error(what);
        return std::pair<double, double>{x, y};
    };
    auto ok = [&] { result.set("ok", Json::fromBool(true)); return result; };
    auto realBool = [&](const char* k) { return input[k].boolean(false) == input[k].boolean(true); };
    if(kind=="sceneKey"){
        if(projectLoading_)throw std::runtime_error("Scene input unavailable during project load");
        for(auto k:{"shift","ctrl","alt","command","down","repeat"})if(!realBool(k))
            throw std::invalid_argument("Invalid Scene key modifiers");
        const auto key=input.getStr("key");
        using K=StudioSceneKey;
        K code=K::Other;
        if(key.size()==1&&key[0]>='a'&&key[0]<='z'){
            constexpr std::array<K,26> letters{K::A,K::B,K::C,K::D,K::E,K::F,K::G,K::H,K::I,K::J,K::K,K::L,K::M,
                K::N,K::O,K::P,K::Q,K::R,K::S,K::T,K::U,K::V,K::W,K::X,K::Y,K::Z};
            code=letters[size_t(key[0]-'a')];
        }else if(key=="escape")code=K::Escape;
        else if(key=="delete"||key=="backspace")code=K::Delete;
        else if(key=="["||key=="bracketleft")code=K::BracketLeft;
        else if(key=="]"||key=="bracketright")code=K::BracketRight;
        else if(key=="home")code=K::Home;
        else if(key=="arrowleft")code=K::Left;
        else if(key=="arrowright")code=K::Right;
        else if(key=="arrowup")code=K::Up;
        else if(key=="arrowdown")code=K::Down;
        if(code==K::Other)throw std::invalid_argument("Unknown Scene physical key");
        const double buttons=input["buttons"].toDouble();
        if(!input["buttons"].isNumber()||!std::isfinite(buttons)||std::floor(buttons)!=buttons||buttons<0||buttons>7)
            throw std::invalid_argument("Invalid Scene key buttons");
        StudioSceneMods mods{input.getBool("shift"),input.getBool("ctrl"),input.getBool("alt"),input.getBool("command")};
        result.set("handled",Json::fromBool(sceneKey(code,input.getBool("down"),mods,unsigned(buttons),input.getBool("repeat"),true)));
        return ok();
    }
    if(kind=="scenePointer"){
        if(projectLoading_)throw std::runtime_error("Scene input unavailable during project load");
        const auto phase=input.getStr("phase");
        const int p=phase=="down"?0:phase=="move"?1:phase=="up"?2:-1;
        const double button=input["button"].toDouble();
        if(p<0||!input["button"].isNumber()||!std::isfinite(button)||std::floor(button)!=button||button<0||button>2)
            throw std::invalid_argument("Invalid Scene pointer phase/button");
        auto [x,y]=delta("x","y",40000,"Invalid Scene pointer location");
        auto [dx,dy]=delta("dx","dy",1000,"Invalid Scene pointer delta");
        auto [w,h]=delta("width","height",20000,"Invalid Scene pointer extent");
        if(w<2||h<2||(p==0&&(x<0||y<0||x>w||y>h)))throw std::invalid_argument("Invalid Scene pointer bounds");
        for(auto k:{"shift","ctrl","alt","command"})if(!realBool(k))throw std::invalid_argument("Invalid Scene pointer modifiers");
        StudioSceneMods mods{input.getBool("shift"),input.getBool("ctrl"),input.getBool("alt"),input.getBool("command")};
        sceneMouse(p,int(button),x,y,dx,dy,w,h,mods);
        return ok();
    }
    if(kind=="cameraPhysical"){
        if(projectLoading_)throw std::runtime_error("Scene input unavailable during project load");
        StudioSceneNavigationInput::Sample sample;
        const auto& buttons=input["buttons"];
        const double mask=buttons.toDouble();
        if(!buttons.isNumber()||!std::isfinite(mask)||std::floor(mask)!=mask||mask<0||mask>7)
            throw std::invalid_argument("Invalid Scene physical buttons");
        sample.buttons=unsigned(mask);
        for(const auto* name:{"alt","command","ctrl","shift"})if(!realBool(name))
            throw std::invalid_argument("Invalid Scene physical modifiers");
        sample.alt=input.getBool("alt");sample.command=input.getBool("command");sample.ctrl=input.getBool("ctrl");sample.shift=input.getBool("shift");
        const auto device=input.getStr("device");
        sample.globe=onScene([&]{return preview_->caveGlobeRequested();});
        if(device=="pointer"){
            auto [dx,dy]=delta("dx","dy",1000,"Invalid Scene physical motion");
            sample.dx=float(dx);sample.dy=float(dy);
            sample.hand=tool()==0;
        }else if(device=="wheel"){
            const double wheel=input["wheel"].toDouble();
            if(!input["wheel"].isNumber()||!std::isfinite(wheel)||std::abs(wheel)>8192)
                throw std::invalid_argument("Invalid Scene wheel");
            sample.webWheel=true;sample.wheel=float(wheel);
        }else if(device=="keyboard"){
            const auto& keys=input["keys"];
            const double ms=input["elapsedMs"].toDouble();
            if(!keys.isArray()||keys.size()>16||!input["elapsedMs"].isNumber()||!std::isfinite(ms)||ms<0||ms>100)
                throw std::invalid_argument("Invalid Scene keyboard sample");
            using K=platform::Key;
            for(const auto& item:keys.items()){
                if(!item.isString())throw std::invalid_argument("Invalid Scene key");
                const auto k=item.str();K key=K::Unknown;
                if(k.size()==1&&k[0]>='a'&&k[0]<='z')key=K(int(K::A)+k[0]-'a');
                else if(k=="arrowup")key=K::Up;else if(k=="arrowdown")key=K::Down;
                else if(k=="arrowleft")key=K::Left;else if(k=="arrowright")key=K::Right;
                else if(k=="home")key=K::Home;
                if(key==K::Unknown)throw std::invalid_argument("Unknown Scene key");
                sample.keys[size_t(key)]=true;
            }
            sample.webTick=true;sample.elapsedMs=float(ms);
        }else throw std::invalid_argument("Unknown Scene physical device");
        if(sceneEditInput_.held()||sceneNavigation_.touchActive())return ok();
        if(!transformDragScope_.empty())return ok();
        const float oldSpeed=sceneNavigation_.flySpeed();
        applySceneNavigation(sample);
        result.set("flySpeed",Json::number(double(sceneNavigation_.flySpeed()),3));
        result.set("speedChanged",Json::fromBool(sceneNavigation_.flySpeed()!=oldSpeed));
        return ok();
    }
    // Explicit programmatic camera commands remain for existing tools/agents.
    if (kind == "orbit") { auto [dx, dy] = delta("dx", "dy", 1000, "Invalid orbit delta"); orbit(dx, dy); return ok(); }
    if (kind == "look") { auto [dx, dy] = delta("dx", "dy", 1000, "Invalid look delta"); look(dx, dy); return ok(); }
    if (kind == "pan") { auto [dx, dy] = delta("dx", "dy", 1000, "Invalid pan delta"); pan(dx, dy); return ok(); }
    if (kind == "move") {
        const double r = input["right"].toDouble(), u = input["up"].toDouble(), f = input["forward"].toDouble();
        if (!input["right"].isNumber() || !input["up"].isNumber() || !input["forward"].isNumber() || !finite({r, u, f}) ||
            std::abs(r) > 50 || std::abs(u) > 50 || std::abs(f) > 50) throw std::runtime_error("Invalid camera movement");
        moveCamera(r, u, f);
        return ok();
    }
    if (kind == "focus") { focusSelection(); return ok(); }
    if (kind == "reset") { resetView(); return ok(); }
    if (kind == "view") {
        auto [yaw, pitch] = delta("yaw", "pitch", 100, "Invalid camera orientation");
        if (std::abs(pitch) > 1.5708) throw std::runtime_error("Invalid camera orientation");
        onScene([&] { preview_->setOrientation(float(yaw), float(pitch)); });
        return ok();
    }
    if (kind == "areaGesture" || kind == "handle") {
        const double x = input["x"].toDouble(), y = input["y"].toDouble(), w = input["width"].toDouble(), h = input["height"].toDouble();
        const std::string phase = input.getStr("phase");
        if (!input["x"].isNumber() || !input["y"].isNumber() || !input["width"].isNumber() || !input["height"].isNumber() ||
            !finite({x, y, w, h}) || w < 2 || h < 2 || w > 20000 || h > 20000) throw std::runtime_error("Invalid move coordinates");
        if(kind=="areaGesture"){
            if(!pickingArea_ || input.getStr("token")!=scenePickerToken_)return ok();
            if(phase=="down")updateAreaPick(0,x,y,w,h);
            else if(phase=="drag" || phase=="up"){
                if(areaOrigin_)updateAreaPick(phase=="up"?2:1,x,y,w,h);
            }else throw std::runtime_error("Invalid area gesture phase");
            return ok();
        }
        if (phase == "down") { result.set("hit", Json::fromBool(moveBegin(x, y, w, h))); return result; }
        if (phase == "drag") { moveUpdate(x, y, w, h, input["invertSnap"].boolean(false)); return ok(); }
        if (phase == "up") { moveEnd(); return ok(); }
        throw std::runtime_error("Invalid move phase");
    }
    if (kind == "hover") {
        // Hierarchy row hover highlights the object in the Scene.
        const std::string id = input["id"].isString() ? input["id"].str() : "";
        if (id.size() > 256) throw std::runtime_error("Invalid hover id");
        hoverId_ = id;
        return ok();
    }
    if (kind == "frameAll") { frameAll(); return ok(); }
    if (kind == "camera") {
        // Camera bookmarks: read the Scene camera, or tween to a stored one.
        const auto& set = input["set"];
        if (set.isObject()) {
            const double x = set["x"].toDouble(), y = set["y"].toDouble(), z = set["z"].toDouble(), dist = set["distance"].toDouble(),
                         yaw = set["yaw"].toDouble(), pitch = set["pitch"].toDouble();
            for (double v : {x, y, z, dist, yaw, pitch}) if (!std::isfinite(v) || std::abs(v) > 1e6) throw std::runtime_error("Invalid camera");
            const double fov = set["fov"].toDouble();
            if (set.has("fov") && (!set["fov"].isNumber() || !std::isfinite(fov) || fov <= 0 || fov >= 3.141592653589793))
                throw std::runtime_error("Invalid camera field of view");
            onScene([&] {
                if (set.has("fov")) preview_->setFieldOfView(float(fov));
                preview_->setOrthographic(set.getBool("ortho"));
                preview_->tweenCamera({float(x), float(y), float(z)}, float(std::clamp(dist, 0.5, 100000.0)), float(yaw), float(pitch));
            });
        }
        const auto cam = onScene([&] { return preview_->cameraState(); });
        result.set("x", Json::number(double(cam.target.x), 3)); result.set("y", Json::number(double(cam.target.y), 3));
        result.set("z", Json::number(double(cam.target.z), 3)); result.set("distance", Json::number(double(cam.distance), 3));
        result.set("yaw", Json::number(double(cam.yaw), 5)); result.set("pitch", Json::number(double(cam.pitch), 5));
        result.set("ortho", Json::fromBool(cam.ortho));
        result.set("fov", Json::number(double(cam.fov), 9));
        return result;
    }
    if (kind == "projection" && realBool("ortho")) { onScene([&] { preview_->setOrthographic(input["ortho"].boolean()); }); return ok(); }
    if (kind == "zoom" && input["amount"].isNumber()) {
        const double wheel = input["amount"].toDouble();
        if (!std::isfinite(wheel) || std::abs(wheel) > 1000) throw std::runtime_error("Invalid zoom delta");
        zoom(wheel);
        return ok();
    }
    if (kind == "pick" || kind == "placeAsset") {
        const double x = input["x"].toDouble(), y = input["y"].toDouble(), w = input["width"].toDouble(), h = input["height"].toDouble();
        if (!input["x"].isNumber() || !input["y"].isNumber() || !input["width"].isNumber() || !input["height"].isNumber() ||
            !finite({x, y, w, h}) || w < 2 || h < 2 || w > 20000 || h > 20000 || x < 0 || y < 0 || x > w || y > h)
            throw std::runtime_error("Invalid pick coordinates");
        if (kind=="placeAsset") {
            // A resolved in-window Assets drag uses the same scene placement
            // and document validation as a native file drop on the GPU view.
const std::string path;            result.set("ok",Json::fromBool(placeAsset(path,x,y,w,h)));
            return result;
        }
        if (input.has("roadToken")) {
            if (pickingRoad_ && input.getStr("roadToken")==scenePickerToken_)
                roadPick(x,y,w,h,input.getBool("chain"));
        } else if (!pickingRoad_) select(x, y, w, h, "replace");
        return ok();
    }
    throw std::runtime_error("Unsupported viewport input");}
 Json now(const Json& input){const std::string kind=input.getStr("kind");Json result=Json::object();auto realBool = [&](const char* k) { return input[k].boolean(false) == input[k].boolean(true); };(void)realBool;
    // Values are checked in apps/editor/fledge/studio_viewport.fdg; what is read below is right.
    auto checked = [&] { return fledge::editorStep("studio_viewport", "check", input)["result"]; };
    auto at = [&](const char* key) { return input[key].toDouble(); };
    auto scenePlace = [](const Json& place) { return int(place.toDouble()); };
    auto ok = [&] { result.set("ok", Json::fromBool(true)); return result; };
    auto realBool2 = [&](const char* k) { return input[k].boolean(false) == input[k].boolean(true); };
    if(kind=="sceneKey"){
        if(projectLoading_)throw std::runtime_error("Scene input unavailable during project load");
        using K=StudioSceneKey;
        constexpr std::array<K,35> codes{K::A,K::B,K::C,K::D,K::E,K::F,K::G,K::H,K::I,K::J,K::K,K::L,K::M,K::N,K::O,K::P,K::Q,K::R,K::S,K::T,K::U,
            K::V,K::W,K::X,K::Y,K::Z,K::Home,K::Left,K::Right,K::Up,K::Down,K::Escape,K::Delete,K::BracketLeft,K::BracketRight};
        const K code=codes[size_t(scenePlace(checked()))];
        StudioSceneMods mods{input.getBool("shift"),input.getBool("ctrl"),input.getBool("alt"),input.getBool("command")};
        result.set("handled",Json::fromBool(sceneKey(code,input.getBool("down"),mods,unsigned(at("buttons")),input.getBool("repeat"),true)));
        return ok();
    }
    if(kind=="scenePointer"){
        if(projectLoading_)throw std::runtime_error("Scene input unavailable during project load");
        const int phase=scenePlace(checked());
        StudioSceneMods mods{input.getBool("shift"),input.getBool("ctrl"),input.getBool("alt"),input.getBool("command")};
        sceneMouse(phase,int(at("button")),at("x"),at("y"),at("dx"),at("dy"),at("width"),at("height"),mods);
        return ok();
    }
    if(kind=="cameraPhysical"){
        if(projectLoading_)throw std::runtime_error("Scene input unavailable during project load");
        const Json keys=checked();
        StudioSceneNavigationInput::Sample sample;
        sample.buttons=unsigned(at("buttons"));
        sample.alt=input.getBool("alt");sample.command=input.getBool("command");sample.ctrl=input.getBool("ctrl");sample.shift=input.getBool("shift");
        const auto device=input.getStr("device");
        sample.globe=onScene([&]{return preview_->caveGlobeRequested();});
        if(device=="pointer"){
            sample.dx=float(at("dx"));sample.dy=float(at("dy"));
            sample.hand=tool()==0;
        }else if(device=="wheel"){
            sample.webWheel=true;sample.wheel=float(at("wheel"));
        }else{
            using K=platform::Key;
            constexpr std::array<K,5> others{K::Home,K::Left,K::Right,K::Up,K::Down};
            for(const auto& item:keys.items()){
                const int place=scenePlace(item);
                sample.keys[size_t(place<26?K(int(K::A)+place):others[size_t(place-26)])]=true;
            }
            sample.webTick=true;sample.elapsedMs=float(at("elapsedMs"));
        }
        if(sceneEditInput_.held()||sceneNavigation_.touchActive())return ok();
        if(!transformDragScope_.empty())return ok();
        const float oldSpeed=sceneNavigation_.flySpeed();
        applySceneNavigation(sample);
        result.set("flySpeed",Json::number(double(sceneNavigation_.flySpeed()),3));
        result.set("speedChanged",Json::fromBool(sceneNavigation_.flySpeed()!=oldSpeed));
        return ok();
    }
    // Explicit programmatic camera commands remain for existing tools/agents.
    if (kind == "orbit") { checked(); orbit(at("dx"), at("dy")); return ok(); }
    if (kind == "look") { checked(); look(at("dx"), at("dy")); return ok(); }
    if (kind == "pan") { checked(); pan(at("dx"), at("dy")); return ok(); }
    if (kind == "move") { checked(); moveCamera(at("right"), at("up"), at("forward")); return ok(); }
    if (kind == "focus") { focusSelection(); return ok(); }
    if (kind == "reset") { resetView(); return ok(); }
    if (kind == "view") {
        checked();
        onScene([&] { preview_->setOrientation(float(at("yaw")), float(at("pitch"))); });
        return ok();
    }
    if (kind == "areaGesture" || kind == "handle") {
        checked();
        const double x = at("x"), y = at("y"), w = at("width"), h = at("height");
        const std::string phase = input.getStr("phase");
        if(kind=="areaGesture"){
            if(!pickingArea_ || input.getStr("token")!=scenePickerToken_)return ok();
            if(phase=="down")updateAreaPick(0,x,y,w,h);
            else if(phase=="drag" || phase=="up"){
                if(areaOrigin_)updateAreaPick(phase=="up"?2:1,x,y,w,h);
            }else throw std::runtime_error("Invalid area gesture phase");
            return ok();
        }
        if (phase == "down") { result.set("hit", Json::fromBool(moveBegin(x, y, w, h))); return result; }
        if (phase == "drag") { moveUpdate(x, y, w, h, input["invertSnap"].boolean(false)); return ok(); }
        if (phase == "up") { moveEnd(); return ok(); }
        throw std::runtime_error("Invalid move phase");
    }
    if (kind == "hover") {
        // Hierarchy row hover highlights the object in the Scene.
        checked();
        hoverId_ = input["id"].isString() ? input["id"].str() : "";
        return ok();
    }
    if (kind == "frameAll") { frameAll(); return ok(); }
    if (kind == "camera") {
        // Camera bookmarks: read the Scene camera, or tween to a stored one.
        const auto& set = input["set"];
        checked();
        if (set.isObject()) {
            const double x = set["x"].toDouble(), y = set["y"].toDouble(), z = set["z"].toDouble(), dist = set["distance"].toDouble(),
                         yaw = set["yaw"].toDouble(), pitch = set["pitch"].toDouble();
            const double fov = set["fov"].toDouble();
            onScene([&] {
                if (set.has("fov")) preview_->setFieldOfView(float(fov));
                preview_->setOrthographic(set.getBool("ortho"));
                preview_->tweenCamera({float(x), float(y), float(z)}, float(std::clamp(dist, 0.5, 100000.0)), float(yaw), float(pitch));
            });
        }
        const auto cam = onScene([&] { return preview_->cameraState(); });
        result.set("x", Json::number(double(cam.target.x), 3)); result.set("y", Json::number(double(cam.target.y), 3));
        result.set("z", Json::number(double(cam.target.z), 3)); result.set("distance", Json::number(double(cam.distance), 3));
        result.set("yaw", Json::number(double(cam.yaw), 5)); result.set("pitch", Json::number(double(cam.pitch), 5));
        result.set("ortho", Json::fromBool(cam.ortho));
        result.set("fov", Json::number(double(cam.fov), 9));
        return result;
    }
    if (kind == "projection" && realBool("ortho")) { onScene([&] { preview_->setOrthographic(input["ortho"].boolean()); }); return ok(); }
    if (kind == "zoom" && input["amount"].isNumber()) {
        checked();
        zoom(at("amount"));
        return ok();
    }
    if (kind == "pick" || kind == "placeAsset") {
        checked();
        const double x = at("x"), y = at("y"), w = at("width"), h = at("height");
        if (kind=="placeAsset") {
            // A resolved in-window Assets drag uses the same scene placement
            // and document validation as a native file drop on the GPU view.
const std::string path;            result.set("ok",Json::fromBool(placeAsset(path,x,y,w,h)));
            return result;
        }
        if (input.has("roadToken")) {
            if (pickingRoad_ && input.getStr("roadToken")==scenePickerToken_)
                roadPick(x,y,w,h,input.getBool("chain"));
        } else if (!pickingRoad_) select(x, y, w, h, "replace");
        return ok();
    }
    throw std::runtime_error("Unsupported viewport input");}
};

int main(){std::mt19937 r(3);auto below=[&](int k){return int(r()%uint32_t(k));};size_t n=0,bad=0,fine=0;int rare=50;
 auto odd=[&]{const char* o[]={"null","\"1\"","true","{}","[]","1e999","-1","0.5","1e300","-1e999"};return std::string(o[below(10)]);};
 auto flag=[&]{return !below(rare)?odd():std::string(below(2)?"true":"false");};
 auto num=[&](int most){char b[40];if(!below(rare))return odd();switch(below(6)){case 0:return std::to_string(most);case 1:return std::to_string(-most);case 2:snprintf(b,40,"%.17g",(below(2001)-1000)/999.*most);return std::string(b);case 3:return std::to_string(below(2)?most+1:-most-1);default:return std::to_string(below(most+1));}};
 const char* kinds[]={"sceneKey","scenePointer","cameraPhysical","orbit","look","pan","move","view","areaGesture","handle","hover","camera","zoom","pick","placeAsset","projection","none","cameraPhysical"};
 const char* names[]={"escape","delete","backspace","[","bracketleft","]","bracketright","home","arrowleft","arrowright","arrowup","arrowdown","A","","{","`","f1","az"};
 for(int i=0;i<400000;++i){rare=below(3)?1000:15;const std::string kind=kinds[below(18)];std::string t="{\"kind\":\""+kind+"\"";auto f=[&](const std::string& k,const std::string& v){if(below(rare*3))t+=",\""+k+"\":"+v;};
  auto key=[&]{return below(rare)?"\""+(below(2)?std::string(1,char('a'+below(26))):std::string(names[below(18)]))+"\"":odd();};
  const bool small=below(4);auto n2=[&](int m){return small?num(below(2)?1:3):num(m);};
  for(auto k:{"shift","ctrl","alt","command","down","repeat","ortho"})f(k,flag());f("key",key());f("buttons",below(20)?std::to_string(below(8)):num(7));f("button",below(20)?std::to_string(below(3)):num(2));
  const char* ph[]={"down","move","up","drag","x"};f("phase","\""+std::string(ph[below(5)])+"\"");for(auto k:{"dx","dy"})f(k,n2(1000));f("x",n2(40000));f("y",n2(40000));f("width",small?std::to_string(2+below(40)):num(20000));f("height",small?std::to_string(2+below(40)):num(20000));
  const char* dev[]={"pointer","wheel","keyboard","keyboard","x"};f("device","\""+std::string(dev[below(5)])+"\"");f("wheel",num(8192));f("elapsedMs",small?"16":num(100));
  std::string ks="[";for(int q=below(rare)?below(3):15+below(4);q;--q)ks+=(ks.size()>1?",":"")+(below(20)?"\"a\"":key());f("keys",below(rare)?ks+"]":odd());
  for(auto k:{"right","up","forward"})f(k,n2(50));f("yaw",n2(100));f("pitch",below(3)?num(1):below(2)?"1.5708":"1.5709");f("id",below(rare)?"\""+std::string(size_t(below(2)?250+below(12):3),'i')+"\"":odd());f("amount",num(1000));f("token",below(2)?"\"t\"":"\"u\"");
  if(below(2)){std::string c="{\"a\":1";for(auto k:{"x","y","z","distance","yaw","pitch"})if(below(5))c+=std::string(",\"")+k+"\":"+n2(1000000);if(!below(3))c+=",\"fov\":"+(below(3)?std::string(below(2)?"0.7":"3.1415926"):num(3));f("set",below(rare)?c+"}":odd());}
  t+="}";const auto p=Json::parse(t);Host a,b;auto go=[&](Host& h,bool old){try{auto s=(old?h.was(p):h.now(p)).dump(-1);return s+h.hoverId_+h.log;}catch(const std::exception& e){return "!"+std::string(e.what())+h.log;}};
  const auto x=go(a,true),y=go(b,false);++n;fine+=x[0]!='!';if(x!=y&&++bad<12)std::cout<<t.substr(0,900)<<"\n old "<<x<<"\n new "<<y<<"\n";}
 std::cout<<n<<" compared, "<<fine<<" accepted, "<<bad<<" differ\n";return bad!=0;}
