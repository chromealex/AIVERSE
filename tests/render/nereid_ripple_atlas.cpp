#include "engine/render/NereidRippleAtlas.h"
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace aiverse::render;
struct Vec {float x=0,y=0,z=0,w=0;};
void check(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
int main(){
    NereidRippleAtlas atlas;std::array<Vec,16> rings{},shapes{};
    NereidRippleAtlasRange a,b;
    check(atlas.append(rings,shapes,a)&&a.count==0,"empty packet");
    rings[1]={-100000000.f,2,3,.5f};shapes[1]={1,0,1.35f,1};
    rings[15]={4,5,6,.25f};
    check(atlas.append(rings,shapes,a)&&a.first==0&&a.count==2,"compact holes");
    check(atlas.append(rings,shapes,b)&&b.first==a.first&&atlas.eventCount()==2,"dedup");
    rings[15].x=7;
    check(atlas.append(rings,shapes,b)&&b.first==2&&b.count==2,"distinct packet");
    auto data=atlas.padded();
    check(data.size()==256&&data[0][0]==-100000000.f&&data[1][2]==1.35f&&data[2][0]==4&&data[6][0]==7,"exact order/values");
    rings[0].w=std::numeric_limits<float>::quiet_NaN();
    check(!atlas.append(rings,shapes,b)&&atlas.eventCount()==4,"invalid input fallback");
    rings={};shapes={};
    NereidRippleAtlas full;
    for(uint32_t i=0;i<256;++i){
        for(uint32_t j=0;j<16;++j)rings[j]={float(i*16+j),0,1,1};
        check(full.append(rings,shapes,a)&&a.first==16*i&&a.count==16,"bounded packet");
    }
    check(full.eventCount()==4096&&full.height()==32,"capacity and rows");
    rings[0].x=-1;check(!full.append(rings,shapes,a)&&full.eventCount()==4096,"overflow does not truncate");
    check(NereidRippleAtlas::legacyUniformBytes-NereidRippleAtlas::compactUniformBytes==496,"uniform byte reduction");
    std::array<NereidRippleAtlasSlotState,2> slots{};
    std::vector<NereidRippleTexel> pixels(260);
    pixels[0]={1,2,3,4};pixels[259]={5,6,7,8};
    auto chosen=selectRippleAtlasSlot(slots,pixels,1,0);
    check(chosen.slot==0&&!chosen.unchanged,"first slot");
    auto spans=rippleAtlasDirtySpans(slots[0],pixels);
    check(spans.size()==2&&spans[0].width==256&&spans[1].width==4,"full prefix upload");
    slots[0]={true,true,1,pixels};
    chosen=selectRippleAtlasSlot(slots,pixels,1,0);
    check(chosen.slot==0&&chosen.unchanged,"immutable same-frame camera sharing");
    pixels[2][1]=42;pixels[259][0]=-5;
    chosen=selectRippleAtlasSlot(slots,pixels,1,0);
    check(chosen.slot==1&&!chosen.unchanged,"no overwrite while busy");
    slots[1]={true,true,1,pixels};
    pixels[4][1]=7;
    check(selectRippleAtlasSlot(slots,pixels,2,0).slot==std::numeric_limits<size_t>::max(),"pool busy fallback");
    check(selectRippleAtlasSlot(slots,pixels,0,1).slot==std::numeric_limits<size_t>::max(),"unknown submission rejected");
    check(selectRippleAtlasSlot(slots,pixels,2,1).slot==0,"completed reuse");
    spans=rippleAtlasDirtySpans(slots[0],pixels);
    check(spans.size()==2&&spans[0].x==2&&spans[0].width==3&&spans[1].x==3&&spans[1].width==1,"dirty bounds");
    slots[0].valid=false;
    spans=rippleAtlasDirtySpans(slots[0],pixels);
    check(spans.size()==2&&spans[0].width==256&&spans[1].width==4,"failed upload forces full prefix");
    slots[0]={true,true,2,pixels};
    auto shorter=pixels;shorter.resize(2);
    check(rippleAtlasDirtySpans(slots[0],shorter).empty(),"shrunk prefix needs no writes");
    slots[0].shadow=shorter;
    check(rippleAtlasDirtySpans(slots[0],pixels).size()==2,"regrown tail rewritten");
    std::cout<<"PASS compact ripple atlas packing and persistent slot policy\n";
}
