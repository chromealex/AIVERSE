// Native ALR3 ray fixture shared by backend acceptance targets.
// Deliberately independent of Model/terrain runtime linkage: actual owner
// packing and stale-generation checks are covered by geometry_clipmap_gpu_contract.
#pragma once
#include "engine/render/LumaTerrainReliefWire.h"
#include "engine/render/GiGpuBvh.h"
#include "engine/render/MacroAnalytic.h"
#include <array>
#include <bit>
#include <cmath>
#include <vector>

namespace aiverse::render::test {
struct TerrainRayFixture {
    std::vector<GiGpuBvhTri> triangles;
    std::vector<GiGpuBvhNode> nodes;
    std::vector<float4> queries; // origin/limit, direction/cone radius
    std::vector<float> expected;
};
enum class TerrainRayFixtureVariant {Contrast,PaintOnly,MissingContrast,BadHeightOffset,BadMagic};
inline TerrainRayFixture makeTerrainRayFixture(TerrainRayFixtureVariant variant){
    using W=LumaTerrainReliefWire;
    const auto bits=[](float f){return std::bit_cast<uint32_t>(f);};
    const bool contrast=variant==TerrainRayFixtureVariant::Contrast||variant==TerrainRayFixtureVariant::BadHeightOffset;
    const bool paint=variant==TerrainRayFixtureVariant::PaintOnly;
    const float strength=paint?0.f:2.f;
    TerrainRayFixture out;
    // Visit the nearer ordinary base first. Its result must be shortened
    // by the positive terrain grain hit behind it, not by an extra mesh.
    out.triangles={
        {{1,.03f,0,0},{1,.03f,1.2f,0},{2.2f,.03f,0,0},{}},
        {{0,0,0,0},{0,0,4,0},{4,0,0,0},{}},
        {{5,0,0,0},{5,0,1,0},{6,0,0,0},{}},
        {{7,0,0,0},{7,0,1,0},{8,0,0,0},{}}};
    const size_t n=out.triangles.size(),image=n*W::kTriangleWords;
    std::vector<uint32_t> words(image+4u,0u);
    words[0]=0xffffffffu;
    words[12]=W::kTerrainTag;
    words[24]=0xfffffffdu;words[24+4]=bits(1.f);words[24+5]=bits(1.f);
    words[36]=0u;words[36+4]=bits(1.f);words[36+5]=bits(1.f);
    words[36+7]=words[36+8]=words[36+9]=words[36+10]=bits(1.f);words[36+11]=bits(.5f);
    const size_t model=words.size();words[24+7]=uint32_t(model);
    words.resize(model+16u,0u);
    words[model]=0u;words[model+1]=words[model+2]=2u;
    words[model+3]=uint32_t(words.size());words[model+4]=words[model+5]=bits(1.f);
    words[model+6]=bits(.04f);words[model+15]=4u;words.push_back(0xffffffffu);
    words[image]=uint32_t(words.size());words[image+1]=1u;words[image+2]=0u;
    const size_t alpha=words.size();
    words.insert(words.end(),{2u,2u,uint32_t(alpha+4u),0u,0u});
    const size_t h=words.size();words[12+7]=uint32_t(h);words.resize(h+W::kHeaderWords,0u);
    words[h+W::Version]=W::kSchema;
    words[h+W::ControlOffset]=uint32_t(words.size());
    words[h+W::ControlCount]=64u;words[h+W::ControlSide]=8u;
    words[h+W::ControlX]=words[h+W::ControlZ]=uint32_t(-4);words[h+W::SpacingCm]=100u;
    words[h+W::UsedMask]=31u;words[h+W::BlendStrength]=bits(strength);words[h+W::DetailCap]=3u;
    words[h+W::HeaderFlags]=contrast?W::DirectContrast:0u;words[h+W::TerrainPadding]=bits(.1f);
    const auto control=[](uint32_t a,uint32_t b,uint32_t weight,uint32_t rotation,uint32_t scale,bool noDetile){
        return a|(b<<5u)|(weight<<10u)|(rotation<<18u)|(scale<<22u)|(uint32_t(noDetile)<<25u);
    };
    const size_t controlAt=words.size();const auto pure=control(0,0,0,0,3,true);
    words[h+W::OutsideWord]=pure;words.resize(controlAt+64u,pure);
    const auto setCell=[&](size_t x,size_t z,uint32_t value){words[controlAt+(z+4u)*8u+x+4u]=value;};
    setCell(1,0,control(1,1,0,0,3,true)); // anchored composite
    setCell(0,1,control(2,2,0,0,3,true)); // standalone grain
    setCell(1,1,control(3,4,128,5,4,false)); // detile, scale, paint/contrast
    setCell(2,0,control(4,4,0,4,3,true)); // pure rotated chart
    const size_t slots=words.size();
    words[h+W::SlotsOffset]=uint32_t(slots);words[h+W::SlotsCount]=W::kSlotCount;
    words[h+W::SlotsStride]=W::kSlotWords;words.resize(slots+W::kSlotCount*W::kSlotWords,0u);
    words[h+W::PhasesOffset]=uint32_t(words.size());words[h+W::PhasesCount]=W::kPhaseCount;
    words[h+W::PhasesStride]=W::kPhaseWords;
    for(uint32_t slot=0;slot<W::kSlotCount;++slot)for(uint32_t r=0;r<16u;++r)for(uint32_t s=0;s<8u;++s){
        const double a=double(r)*6.2831853071795864769/16.0,frequency=std::exp2((double(s)-3.0)*.5);
        // Same rows as the existing integer-origin terrain phase table.
        const float c=float(std::cos(a)*frequency),sn=float(std::sin(a)*frequency);
        words.insert(words.end(),{bits(c),bits(-sn),bits(sn),bits(c),0u,0u,0u,0u});
    }
    const uint32_t seed=macro::appearanceSeed(71,0);
    const std::array<uint32_t,2> cellOrigin{0xffffffffu,0x80000000u};
    const std::array<float,2> phase{.25f,.125f};
    const std::array<float,5> bound{.04f,.05f,.05f,.04f,.04f};
    const std::array<float,5> authored{.04f,.02f,0.f,.02f,.04f};
    for(size_t i=0;i<5;++i){
        const size_t at=slots+i*W::kSlotWords;
        const bool height=i!=2,grain=i==1||i==2;
        uint32_t flags=(height?W::HasHeight:0u)|(grain?W::HasGrain:0u)|
            (i==1?W::Composite:0u)|(contrast&&height?W::HasContrast:0u);
        words[at+W::SlotFlags]=flags;words[at+W::SlotDetail]=grain?3u:2u;words[at+W::SlotRepeatCm]=100u;
        words[at+W::SlotTileU]=words[at+W::SlotTileV]=bits(1.f);words[at+W::SlotBound]=bits(bound[i]);
        if(height){
            words[at+W::SlotWidth]=words[at+W::SlotHeight]=2u;
            words[at+W::SlotHeightOffset]=uint32_t(words.size());words[at+W::SlotHeightBytes]=8u;
            // Deliberately conservative slopes for the oblique mixed ray:
            // exercise the complete nonmonotone interval-search branch.
            words[at+W::SlotSlopeU]=words[at+W::SlotSlopeV]=bits(i>=3?1.5f:.001f);
            const uint32_t code=uint32_t(32768+std::lround(double(authored[i])/bound[i]*32767.0));
            const uint32_t pair=(code>>8u)|((code&255u)<<8u);
            words.push_back(pair|(pair<<16u));words.push_back(pair|(pair<<16u));
            if(contrast){
                const size_t mip=words.size();
                words[at+W::SlotMipOffset]=uint32_t(mip);words[at+W::SlotMipCount]=2u;
                words.resize(mip+8u,0u);
                words[mip]=words[mip+1]=2u;words[mip+2]=uint32_t(words.size());words[mip+3]=4u;
                words.push_back(i==4?0xffffffffu:0u);
                words[mip+4]=words[mip+5]=1u;words[mip+6]=uint32_t(words.size());words[mip+7]=1u;
                words.push_back(i==4?255u:0u);
            }
        }
        if(grain){
            words[at+W::SlotSeed]=seed;words[at+W::SlotCell]=bits(.1f);
            words[at+W::SlotMinDiameter]=words[at+W::SlotMaxDiameter]=bits(.08f);
            words[at+W::SlotGrainHeight]=bits(.04f);words[at+W::SlotAspect]=words[at+W::SlotDensity]=bits(1.f);
            words[at+W::SlotCellX]=cellOrigin[0];words[at+W::SlotCellZ]=cellOrigin[1];
            words[at+W::SlotPhaseX]=bits(phase[0]);words[at+W::SlotPhaseZ]=bits(phase[1]);
        }
    }
    if(variant==TerrainRayFixtureVariant::BadHeightOffset)words[slots+W::SlotHeightOffset]=uint32_t(words.size()+1u);
    out.nodes.resize(2u+(words.size()+3u)/4u);
    out.nodes[0].lo={0,0,0,0};out.nodes[0].hi={8,.03f,4,0};
    out.nodes[0].meta={0,0,0,uint32_t(n)};
    out.nodes[1].meta={variant==TerrainRayFixtureVariant::BadMagic?0x414c5232u:W::kMagic,
                      uint32_t(n),1u,uint32_t(words.size())};
    out.nodes[1].lo.x=.1f;
    for(size_t i=0;i<words.size();++i)out.nodes[2u+i/4u].meta[i%4u]=words[i];
    const auto add=[&](float4 a,float4 b,float expected){
        out.queries.push_back(a);out.queries.push_back(b);
        out.expected.push_back(variant==TerrainRayFixtureVariant::BadMagic?a.w:expected);
    };
    const auto grainCentre=[&](int32_t x,int32_t z){
        const int32_t gx=std::bit_cast<int32_t>(cellOrigin[0]+uint32_t(x)),gz=std::bit_cast<int32_t>(cellOrigin[1]+uint32_t(z));
        return float2{(float(x)+.35f+.3f*macro::analyticRandom(seed,gx,gz,1)-phase[0])*.1f,
                      (float(z)+.35f+.3f*macro::analyticRandom(seed,gx,gz,2)-phase[1])*.1f};
    };
    const auto composite=grainCentre(15,5),grain=grainCentre(5,15);
    const float paintWeight=128.f/255.f;
    const float weight=contrast?(paintWeight*4.f)/(1.f-paintWeight+paintWeight*4.f):paintWeight;
    const float mixed=(paint||contrast)?float(std::exp2(-.5)*(.02*(1-weight)+.04*weight)):0.f;
    add({.5f,1,.5f,2},{0,-1,0,0},variant==TerrainRayFixtureVariant::BadHeightOffset?1.f:.96f);
    add({.01f,1,.5f,2},{0,-1,0,0},1.f); // categorical boundary
    add({composite.x,1,composite.y,.99f},{0,-1,0,0},.95f);
    add({composite.x,1,composite.y,.99f},{0,-1,0,1.f},.97f); // ordinary overlap wins
    add({grain.x,1,grain.y,.99f},{0,-1,0,0},.96f);
    add({1.5f,1,1.5f,2},{0,-1,0,0},1.f-mixed);
    add({.9f,.8f,1.5f,2},{.6f,-.8f,0,0},1.f-mixed/.8f);
    add({2.5f,1,.5f,2},{0,-1,0,0},.96f);
    add({.5f,-1,.5f,2},{0,1,0,0},1.f); // backside base
    add({5.2f,1,.2f,.98f},{0,-1,0,0},.96f); // ALR2 model row inside ALR3
    add({7.2f,1,.2f,2},{0,-1,0,0},2.f); // alpha row inside ALR3
    return out;
}
} // namespace aiverse::render::test
