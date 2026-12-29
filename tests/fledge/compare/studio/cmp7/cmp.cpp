#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/StudioPanels.h"
#include "apps/studio-native/StudioPreviewInput.h"
#include <iostream>
#include <random>
#include <cmath>
using namespace nemi; using namespace nemi::studio;
struct StudioHost{using PreviewId=uint64_t;using PreviewCamera=StudioPreviewInput::Camera;};
namespace was{
StudioHost::PreviewId readPreviewId(const Json& p,const char* key){
            const auto v=p.getStr(key);
            if(!p[key].isString()||v.empty()||v.size()>16||v.find_first_not_of("0123456789")!=std::string::npos)
                throw std::invalid_argument("Invalid preview session id");
            const auto id=std::stoull(v);
            if(!id||id>9007199254740991ULL)throw std::invalid_argument("Invalid preview session id");
            return id;
}
StudioHost::PreviewCamera readPreviewCamera(const Json& p){
            const auto& c=p["camera"];
            if(!c.isObject())throw std::invalid_argument("Preview camera required");
            StudioHost::PreviewCamera out;
            auto number=[&](const char* key){
                if(!c[key].isNumber())throw std::invalid_argument("Invalid preview camera field");
                const auto n=c[key].toDouble();
                if(!std::isfinite(n)||std::abs(n)>1000000)throw std::invalid_argument("Invalid preview camera extent");
                return n;
            };
            out.x=number("x");out.y=number("y");out.z=number("z");out.distance=number("distance");
            out.yaw=number("yaw");out.pitch=number("pitch");
            if(c["ortho"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid preview projection");
            out.ortho=c.getBool("ortho");
            return out;
}

platform::Key previewDomKey(const std::string& code){
    using K=platform::Key;
    if(code.size()==4&&code.rfind("Key",0)==0&&code[3]>='A'&&code[3]<='Z')return K(int(K::A)+code[3]-'A');
    if(code=="ShiftLeft")return K::LeftShift;
    if(code=="ShiftRight")return K::RightShift;
    return K::Unknown;
}
std::vector<StudioPreviewInput::Sample> readPreviewInput(const Json& p){
    const auto& samples=p["samples"];
    if(samples.type()!=Json::Type::Array||samples.size()>64)throw std::invalid_argument("Invalid preview input batch");
    std::vector<StudioPreviewInput::Sample> out;
    for(const auto& item:samples.items()){
        if(!item.isObject()||item["cancel"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid preview input sample");
        StudioPreviewInput::Sample s;s.cancel=item.getBool("cancel");
        if(s.cancel){out.push_back(s);continue;}
        auto number=[&](const char* k){if(!item[k].isNumber())throw std::invalid_argument("Invalid preview input field");return item[k].toDouble();};
        const double buttons=number("buttons");
        if(!std::isfinite(buttons)||buttons<0||buttons>7||std::floor(buttons)!=buttons)throw std::invalid_argument("Invalid preview buttons");
        s.buttons=unsigned(buttons);s.dx=number("dx");s.dy=number("dy");s.wheel=number("wheel");s.height=number("height");s.seconds=number("seconds");
        const auto& keys=item["keys"];
        if(keys.type()!=Json::Type::Array||keys.size()>32)throw std::invalid_argument("Invalid preview input keys");
        for(const auto& key:keys.items()){
            if(!key.isString())throw std::invalid_argument("Invalid preview key");
            const auto code=previewDomKey(key.str());
            if(code==platform::Key::Unknown)throw std::invalid_argument("Unsupported preview key");
            s.keys[size_t(code)]=true;
        }
        if(item.has("touch")){
            const auto& t=item["touch"];
            if(!t.isObject()||!t["id"].isNumber()||!t["x"].isNumber()||!t["y"].isNumber())
                throw std::invalid_argument("Invalid preview touch");
            StudioPreviewInput::Touch touch;
            const auto phase=t.getStr("phase");
            using P=StudioPreviewInput::Touch::Phase;
            if(phase=="begin")touch.phase=P::Begin;
            else if(phase=="move")touch.phase=P::Move;
            else if(phase=="end")touch.phase=P::End;
            else if(phase=="cancel")touch.phase=P::Cancel;
            else throw std::invalid_argument("Unknown preview touch phase");
            const double id=t["id"].toDouble();
            if(!std::isfinite(id)||id<0||id>2147483647||std::floor(id)!=id)
                throw std::invalid_argument("Invalid preview touch ID");
            touch.id=int64_t(id);touch.x=t["x"].toDouble();touch.y=t["y"].toDouble();s.touch=touch;
        }
        if(item.has("nativePad")){
            if(item["nativePad"].type()!=Json::Type::Bool||item.has("pad"))throw std::invalid_argument("Invalid native pad request");
            s.nativePad=item.getBool("nativePad");
        }
        if(item.has("pad")){
            const auto& p=item["pad"];
            if(!p.isObject()||p["connected"].type()!=Json::Type::Bool)throw std::invalid_argument("Invalid preview pad");
            StudioPreviewInput::Pad pad;pad.connected=p.getBool("connected");
            if(pad.connected){
                const auto& axes=p["axes"];const auto& buttons=p["buttons"];
                if(!axes.isArray()||axes.size()!=pad.axes.size()||!buttons.isArray()||buttons.size()!=pad.buttons.size())
                    throw std::invalid_argument("Invalid preview pad layout");
                for(size_t i=0;i<pad.axes.size();++i){
                    if(!axes[i].isNumber())throw std::invalid_argument("Invalid preview pad axis");
                    pad.axes[i]=axes[i].toDouble();
                }
                for(size_t i=0;i<pad.buttons.size();++i){
                    if(!buttons[i].isNumber())throw std::invalid_argument("Invalid preview pad button");
                    pad.buttons[i]=buttons[i].toDouble();
                }
            }
            s.pad=pad;
        }
        out.push_back(s);
    }
    return out;
}

std::string size(const Json& p){
                const auto dimension=[&](const char* key){
                    const auto n=p[key].toDouble();
                    if(!p[key].isNumber()||!std::isfinite(n)||n<2||n>512||std::floor(n)!=n)
                        throw std::invalid_argument("Preview bridge dimensions must be integer 2..512");
                    return int(n);
                };
                const int w=dimension("width"),h=dimension("height");
                // Limit the encoded reply to one bounded image per request.
                if(w*h>384*384)throw std::invalid_argument("Preview bridge pixel budget exceeded");
 return std::to_string(w)+"x"+std::to_string(h);}
}
namespace now{
Json previewStep(const char* name,const Json& asked){
    try{return fledge::editorStep("studio_preview",name,asked)["result"];}
    catch(const std::runtime_error& e){throw std::invalid_argument(e.what());}
}
StudioHost::PreviewId readPreviewId(const Json& p,const char* key){
    Json asked=Json::object();asked.set("id",p[key]);
    return StudioHost::PreviewId(previewStep("id",asked).toDouble());
}
StudioHost::PreviewCamera readPreviewCamera(const Json& p){
    Json asked=Json::object();asked.set("camera",p["camera"]);
    const auto c=previewStep("camera",asked);
    StudioHost::PreviewCamera out;
    out.x=c["x"].toDouble();out.y=c["y"].toDouble();out.z=c["z"].toDouble();out.distance=c["distance"].toDouble();
    out.yaw=c["yaw"].toDouble();out.pitch=c["pitch"].toDouble();out.ortho=c.getBool("ortho");
    return out;
}
platform::Key previewKey(int place){
    using K=platform::Key;
    return place<0?K::Unknown:place<26?K(int(K::A)+place):place==26?K::LeftShift:K::RightShift;
}
platform::Key previewDomKey(const std::string& code){return previewKey(fledge::studioPreviewKey(code));}
std::vector<StudioPreviewInput::Sample> readPreviewInput(const Json& p){
    StudioPreviewInput::Pad shape;
    Json asked=Json::object(),layout=Json::array();
    layout.push(Json::number(int64_t(shape.axes.size())));layout.push(Json::number(int64_t(shape.buttons.size())));
    asked.set("samples",p["samples"]);asked.set("layout",std::move(layout));
    const auto samples=previewStep("samples",asked);
    std::vector<StudioPreviewInput::Sample> out;
    for(const auto& item:samples.items()){
        auto& s=out.emplace_back();
        s.cancel=item.getBool("cancel");
        if(s.cancel)continue;
        s.buttons=unsigned(item.getInt("buttons"));
        s.dx=item["dx"].toDouble();s.dy=item["dy"].toDouble();s.wheel=item["wheel"].toDouble();
        s.height=item["height"].toDouble();s.seconds=item["seconds"].toDouble();
        for(const auto& key:item["keys"].items())s.keys[size_t(previewKey(int(key.toDouble())))]=true;
        if(item.has("touch")){
            const auto& t=item["touch"];
            auto& touch=s.touch.emplace();
            touch.phase=StudioPreviewInput::Touch::Phase(t.getInt("phase"));
            touch.id=int64_t(t["id"].toDouble());touch.x=t["x"].toDouble();touch.y=t["y"].toDouble();
        }
        s.nativePad=item.getBool("nativePad");
        if(item.has("pad")){
            auto& pad=s.pad.emplace();
            pad.connected=item["pad"].getBool("connected");
            const auto& axes=item["pad"]["axes"];const auto& buttons=item["pad"]["buttons"];
            for(size_t i=0;pad.connected&&i<pad.axes.size();++i)pad.axes[i]=axes[i].toDouble();
            for(size_t i=0;pad.connected&&i<pad.buttons.size();++i)pad.buttons[i]=buttons[i].toDouble();
        }
    }
    return out;
}

std::string size(const Json& p){
                Json asked=Json::object();asked.set("width",p["width"]);asked.set("height",p["height"]);
                const auto size=previewStep("size",asked);
                const int w=int(size[0].toDouble()),h=int(size[1].toDouble());
 return std::to_string(w)+"x"+std::to_string(h);}
}

static size_t n=0,bad=0,fine=0;
template<class F> std::string said(F f){try{auto s=f();++fine;return s;}catch(const std::invalid_argument& e){return std::string("!")+e.what();}catch(const std::exception& e){return std::string("!!")+e.what();}}
static void same(const std::string& a,const std::string& b,const std::string& what){++n;if(a!=b&&++bad<15)std::cout<<what.substr(0,600)<<"\n old "<<a<<"\n new "<<b<<"\n";}
static std::string h(double x){char b[64];snprintf(b,64,"%a ",x);return b;}
static std::string show(const std::vector<StudioPreviewInput::Sample>& v){std::string o;for(auto& s:v){o+="["+std::to_string(s.buttons)+(s.cancel?"c":"")+(s.nativePad?"n":"")+(s.resetPad?"r":"")+h(s.dx)+h(s.dy)+h(s.wheel)+h(s.height)+h(s.seconds);for(size_t i=0;i<s.keys.size();++i)if(s.keys[i])o+="k"+std::to_string(i);
 if(s.touch)o+=" t"+std::to_string(int(s.touch->phase))+" "+std::to_string(s.touch->id)+h(s.touch->x)+h(s.touch->y);if(s.pad){o+=s.pad->connected?" P":" p";for(auto x:s.pad->axes)o+=h(x);for(auto x:s.pad->buttons)o+=h(x);}o+="]";}return o;}
int main(){std::mt19937 r(11);auto below=[&](int k){return int(r()%uint32_t(k));};
 auto odd=[&]{const char* o[]={"null","\"1\"","true","{}","[]","1e999","-1","0.5","1e300"};return std::string(o[below(9)]);};
 int rare=60;
 auto num=[&]{if(!below(rare))return odd();char b[40];switch(below(4)){case 0:return std::to_string(below(9));case 1:snprintf(b,40,"%.17g",(below(2000001)-1000000)/977.);return std::string(b);case 2:snprintf(b,40,"%g",below(1000)/1000.);return std::string(b);default:return std::to_string(below(5000)-2500);}};
 auto flag=[&]{return !below(rare)?odd():std::string(below(2)?"true":"false");};
 auto field=[&](std::string& s,const char* k,const std::string& v){if(!below(rare*4))return;if(s.size()>1)s+=",";s+=std::string("\"")+k+"\":"+v;};
 for(int i=0;i<200000;++i){rare=below(3)?400:20;
  {std::string id;switch(below(6)){case 0:id=odd();break;case 1:id="\"9007199254740"+std::to_string(985+below(12))+"\"";break;case 2:id="\""+std::to_string(below(3))+std::string(size_t(below(17)),'0')+"\"";break;case 3:id="\"1"+std::string(1,char('*'+below(30)))+"\"";break;default:id="\""+std::to_string(r())+"\"";}
   auto p=Json::parse("{\"session\":"+id+"}");for(auto k:{"session","none"})same(said([&]{return std::to_string(was::readPreviewId(p,k));}),said([&]{return std::to_string(now::readPreviewId(p,k));}),id);}
  {std::string c="{";for(auto k:{"x","y","z","distance","yaw","pitch"})field(c,k,!below(200)?"1000000":!below(200)?"-1000000.1":num());field(c,"ortho",flag());c+="}";if(!below(200))c=odd();c="{\"camera\":"+c+"}";auto p=Json::parse(c);
   auto s=[](const auto& c){return h(c.x)+h(c.y)+h(c.z)+h(c.distance)+h(c.yaw)+h(c.pitch)+(c.ortho?"o":"");};same(said([&]{return s(was::readPreviewCamera(p));}),said([&]{return s(now::readPreviewCamera(p));}),c);}
  {std::string c="{";auto d=[&]{return below(8)?std::to_string(below(520)):num();};field(c,"width",d());field(c,"height",d());c+="}";auto p=Json::parse(c);same(said([&]{return was::size(p);}),said([&]{return now::size(p);}),c);}
  if(i%4==0){std::string b="[";for(int k=below(100)?below(5):62+below(5);k;--k){std::string s="{";const bool many=k>5;field(s,"cancel",below(6)?"false":flag());field(s,"buttons",below(30)?std::to_string(below(8)):num());for(auto f:{"dx","dy","wheel","height","seconds"})field(s,f,num());
    std::string keys="[";for(int q=below(200)?below(4):30+below(5);q;--q){const char* w[]={"ShiftLeft","ShiftRight","Shift","Key","Keya","KeyAB","Digit1","KeyA\u0000"};keys+=(keys.size()>1?",":"")+(below(rare)?"\"Key"+std::string(1,char('A'+below(26)))+"\"":below(4)?"\""+std::string(w[below(8)])+"\"":odd());}keys+="]";field(s,"keys",below(rare)?keys:odd());
    if(!many&&!below(3)){std::string t="{";const char* ph[]={"begin","move","end","cancel","x"};field(t,"phase",below(rare)?"\""+std::string(ph[below(rare)?below(4):4])+"\"":odd());field(t,"id",below(4)?std::to_string(below(100)):below(2)?"2147483647":num());field(t,"x",num());field(t,"y",num());t+="}";field(s,"touch",below(rare)?t:odd());}
    if(!below(4))field(s,"nativePad",flag());
    if(!below(3)&&(s.find("nativePad")==std::string::npos||!below(20))){std::string t="{";field(t,"connected",flag());for(auto [k,c]:{std::pair{"axes",4},{"buttons",17}}){std::string l="[";for(int q=below(rare)?c:below(20);q;--q)l+=(l.size()>1?",":"")+num();field(t,k,below(rare)?l+"]":odd());}t+="}";field(s,"pad",below(rare)?t:odd());}
    s+="}";b+=(b.size()>1?",":"")+(below(rare)?s:odd());}
   b="{\"samples\":"+(below(400)?b+"]":odd())+"}";auto p=Json::parse(b);same(said([&]{return show(was::readPreviewInput(p));}),said([&]{return show(now::readPreviewInput(p));}),b);}
 }
 for(int i=0;i<200000;++i){std::string c=below(2)?"Key":below(2)?"Shift":"";c+=below(3)?std::string(1,char(below(256))):below(2)?"Left":"Right";same(std::to_string(int(was::previewDomKey(c))),std::to_string(int(now::previewDomKey(c))),c);}
 std::cout<<n<<" compared, "<<fine<<" accepted, "<<bad<<" differ\n";return bad!=0;}
