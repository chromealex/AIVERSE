#pragma once
// NEREID spectral sea, the picture: from orbit down to ripples of a centimetre and from under the water, on a plane or a planet.
//
//   surface   a round grid that goes with the eye, finer towards it, moved by the waves of NereidSeaWaves.h
//   shore     where the ground lies below the sea there is water, to the pixel at any distance. The bed is seen through the
//             water: bent, absorbed colour by colour, with the light the waves gather on it
//   light     mirror of the sky as it stands, glitter of the star from the slopes too small to see (Cox & Munk 1954, Bruneton
//             et al. 2010), the colour of the water below, foam where the surface folds and in the surf
//   below     the same surface seen from under it with the round window of the sky, the water between the eye and what it sees
//
// It knows no scene and no game. The host gives the air, the way its depth is stored, heights of the ground for the shoal
// (SeaHost) and once a frame the eye, the lens and the pictures of the ground (SeaFrame). NereidSeaScene.h is the host of a
// Renderer3D scene. Presentation only.
#include "NereidSeaFloor.h"
#include "NereidSeaWaves.h"
#include "engine/render/shaders/generated/sea_foam.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <memory>

namespace nemi::render::nereidsea {

/// The programs of a host: a file like engine/render/shaders/sea_scene.fdg with the air of that host in it, and its space where it has one
/// (sea_space.fdg). Things that swim in the sea use sea_light.fdg and sea_lens.fdg for the same light, and NereidSea::bind().
struct SeaShaders {
    Text surface,dim,haze,sky;
    int airTextures=0;                      // of the air: in the programs of the picture they come after the eight of the sea, in `sky` they are the first
    /// true (feature `sees`): SeaFrame::sheet is the picture of the scene without the sea, in its own light. false: a sheet of the ground, colour and
    /// height over the sea (6e4: nothing there), which works at any distance.
    bool sees=false;
};

struct SeaHost {
    SeaShaders shaders;
    /// Gives the air its block, number 2, and its textures from slot `first` on.
    std::function<void(gfx::Device&,int first)> bindAir;
    /// Height of the ground over the radius at a unit direction, seen in steps of so many metres. May change while tiles
    /// arrive. Without it the depth is taken from the pictures: no shoal in the waves themselves.
    std::function<double(Vec direction,double step)> heights;
    /// Share of the water under ice, 0..1, round a unit direction, over a kilometre or so; may be missing, may change. Ice takes the waves
    /// away: they die out some hundred metres behind its edge, and between floes the wind has no water to run over.
    std::function<double(Vec direction)> ice;
};

/// sight: metres until an eye in the water sees nothing any more, above 0; color: of deep water from above, linear reflectance at 620, 545 and 465 nm.
struct SeaWater { double sight=0; float color[3]{}; };

struct SeaFrame {
    Vec eye;                                // metres from the centre, body axes
    Vec x,y,z;                              // axes of the lens in the body's; z points back
    float wide[4]{1,1,0,0};                 // half width and height of the view at one metre, shift of its middle
    mat4 clip;                              // place() of metres from the eye, body axes, to clip
    double zNear=.1,zFar=1000,unit=1;       // of the depth, in units; metres in one
    Vec sun{0,1,0};                         // unit
    double lightKey=0;                      // another number: the light of the air has changed
    double seconds=0;
    int width=1,height=1;
    double reach=0;                         // metres the surface goes on; 0: to behind the horizon
    bool rowsDown=false;                    // pictures of the scene stand on their head (DeviceInfo::renderTargetFlipY)
    gfx::TextureHandle depth,sheet,marks;   // marks, r: small ice, g: silt, if its shaders have the feature `murk`, a: 0 where a body floats (it has walls, no bed); may be missing, as the sheet
    static SeaFrame of(const mat4& view,const mat4& proj);
};
/// Lens of a scene whose axes are the body's.
inline SeaFrame SeaFrame::of(const mat4& v,const mat4& p) {
    SeaFrame f;const auto row=[&](int i){return Vec{v.at(i,0),v.at(i,1),v.at(i,2)};};
    f.x=row(0);f.y=row(1);f.z=row(2);
    f.wide[0]=1/p.at(0,0);f.wide[1]=1/p.at(1,1);f.wide[2]=-p.at(0,2);f.wide[3]=-p.at(1,2);
    mat4 turn=v;turn.at(0,3)=turn.at(1,3)=turn.at(2,3)=0;f.clip=p*turn;
    return f;
}

class NereidSea final {
public:
    /// phone: half the points of a wave band and half the sectors of the grid.
    bool init(gfx::Device& dev,SeaHost host,bool phone=false) {
        host_=std::move(host);phone_=phone;floor_=std::make_unique<SeaFloor>(host_.heights,host_.ice);
        if (!waves_.init(dev,phone_ ? 128 : 256)) { error_=waves_.error(); return false; }
        gfx::TextureDesc d; d.width=kCells*kLevels; d.height=kCells; d.format=gfx::PixelFormat::RGBA32F; d.filter=gfx::Filter::Nearest; d.label="sea bed"; bed_=dev.createTexture(d);
        d={}; d.width=64; d.height=32; d.mipLevels=5; d.format=gfx::PixelFormat::RGBA16F; d.renderTarget=true; d.label="sea sky"; sky_=dev.createTexture(d);
        d={}; d.width=d.height=512; d.mipLevels=9; d.format=gfx::PixelFormat::RGBA8; d.renderTarget=true; d.repeat=true; d.label="sea foam"; foam_=dev.createTexture(d);
        const std::uint8_t none[4]={0,0,0,255}; d={}; d.width=d.height=1; d.data=none; none_=dev.createTexture(d);
        std::vector<std::uint16_t> k; k.reserve(std::size_t(kRings)*kBlock*6);
        for (int r=0;r<kRings;++r) for (int s=0;s<kBlock;++s) { const int a=r*(kBlock+1)+s, b=a+kBlock+1; for (int i:{a,a+1,b+1,a,b+1,b}) k.push_back(std::uint16_t(i)); }
        gfx::BufferDesc b; b.type=gfx::BufferType::Index; b.size=k.size()*2; b.data=k.data(); b.label="sea grid"; grid_=dev.createBuffer(b);

        const auto& own=host_.shaders;
        gfx::ShaderDesc s; s.glslVertex=own.surface.vertex; s.glslFragment=own.surface.fragment; s.msl=own.surface.metal; s.textureSlots=textures(); s.uniformSlots=4; s.label="sea"; shader_=dev.createShader(s);
        if (!shader_.valid()) { error_="sea: "+dev.lastError(); return false; }
        gfx::PipelineDesc p; p.shader=shader_; p.indexType=gfx::IndexType::UInt16; p.cull=gfx::CullMode::None; p.blend=gfx::BlendMode::Premultiplied; p.label="sea"; pipeline_=dev.createPipeline(p);
        const std::vector<gfx::PixelFormat> scene{gfx::PixelFormat::RGBA8};           // the RHI fits it to the pass
        const auto over=[&](Text text, gfx::BlendMode blend) { return Program::Desc{text,textures(),4,scene,blend}; };
        if (!pipeline_.valid() || !drawSky_.init(dev,"sea sky",{own.sky,own.airTextures,3}) || !drawFoam_.init(dev,"sea foam",{NEMI_SEA_TEXT(sea_foam),0,1,{gfx::PixelFormat::RGBA8}}) ||
            !dim_.init(dev,"sea dims",over(own.dim,gfx::BlendMode::Multiply)) || !haze_.init(dev,"sea haze",over(own.haze,gfx::BlendMode::Additive))) {
            error_=drawSky_.error()+drawFoam_.error()+dim_.error()+haze_.error()+dev.lastError(); return false; }
        return true;
    }
    void set(const SeaModel& m){if(m==model_&&set_)return;set_=true;model_=m;waves_.set(m);if(floor_)floor_->forget();skyFor_=-9;}
    void instant(bool on){instant_=on;}                 // everything at once, for stills
    void setWaveInterval(int frames){waves_.setInterval(frames);}

    /// Metres the surface stands over the still sea at a place (from the body's centre); for the eye and for what floats.
    double heightAt(Vec place) const { return waves_.height(place,-bedAt(place),openAt(place)); }
    /// 1 where the waves of an open sea come, near 0 in a pond: how far the wind has run over water to get here.
    double open(Vec place) const { return openAt(place); }
    /// Height of the bed over the still sea at a place, as far as the shoal knows it.
    double bed(Vec place) const { return bedAt(place); }
    bool under() const { return under_; }
    bool shown() const { return shown_&&foamy_; }
    bool ready() const { return foamy_; }
    /// Water over the eye, m; daylight lost per metre of depth and light lost per metre of a ray, at 620, 545 and 465 nm.
    double depth() const { return over_; }
    /// 0 the sea as it is, 1 water made thin and lit from above, to see a whole wreck in it. A drawing: say so beside the picture.
    void thin(double k) { thin_=std::clamp(k,0.,1.); }
    /// What the water round the eye was measured to be: silt, algae and peat take the sight and give it their colour. For the eye in it; seen from above the
    /// water is what the marks say. Without a sight the rule of the latitudes stands.
    void water(const SeaWater& w) { water_=w; }
    /// The depth whose light is drawn: depth(), less where the water is thin.
    double litDepth() const { return u_.kd.w; }
    Vec lossDown() const { return {u_.kd.x,u_.kd.y,u_.kd.z}; }
    Vec lossAlong() const { return {u_.lost.x,u_.lost.y,u_.lost.z}; }
    const SeaModel& model() const { return model_; }
    const std::string& error() const { return error_; }

    /// The texture slots of the sea and its air: whoever is drawn in the water of this sea after it has its own ones from here on.
    int textures() const { return kOwn+host_.shaders.airTextures; }
    /// The blocks 0 to 3 and the textures for the modules sea_*.fdg. Between prepare() and the end of the frame, while shown().
    void bind(gfx::Device& dev,const SeaFrame& f) const {
        waves_.bind(dev,0); dev.setTexture(2,bed_); dev.setTexture(3,sky_); dev.setTexture(4,foam_);
        dev.setTexture(5,f.depth); dev.setTexture(6,f.sheet.valid() ? f.sheet : none_); dev.setTexture(7,f.marks.valid() ? f.marks : none_);
        bindAir(dev,kOwn); dev.setUniforms(0,&u_,sizeof(u_)); dev.setUniforms(3,bedAt_,sizeof(bedAt_));
    }

    /// Once a frame, outside any pass. The pictures of `f` need not be there yet: setPictures().
    void prepare(gfx::Device& dev,const SeaFrame& f) {
        shown_=false; if (!pipeline_.valid()) return;
        const double level=model_.radius+model_.level, high=model_.high(f.eye);
        if (high>level*400) return;
        if (!foamy_) foamy_=foam(dev);
        waves_.settle(dev,f.eye,instant_); survey(dev,f.eye,high);
        // Far from any shore there is no water to move or to draw: the widest level reaches past the horizon of a kilometre.
        if (high>1000 || high<0 || instant_) dry_=false;
        else if (++count_%16==0) dry_=floor_->dry();
        if (dry_) { under_=false; over_=0; return; }
        waves_.prepare(dev,f.eye,std::fabs(high),f.seconds,instant_);
        aside_=0; const double wave=std::fabs(high)<30 ? waves_.height(f.eye,-bedAt(f.eye),openAt(f.eye),&aside_) : 0;
        under_=high<wave;
        look(f,high,wave);
        sky(dev,f);
        shown_=true;
    }
    /// In the pass of the scene, after what is opaque.
    void draw(gfx::Device& dev,const SeaFrame& f) {
        if (!shown()||!f.depth.valid()) return;
        u_.more.x=f.sheet.valid()||host_.shaders.sees ? 1.f : 0.f; u_.more.y=f.marks.valid() ? 1.f : 0.f;
        if (under_) for (const Program* p:{&dim_,&haze_}) { p->use(dev); bind(dev,f); dev.draw(3); }
        if (under_ && thin_<=0 && over_>1200) return;      // no light of the surface comes down here
        dev.setPipeline(pipeline_); bind(dev,f); dev.setIndexBuffer(grid_);
        dev.drawIndexed(std::uint32_t(rings_*kBlock*6),0,0,std::uint32_t(drawn_));
    }
    std::uint32_t triangles() const { return shown_ ? std::uint32_t(rings_*kBlock*2*drawn_) : 0; }
    void shutdown(gfx::Device& dev) {
        waves_.shutdown(dev); drop(dev,bed_); drop(dev,sky_); drop(dev,foam_); drop(dev,none_);
        if (grid_.valid()) dev.destroyBuffer(grid_);
        if (pipeline_.valid()) dev.destroyPipeline(pipeline_);
        if (shader_.valid()) dev.destroyShader(shader_);
        grid_={}; pipeline_={}; shader_={}; drawSky_.shutdown(dev); drawFoam_.shutdown(dev); dim_.shutdown(dev); haze_.shutdown(dev);
    }

private:
    static constexpr int kCells=SeaFloor::kCells, kLevels=SeaFloor::kLevels, kBlock=32, kRings=1200;       // the grid by blocks of sectors
    void survey(gfx::Device& dev, Vec eye, double high) {
        const unsigned fresh=floor_->survey({waves_.origin(),waves_.east(),waves_.north(),model_.radius,model_.level,model_.flat},eye,high,instant_);
        for (int k=0;k<kLevels;++k) if (fresh>>k&1u) {
            sent_.resize(std::size_t(kCells)*kCells*4); floor_->rows(k,sent_);
            gfx::TextureUploadDesc u; u.x=k*kCells; u.width=u.height=kCells; u.rowPitchBytes=kCells*16; u.slicePitchBytes=kCells*kCells*16; u.data=sent_.data(); dev.updateTextureRegion(bed_,u);
        }
    }
    double openAt(Vec place) const { return floor_ ? floor_->open(dot(place,waves_.east()),dot(place,waves_.north())) : 1; }
    double bedAt(Vec place) const { return floor_ ? floor_->height(dot(place,waves_.east()),dot(place,waves_.north())) : -4000; }

    void look(const SeaFrame& f, double high, double wave) {
        SeaLook v; v.zNear=f.zNear; v.zFar=f.zFar; v.unit=f.unit; v.reach=f.reach; v.high=high; v.wave=wave; v.aside=aside_; v.bed=bedAt(f.eye); v.sea=model_.radius+model_.level;
        v.clarity=model_.clarity; v.thin=thin_; v.sight=water_.sight; v.unsure=floor_->unsure(); v.width=f.width; v.height=f.height;
        v.phone=phone_; v.flat=model_.flat; v.rowsDown=f.rowsDown; v.heights=bool(host_.heights); v.under=under_; v.windy=waves_.windy();
        std::copy(f.clip.m,f.clip.m+16,u_.clip);
        const SeaGrid g=v.fill({f.eye,f.x,f.y,f.z,f.sun,waves_.east(),waves_.north()},f.wide,water_.color,u_.clip,&bedAt_[0].x);
        rings_=g.rings; drawn_=g.drawn; over_=g.over; sunHigh_=g.sun; skyAt_=g.skyAt; skyKey_=g.sky;
    }
    // The sky around the eye: azimuth from the star across, height up; coarser levels for rougher water.
    void sky(gfx::Device& dev, const SeaFrame& f) {
        const double key=skyKey_+f.lightKey;
        if (key==skyFor_) return;
        for (int l=0;l<5;++l) {
            if (!openTargets(dev,{sky_},l)) return;
            drawSky_.use(dev); bindAir(dev,0); const float u[4]={float(sunHigh_),float(skyAt_),float(64>>l),float(32>>l)}; dev.setUniforms(1,u,sizeof(u)); dev.draw(3); dev.endPass();
        }
        skyFor_=key;
    }
    bool foam(gfx::Device& dev) {
        for (int l=0;l<9;++l) { if (!openTargets(dev,{foam_},l)) return false; drawFoam_.use(dev); const float u[4]={float(512>>l),float(std::min(1<<l,8)),0,0}; dev.setUniforms(0,u,sizeof(u)); dev.draw(3); dev.endPass(); }
        return true;
    }

    void bindAir(gfx::Device& dev,int first) const { if (host_.bindAir) host_.bindAir(dev,first); }

    std::vector<float> sent_;
    struct { float clip[16]; float lens[4]; float4 x, y, z, depth, up, a, b, sun, grid, size, kd, lost, more, rows, tint; } u_{};       // sea_lens.fdg has it as Lens
    float4 bedAt_[kLevels]{};
    static constexpr int kOwn=8;
    SeaHost host_; bool phone_=false, instant_=false, shown_=false, foamy_=false, under_=false, set_=false; double aside_=0;
    int rings_=8, drawn_=0, count_=0; double skyFor_=-9, skyAt_=0, skyKey_=0, sunHigh_=0, thin_=0, over_=0; SeaWater water_; bool dry_=false;      // no water up to the horizon
    SeaModel model_; SeaWaves waves_; std::unique_ptr<SeaFloor> floor_;
    gfx::TextureHandle bed_, sky_, foam_, none_; gfx::BufferHandle grid_; gfx::ShaderHandle shader_; gfx::PipelineHandle pipeline_;
    Program drawSky_, drawFoam_, dim_, haze_; std::string error_;
};

} // namespace nemi::render::nereidsea
