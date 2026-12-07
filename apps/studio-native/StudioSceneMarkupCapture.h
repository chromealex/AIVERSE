#pragma once
// One actual offscreen map frame, tied to the authoring document and the
// camera submitted by the Scene render owner. Never a simulation tick.
#include "StudioMarkupCapture.h"
#include "StudioSceneDocument.h"
#include <array>
#include <algorithm>
#include <cmath>

namespace aiverse::studio {
struct SceneMarkupCamera {
    std::array<float,3> eye{},target{};
    float fovY=0,nearPlane=0,farPlane=0;
    bool ortho=false;
    bool valid()const noexcept {
        for(float v:eye)if(!std::isfinite(v))return false;
        for(float v:target)if(!std::isfinite(v))return false;
        return std::isfinite(fovY)&&fovY>0&&fovY<3.141593f&&std::isfinite(nearPlane)&&
            std::isfinite(farPlane)&&nearPlane<farPlane;
    }
};
// Authoring selection at lease admission, NOT the entities under a mark.
// Only stable map entity IDs validated by the document owner are retained.
struct SceneMarkupSelection {
    static constexpr std::size_t MaxIds=32,MaxScanned=128,MaxIdBytes=128;
    std::vector<std::string> ids;
    std::size_t omitted=0;
    template<class Exists>
    static SceneMarkupSelection collect(const std::vector<std::string>& selected,Exists&& exists) {
        SceneMarkupSelection out;
        for(std::size_t i=0;i<selected.size()&&i<MaxScanned&&out.ids.size()<MaxIds;++i) {
            const auto& id=selected[i];
            if(id.size()<=8||id.size()>MaxIdBytes||id.rfind("entity:@",0)!=0)continue;
            const auto safe=[](char c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||
                (c>='0'&&c<='9')||c=='-'||c=='_'||c=='.';};
            if(!std::all_of(id.begin()+8,id.end(),safe)||
               std::find(out.ids.begin(),out.ids.end(),id)!=out.ids.end()||
               !exists(id.substr(8)))continue;
            out.ids.push_back(id);
        }
        out.omitted=selected.size()-out.ids.size();
        return out;
    }
};
struct SceneMarkupFrame {
    StudioSceneDocument document;
    StudioMarkupFrame image;
    SceneMarkupCamera camera;
};
class SceneMarkupReadback {
public:
    SceneMarkupReadback(StudioSceneDocument document,int width,int height):
        document_(std::move(document)),width_(width),height_(height){}
    bool begin(const StudioSceneDocument& actual,std::uint64_t serial,int w,int h,SceneMarkupCamera camera) {
        std::lock_guard lock(mutex_);
        if(done_||key_.valid()||actual!=document_||w!=width_||h!=height_||w<1||h<1||!camera.valid())return false;
        const markup::FrameKey key{actual.epoch,serial,std::uint32_t(w),std::uint32_t(h)};
        if(!StudioMarkupFrame::validKey(key))return false;
        key_=key;camera_=camera;return true;
    }
    void finish(int w,int h,std::vector<std::uint8_t> rgba) {
        std::lock_guard lock(mutex_);
        if(done_)return;
        done_=true;
        if(!key_.valid()||w!=width_||h!=height_||rgba.size()!=std::size_t(w)*h*4)return;
        frame_=SceneMarkupFrame{document_,{key_,0,std::move(rgba)},camera_};
    }
    bool ready()const {std::lock_guard lock(mutex_);return done_;}
    std::optional<SceneMarkupFrame> take(const StudioSceneDocument& current) {
        std::lock_guard lock(mutex_);
        if(!done_||consumed_)return {};
        consumed_=true;
        if(current!=document_){frame_.reset();return {};}
        return std::exchange(frame_,{});
    }
private:
    const StudioSceneDocument document_;
    const int width_,height_;
    mutable std::mutex mutex_;
    markup::FrameKey key_{};
    SceneMarkupCamera camera_{};
    bool done_=false,consumed_=false;
    std::optional<SceneMarkupFrame> frame_;
};
} // namespace aiverse::studio
