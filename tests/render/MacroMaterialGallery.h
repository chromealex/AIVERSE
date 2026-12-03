#pragma once
// Test-only, deterministic material swatches for the production MACRO
// renderer. No external assets, genre code, new runtime material schema,
// mesh amplification or engine-side procedural texture dependency.
#include "MacroRendererTestScene.h"
#include "engine/render/MacroAppearanceShared.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

namespace aiverse::render::macro_fixture {
constexpr int gallerySide=64;
constexpr float galleryMetres=.08f;
enum class GalleryKind : uint8_t { Sand, Stone, Concrete, Rust, Wood };
struct GalleryMaterial {
    GalleryKind kind;
    const char* name;
    uint32_t seed;
    float3 dark,light; // sRGB source texture colours, not linear factors
    float relief,cell,diameterMin,diameterMax,grainHeight,aspect,density;
    float rough,metal,colourStrength,chroma,colourScale;
    bool granular;
};
inline constexpr std::array<GalleryMaterial,5> galleryMaterials{{
    {GalleryKind::Sand,"sand",0x6ab341u,{.39f,.29f,.19f},{.79f,.68f,.48f},
        .00035f,.00043f,.00014f,.00039f,.00018f,.48f,.94f,.87f,0.f,.67f,.25f,.0015f,true},
    {GalleryKind::Stone,"stone",0x48a31u,{.24f,.27f,.30f},{.61f,.62f,.60f},
        .0014f,.001f,.00028f,.00085f,.00035f,.4f,.8f,.8f,0.f,.38f,.12f,.004f,false},
    {GalleryKind::Concrete,"concrete",0x99a17u,{.31f,.30f,.27f},{.70f,.68f,.63f},
        .0009f,.0012f,.00030f,.00105f,.00048f,.48f,.73f,.91f,0.f,.60f,.18f,.003f,true},
    {GalleryKind::Rust,"rust",0x739ab1u,{.17f,.075f,.036f},{.70f,.30f,.10f},
        .00055f,.00064f,.00018f,.00059f,.00027f,.42f,.67f,.73f,0.f,.72f,.42f,.002f,true},
    {GalleryKind::Wood,"wood",0x6428a1u,{.22f,.095f,.035f},{.69f,.43f,.20f},
        .0006f,.0006f,.00018f,.00053f,.00024f,.4f,.75f,.63f,0.f,.29f,.12f,.0012f,false},
}};

inline double galleryNoise(uint32_t seed,double u,double v,int nx,int ny) {
    const double x=u*nx,y=v*ny;
    const int ix=int(std::floor(x)),iy=int(std::floor(y));
    double tx=x-ix,ty=y-iy;tx=tx*tx*(3.-2.*tx);ty=ty*ty*(3.-2.*ty);
    const auto sample=[&](int a,int b){
        a=(a%nx+nx)%nx;b=(b%ny+ny)%ny;
        return double(macro::appearanceLatticeHash(seed,uint32_t(a),uint32_t(b),0u)>>8)/16777215.;
    };
    return std::lerp(std::lerp(sample(ix,iy),sample(ix+1,iy),tx),
                     std::lerp(sample(ix,iy+1),sample(ix+1,iy+1),tx),ty);
}
struct GallerySample {double height=0,colour=0,roughness=0;};
inline GallerySample gallerySample(const GalleryMaterial& p,double u,double v){
    constexpr double tau=6.283185307179586;
    const double low=galleryNoise(p.seed,u,v,3,3);
    const double mid=galleryNoise(p.seed^0x93f1u,u,v,9,7);
    const double high=galleryNoise(p.seed^0x15b7u,u,v,23,21);
    double h=0,c=0,r=0;
    switch(p.kind){
    case GalleryKind::Sand:{
        const double ripple=.5+.5*std::sin(tau*(3*v+.7*low));
        h=.35*ripple+.38*mid+.27*high;
        c=.42*low+.24*mid+.34*high;r=.9+.1*high;
        break;}
    case GalleryKind::Stone:{
        const double vein=std::pow(std::abs(std::sin(tau*(2*u+v+.47*low+.18*mid))),.45);
        h=.42*low+.28*mid+.18*high+.12*vein;
        c=.38*low+.31*mid+.13*high+.18*vein;r=.72+.27*high;
        break;}
    case GalleryKind::Concrete:{
        const double pits=std::pow(std::clamp(1.-high,0.,1.),4.);
        h=.5*mid+.25*low+.25*(1.-pits);
        c=.43*mid+.35*high+.22*low;r=.9+.1*pits;
        break;}
    case GalleryKind::Rust:{
        const double pits=std::pow(std::clamp(1.-mid*high,0.,1.),3.);
        h=.25*low+.4*high+.35*(1.-pits);
        c=.22*low+.46*mid+.32*high;r=.65+.35*high;
        break;}
    case GalleryKind::Wood:{
        // Along-U fibres, warped by a slower periodic field; no round
        // grains on this anisotropic continuous relief material.
        const double phase=18*v+1.3*galleryNoise(p.seed^19u,u,v,3,6);
        const double rings=.5+.5*std::sin(tau*phase);
        const double fibres=galleryNoise(p.seed^0xabcdu,u,v,4,29);
        h=.48*rings+.4*fibres+.12*low;
        c=.52*rings+.32*fibres+.16*low;r=.54+.42*fibres;
        break;}
    }
    return {double(p.relief)*.65*(2*h-1),std::clamp(c,0.,1.),
            std::clamp(double(p.rough)*r,.12,1.)};
}
inline uint8_t galleryByte(double x){
    return uint8_t(std::lround(255.*std::clamp(x,0.,1.)));
}
inline std::unique_ptr<Model> makeGallerySwatch(const GalleryMaterial& p){
    auto model=std::make_unique<Model>();
    model->path=std::string("macro-gallery-")+p.name;
    model->batching.autoLod=false;
    model->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
    Image normal,albedo,mr;
    normal.name=std::string(p.name)+"-normal.png";
    albedo.name=std::string(p.name)+"-albedo.png";
    mr.name=std::string(p.name)+"-metal-rough.png";
    for(auto* image:{&normal,&albedo,&mr}){
        image->width=image->height=gallerySide;image->repeat=true;
        image->rgba.reserve(size_t(gallerySide)*gallerySide*4);
    }
    constexpr double du=1./gallerySide;
    for(int y=0;y<gallerySide;++y)for(int x=0;x<gallerySide;++x){
        const double u=(x+.5)*du,v=(y+.5)*du;
        const auto s=gallerySample(p,u,v);
        const double dx=(gallerySample(p,u+du,v).height-gallerySample(p,u-du,v).height)/(2*du*galleryMetres);
        const double dy=(gallerySample(p,u,v+du).height-gallerySample(p,u,v-du).height)/(2*du*galleryMetres);
        const double inv=1./std::sqrt(1.+dx*dx+dy*dy);
        normal.rgba.insert(normal.rgba.end(),{galleryByte(.5-.5*dx*inv),
            galleryByte(.5-.5*dy*inv),galleryByte(.5+.5*inv),255});
        const auto mix=[&](float a,float b){return galleryByte(std::lerp(double(a),double(b),s.colour));};
        albedo.rgba.insert(albedo.rgba.end(),{mix(p.dark.x,p.light.x),mix(p.dark.y,p.light.y),
            mix(p.dark.z,p.light.z),255});
        mr.rgba.insert(mr.rgba.end(),{255,galleryByte(s.roughness),galleryByte(p.metal),255});
    }
    normal.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::move(normal.rgba));
    model->images.push_back(std::move(normal));
    model->images.push_back(std::move(albedo));
    model->images.push_back(std::move(mr));
    Material material;material.name=p.name;material.normalTex=0;material.baseTex=1;material.mrTex=2;
    material.baseColor={1,1,1,1};material.roughness=1.f;material.metallic=1.f;
    material.doubleSided=true;material.castShadow=false;material.receiveShadow=false;
    auto& profile=material.macro;
    profile.mode=p.granular?macro::MaterialMode::Granular:macro::MaterialMode::Normal;
    profile.maxDetail=p.granular?3:2;
    profile.tileMetresU=profile.tileMetresV=galleryMetres;profile.maxDisplacementMetres=p.relief;
    profile.grain.seed=p.seed;profile.grain.cellMetres=p.cell;
    profile.grain.minDiameter=p.diameterMin;profile.grain.maxDiameter=p.diameterMax;
    profile.grain.maxHeight=p.grainHeight;profile.grain.minAspect=p.aspect;profile.density=p.density;
    profile.appearance.strength=p.colourStrength;profile.appearance.chroma=p.chroma;
    profile.appearance.firstScaleMetres=p.colourScale;profile.appearance.grainTint=.65f;
    profile.appearance.grainMix=.8f;
    if(p.kind==GalleryKind::Wood)profile.appearance.pattern=macro::AppearancePattern::FibresV;
    if(!aiverse::render::macro::validMaterialProfile(profile))throw std::logic_error("gallery metric profile");
    model->materials.push_back(material);
    MeshDef mesh;mesh.name=std::string(p.name)+" metric swatch";
    constexpr float half=galleryMetres*.5f;
    addQuad(*model,mesh,-half,half,-half,half,0,0);
    mesh.boundsMin={-half,-half,0};mesh.boundsMax={half,half,0};
    model->meshes.push_back(std::move(mesh));Node n;n.mesh=0;model->nodes.push_back(n);
    model->finalize();return model;
}
} // namespace aiverse::render::macro_fixture
