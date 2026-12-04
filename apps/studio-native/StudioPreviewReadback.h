#pragma once
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <optional>
#include <utility>
#include <vector>

namespace aiverse::studio {
// Shared with GPU completion callbacks. No renderer or host pointer escapes
// the render owner. Even a late or duplicate callback is harmless.
class StudioPreviewReadback {
public:
    struct Result {int width=0,height=0;std::vector<uint8_t> rgba;};
    StudioPreviewReadback(int width,int height):width_(width),height_(height){}
    void complete(int width,int height,std::vector<uint8_t> rgba) {
        std::lock_guard lock(mutex_);
        if(result_||taken_)return;
        if(width!=width_||height!=height_||width<2||height<2||
           width>2048||height>2048||uint64_t(width)*height>2097152||
           rgba.size()!=size_t(width)*height*4)result_=Result{0,0,{}};
        else result_=Result{width,height,std::move(rgba)};
    }
    bool ready()const {std::lock_guard lock(mutex_);return result_.has_value();}
    std::optional<Result> take(){
        std::lock_guard lock(mutex_);
        if(!result_)return std::nullopt;
        auto out=std::move(result_);result_.reset();taken_=true;return out;
    }
private:
    const int width_,height_;
    mutable std::mutex mutex_;
    std::optional<Result> result_;
    bool taken_=false;
};
}
