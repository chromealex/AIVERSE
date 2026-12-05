// Primary native GameClient acceptance (also used by Studio hosted Play).
// No renderer substitute, force-enable API or fake consumption result.
#include "apps/client/GameClient.h"
#include "engine/render/GeometryScene.h"
#include "engine/render/RenderTargetPool.h"
#include "engine/render/CameraPng.h"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

using namespace aiverse;
namespace {
void require(bool ok,const std::string& reason){if(!ok)throw std::runtime_error(reason);}
struct Phase {
    const char* name;
    bool requested,invalid,consume;
    const char* status;
};
constexpr Phase phases[]={
    {"inherited",true,false,true,"software compute / Metal"},
    {"uncertified",true,false,false,"coverage not certified"},
    {"reset",false,false,false,"off"},
    {"invalid",false,true,false,"off"},
    {"explicit",true,false,true,"software compute / Metal"}
};
struct Capture {bool ready{};int w{},h{};std::vector<uint8_t> pixels;};
}
int aiverseMain(int argc,char** argv){
    require(argc==4,"usage: client_hybrid_ao_frame PROJECT ENGINE_ASSETS CAPTURES");
    constexpr int W=320,H=240;
    client::GameClient client;
    render::CameraRenderTargetPool targets;
    platform::HostedView hosted;
    hosted.width=hosted.fbWidth=W;hosted.height=hosted.fbHeight=H;
    hosted.contentRoot=argv[1];hosted.engineAssets=argv[2];
    const std::filesystem::path output=argv[3];
    gfx::Device* device=nullptr;
    unsigned phase=0,frames=0,accepted=0;
    uint64_t lastSerial=0,captureFence=0;
    bool failed=false,done=false,nextMap=false,paused=false;
    std::shared_ptr<Capture> capture;
    platform::AppConfig app;app.title="GameClient Hybrid AO acceptance";app.width=W;app.height=H;app.highDpi=false;
    auto open=[&]{
        client.setStartCamera(12,8,17,58,25);
        client.autostart(phase,uint8_t(1));
        require(client.errorText().empty(),client.errorText());
        require(client.hostMapIndex()==phase,"wrong map");
        require(!client.hybridAoDiagnostics().serial,"stale primary diagnostic after map load");
        frames=accepted=0;paused=false;capture.reset();captureFence=0;
    };
    platform::AppCallbacks cb;
    cb.init=[&](gfx::Device& d){
        device=&d;platform::setHostedView(&hosted);
        try{
            require(d.info().backend==gfx::Backend::Metal&&d.supportsCompute(),"physical Metal compute required");
            require(targets.init(d),"target pool init");
            std::filesystem::create_directories(output);
            client.forceLanguage("en");
            client.setHostPostQuality(render::PrismaQuality::High);
            client.init(d);
            require(client.errorText().empty(),client.errorText());
            require(client.staticGeometry().instanceCount()==3,"fixture requires all three authored models");
            open();
        }catch(const std::exception& e){std::cerr<<"[hybrid-ao-client] init FAIL: "<<e.what()<<'\n';failed=true;}
        platform::setHostedView(nullptr);
    };
    cb.frame=[&](gfx::Device& d,double){
        if(failed||done){platform::requestQuit();return;}
        platform::setHostedView(&hosted);
        try{
            require(d.gpuHealthy(),"GPU health failure");
            if(nextMap){
                // Previous capture and GPU fence have completed before map
                // replacement. Do not mutate state inside a readback callback.
                nextMap=false;open();
            }
            require(++frames<=480,std::string("phase timeout: ")+phases[phase].name+" "+client.hybridAoDiagnostics().status+" "+d.lastError());
            const auto* target=targets.acquire(1,W,H);require(target,"target allocation");
            client.setHostTarget(target->color,target->depth,W,H);
            if(client.inMatch()&&!paused){
                require(client.setHostPaused(true),"fixture must be a pausable local match");
                paused=true;
            }
            client.frame(d,1.0/60);
            require(client.errorText().empty(),client.errorText());
            require(d.gpuHealthy(),"GPU lost during client frame");
            if(client.inMatch()&&paused){
                const auto report=client.hybridAoDiagnostics();
                const auto& expected=phases[phase];
                if(report.serial&&report.serial!=lastSerial){
                    require(report.serial>lastSerial&&report.mapIndex==phase,"stale/cross-map primary report");
                    lastSerial=report.serial;
                    require(report.requested==expected.requested&&report.invalidPolicy==expected.invalid,"map/project policy precedence");
                    require(report.legacyDirect,"AO-only path stole direct lighting");
                    if(expected.consume){
                        // Structural refusal is not an ordinary fence/budget
                        // deferral. Surface the first actual rejection rather
                        // than rendering hundreds of identical bad frames.
                        require(!report.rejected,"certified fixture capture rejected: "+report.status);
                        if(report.consumed){
                            require(report.admitted&&report.published&&!report.rejected&&report.encoded&&report.fenced&&report.software,"incomplete AO consumption");
                            require(report.primitives>=3&&report.uniqueGeometry>=2,"missing fixture source geometry");
                            require(report.width&&report.height&&report.divisor>=4&&report.divisor<=32,"invalid receiver plan");
                            require(report.status.find(expected.status)!=std::string::npos,"unexpected tracing backend");
                            ++accepted;
                        }
                    }else{
                        require(!report.admitted&&!report.published&&!report.encoded&&!report.consumed&&!report.software,"refused/off map consumed AO");
                        require(report.status==expected.status,"unexpected refusal status: "+report.status);
                        ++accepted;
                    }
                    // Capture a genuine accepted view after multiple frames.
                    if(!capture&&accepted>=3&&(!expected.consume||report.consumed)){
                        require(report.submissionFence>0,"missing submission fence");
                        captureFence=report.submissionFence;
                        capture=std::make_shared<Capture>();auto result=capture;
                        require(d.captureTexture(target->color,[result](int w,int h,std::vector<uint8_t> pixels){
                            result->w=w;result->h=h;result->pixels=std::move(pixels);result->ready=true;
                        }),"capture submission");
                        std::cout<<"[hybrid-ao-client] "<<expected.name<<" "<<report.status
                                 <<" sources="<<report.primitives<<" unique="<<report.uniqueGeometry
                                 <<" fence="<<captureFence<<'\n';
                    }
                }
                if(capture&&capture->ready&&d.gpuCompletedFence()>=captureFence){
                    require(capture->w==W&&capture->h==H&&capture->pixels.size()==size_t(W)*H*4,"framebuffer size");
                    // Reject blank/fake frames, retain evidence for manual
                    // inspection. Not an image-delta or reference AO proof.
                    uint64_t energy=0;unsigned low=255,high=0;
                    for(size_t i=0;i<capture->pixels.size();i+=4)
                        for(unsigned c=0;c<3;++c){
                            unsigned value=capture->pixels[i+c];energy+=value;
                            low=std::min(low,value);high=std::max(high,value);
                        }
                    require(energy>uint64_t(W)*H*10&&high>low+12,"blank framebuffer");
                    require(render::cameraWritePngRgba8((output/(std::string(expected.name)+".png")).string(),
                                                       W,H,capture->pixels),"write capture");
                    capture.reset();
                    if(++phase==sizeof(phases)/sizeof(phases[0])){
                        done=true;
                        std::cout<<"[hybrid-ao-client] map override, refusal, reset, invalid policy and re-enable PASS\n";
                    }else nextMap=true;
                }
            }
        }catch(const std::exception& e){std::cerr<<"[hybrid-ao-client] FAIL phase="<<phase<<": "<<e.what()<<'\n';failed=true;}
        platform::setHostedView(nullptr);
    };
    cb.shutdown=[&]{
        platform::setHostedView(&hosted);
        if(device&&device->waitForResourceIdle()){
            client.shutdown();targets.shutdownAfterGpuIdle();
        }else failed=true;
        platform::setHostedView(nullptr);
        if(failed||!done){std::fflush(nullptr);std::exit(1);}
    };
    platform::run(app,cb);
    return failed||!done?1:0;
}
