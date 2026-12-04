#include "StudioPreviewRenderer.h"
#include "StudioScene.h"
#include "StudioDocumentIds.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <stdexcept>

namespace aiverse::studio {
struct StudioPreviewRenderer::Slot {
    std::unique_ptr<StudioScene> scene;
    std::optional<StudioSceneDocument> cachedDocument;
    Id cachedSession=0;
    Json cachedRules,cachedGamePost;
    bool cachedFps=false;
    float cachedLevelHeight=0;
    std::optional<StudioPreviewSessions::Frame> frame;
    Snapshot source;
    struct PickFrame {
        StudioPreviewSessions::Frame frame;
        std::shared_ptr<const editor::MapDoc> map;
        bool fpsProject=false,delivered=false;
    };
    // Only two resident contexts, no independent geometry/GPU copies.
    std::optional<PickFrame> pickFrame;
    std::shared_ptr<StudioPreviewReadback> readback;
    std::chrono::steady_clock::time_point deadline;
    std::string error;
    bool submitted=false,prepared=false;
};
StudioPreviewRenderer::StudioPreviewRenderer(DeviceFactory factory):factory_(std::move(factory)){
    if(!factory_)throw std::invalid_argument("Preview device factory required");
    for(auto& slot:slots_)slot=std::make_unique<Slot>();
}
StudioPreviewRenderer::~StudioPreviewRenderer(){
    // The host normally calls shutdown on the render owner. If a device
    // cannot prove retirement, quarantine its scene rather than destroy
    // resources still referenced by submitted GPU work.
    try{if(shutdown())return;}catch(...){}
    for(auto& slot:slots_)if(slot&&slot->scene)(void)slot.release();
}
StudioPreviewRenderer::Id StudioPreviewRenderer::open(Id owner,const StudioSceneDocument& document,const Camera& camera){
    if(stopping_)throw std::runtime_error("Preview renderer stopping");
    return sessions_.open(owner,document,camera);
}
void StudioPreviewRenderer::update(Id owner,Id session,const StudioSceneDocument& document,const Camera& camera){
    if(stopping_)throw std::runtime_error("Preview renderer stopping");
    sessions_.update(owner,session,document,camera);
    delivery_.prune(sessions_);
}
void StudioPreviewRenderer::invalidate(Id owner,Id session){
    if(stopping_)throw std::runtime_error("Preview renderer stopping");
    sessions_.invalidate(owner,session);
    delivery_.prune(sessions_);
}
std::optional<StudioPreviewRenderer::Id> StudioPreviewRenderer::submit(Id owner,Id session,int width,int height,Snapshot source){
    if(stopping_)throw std::runtime_error("Preview renderer stopping");
    if(width<2||height<2||!source.map||source.map->path!=source.document.path||
       source.map->revision!=source.document.revision||!std::isfinite(source.levelHeight)||source.levelHeight<=0)
        throw std::invalid_argument("Invalid native preview snapshot");
    if(!sessions_.owns(owner,session))throw std::invalid_argument("Unknown preview session");
    delivery_.prune(sessions_);
    if(delivery_.pending(session))return std::nullopt;
    retireInvalidated();
    auto slot=std::find_if(slots_.begin(),slots_.end(),[&](const auto& s){return !s->frame&&s->cachedSession==session;});
    if(slot==slots_.end())slot=std::find_if(slots_.begin(),slots_.end(),[](const auto& s){return !s->frame;});
    if(slot==slots_.end())return std::nullopt;
    auto readback=std::make_shared<StudioPreviewReadback>(width,height);
    auto frame=sessions_.begin(owner,session,width,height);
    if(!frame)return std::nullopt;
    if(frame->document!=source.document){
        sessions_.finish(frame->ticket);
        throw std::invalid_argument("Preview snapshot generation changed");
    }
    auto& job=**slot;
    job.frame=std::move(frame);
    job.source=std::move(source);
    job.error.clear();
    job.submitted=false;job.prepared=false;
    job.deadline=std::chrono::steady_clock::now()+std::chrono::seconds(30);
    job.readback=std::move(readback);
    return job.frame->ticket;
}
void StudioPreviewRenderer::service(){
    for(auto& output:collect())delivery_.publish(sessions_,std::move(output));
}
size_t StudioPreviewRenderer::submittedCount()const{
    size_t count=0;
    for(const auto& slot:slots_)if(slot->frame&&slot->submitted)++count;
    return count;
}
bool StudioPreviewRenderer::needsService()const{
    if(stopping_)return false;
    for(const auto& slot:slots_)
        if(slot->frame||(slot->cachedSession&&!sessions_.hasSession(slot->cachedSession)))return true;
    return false;
}
std::vector<StudioPreviewRenderer::Output> StudioPreviewRenderer::take(Id owner){return takeSession(owner,0);}
std::vector<StudioPreviewRenderer::Output> StudioPreviewRenderer::takeSession(Id owner,Id session){
    if(stopping_)return {};
    if(session&&!sessions_.owns(owner,session))throw std::invalid_argument("Unknown preview session");
    auto outputs=delivery_.take(sessions_,owner,session);
    for(auto& output:outputs){
        if(output.error.empty()&&!output.assets.current()){
            output.pixels={};
            output.error="Preview assets changed before delivery; request another frame";
        }
        for(auto& slot:slots_)if(slot->pickFrame&&slot->pickFrame->frame.ticket==output.frame.ticket){
            if(output.error.empty())slot->pickFrame->delivered=true;
            else slot->pickFrame.reset();
        }
    }
    return outputs;
}
StudioPreviewRenderer::FrameStatus StudioPreviewRenderer::frameStatus(Id owner,Id session,Id displayedTicket)const{
    if(stopping_||!sessions_.owns(owner,session))throw std::invalid_argument("Unknown preview session");
    FrameStatus status;
    status.pending=delivery_.pending(session);
    for(const auto& slot:slots_){
        if(slot->frame&&slot->frame->session==session)status.pending=true;
        if(!displayedTicket||!slot->scene||!slot->pickFrame)continue;
        const auto& p=*slot->pickFrame;
        if(p.delivered&&p.frame.session==session&&p.frame.ticket==displayedTicket&&
           sessions_.isCurrent(p.frame)&&slot->scene->previewAssetVersions().current())status.current=true;
    }
    return status;
}
Json StudioPreviewRenderer::pick(Id owner,Id session,Id ticket,Id generation,double u,double v)const{
    if(stopping_||!sessions_.owns(owner,session))throw std::invalid_argument("Unknown preview session");
    if(!std::isfinite(u)||!std::isfinite(v)||u<0||u>=1||v<0||v>=1)
        throw std::invalid_argument("Preview coordinates must be normalized in [0,1)");
    Json result=Json::object();result.set("available",Json::fromBool(false));
    result.set("hit",Json::fromBool(false));
    for(const auto& slot:slots_){
        if(!slot->scene||!slot->pickFrame)continue;
        const auto& p=*slot->pickFrame;const auto& f=p.frame;
        if(!p.delivered||f.session!=session||f.ticket!=ticket||f.generation!=generation||
           !sessions_.isCurrent(f)||!p.map||!slot->scene->previewAssetVersions().current())continue;
        const auto hit=slot->scene->pickPreviewCapture(float(u*f.width),float(v*f.height),
                          float(f.width),float(f.height),*p.map,p.fpsProject);
        if(!hit)return result;
        result=studioMapPickResult(*hit,*p.map);
        result.set("available",Json::fromBool(true));
        result.set("hit",Json::fromBool(!hit->empty()));
        result.set("ticket",Json::string(std::to_string(ticket)));
        result.set("generation",Json::string(std::to_string(generation)));
        result.set("map",Json::string(f.document.path));
        result.set("revision",Json::string(std::to_string(f.document.revision)));
        if(auto bounds=slot->scene->previewFocusBounds(*hit)){
            Json focus=Json::object();
            focus.set("x",Json::number(double((*bounds)[0]),6));
            focus.set("y",Json::number(double((*bounds)[1]),6));
            focus.set("z",Json::number(double((*bounds)[2]),6));
            focus.set("radius",Json::number(double((*bounds)[3]),6));
            result.set("focus",std::move(focus));
        }
        const int index=studioMapEntityIndex(*hit,*p.map);
        if(index>=0){
            const auto& entity=p.map->data.entities[size_t(index)];
            Json info=Json::object();
            info.set("type",Json::string(entity.type.substr(0,512)));
            info.set("asset",Json::string(editor::authoredModelAsset(entity).substr(0,512)));
            info.set("owner",Json::number(int64_t(entity.owner)));
            info.set("x",Json::number(double(entity.x),6));info.set("z",Json::number(double(entity.z),6));
            if(entity.at.isObject()){
                info.set("body",Json::string(entity.at.getStr("body").substr(0,512)));
                info.set("face",Json::number(entity.at.getInt("face",-1)));
            }
            Json components=Json::array();
            for(const auto& [name,value]:entity.extra["components"].members()){
                (void)value;
                if(components.size()>=64)break;
                components.push(Json::string(name.substr(0,128)));
            }
            info.set("components",std::move(components));
            result.set("inspector",std::move(info));
        }
        return result;
    }
    return result;
}
Json StudioPreviewRenderer::select(Id owner,Id session,Id ticket,Id generation,double u,double v){
    auto result=pick(owner,session,ticket,generation,u,v);
    if(!result.getBool("available"))return result;
    for(const auto& slot:slots_)if(slot->pickFrame&&slot->pickFrame->frame.ticket==ticket){
        if(!sessions_.select(owner,slot->pickFrame->frame,result.getStr("objectId"))){
            Json stale=Json::object();stale.set("available",Json::fromBool(false));
            stale.set("hit",Json::fromBool(false));return stale;
        }
        delivery_.prune(sessions_);
        break;
    }
    return result;
}
std::vector<StudioPreviewRenderer::Output> StudioPreviewRenderer::collect(){
    std::vector<Output> outputs;
    if(stopping_)return outputs;
    retireInvalidated();
    for(auto& slot:slots_){
        auto& job=*slot;
        if(!job.frame||!sessions_.isCurrent(job.frame->ticket))continue;
        auto& frame=*job.frame;
        if(!job.submitted&&job.error.empty()){
            try{
                // Any subsequent preload can mutate the resident geometry.
                // A previously delivered frame is no longer pickable.
                job.pickFrame.reset();
                const bool changed=job.scene&&!job.scene->previewAssetVersions().current();
                if(changed&&job.prepared)
                    throw std::runtime_error("Preview assets changed while loading; request another frame");
                if(job.scene&&(changed||job.cachedDocument!=frame.document||job.cachedSession!=frame.session||
                              job.cachedRules!=job.source.rules||job.cachedGamePost!=job.source.gamePost||
                              job.cachedFps!=job.source.fpsProject||job.cachedLevelHeight!=job.source.levelHeight)){
                    if(!job.scene->previewResourcesIdle()){
                        if(std::chrono::steady_clock::now()>=job.deadline)
                            job.error="Native preview context retirement timed out";
                        continue;
                    }
                    job.scene.reset();job.cachedDocument.reset();job.cachedSession=0;
                }
                if(!job.scene){
                    auto device=factory_();
                    if(!device||!device->supportsOffscreenFrames()||!device->gpuHealthy())
                        throw std::runtime_error("Native offscreen preview unavailable");
                    job.scene=std::make_unique<StudioScene>(std::move(device));
                    job.scene->requirePreviewAssets(true);
                    job.cachedDocument=frame.document;job.cachedSession=frame.session;
                    job.cachedRules=job.source.rules;job.cachedGamePost=job.source.gamePost;
                    job.cachedFps=job.source.fpsProject;job.cachedLevelHeight=job.source.levelHeight;
                }
                // The normal map model streamer is shared, not reimplemented.
                job.prepared=true;
                job.scene->preloadSceneModels(*job.source.map,job.source.fpsProject,job.source.levelHeight,
                                              frame.document.project,job.source.rules);
                if(!job.scene->previewAssetError().empty())
                    throw std::runtime_error(job.scene->previewAssetError());
                if(job.scene->previewAssetsPending()&&std::chrono::steady_clock::now()<job.deadline)continue;
                if(job.scene->previewAssetsPending())throw std::runtime_error("Preview assets did not finish loading");
                job.scene->setPostPreview(frame.document.project,job.source.gamePost,
                    job.source.map->data.extra["postfx"],render::PrismaQuality::High,true);
                editor::SceneScreenshotOptions options;
                options.clean=true;options.width=frame.width;options.height=frame.height;
                options.x=float(frame.camera.x);options.y=float(frame.camera.y);options.z=float(frame.camera.z);
                options.distance=float(frame.camera.distance);options.yaw=float(frame.camera.yaw);options.pitch=float(frame.camera.pitch);
                options.ortho=frame.camera.ortho;
                const auto result=job.readback;
                job.scene->setEditorState(frame.selection.empty()?std::set<std::string>{}:std::set<std::string>{frame.selection},{},{},"");
                job.scene->requestMapCapture(frame.document,options,[result](int w,int h,std::vector<uint8_t> rgba){
                    result->complete(w,h,std::move(rgba));
                });
                job.submitted=true;
                job.scene->renderMapOutput(frame.document,frame.width,frame.height,[&](int w,int h){
                    job.scene->frame(w,h,*job.source.map,job.source.fpsProject,"","",Json::object(),0,
                                     job.source.levelHeight,frame.document.project,job.source.rules);
                });
                if(!job.scene->previewAssetError().empty())
                    throw std::runtime_error(job.scene->previewAssetError());
                // Leave retirement to the next service call, including on an
                // RHI that delivers the readback synchronously. Both slots can
                // submit before either performs the resource-idle wait.
                continue;
            }catch(const std::exception& e){job.error=e.what();if(job.scene)job.scene->cancelMapCapture();}
        }
        if(job.submitted&&!job.readback->ready()&&job.error.empty()){
            try{
                if(std::chrono::steady_clock::now()>=job.deadline)job.error="Native preview readback timed out";
                else if(!job.scene->serviceMapCaptureReadback())job.error="Native preview readback unavailable";
            }catch(const std::exception& e){job.error=e.what();}
        }
        if(job.error.empty()&&!job.readback->ready())continue;
        // A failure callback may be synchronous, even after commands were
        // submitted. Never release the ticket until the queue is retired.
        if(job.scene&&!job.scene->previewResourcesIdle())continue;
        auto pixels=job.readback->take();
        if(job.error.empty()&&job.scene&&!job.scene->previewAssetVersions().current())
            job.error="Preview assets changed during rendering; request another frame";
        if(job.error.empty()&&(!pixels||pixels->rgba.empty()))job.error="Native preview returned no pixels";
        if(sessions_.finish(frame.ticket)){
            if(job.error.empty())job.pickFrame=Slot::PickFrame{frame,job.source.map,job.source.fpsProject,false};
            outputs.push_back({frame,job.error.empty()&&pixels?std::move(*pixels):StudioPreviewReadback::Result{},job.error,
                               job.error.empty()&&job.scene?job.scene->previewAssetVersions():StudioPreviewAssetVersions{}});
        }
        job.frame.reset();job.source={};job.readback.reset();
        if(!job.error.empty()){job.scene.reset();job.cachedDocument.reset();job.cachedSession=0;}
        job.error.clear();job.submitted=false;
    }
    return outputs;
}
void StudioPreviewRenderer::retireInvalidated(){
    for(auto& slot:slots_){
        auto& job=*slot;
        const bool stale=job.frame&&!sessions_.isCurrent(job.frame->ticket);
        const bool closed=job.cachedSession&&!sessions_.hasSession(job.cachedSession);
        if(!stale&&!closed)continue;
        // A slot can still contain the idle cache of a different session.
        // Do not discard its current, valid ticket on that account.
        if(job.frame&&!stale)continue;
        if(job.scene){
            job.scene->cancelMapCapture();
            if(!job.scene->previewResourcesIdle())continue;
        }
        if(job.frame)sessions_.finish(job.frame->ticket);
        // Keep a cache only for a still-open session with no cancelled work.
        job=Slot{};
    }
}
void StudioPreviewRenderer::close(Id owner,Id session){sessions_.close(owner,session);delivery_.prune(sessions_);retireInvalidated();}
void StudioPreviewRenderer::closeOwner(Id owner){sessions_.closeOwner(owner);delivery_.prune(sessions_);retireInvalidated();}
void StudioPreviewRenderer::closeProject(const std::string& project){sessions_.closeProject(project);delivery_.prune(sessions_);retireInvalidated();}
bool StudioPreviewRenderer::shutdown(){
    stopping_=true;
    delivery_.clear();
    // Do not schedule new draws on shutdown. Retire already recorded work;
    // no callback captures this or the owning renderer.
    bool safe=true;
    for(auto& slot:slots_){
        if(!slot)continue;
        if(slot->scene){
            slot->scene->cancelMapCapture();
            if(!slot->scene->previewResourcesIdle()){safe=false;continue;}
        }
        if(slot->frame){sessions_.finish(slot->frame->ticket);slot->frame.reset();}
        slot->readback.reset();slot->source={};slot->pickFrame.reset();slot->scene.reset();slot->cachedDocument.reset();slot->cachedSession=0;
    }
    return safe;
}
}
