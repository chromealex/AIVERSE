#include <vector>
#include <string>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include "engine/splash/SplashData.h"
#include "iface.h"
namespace S=nemi::splash;using nemi::Json;
static void bits(std::string&o,float v){char b[30];if(std::fabs(v)<1e-4f)v=0;snprintf(b,30,"%.5g ",v);o+=b;}
static void col(std::string&o,const S::Color&c){for(float x:{c.r,c.g,c.b,c.a})bits(o,x);}
static std::string show(const S::Spec&s,std::vector<std::string>&w){std::string o;for(auto&x:w)o+=x+"|";o+=s.enabled?"on ":"off ";col(o,s.background);col(o,s.progress.color);col(o,s.progress.track);for(float x:{s.minSeconds,s.maxSeconds,s.fadeOut,s.progress.width,s.progress.height,s.progress.offset,s.sequenceLength(),s.minimumTime()})bits(o,x);o+=s.progress.position;for(bool b:{s.loop,s.skippable,s.waitForContent,s.progress.show})o+=b?"1":"0";for(auto&i:s.images())o+=i+",";
 for(auto&l:s.layers){o+="\nL ";for(auto&i:l.images)o+=i+",";o+=l.sheet;for(int x:{l.frameW,l.frameH,l.frameCount,int(l.fit),int(l.loopFrames),l.frames()})o+=" "+std::to_string(x);for(float x:{l.fps,l.scale,l.anchorX,l.anchorY,l.start,l.duration,l.fx.fadeIn,l.fx.fadeOut,l.fx.pulseAmount,l.fx.pulsePeriod,l.fx.rotateSpeed,l.fx.slideFromX,l.fx.slideFromY,l.fx.slideTime,l.fx.zoomFrom,l.fx.zoomTime})bits(o,x);for(auto&k:l.keys){o+="K";bits(o,k.t);for(int p=0;p<5;++p){bits(o,k.value[p]);o+=k.has[p]?"y":"n";}o+=std::to_string(int(k.ease));}}return o;}
static std::string spec(const std::string&t,float at,int z){std::string o;try{Json j=Json::parse(t);std::vector<std::string>w;auto s=S::parseSpec(j,&w);o=show(s,w);std::vector<S::ImageSize>q;for(size_t i=0;i<s.layers.size();++i)q.push_back({z%7?100+int(i)*77:0,z%11?300-int(i)*13:0});if(z%13==0&&q.size())q.pop_back();float W=float(300+z%1700),H=float(200+z%1300);for(int k=0;k<6;++k){float x=at*k;for(auto&d:S::evaluate(s,q,x,W,H,1.5f)){o+="\nD"+std::to_string(d.layer)+" "+std::to_string(d.frame)+" ";for(float v:{d.cx,d.cy,d.w,d.h,d.rotation,d.opacity,d.uv[0],d.uv[1],d.uv[2],d.uv[3]})bits(o,v);}for(auto&l:s.layers){float st[5];S::layerState(l,x,st);for(float v:st)bits(o,v);}bits(o,S::advanceTimeline(s,x,at,z&1));o+=S::readyToLeave(s,x,z&2,z&4)?"go":"stay";}float a=0,b=0,c=0,d=0;if(S::progressRect(s,W,H,1.5f,a,b,c,d))for(float v:{a,b,c,d})bits(o,v);}catch(const std::exception&e){o=std::string("!")+e.what();}return o;}
static std::string choice(const std::string&t){std::string o;for(int k=0;k<3;++k)try{Json j=Json::parse(t);if(k<2){auto c=k?S::resolveMapBlock(j):S::resolveBlock(j);o+=c.off?"off;":c.block.dump(-1)+";";}else{std::vector<std::string>w;auto s=S::projectSpec(j,&w);o+=show(s,w);}}catch(const std::exception&e){o+=std::string("!")+e.what();}return o;}
static std::string colour(const std::string&t,const float*f){S::Color c{f[0],f[1],f[2],f[3]};std::string o=S::colorHex(c)+S::colorHex(c,true)+std::to_string(c.rgba8());o+=S::parseColor(t,c)?"y":"n";col(o,c);try{o+=S::parseColor(Json::parse(t),c)?"y":"n";}catch(...){o+="x";}col(o,c);return o;}
static double sink;
static void timed(int w,int n,const std::string&t){static Json j=Json::parse(t);static S::Spec s=S::parseSpec(j);static S::Spec e=S::projectSpec(Json());static std::vector<S::ImageSize>q(s.layers.size(),S::ImageSize{256,128});static S::Color c{.3f,.2f,.7f,1};
 for(int k=0;k<n;++k)switch(w){case 0:sink+=S::evaluate(s,q,1+(k&7)*.1f,1920,1080).size();break;case 1:sink+=S::evaluate(e,q,1+(k&7)*.2f,1920,1080).size();break;case 2:sink+=S::parseSpec(j).layers.size();break;case 3:sink+=S::resolveBlock(j).off;break;case 4:sink+=c.rgba8();break;case 5:sink+=s.minimumTime();break;}}
