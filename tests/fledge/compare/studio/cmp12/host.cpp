#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/core/SoundGenOps.h"
#include <cmath>
#include <iostream>
#include <map>
#include <optional>
#include <random>
#include <functional>
#include <set>
using namespace nemi;
inline Json str(const std::string&s){return Json::string(s);} inline Json num(int64_t v){return Json::number(v);}
namespace nemi::render{struct float3{float x=0,y=0,z=0;};}
struct Dev{std::string id="none";bool landscape=true,safeArea=false;};
struct Settings{bool enabled=false,playing=true,grass=true,flames=true,sound=true;float speed=1,windDirectionDeg=0,windSpeed=9,humidity=.12f;int previewCellMeters=4;std::string grassMeadow="auto";float shoreSandMeters=7,volume=.8f;};
struct Target{bool showNature=true,forestEnabled=false;};
struct Commit{enum class TransformTool{Move,Rotate,Scale};TransformTool tool;render::float3 move{};float degrees=0,factor=1;int axis=0;std::string id;std::optional<uint64_t> expectedRevision;Json surfacePlacement;};
struct CameraState{render::float3 target{};float distance=0,yaw=0,pitch=0;bool ortho=false;};
namespace nemi::editor{inline const char* findDevice(const std::string& id){return id=="phone"||id=="none"?"x":nullptr;}}
struct WS{Json call(const char* op,const Json& p){Json r=Json::object();const std::string n=p.getStr("name"),k=p["graph"].getStr("k");if(n=="bad"||k=="err")r.set("error",str(std::string(op)+" error"));if(n=="broken")r.set("parseError",str("oops"));if(k=="no"){r.set("ok",Json::fromBool(false));r.set("w",num(1));}if(k=="ok")r.set("ok",Json::fromBool(true));return r;}
    struct{struct{struct{double toDouble()const{return .5;}}levelHeight;}rules;}project;struct{int data=0;}map;};
namespace nemi::editor{inline Json loadMaterialLibrary(WS&){return Json::parse("{\"gold\":{},\"x\":1}");}}
struct Sess{WS ws;WS& workspace(){return ws;}};
inline float terrainPreviewHeight(int,float x,float z,float l){return x*.3f-z*.7f+l;}
struct Base{Sess s;Sess* session_=&s;bool surfaceSnap_=false;Json shaderGraphReport_;Json object;
    static bool finite(std::initializer_list<double> values){for(double v:values)if(!std::isfinite(v))return false;return true;}
    Json panelAction(const char* panel,const char* tool,const Json& a,const std::string& t){return str(std::string(panel)+tool+a.dump(-1)+t);}
    Json request(const char*,const Json&){return object;}};
namespace nemi::was{
#include "hold.inc"
}
namespace nemi::now{
#include "hnew.inc"
}
static std::mt19937 g(5);static int r(int n){return int(g()%unsigned(n));}
static std::string any(std::initializer_list<const char*> l){return l.begin()[r(int(l.size()))];}
static std::string val(){return any({"0","1","2","0.5","-1","0.1","1.0004","true","false","true","null","\"x\"","\"phone\"","\"gold\"","\"low\"","\"portrait\"","{\"k\":\"ok\"}","{\"k\":\"no\"}","{\"k\":\"err\"}","\"bad\"","\"fx\"","\"\"","300","64","-360","60.5","\"landscape\"","128","768","769","[1]"});}
static std::string obj(std::initializer_list<const char*> keys,int most){std::string s="{";std::set<std::string> used;for(int k=r(most+1);k-->0;){std::string key=any(keys);if(!used.insert(key).second)continue;if(s.size()>1)s+=",";s+="\""+key+"\":"+val();}return s+"}";}
static int bad=0;static long wrong=0,fine=0;
template<class F>static void both(const std::string& what,F f){was::H a;now::H b;auto run=[&](auto& h){try{return f(h).dump(-1);}catch(const std::exception& e){return std::string("!")+e.what();}};
    const auto x=run(a),y=run(b);(x[0]=='!'?wrong:fine)++;if(x!=y&&bad++<8)std::cout<<what<<"\n  old "<<x<<"\n  new "<<y<<"\n";}
static void done(const char* n){std::cout<<n<<": "<<fine<<" right, "<<wrong<<" refused, differ "<<bad<<std::endl;bad=0;fine=wrong=0;}
int main(){
    for(const char* id:{"animation_assets","animation_graph","animation_rig","animation_attachments","animation_authoring","studio_asset_audit","lens_cameras","studio_camera_bookmarks","tools","FpsWindow","ModelingWindow","AnimationWindow","spectrafx_gpu_assets","spectrafx_graph","spectrafx_vfx_graph","static-geometry","studio_extensions","studio_frame_capture","studio_snapshot_diff","scene","","a>b","tools>scene","x y"})if(was::currentPanelId(id)!=now::currentPanelId(id))std::cout<<"panel "<<id<<"\n";
    for(int i=0;i<30000;++i){
        std::string s=obj({"time","clouds","storm","off"},3);{const Json p=Json::parse(s);both(s,[&](auto& h){return h.view_lighting(p);});}
        s=obj({"loop","moving","speed","quality","stop"},3);if(r(9))s=std::string("{\"effect\":")+any({"\"boom\"","\"boom\"","\"boom\"","\"bad\"","\"broken\"","\"fx\"","3"})+(s.size()>2?",":"")+s.substr(1);if(!r(9)){s.pop_back();s+=std::string(s.size()>1?",":"")+"\""+any({"x","color","pitch","distance"})+"\":1}";}
        {const Json p=Json::parse(s);both(s,[&](auto& h){return h.fx_preview(p);});}
        s=obj({"material","shape","other"},2);{const Json p=Json::parse(s);both(s,[&](auto& h){return h.material_preview(p);});}
        s=obj({"graph","graph","name"},2);{const Json p=Json::parse(s);both(s,[&](auto& h){return h.shader_graph_preview(p);});}
        s=obj({"device","orientation","safeArea"},3);{const Json p=Json::parse(s);both(s,[&](auto& h){return h.device_set(p);});}
        s=obj({"maxSide","requireReplayReady"},2);{const Json p=Json::parse(s);both(s,[&](auto& h){return h.capture(p);});}
        auto f=[&](double m){char b[40];snprintf(b,40,"%.6f",(double(g())/4294967296.-.5)*2.1*m);return r(40)?std::string(b):val();};
        s="{\"target\":["+f(8192)+","+f(8192)+(r(20)?","+f(8192):"")+"],\"distance\":"+f(8192)+",\"yaw\":"+f(r(2)?4:1000)+",\"pitch\":"+f(1.5)+",\"ortho\":"+(r(20)?"true":"1")+"}";{const Json p=Json::parse(s);both(s,[&](auto& h){return h.orbit(p);});}}
    done("ports");
    for(int i=0;i<100000;++i){const bool showcase=r(2);
        std::string s=r(2)?obj({"enabled","playing","grass","flames","sound","reset","forest","hierarchical","horizon","nature","treeGeometry","lodScale","debug","grassQuality","grassMeadow"},3):obj({"speed","volume","windSpeed","windDirection","cellMeters","humidity","shoreSand","advanceTicks","enabled"},3);
        if(!r(5)){s.pop_back();s+=std::string(s.size()>1?",":"")+"\"ignite\":"+any({"{\"x\":1,\"z\":2}","{\"x\":1}","{\"x\":2000000000,\"z\":2}","1"})+"}";}
        const Json p=Json::parse(s);Target t;t.showNature=r(2);t.forestEnabled=r(2);Target* at=r(3)?&t:nullptr;Settings set;set.enabled=r(2);set.playing=r(2);std::optional<int> live;if(!r(4))live=1;
        both(s+(showcase?" showcase":""),[&](auto& h){return h.nature(p,showcase,at,live,set);});}
    done("nature");
    for(int i=0;i<100000;++i){Commit c;c.tool=Commit::TransformTool(r(3));auto n=[&](float m){return r(9)?(float(r(20001))-10000)*1e-4f*m:any({"a","b"})=="a"?0.f:float(r(9))*2e-5f;};
        c.move={n(30),n(3),n(30)};c.degrees=r(9)?n(700):float(r(5)-2)*180.f;c.factor=r(9)?std::abs(n(3)):1.f+n(1e-4f);c.axis=r(8)-1;c.id=r(2)?"entity:1":"light:2";const bool snap=r(2);
        if(!r(200))c.degrees=NAN;if(!r(200))c.factor=INFINITY;
        std::string o="{\"result\":{\"components\":[{\"id\":\""+any({"Transform","Transform","OrientedBoxCollider"})+"\",\"scope\":{},\"properties\":[";bool first=true;for(const char* k:{"x","y","height","z","rotationX","rotationY","rotationZ","scaleX","scaleY","scaleZ"})if(r(4)){char b[80];snprintf(b,80,"%s{\"key\":\"%s\",\"value\":%.4f%s}",first?"":",",k,k[0]=='r'?(r(3)?double(r(720)-360):double(r(5)-2)*90):double(r(200000))/1000.,r(12)?"":",\"editable\":false");first=false;o+=b;}
        o+="]}]}}";const Json object=Json::parse(o);char what[200];snprintf(what,200,"tool %d move %g %g %g deg %.9g factor %.9g axis %d snap %d ",int(c.tool),c.move.x,c.move.y,c.move.z,c.degrees,c.factor,c.axis,snap);
        both(what+o,[&](auto& h){h.object=object;h.surfaceSnap_=snap;return h.transform(&c);});}
    done("transform");
}
