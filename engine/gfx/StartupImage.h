#pragma once
#include "engine/gfx/Gfx.h"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

namespace aiverse::gfx {
// Render-thread handoff, scoped to the live splash. Never keep the device
// alive through a global cache. Both consumers release before device teardown.
struct StartupImage {
    Device& device;
    TextureHandle texture;
    int width, height;
    std::string source;
    bool offered = true;

    StartupImage(Device& d, TextureHandle h, int w, int y, const std::string& path)
        : device(d), texture(h), width(w), height(y), source(path) {}
    StartupImage(const StartupImage&) = delete;
    ~StartupImage() { device.destroyTexture(texture); }

    static auto& offers() {
        static thread_local std::vector<std::weak_ptr<StartupImage>> images;
        return images;
    }
    static auto offer(Device& d, TextureHandle h, int w, int y, const std::string& path) {
        auto image = std::make_shared<StartupImage>(d,h,w,y,path);
        auto& list = offers();
        list.erase(std::remove_if(list.begin(),list.end(),[](auto& p){return p.expired();}),list.end());
        list.push_back(image);
        return image;
    }
    static std::shared_ptr<StartupImage> find(Device& d, const std::string& path) {
        auto& list = offers();
        for (auto it = list.rbegin(); it != list.rend(); ++it) {
            auto image = it->lock();
            if (image && image->offered && &image->device == &d && image->source == path) return image;
        }
        return {};
    }
};
}
