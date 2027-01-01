#pragma once
#include "LumaWeaveHybridAtlas.h"
#include "LumaWeaveTextureRetirement.h"
#include "../gfx/Gfx.h"
#include <array>
namespace nemi::render::hybrid {
// One instance per view. Owner must retire resources after GPU completion.
// No implicit destruction: device lifetime and fence are controlled by host.
class DepthResources {
    std::array<gfx::TextureHandle,15> textures_{};
    ViewResourceKey key_{};
    uint32_t count_{};
    uint64_t bytes_{};
    bool farOnly_{};
    bool tiled_{};
public:
    DepthResources()=default;
    DepthResources(const DepthResources&)=delete;
    DepthResources& operator=(const DepthResources&)=delete;
    bool matches(const ViewResourceKey& key) const noexcept {
        return count_ && key_==key;
    }
    const ViewResourceKey& sourceKey() const noexcept {return key_;}
    uint32_t count() const noexcept {return count_;}
    uint64_t bytes() const noexcept {return bytes_;}
    gfx::TextureHandle level(uint32_t i) const noexcept {
        return i<count_?textures_[i]:gfx::TextureHandle{};
    }
    // Call only with an empty owner; resize requires retiring the old owner.
    bool allocate(gfx::Device& dev,const ViewResourceKey& key,uint64_t budget,bool farOnly=false,bool tiled=false);   // engine/fledge/mixed_screen.fdg
    // Tiled resources represent farthest depth in 4x4 source blocks.
    // Call after the final consumer has been submitted. Zero fence quarantines.
    bool retire(LumaWeaveTextureRetirement& queue,uint64_t lastUseFence) {
        if(!queue.prepare(count_)) return false;
        for(uint32_t i=0;i<count_;++i) queue.retire(textures_[i],lastUseFence);
        count_=0;bytes_=0;key_={};return true;
    }
    // Host must establish completion of all uses on this same device.
    void releaseAfterCompletion(gfx::Device& dev) {
        for(uint32_t i=0;i<count_;++i) {
            dev.destroyTexture(textures_[i]);textures_[i]={};
        }
        count_=0;bytes_=0;key_={};
    }
};
}
