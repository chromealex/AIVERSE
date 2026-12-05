#include "SoftBody.h"
#include "tools/modeling/Modeling.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#ifndef _WIN32
#include <arpa/inet.h>
#include <poll.h>
#ifdef AIVERSE_ROKOKO_LZ4
#include <lz4frame.h>
#endif
#include <unistd.h>
#endif

namespace aiverse::medical {
using modeling::require;
void Feedback::stop() noexcept{
    active_=false;last_=-1;sink_.disable();
}
bool Feedback::arm(Calibration c){
    stop();
    if(!(c.gain>=0&&c.gain<=5&&c.zeroN>=0&&c.zeroN<=10&&c.limitN>0&&c.limitN<=5&&c.finger<5))return false;
    calibration_=c;
    active_=sink_.armWatchdog(50);
    if(!active_)stop();
    return active_;
}
Cue Feedback::sample(int64_t us,float force,bool connected){
    if(!active_)return {};
    if(!connected||us<0||(last_>=0&&(us<=last_||us-last_>=50000))||!std::isfinite(force)||force<0){
        stop();return {};
    }
    last_=us;
    Cue out;
    out.forceN=std::clamp((force-calibration_.zeroN)*calibration_.gain,0.f,calibration_.limitN);
    out.vibration=out.forceN/calibration_.limitN;
    out.fingers[calibration_.finger]=out.vibration;
    if(!sink_.write(out)){stop();return {};}
    return out;
}

namespace {
std::string unpack(const char* data,size_t bytes){
#ifdef AIVERSE_ROKOKO_LZ4
    if(std::string_view(data,bytes).starts_with("\x04\x22\x4d\x18")){
        LZ4F_dctx* ctx=nullptr;
        if(LZ4F_isError(LZ4F_createDecompressionContext(&ctx,LZ4F_VERSION)))return {};
        std::string out(512*1024,'\0');
        size_t n=out.size(),used=bytes;
        auto result=LZ4F_decompress(ctx,out.data(),&n,data,&used,nullptr);
        LZ4F_freeDecompressionContext(ctx);
        if(result!=0||used!=bytes)return {};
        out.resize(n);return out;
    }
#endif
    return {data,bytes};
}
// Rokoko JSON v3 and v4 can report the same version. Match the scene layout.
Json finger(const Json& packet,bool left){
    const auto& scene=packet["scene"];
    const bool v4=scene["newtons"].size()>0;
    const auto& people=scene[v4?"newtons":"actors"];
    if(!people.isArray()||people.size()!=1)return {};
    const auto& actor=people[0];
    const auto& meta=actor["meta"];
    if(!meta.getBool(v4?(left?"hasLeftHand":"hasRightHand"):(left?"hasLeftGlove":"hasRightGlove")))return {};
    const std::string base=v4?(left?"LeftFinger2":"RightFinger2"):(left?"leftIndex":"rightIndex");
    cloth::Vec points[3];
    for(int i=0;i<3;++i){
        const auto name=base+(i==0?"Proximal":i==1?"Medial":"Distal");
        const Json* j=&actor["body"][name];
        if(v4)for(auto& joint:actor["joints"].items())if(joint.getStr("name")==name){j=&joint;break;}
        if(!v4&&i==1&&!j->has("position"))j=&actor["body"][base+"Intermediate"];
        const auto& p=(*j)["position"];
        if(!p["x"].isNumber()||!p["y"].isNumber()||!p["z"].isNumber())return {};
        points[i]={float(p["x"].toDouble()),float(p["y"].toDouble()),float(p["z"].toDouble())};
    }
    const auto a=points[1]-points[0],b=points[2]-points[1];
    if(!(length(a)>1e-6f&&length(b)>1e-6f&&length(a)<100&&length(b)<100))return {};
    return Json::number(std::acos(std::clamp(dot(normalize(a),normalize(b)),-1.f,1.f))*57.295779513,5);
}
void append(Json& out,int64_t time,Json value){
    auto row=Json::array();row.push(Json::number(time));row.push(std::move(value));out.push(std::move(row));
}
}
Json fingerRecording(const Json& packets,bool left){
    require(packets.isArray()&&packets.size()>=2&&packets.size()<=480,"Supply 2–480 plain Rokoko JSON frames");
    Json result=Json::array();bool valid=false;
    double origin=packets[0]["scene"]["timestamp"].toDouble();
    int64_t last=-1;
    for(auto& packet:packets.items()){
        const auto& ts=packet["scene"]["timestamp"];
        double elapsed=ts.toDouble()-origin;
        require(ts.isNumber()&&elapsed>=0&&elapsed<=10,"Invalid capture timestamp (seconds)");
        auto us=int64_t(std::llround(elapsed*1e6));
        require(us>last,"Rokoko timestamps must increase");last=us;
        auto value=finger(packet,left);valid|=value.isNumber();
        append(result,us,std::move(value));
    }
    require(valid,"No tracked index finger for the selected hand");
    return result;
}
Json captureFinger(bool left){
#ifdef _WIN32
    (void)left;throw std::runtime_error("Import plain Rokoko frames on this platform");
#else
    using namespace std::chrono;
    struct Socket {int fd;~Socket(){if(fd>=0)::close(fd);}} sock{::socket(AF_INET,SOCK_DGRAM,0)};
    sockaddr_in addr{};addr.sin_family=AF_INET;addr.sin_port=htons(14053);addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    require(sock.fd>=0&&::bind(sock.fd,reinterpret_cast<sockaddr*>(&addr),sizeof(addr))==0,"Cannot bind loopback UDP 14053");
    Json result=Json::array();std::array<char,65536> bytes;
    const auto start=steady_clock::now();auto first=start;
    bool valid=false;
    while(steady_clock::now()-start<seconds(2)&&result.size()<480){
        pollfd p{sock.fd,POLLIN,0};
        if(::poll(&p,1,10)<=0)continue;
        auto len=::recv(sock.fd,bytes.data(),bytes.size(),MSG_DONTWAIT);
        if(len<=0)continue;
        auto now=steady_clock::now();if(!result.size())first=now;
        Json value;
        try{value=finger(Json::parse(unpack(bytes.data(),size_t(len))),left);}
        catch(const std::exception&){value=Json{};}
        valid|=value.isNumber();
        append(result,duration_cast<microseconds>(now-first).count(),std::move(value));
    }
    require(result.size()>=2,"No UDP stream on 127.0.0.1:14053");
    require(valid,"No tracked finger. Check hand and Rokoko Studio UDP 127.0.0.1:14053, JSON and glove assignment");
    return result;
#endif
}
} // namespace aiverse::medical
