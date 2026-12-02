#pragma once
#include <bit>
#include "engine/gfx/VirtualTextureFileStreamer.h"
#include "engine/render/TerrainControlMaterial.h"

namespace aiverse::render {
struct TerrainDisplacementHeightMip {
    uint32_t width=0,height=0;
    std::shared_ptr<const std::vector<uint8_t>> red;
};

// The upload owner supplies the same immutable bytes used for each level of its
// bound direct height array. The file streamer compares incoming physical page
// interiors AND repeated gutters against those bytes before making them visible.
class TerrainControlStreamedHeight final : public gfx::VirtualTexturePageValidator {
public:
    struct Layer {
        uint32_t directLayer=0;
        std::vector<TerrainDisplacementHeightMip> mips;
    };
    static std::shared_ptr<const TerrainControlStreamedHeight> create(
            std::shared_ptr<const void> directOwner,gfx::TextureHandle direct,
            int pageSize,int gutter,std::vector<Layer> layers) {
        if(!directOwner||!direct.valid()||pageSize<4||pageSize>4096||gutter<1||
           gutter>=(pageSize+1)/2||layers.empty()||layers.size()>16||layers[0].mips.empty())return {};
        const auto w=layers[0].mips[0].width,h=layers[0].mips[0].height;
        const uint32_t interior=uint32_t(pageSize-2*gutter);
        if(!w||!h||w>16384||h>16384||w%interior||h%interior)return {};
        const auto tx=w/interior,ty=h/interior;
        if(!std::has_single_bit(tx)||!std::has_single_bit(ty))return {};
        const size_t levels=std::bit_width(std::max(w,h));
        size_t bytes=0;
        for(const auto& layer:layers){
            if(layer.mips.size()!=levels)return {};
            for(size_t m=0;m<levels;++m){
                const auto& mip=layer.mips[m];
                if(mip.width!=std::max(1u,w>>m)||mip.height!=std::max(1u,h>>m)||
                   !mip.red||mip.red->size()!=size_t(mip.width)*mip.height)return {};
                bytes+=mip.red->size();
                if(bytes>(64u<<20))return {};
            }
        }
        auto proof=std::shared_ptr<TerrainControlStreamedHeight>(new TerrainControlStreamedHeight);
        proof->owner_=std::move(directOwner);proof->direct_=direct;proof->layers_=std::move(layers);
        proof->pageSize_=pageSize;proof->gutter_=gutter;return proof;
    }

    bool matches(const void* owner,const gfx::TextureResourceInfo& height,
                 const gfx::VirtualTextureStreamConfig& stream,float gutter,float bias,
                 int virtualLayer,uint32_t directLayer) const noexcept {
        const auto& mips=layers_[0].mips;const auto& base=mips[0];
        const auto interior=uint32_t(pageSize_-2*gutter_);
        return owner_.get()==owner&&height.handle==direct_&&height.width==int(base.width)&&
            height.height==int(base.height)&&height.mipLevels==int(mips.size())&&
            (height.format==gfx::PixelFormat::R8||height.format==gfx::PixelFormat::RGBA8)&&
            stream.tilesX==int(base.width/interior)&&stream.tilesY==int(base.height/interior)&&
            stream.physicalPageSize==pageSize_&&gutter==float(gutter_)&&bias==0&&
            virtualLayer>=0&&size_t(virtualLayer)<layers_.size()&&
            layers_[size_t(virtualLayer)].directLayer==directLayer;
    }

    bool accepts(gfx::VirtualPageKey key,std::span<const uint8_t> rgba) const noexcept override {
        if(key.layer<0||size_t(key.layer)>=layers_.size()||key.mip<0||key.x<0||key.y<0||
           rgba.size()!=size_t(pageSize_)*pageSize_*4)return false;
        const auto& mips=layers_[key.layer].mips;
        if(size_t(key.mip)>=mips.size())return false;
        const auto& mip=mips[key.mip];const int core=pageSize_-2*gutter_;
        const int w=int(mip.width),h=int(mip.height);
        if(key.x>(w-1)/core||key.y>(h-1)/core)return false;
        for(int y=0;y<pageSize_;++y){
            const int v=((key.y*core+y-gutter_)%h+h)%h;
            for(int x=0;x<pageSize_;++x){
                const int u=((key.x*core+x-gutter_)%w+w)%w;
                if(rgba[(size_t(y)*pageSize_+x)*4]!=(*mip.red)[size_t(v)*w+u])return false;
            }
        }
        return true;
    }
private:
    TerrainControlStreamedHeight()=default;
    std::shared_ptr<const void> owner_;
    gfx::TextureHandle direct_{};
    std::vector<Layer> layers_;
    int pageSize_=0,gutter_=0;
};
}
