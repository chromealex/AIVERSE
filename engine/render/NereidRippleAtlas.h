// Compact per-view ripple packet storage, independent of graphics backend.
#pragma once
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <map>
#include <vector>

namespace aiverse::render {
struct NereidRippleAtlasRange {uint32_t first=0,count=0;};
struct NereidRippleAtlasStats {
    bool requested=false,prepared=false,active=false,fallback=false;
    uint32_t events=0,uniquePackets=0,draws=0;
    uint64_t textureBytes=0,uniformBytes=0,legacyUniformBytes=0;
};
class NereidRippleAtlas {
    using Key=std::vector<std::array<uint32_t,8>>;
    std::map<Key,NereidRippleAtlasRange> packets_;
    std::vector<std::array<float,4>> texels_;
public:
    static constexpr uint32_t width=256,maxEvents=4096,maxDrawItems=4096;
    static constexpr uint32_t legacyUniformBytes=672,compactUniformBytes=176;
    // Preserve original active-event order, exact float bits and associated
    // shape. Empty holes disappear; identical ordered packets share ranges.
    template<class V>
    bool append(const std::array<V,16>& rings,const std::array<V,16>& shapes,NereidRippleAtlasRange& out){
        out={};
        Key key;
        for(size_t i=0;i<rings.size();++i){
            const auto& r=rings[i];const auto& s=shapes[i];
            if(!std::isfinite(r.w))return false;
            if(r.w<=0.f)continue;
            const std::array<float,8> values{r.x,r.y,r.z,r.w,s.x,s.y,s.z,s.w};
            std::array<uint32_t,8> bits{};
            for(size_t j=0;j<8;++j){
                if(!std::isfinite(values[j]))return false;
                bits[j]=std::bit_cast<uint32_t>(values[j]);
            }
            key.push_back(bits);
        }
        if(key.empty())return true;
        if(auto it=packets_.find(key);it!=packets_.end()){out=it->second;return true;}
        if(eventCount()+key.size()>maxEvents)return false;
        out={eventCount(),uint32_t(key.size())};
        for(const auto& row:key){
            std::array<float,4> ring{},shape{};
            for(size_t j=0;j<4;++j){ring[j]=std::bit_cast<float>(row[j]);shape[j]=std::bit_cast<float>(row[j+4]);}
            texels_.push_back(ring);texels_.push_back(shape);
        }
        packets_.emplace(std::move(key),out);
        return true;
    }
    uint32_t eventCount()const{return uint32_t(texels_.size()/2);}
    uint32_t uniquePackets()const{return uint32_t(packets_.size());}
    uint32_t height()const{return uint32_t((texels_.size()+width-1)/width);}
    // Upload once, before graphics encoders. Keep actual event count separate
    // from row padding; empty atlas is not submitted by the renderer.
    std::vector<std::array<float,4>> padded()const{
        auto data=texels_;data.resize(size_t(width)*height());return data;
    }
};
}
