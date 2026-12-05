#pragma once
#include "engine/gfx/Gfx.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

namespace aiverse::studio {
// Fixture only. Keep disk writes outside the measured sequence. Metal has one
// drawable readback slot, so drain after submission before requesting the next.
class StudioPortraitSequence {
    struct Frames {
        std::string base, guid;
        int width=0,height=0;
        std::vector<uint64_t> serials;
        std::vector<int64_t> times;
        std::vector<std::vector<uint8_t>> images;
    };
    std::shared_ptr<Frames> frames_;
    static constexpr size_t count=120;
    void finish(gfx::Device& device,const char* error) {
        auto f=std::move(frames_);
        device.setScreenReadable(false);
        if(!error) {
            std::ofstream raw(f->base+".rgba",std::ios::binary);
            for(const auto& image:f->images)
                raw.write(reinterpret_cast<const char*>(image.data()),image.size());
            raw.close();
            std::ofstream table(f->base+".pending");
            for(size_t i=0;i<count;++i)
                table<<f->serials[i]<<' '<<f->times[i]<<' '<<f->width<<' '<<f->height<<'\n';
            table.close();
            std::error_code ec;
            if(raw && table) {
                std::filesystem::rename(f->base+".pending",f->base+".frames",ec);
                if(!ec)return;
            }
            error="sequence write failed";
        }
        std::ofstream(f->base+".error")<<error;
    }
public:
    void start(gfx::Device& device,const std::string& base,const std::string& guid) {
        if(frames_){std::ofstream(base+".error")<<"sequence busy";return;}
        frames_=std::make_shared<Frames>();
        frames_->base=base;
        frames_->guid=guid;
        device.setScreenReadable(true);
    }
    bool active() const {return bool(frames_);}
    void request(gfx::Device& device,const std::string& guid,bool ready,
                 std::chrono::steady_clock::time_point time) {
        auto& f=*frames_;
        const auto serial=device.frameSerial();
        if(!ready || guid!=f.guid || (!f.serials.empty() && serial!=f.serials.back()+1)) {
            finish(device,"portrait changed or frame skipped");
            return;
        }
        f.serials.push_back(serial);
        f.times.push_back(std::chrono::duration_cast<std::chrono::microseconds>(time.time_since_epoch()).count());
        device.captureNextFrameTagged([weak=std::weak_ptr<Frames>(frames_)](
                uint64_t tag,int w,int h,std::vector<uint8_t> pixels) {
            auto state=weak.lock();
            if(!state || tag!=state->serials.back() || w<=0 || h<=0 ||
               size_t(w)*h>524288 || pixels.size()!=size_t(w)*h*4)return;
            if(state->images.empty()){state->width=w;state->height=h;}
            if(w==state->width && h==state->height)state->images.push_back(std::move(pixels));
        });
    }
    void drain(gfx::Device& device) {
        if(!device.waitIdle() || frames_->images.size()!=frames_->serials.size())
            finish(device,"missing, oversized or mismatched readback");
        else if(frames_->images.size()==count)finish(device,nullptr);
    }
};
}
