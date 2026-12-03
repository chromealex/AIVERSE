#include "engine/render/GeometryClipmapHeightCache.h"
#include "engine/render/GeometryClipmapHeightRhi.h"
#include "engine/world/TerraWeaveClipmapHeightSource.h"
#include <iostream>
#include <limits>

using namespace aiverse::render;
using namespace aiverse::terraweave;

namespace {
void require(bool ok,const char* message) {
    if(!ok) throw std::runtime_error(message);
}
struct Mirror {
    uint32_t side;
    std::vector<float> texels;
    explicit Mirror(const GeometryClipmapSettings& s)
        :side(4*s.quarterCells+1),texels(size_t(side)*side*s.levels,
          std::numeric_limits<float>::quiet_NaN()) {}
    bool put(const GeometryClipmapHeightUpload& r,std::span<const float> data) {
        for(uint32_t z=0;z<r.height;++z) for(uint32_t x=0;x<r.width;++x)
            texels[(size_t(r.layer)*side+r.z+z)*side+r.x+x]=data[size_t(z)*r.width+x];
        return true;
    }
    template<class Source>
    void verify(const GeometryClipmapPlan& p,Source&& source) const {
        for(uint32_t i=0;i<p.count;++i) {
            const auto& l=p.levels[i];
            for(uint32_t z=0;z<side;++z) for(uint32_t x=0;x<side;++x) {
                const auto wx=l.originXcm+x*l.spacingCm,wz=l.originZcm+z*l.spacingCm;
                const auto tx=geometryClipmapHeightTexel(wx,l.spacingCm,side);
                const auto tz=geometryClipmapHeightTexel(wz,l.spacingCm,side);
                require(texels[(size_t(i)*side+tz)*side+tx]==float(source(wx,wz))*0.01f,
                        "atlas sample differs from authoritative world sample");
            }
        }
    }
};

void testSharedPagesAndScroll() {
    const GeometryClipmapSettings s{4,3,50};
    int edits=0;
    size_t calls=0;
    const auto source=[&](int64_t x,int64_t z)->int32_t {
        return int32_t(x/10+z/10+(x==0&&z==0?edits:0));
    };
    GeometryClipmapHeightPages pages([&](int64_t x,int64_t z){++calls;return source(x,z);},64);
    pages.advance({1,1});
    const auto p0=planGeometryClipmap(s,0,0),p1=planGeometryClipmap(s,100,0);
    const size_t full=size_t(17)*17*3;
    Mirror mirror(s);
    std::optional<GeometryClipmapHeightWindow> window;
    const auto sink=[&](const auto& r,auto texels){return mirror.put(r,texels);};
    auto first=prepareGeometryClipmapHeights(pages,p0,window);
    require(first && first->metres.size()==full && first->uploads.size()==3,"full upload");
    require(publishGeometryClipmapHeights(pages,*first,window,sink),"first publication");
    mirror.verify(p0,source);
    const size_t sampled=calls;
    auto secondObserver=prepareGeometryClipmapHeights(pages,p0);
    require(secondObserver && calls==sampled,"identical observers share world pages");
    auto idle=prepareGeometryClipmapHeights(pages,p0,window,0);
    require(idle && idle->uploads.empty() && idle->metres.empty() && calls==sampled,"stationary no work");
    auto scroll=prepareGeometryClipmapHeights(pages,p1,window);
    require(scroll && scroll->metres.size()==34,"two entering columns only");
    require(!prepareGeometryClipmapHeights(pages,p1,window,33),"budget deferral");
    require(window && window->plan==p0,"budget preserves publication");
    require(publishGeometryClipmapHeights(pages,*scroll,window,sink),"scroll publication");
    mirror.verify(p1,source);
    const auto neg=planGeometryClipmap(s,-1601,-1803);
    auto jump=prepareGeometryClipmapHeights(pages,neg,window);
    require(jump && !jump->uploads.empty(),"negative camera jump");
    require(publishGeometryClipmapHeights(pages,*jump,window,sink),"negative publication");
    mirror.verify(neg,source);
    auto back=prepareGeometryClipmapHeights(pages,p0,window);
    require(back && publishGeometryClipmapHeights(pages,*back,window,sink),"return to origin");
    edits=123;
    const std::array<GeometryClipmapHeightRect,1> dirty{{{0,0,0,0}}};
    const GeometryClipmapHeightDelta delta{{1,1},dirty};
    pages.advance({1,2},&delta);
    auto patch=prepareGeometryClipmapHeights(pages,p0,window);
    require(patch && patch->metres.size()==3,"one changed sample per level");
    require(publishGeometryClipmapHeights(pages,*patch,window,sink),"dirty publication");
    mirror.verify(p0,source);
    // Missed revision information must never reuse the old GPU window.
    pages.advance({1,4});
    auto refresh=prepareGeometryClipmapHeights(pages,p0,window);
    require(refresh && refresh->metres.size()==full,"unknown delta full refresh");
    size_t writes=0;
    require(!publishGeometryClipmapHeights(pages,*refresh,window,
            [&](const auto& r,auto texels){mirror.put(r,texels);return ++writes<2;}),
            "partial transfer failure");
    require(!window && writes==2,"failed transfer invalidates publication");
    auto recovery=prepareGeometryClipmapHeights(pages,p0,window);
    require(recovery && recovery->metres.size()==full,"recover by full refresh");
    require(publishGeometryClipmapHeights(pages,*recovery,window,sink),"recovery publication");
    pages.advance({2,4}); // same numeric revision, distinct rollback/world epoch
    require(prepareGeometryClipmapHeights(pages,p0,window)->metres.size()==full,"epoch reset");
    require(!publishGeometryClipmapHeights(pages,*recovery,window,sink),"reject stale batch");
    bool rejected=false;
    try {pages.advance({2,3});} catch(const std::invalid_argument&) {rejected=true;}
    require(rejected,"same-epoch rewind rejected");

    GeometryClipmapHeightPages bounded(source,1);
    bounded.advance({1,0});
    require(bounded.sampleCm(50,-50,-50)==source(-50,-50),"negative page coordinates");
    bounded.sampleCm(50,800,800);
    require(bounded.residentPages()==1,"bounded LRU");
    require(bounded.sampleCm(50,-50,-50)==source(-50,-50),"evicted page reconstructs");
}

void testEarthworksAndRhiDescriptor() {
    EarthworksLayer earth(100,[](int64_t,int64_t){return 0;});
    auto pages=makeEarthworksClipmapHeightPages(earth,128);
    advanceEarthworksClipmapHeights(pages,earth,1);
    require(pages.sourceIdentity()==&earth,"bound Earthworks source identity");
    EarthworksLayer other(100,[](int64_t,int64_t){return 900;});
    bool wrongSourceRejected=false;
    try{advanceEarthworksClipmapHeights(pages,other,1);}
    catch(const std::invalid_argument&){wrongSourceRejected=true;}
    require(wrongSourceRejected,"equal-revision foreign world rejected");
    const GeometryClipmapSettings s{4,3,50};
    const auto plan=planGeometryClipmap(s,0,0);
    std::optional<GeometryClipmapHeightWindow> window;
    Mirror mirror(s);
    const auto sink=[&](const auto& r,auto texels){return mirror.put(r,texels);};
    auto initial=prepareGeometryClipmapHeights(pages,plan);
    require(initial && publishGeometryClipmapHeights(pages,*initial,window,sink),"Earthworks initial");
    const auto previous=pages.stamp();
    const auto edit=earth.setHeight({0,0},100);
    advanceEarthworksClipmapHeights(pages,earth,1,previous,std::span<const EarthworkChange>(&edit,1));
    auto batch=prepareGeometryClipmapHeights(pages,plan,window);
    require(batch && !batch->metres.empty() && batch->metres.size()<initial->metres.size(),
            "Earthworks partial dirty expansion");
    require(publishGeometryClipmapHeights(pages,*batch,window,sink),"Earthworks dirty upload");
    mirror.verify(plan,[&](int64_t x,int64_t z){return earth.sampleHeightCm(x,z);});
    require(earth.sampleHeightCm(-50,-50)==25,"negative adjacent interpolated edit");
    const auto desc=geometryClipmapHeightTextureDesc(s);
    require(desc.width==17 && desc.height==17 && desc.arrayLayers==3 &&
            desc.dimension==aiverse::gfx::TextureDimension::Texture2DArray &&
            desc.format==aiverse::gfx::PixelFormat::R32F && desc.mipLevels==1 &&
            aiverse::gfx::validateTextureDesc(desc)==aiverse::gfx::TextureDescError::None,
            "portable RHI texture layout");
}
}

int main() {
    try {
        testSharedPagesAndScroll();
        testEarthworksAndRhiDescriptor();
        std::cout<<"GeometryClipmap height cache and RHI descriptor PASS\n";
        return 0;
    } catch(const std::exception& e) {
        std::cerr<<"GeometryClipmap height cache FAIL: "<<e.what()<<'\n';
        return 1;
    }
}
