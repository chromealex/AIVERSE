#pragma once
#include "MarkupPixelPicking.h"
#include "engine/gfx/Gfx.h"
#include <cstring>
#include <memory>
#include <mutex>

namespace aiverse::markup {

// The render owner supplies already-written, full-resolution linear RGBA8
// ID and optional depth attachments. This is a readback adapter, NOT an
// ID-pass renderer. Never infer ownership from normal colour/depth alone.
// The caller retains its attachments until all accepted reads have completed.
class PixelReadback {
    struct State {
        std::mutex mutex;
        PixelOwnership map;
        bool idDone=false,depthDone=false,failed=false,cancelled=false;
    };
public:
    bool begin(gfx::Device& dev,FrameKey frame,PixelCoverage coverage,
               std::vector<PixelOwner> owners,gfx::TextureHandle idTarget,
               gfx::TextureHandle depthTarget={}) {
        if(state_ || !frame.valid() || dev.frameSerial()!=frame.serial ||
           std::size_t(frame.width)*frame.height>PixelOwnership::MaxPixels ||
           owners.size()>PixelOwnership::MaxOwners || !idTarget.valid())return false;
        for(const auto& owner:owners)
            if(!owner.world || std::uint32_t(owner.entity)==UINT32_MAX)return false;
        switch(coverage) {
        case PixelCoverage::Partial:case PixelCoverage::OpaqueOnly:case PixelCoverage::Complete:break;
        default:return false;
        }
        gfx::TextureInfo idInfo;
        if(!dev.textureInfo(idTarget,idInfo)||idInfo.format!=gfx::PixelFormat::RGBA8||
           idInfo.sampleCount!=1||idInfo.width!=int(frame.width)||idInfo.height!=int(frame.height))
            return false;
        if(depthTarget.valid()) {
            gfx::TextureInfo info;
            if(!dev.textureInfo(depthTarget,info)||info.format!=gfx::PixelFormat::Depth||
               info.sampleCount!=1||info.width!=int(frame.width)||info.height!=int(frame.height)||
               !info.depthReplay)return false;
        }
        auto s=std::make_shared<State>();
        s->map.frame=frame;s->map.coverage=coverage;s->map.owners=std::move(owners);
        s->depthDone=!depthTarget.valid();
        state_=s;
        const auto finishId=[s,frame](int w,int h,std::vector<std::uint8_t> bytes) {
            std::lock_guard lock(s->mutex);
            if(w!=int(frame.width)||h!=int(frame.height)||
               bytes.size()!=std::size_t(frame.width)*frame.height*4)s->failed=true;
            else if(!s->cancelled)s->map.rgba=std::move(bytes);
            s->idDone=true;
        };
        bool accepted=dev.readTextureAsync(idTarget,{},[finishId](gfx::TextureReadbackResult result) {
            if(result.format!=gfx::PixelFormat::RGBA8) {finishId(0,0,{});return;}
            finishId(result.width,result.height,std::move(result.pixels));
        });
        if(!accepted) accepted=dev.readColorTextureAsync(idTarget,finishId);
        if(!accepted) {state_.reset();return false;}
        if(depthTarget.valid()) {
            const bool depthAccepted=dev.readDepthTextureAsync(depthTarget,
                [s,frame](int w,int h,std::vector<std::uint8_t> bytes) {
                    std::lock_guard lock(s->mutex);
                    const auto n=std::size_t(frame.width)*frame.height;
                    if(w!=int(frame.width)||h!=int(frame.height)||bytes.size()!=n*sizeof(float))
                        s->failed=true;
                    else if(!s->cancelled) {
                        s->map.depth.resize(n);
                        std::memcpy(s->map.depth.data(),bytes.data(),bytes.size());
                    }
                    s->depthDone=true;
                });
            if(!depthAccepted) {
                // ID read was accepted: do not release its attachment yet.
                std::lock_guard lock(s->mutex);
                s->failed=true;s->depthDone=true;
            }
        }
        return true; // one or more requests accepted; check result after retirement
    }
    void cancel() {
        if(!state_)return;
        std::lock_guard lock(state_->mutex);state_->cancelled=true;
    }
    bool pending() const {
        if(!state_)return false;
        std::lock_guard lock(state_->mutex);
        return !state_->idDone || !state_->depthDone;
    }
    // Only call after !pending(). No stale or partial result on failure.
    std::optional<PixelOwnership> take(FrameKey current) {
        if(!state_)return {};
        auto s=state_;
        std::lock_guard lock(s->mutex);
        if(!s->idDone||!s->depthDone)return {};
        state_.reset();
        if(s->failed||s->cancelled||!validPixelOwnership(s->map,current))return {};
        return std::move(s->map);
    }
private:
    std::shared_ptr<State> state_;
};
} // namespace aiverse::markup
