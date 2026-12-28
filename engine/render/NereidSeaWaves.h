#pragma once
// NEREID spectral sea, the moving surface: wind waves and swell (Elfouhaily et al. 1997) under any gravity, summed by an FFT
// in five bands of wavelength from 2.3 km to 1 cm. Every band moves all the time; a band shows as soon as its waves are wider
// than a pixel, until then the light sees it as roughness. So coming closer only adds, on a plane and on a planet.
//
// A shader that needs the surface uses engine/render/shaders/sea_waves.fdg, with the two array sheets and the block U1 that bind() gives.
// The transform is engine/render/shaders/sea_transform.fdg.
//
// The RHI draws into RGBA16F only, so every band is scaled to a few units before the transform and back after it: a half
// float then keeps slopes to a thousandth. The levels of the sheets are drawn, the RHI makes none for RGBA16F.
// GPU-TWIN: the transform runs on the GPU only; the CPU sums the largest of the same waves (NereidSeaHeight.h).
#include "NereidSeaGpu.h"
#include "NereidSeaSpectrum.h"
#include "engine/render/shaders/generated/sea_transform.h"
#include <array>
#include <bit>
#include <cstdint>

namespace nemi::render::nereidsea {

struct SeaModel {
    double radius=6371000;              // of the body, m; a plane is a body of 1e9 m (SeaModel::plane)
    double level=0;                     // of the sea above the radius, m
    double gravity=9.81;
    double windMS=7;                    // mean wind over the sea; 0: a mirror
    double swell=1;                     // share of the swell a storm far away has sent
    bool ownWind=false;                 // false: trade winds, westerlies and polar winds by latitude
    double heading=0;                   // where ownWind blows to, radians from east() to north()
    double dayHours=24;                 // slow or locked planets have one wind cell to the pole
    bool locked=false;
    double clarity=-1;                  // of the water: 0 green coast, 1 blue ocean; below 0 by latitude and depth
    uint32_t seed=1;
    bool flat=false;                    // a plane: x and z of a place are metres of the world, y=radius at the still sea
    static SeaModel plane(){SeaModel m;m.radius=1e9;m.flat=m.ownWind=true;return m;}
    /// Up at a place and its height over the radius.
    Vec up(Vec eye)const{return flat?Vec{0,1,0}:normalize(eye);}
    double high(Vec eye)const{return (flat?eye.y:length(eye))-radius-level;}
    bool operator==(const SeaModel&)const=default;
};

class SeaWaves {
public:
    static constexpr int kBands=kSeaBands,kTextures=2;
    static constexpr const double (&kLong)[kBands]=kSeaLong,(&kTurn)[kBands]=kSeaTurn;
    static constexpr double kShoal[kBands]={3.2,1.3,.35,.10,.03};
    static constexpr double kLoop=kSeaLoop;
    static constexpr double kBeach=.035;                // slope of a beach, for the pace of the surf: a gentler one packs the fronts too close on the usual sand

    /// side: points of a band, a power of two. 256; 128 for a phone.
    bool init(gfx::Device& dev,int side) {
        n_=side;levels_=0;for(int k=n_;k>1;k>>=1)++levels_;
        const auto wide=[&](const char* label,bool smooth,int less=1) {
            gfx::TextureDesc d;d.width=n_/less*kBands;d.height=n_/less;d.format=gfx::PixelFormat::RGBA16F;d.renderTarget=true;d.label=label;
            d.filter=smooth?gfx::Filter::Linear:gfx::Filter::Nearest;return dev.createTexture(d);};
        for(auto& t:step_)t=wide("sea transform",false);
        for(auto& t:flat_)t=wide("sea bands",true);
        for(auto& t:small_)t=wide("sea bands, an eighth",true,kSmall);
        for(auto& t:sheet_) {
            gfx::TextureDesc d;d.dimension=gfx::TextureDimension::Texture2DArray;d.width=d.height=n_;d.arrayLayers=kBands;d.mipLevels=levels_;
            d.format=gfx::PixelFormat::RGBA16F;d.renderTarget=true;d.repeat=true;d.label="sea sheet";t=dev.createTexture(d);
        }
        for(size_t i=0;i<2;++i) {
            gfx::TextureViewDesc v;v.dimension=gfx::TextureDimension::Texture2DArray;v.mipLevelCount=levels_;v.arrayLayerCount=kBands;
            view_[i]=dev.createTextureView(sheet_[i],v);
        }
        gfx::SamplerDesc s;s.addressU=s.addressV=gfx::SamplerAddressMode::Repeat;s.maxAnisotropy=n_>128?8.f:4.f;sampler_=dev.createSampler(s);
        const std::vector<gfx::PixelFormat> two(2,gfx::PixelFormat::RGBA16F),four(4,gfx::PixelFormat::RGBA16F);
        return step_[3].valid()&&flat_[3].valid()&&small_[1].valid()&&sheet_[1].valid()&&moment_.init(dev,"sea moment",{NEMI_SEA_TEXT(sea_transform::moment),1,1,two})&&
               turn_.init(dev,"sea transform",{NEMI_SEA_TEXT(sea_transform::turn),2,1,two})&&band_.init(dev,"sea band",{NEMI_SEA_TEXT(sea_transform::band),3,1,two})&&
               level_.init(dev,"sea levels",{NEMI_SEA_TEXT(sea_transform::level_two),2,1,four})&&last_level_.init(dev,"sea level",{NEMI_SEA_TEXT(sea_transform::level_one),2,1,two})&&
               shrink_.init(dev,"sea bands, an eighth",{NEMI_SEA_TEXT(sea_transform::shrink),2,1,two});
    }
    /// Other wind or swell over the same sea comes as another belt of wind does (settle()); another sea is there at once.
    void set(const SeaModel& m) {
        if(key_>=0&&m==model_)return;
        const bool same=m.radius==model_.radius&&m.level==model_.level&&m.gravity==model_.gravity&&m.flat==model_.flat&&m.seed==model_.seed&&(m.windMS>0)==windy();
        if(!same){key_=-1;at_={};}
        model_=m;stale_=true;
    }
    const SeaModel& model()const{return model_;}
    bool windy()const{return model_.windMS>0;}
    /// Share of the frames that move the water: 2 on a phone. Between them the surface stands for one frame.
    void setInterval(int frames){interval_=std::max(frames,1);}

    /// Once a frame: where the waves are counted from. It moves only when the eye has gone a long way: they are too small to see then.
    /// In another belt of wind the sea stays as it was for some twenty frames, until the waves of the new wind are worked out;
    /// place, wind and heights then change together. whole: all in this frame, as for the first sea and for stills.
    void settle(gfx::Device& dev,Vec eye,bool whole=false) {
        settled_=true;
        const Vec up=model_.up(eye);
        if(!stale_&&length(at_)>.5&&dot(up,at_)>.985){next_.stop();return;}
        const SeaWind wind=windAt(up);whole|=key_<0;
        if(key_<0||differs(wind,wind_)) {
            // A wind that goes on changing does not begin the work anew, or it would never come to an end.
            if(!next_.busy()||(whole&&differs(wind,next_.wind())))next_.begin(wind,n_);
            if(!next_.step(whole))return;
            take(dev);
        }
        next_.stop();place(up);stale_=differs(wind,wind_);
    }
    /// The waves of another wind are being worked out.
    bool settling()const{return next_.busy();}
    /// Once a frame, outside any pass; eye in metres from the centre, body axes. instant: foam as after a while, for stills.
    void prepare(gfx::Device& dev,Vec eye,double altitude,double seconds,bool instant) {
        if(!settled_)settle(dev,eye,instant);
        settled_=false;
        const double t=std::fmod(seconds,kLoop);
        if(fresh_) {
            for(int i=instant?14:6;i>0;--i)run(dev,t-i*.22,.22);
            run(dev,t,.22);fresh_=false;last_=seconds;waited_=0;
        }else if(altitude<7e4&&seconds!=last_&&++waited_>=interval_) {
            run(dev,t,std::clamp(seconds-last_,0.0,.25));last_=seconds;waited_=0;
        }
        fill(eye,std::fmod(last_,kLoop));
    }
    void bind(gfx::Device& dev,int first)const {
        for(int i=0;i<2;++i)if(!sampler_.valid()||!view_[size_t(i)].valid()||!dev.bindTextureView(first+i,view_[size_t(i)],sampler_))dev.setTexture(first+i,sheet_[size_t(i)]);
        dev.setUniforms(1,&u_,sizeof(u_));
    }
    /// Height of the surface over a place, metres above the still sea: the largest waves, summed here. depth: of the water there.
    /// aside: how far, metres, the waves have carried the water that stands here from its place on the still sea.
    double height(Vec place,double depth,double open=1,double* aside=nullptr)const {
        if(aside)*aside=0;
        if(!windy()||depth<=0)return 0;
        const double e=dot(place,east_),n=dot(place,north_),t=std::fmod(last_,kLoop);
        double qe=e,qn=n,up=0;
        for(int pass=0;pass<3;++pass) {                 // the point of the still sea that has come to stand here
            double de=0,dn=0;up=0;
            for(size_t b=0;b<big_.size();++b) {
                const double shoal=(1-std::exp(-depth/kShoal[b]))*open;
                const WaveSum s=sumWaves(big_[b],pass<2?big_[b].near:big_[b].size(),qe,qn,t);
                de+=s.east*shoal;dn+=s.north*shoal;up+=s.up*shoal;
            }
            if(pass<2){qe=e-de;qn=n-dn;}
            else if(aside)*aside=std::hypot(de,dn);
        }
        return up;
    }
    Vec origin()const{return at_;}                      // unit; east() and north() are the level axes there
    Vec east()const{return east_;}
    Vec north()const{return north_;}
    std::string error()const{return moment_.error()+turn_.error()+band_.error()+level_.error()+last_level_.error()+shrink_.error();}
    void shutdown(gfx::Device& dev) {
        for(auto& v:view_){if(v.valid())dev.destroyTextureView(v);v={};}
        if(sampler_.valid())dev.destroySampler(sampler_);
        sampler_={};
        for(auto* set:{&step_,&flat_})for(auto& t:*set)drop(dev,t);
        for(auto& t:sheet_)drop(dev,t);
        for(auto& t:small_)drop(dev,t);
        drop(dev,start_);
        for(Program* p:{&moment_,&turn_,&band_,&level_,&last_level_,&shrink_})p->shutdown(dev);
        next_={};key_=-1;at_={};fresh_=stale_=true;settled_=false;
    }

private:
    SeaWind windAt(Vec up)const {
        double blow=model_.heading;
        if(!model_.ownWind) {                           // trade winds, westerlies, polar winds
            const double lat=std::asin(std::clamp(up.y,-1.0,1.0)),a=std::fabs(lat)*180/kPi,side=lat<0?-1:1;
            const bool west=model_.locked||model_.dayHours>200||a<30||a>62;
            blow=(west?kPi:0)+side*(west?.45:.4);
        }
        return {model_.gravity,model_.windMS,model_.swell,blow,model_.seed};
    }
    static bool differs(SeaWind a,const SeaWind& b) {
        const double turn=a.heading-b.heading;a.heading=b.heading;
        return !(a==b)||std::fabs(std::atan2(std::sin(turn),std::cos(turn)))>.3;
    }
    void place(Vec up){at_=up;east_=normalize(std::fabs(up.y)>.9999?Vec{0,0,1}:cross({0,1,0},up));north_=cross(up,east_);}
    void take(gfx::Device& dev) {
        wind_=next_.wind();big_=std::move(next_.big);km_=next_.shortest;rest_=next_.rest;
        std::copy_n(next_.scale,kBands,scale_);std::copy_n(next_.steep,kBands,steep_);
        drop(dev,start_);
        gfx::TextureDesc d;d.width=n_*kBands;d.height=n_;d.format=gfx::PixelFormat::RGBA32F;d.filter=gfx::Filter::Nearest;d.data=next_.start.data();d.label="sea spectrum";start_=dev.createTexture(d);
        key_=1;fresh_=true;
    }

    // One moment of the sea.
    void run(gfx::Device& dev,double t,double dt) {
        struct {float4 band[kBands],more[kBands];float4 at;} m{};
        for(int i=0;i<kBands;++i){m.band[i]={float(kLong[i]),float(std::cos(kTurn[i])),float(std::sin(kTurn[i])),scale_[i]};m.more[i]={steep_[i],0,0,0};}
        m.at={float(t<0?t+kLoop:t),float(model_.gravity),float(km_),float(dt)};
        if(!openTargets(dev,{step_[0],step_[1]}))return;
        moment_.use(dev);dev.setTexture(0,start_);dev.setUniforms(0,&m,sizeof(m));dev.draw(3);dev.endPass();
        size_t a=0;
        for(int down=0;down<2;++down)for(int done=1,by=0;done<n_;done*=by) {
            by=n_/done%4==0&&std::countr_zero(unsigned(n_/done))%2==0?4:2;        // four at a time: half the passes
            if(!openTargets(dev,{step_[2-2*a],step_[3-2*a]}))return;
            const int32_t at[4]={done,down,by,0};
            turn_.use(dev);dev.setTexture(0,step_[2*a]);dev.setTexture(1,step_[2*a+1]);dev.setUniforms(0,at,sizeof(at));dev.draw(3);dev.endPass();
            a=1-a;
        }
        const size_t old=flip_*2;flip_=1-flip_;const size_t now=flip_*2;
        if(!openTargets(dev,{flat_[now],flat_[now+1]}))return;
        band_.use(dev);dev.setTexture(0,step_[2*a]);dev.setTexture(1,step_[2*a+1]);dev.setTexture(2,flat_[old]);
        dev.setUniforms(0,&m,sizeof(m));dev.draw(3);dev.endPass();
        const auto from=[&](const std::array<gfx::TextureHandle,2>& two){dev.setTexture(0,two[0]);dev.setTexture(1,two[1]);};
        const std::array<gfx::TextureHandle,2> full{flat_[now],flat_[now+1]};
        if(!openTargets(dev,{small_[0],small_[1]}))return;
        const int32_t eighth[4]={0,0,kSmallLevel,0};
        shrink_.use(dev);from(full);dev.setUniforms(0,eighth,sizeof(eighth));dev.draw(3);dev.endPass();
        // Two bands at once into the sheets, every level from the finest; the small ones from the eighth.
        for(int l=0;l<levels_;++l)for(int b=0;b<kBands;b+=2) {
            const int c=std::min(b+1,kBands-1);
            gfx::RenderTargetPassDesc d;d.colorCount=b==c?2:4;d.requireLinkedPrograms=true;
            for(int i=0;i<d.colorCount;++i){auto& x=d.colors[size_t(i)];x.texture=sheet_[size_t(i&1)];x.mipLevel=l;x.arrayLayer=i<2?b:c;x.clear=false;}
            const bool little=l>=kSmallLevel;const int32_t at[4]={b,c,little?l-kSmallLevel:l,little?kSmallLevel:0};
            if(!dev.beginRenderTargets(d))return;
            (d.colorCount==4?level_:last_level_).use(dev);from(little?small_:full);dev.setUniforms(0,at,sizeof(at));dev.draw(3);dev.endPass();
        }
    }

    void fill(Vec eye,double t) {
        const double e=dot(eye,east_),n=dot(eye,north_);
        const auto part=[](double x){return float(x-std::floor(x));};
        u_.east=pack(east_,t);u_.north=pack(north_,model_.gravity);u_.state={windy()?1.f:0.f,float(rest_),float(kBeach),0};
        for(int i=0;i<kBands;++i) {
            const double c=std::cos(kTurn[i]),s=std::sin(kTurn[i]),l=kLong[i];
            u_.turn[i]={float(c/l),float(s/l),float(n_/l),float(kShoal[i])};u_.from[i]={part((c*e+s*n)/l),part((c*n-s*e)/l),0,0};
        }
        // Whole numbers that a float holds; past 8 million cells the noise begins anew.
        const auto cell=[](double x){return float(std::remainder(std::floor(x),16777216.));};
        constexpr double wide[8][2]={{1900,900},{430,270},{137,137},{41,41},{71,71},{19,19},{12,12},{6,6}};
        for(int i=0;i<8;++i) {
            const double a=e/wide[i][0],b=n/wide[i][1];
            u_.at[i]={part(a),part(b),0,0};u_.cell[i]={cell(a),cell(b),0,0};
        }
    }

    static constexpr int kSmallLevel=3,kSmall=1<<kSmallLevel;
    int n_=256,levels_=8,key_=-1,interval_=1,waited_=0;size_t flip_=0;bool fresh_=true,settled_=false,stale_=true;
    SeaSpectrum next_;SeaWind wind_;
    double last_=0,km_=370,rest_=0;float scale_[kBands]{},steep_[kBands]{};
    SeaModel model_;Vec at_{},east_{1,0,0},north_{0,1,0};std::array<WaveList,3> big_;
    std::array<gfx::TextureHandle,4> step_{},flat_{};std::array<gfx::TextureHandle,2> sheet_{},small_{};gfx::TextureHandle start_;
    std::array<gfx::TextureViewHandle,2> view_{};gfx::SamplerHandle sampler_;
    Program moment_,turn_,band_,level_,last_level_,shrink_;
    struct {float4 east,north,state,turn[kBands],from[kBands],at[8],cell[8];} u_{};       // the rows of sea_waves.fdg
};

} // namespace nemi::render::nereidsea
