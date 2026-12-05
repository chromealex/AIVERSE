#pragma once
#include "StudioSceneDocument.h"
#include <atomic>
#include <cmath>
#include <map>
#include <optional>
#include <stdexcept>

namespace aiverse::studio {
// UI/render-owner coordinator only. The host supplies owner identities; never
// trust a caller-provided owner. GPU completion must be marshalled to this thread.
class StudioPreviewSessions {
public:
    using Id = uint64_t;
    struct Camera {
        double x=0,y=0,z=0,distance=10,yaw=0,pitch=35;
        bool ortho=false;
        bool operator==(const Camera&) const = default;
    };
    struct Frame {
        Id ticket=0,session=0,generation=0;
        StudioSceneDocument document;
        Camera camera;
        int width=0,height=0;
        std::string selection;
    };
    static constexpr size_t maxSessions=8,maxFrames=2;
    Id open(Id owner,const StudioSceneDocument& document,const Camera& camera) {
        if(!owner || !valid(document) || !valid(camera) || sessions_.size()>=maxSessions)
            throw std::invalid_argument("Invalid or exhausted preview session");
        const Id id=nextId();
        sessions_.emplace(id,Session{owner,nextId(),document,camera,{}});
        return id;
    }
    void update(Id owner,Id id,const StudioSceneDocument& document,const Camera& camera) {
        if(!valid(document)||!valid(camera))throw std::invalid_argument("Invalid preview state");
        auto& s=require(owner,id);
        if(s.document==document&&s.camera==camera)return;
        if(s.document!=document)s.selection.clear();
        s.generation=nextId();s.document=document;s.camera=camera;
    }
    void invalidate(Id owner,Id id){auto& s=require(owner,id);s.selection.clear();s.generation=nextId();}
    bool select(Id owner,const Frame& frame,const std::string& object){
        auto& s=require(owner,frame.session);
        if(!isCurrent(frame)||object.size()>4096)return false;
        if(s.selection!=object){s.generation=nextId();s.selection=object;}
        return true;
    }
    std::optional<Frame> begin(Id owner,Id id,int width,int height) {
        auto& s=require(owner,id);
        if(width<1||height<1||width>2048||height>2048||int64_t(width)*height>2097152)
            throw std::invalid_argument("Invalid preview frame dimensions");
        if(frames_.size()>=maxFrames)return std::nullopt;
        for(const auto& [ticket,frame]:frames_)if(frame.session==id)return std::nullopt;
        Frame frame{nextId(),id,s.generation,s.document,s.camera,width,height,s.selection};
        frames_.emplace(frame.ticket,frame);
        return frame;
    }
    // Exactly one retirement per issued ticket, even after close/invalidation.
    // False means drop pixels: the owning session or its generation is stale.
    bool finish(Id ticket) {
        auto it=frames_.find(ticket);
        if(it==frames_.end())return false;
        const auto session=it->second.session,generation=it->second.generation;
        frames_.erase(it);
        auto s=sessions_.find(session);
        return s!=sessions_.end()&&s->second.generation==generation;
    }
    void close(Id owner,Id id) { require(owner,id);sessions_.erase(id); }
    void closeOwner(Id owner) {
        std::erase_if(sessions_,[&](const auto& entry){return entry.second.owner==owner;});
    }
    void closeProject(const std::string& project) {
        std::erase_if(sessions_,[&](const auto& entry){return entry.second.document.project==project;});
    }
    // Non-destructive queries: cancellation must never release the ticket
    // until the renderer has proved retirement.
    bool hasSession(Id id)const{return sessions_.contains(id);}
    bool owns(Id owner,Id id)const{
        auto s=sessions_.find(id);
        return owner&&s!=sessions_.end()&&s->second.owner==owner;
    }
    bool isCurrent(const Frame& frame)const{
        auto s=sessions_.find(frame.session);
        return s!=sessions_.end()&&s->second.generation==frame.generation;
    }
    bool isCurrent(Id ticket)const{
        auto f=frames_.find(ticket);
        if(f==frames_.end())return false;
        return isCurrent(f->second);
    }
    size_t sessionCount()const{return sessions_.size();}
    size_t inFlightCount()const{return frames_.size();}
private:
    struct Session {Id owner,generation;StudioSceneDocument document;Camera camera;std::string selection;};
    std::map<Id,Session> sessions_;
    std::map<Id,Frame> frames_;
    Session& require(Id owner,Id id) {
        auto it=sessions_.find(id);
        if(it==sessions_.end()||it->second.owner!=owner)throw std::invalid_argument("Unknown preview session");
        return it->second;
    }
    static Id nextId() {
        static std::atomic<Id> next{1};
        constexpr Id max=9007199254740991ULL;
        auto id=next.load(std::memory_order_relaxed);
        for(;;){
            if(id>max)throw std::overflow_error("Preview identity exhausted");
            if(next.compare_exchange_weak(id,id+1,std::memory_order_relaxed))return id;
        }
    }
    static bool valid(const StudioSceneDocument& d) {
        return !d.project.empty()&&!d.path.empty()&&!d.historyEpoch.empty();
    }
    static bool valid(const Camera& c) {
        for(double v:{c.x,c.y,c.z,c.distance,c.yaw,c.pitch})
            if(!std::isfinite(v)||std::abs(v)>1000000)return false;
        return c.distance>0&&c.pitch>=-89&&c.pitch<=89;
    }
};
}
