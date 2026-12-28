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
#include "NereidSeaWaves.h"
#include "engine/render/shaders/generated/sea_foam.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <functional>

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
        host_=std::move(host);phone_=phone;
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
    void set(const SeaModel& m){if(m==model_&&set_)return;set_=true;model_=m;waves_.set(m);origin_={};skyFor_=-9;icy_=false;}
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
        else if (++count_%16==0) { dry_=true; for (const auto& l:level_) for (const float h:l.height) if (h<=2) { dry_=false; break; } }
        if (dry_) { under_=false; over_=0; return; }
        waves_.prepare(dev,f.eye,std::fabs(high),f.seconds,instant_);
        aside_=0; const double wave=std::fabs(high)<30 ? waves_.height(f.eye,-bedAt(f.eye),openAt(f.eye),&aside_) : 0;
        under_=high<wave;
        look(f,high,wave);
        sky(dev,f,high);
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
    struct Open { float share=1, east=0, north=0; };                          // of the waves of an open sea; the way to it
    struct Level { std::vector<float> height; std::vector<std::pair<std::int64_t,std::int64_t>> of; std::vector<Open> open, even; std::vector<float> ice; std::int64_t x=0, y=0; int next=0, blown=0, due=0, thawed=0; };
    static constexpr int kNearLevels=2;                                       // of 2 and 8 m: as far as the picture of a beach goes
    static constexpr int kCells=128, kLevels=6, kBlock=32, kRings=1200;       // the bed around the eye: levels of cells 2 m to 2 km; the grid by blocks of sectors
    static constexpr double kFine=2, kHalf=52;                                // metres of the finest cell; cells to the side that are always there
    static constexpr int kAsks=256, kProbes=24;                               // places asked about the ground in a frame where all is known; of these in each near level
    static constexpr int kIcy=4; static constexpr double kCalm=300;            // the finest level that knows the ice; metres of whole ice that leave a third of the waves
    static constexpr float kLand=2.0f;                                         // higher land is the same to the water: a cliff must not end the surf off its foot
    static double cell(int l) { return kFine*double(1<<2*l); }

    // The bed around the eye. Sheets that repeat, so a step of the eye only asks for what is new; all of it is asked again in turn.
    void survey(gfx::Device& dev, Vec eye, double high) {
        const Vec o=waves_.origin(); const bool moved=dot(o,origin_)<.999999999;
        if (moved) { origin_=o; for (auto& l:level_) l={}; }
        if (high>2e5) return;
        const double e=dot(eye,waves_.east()), n=dot(eye,waves_.north());
        const auto began=std::chrono::steady_clock::now(); const auto spent=[&]{ return std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count(); };
        bool late=false; std::array<bool,kLevels> fresh{};
        const auto seen=[&](int k) { return high<=cell(k)*600 || k==kLevels-1; };       // or its cells are too small to be seen from here
        const auto news=[&](int k) { fresh[std::size_t(k)]=true; for (auto& l:level_) l.due=kCells*kCells; };
        const auto ask=[&](int k, std::int64_t i, std::int64_t j, bool exact) {
            auto& l=level_[std::size_t(k)]; const double c=cell(k); const std::size_t at=std::size_t(wrap(j)*kCells+wrap(i));
            const float h=exact || k==kLevels-1 ? sound(double(i)*c,double(j)*c,c) : coarse(k+1,double(i)*c,double(j)*c);
            const auto was=std::exchange(l.of[at],std::pair{i,j}); const bool step=was!=l.of[at];
            // By the water another ground has come than the one learnt here: the levels around the eye are told anew at once, see sweep().
            if (!step && k<kNearLevels && std::fabs(h-l.height[at])>.25f && std::min(h,l.height[at])<4 && std::max(h,l.height[at])>-1.5f && !sweep_[std::size_t(k)]) sweep_[std::size_t(k)]=kCells*kCells;
            if (h!=l.height[at]) { l.height[at]=h; if (step) fresh[std::size_t(k)]=true; else news(k); }
            if (step) { l.due=std::min(l.due+4,kCells*kCells); l.open[at]=l.even[at]=k==kLevels-1 ? Open{} : openOf(k+1,double(i)*c,double(j)*c); if (!l.ice.empty()) l.ice[at]=exact ? frozen(double(i)*c,double(j)*c) : iceNear(double(i)*c,double(j)*c,1e9); } };
        const auto enter=[&](int k) {                                       // what the step of the eye has brought in
            auto& l=level_[std::size_t(k)]; const double c=cell(k);
            const std::int64_t x=std::int64_t(std::floor(e/c))-kCells/2, y=std::int64_t(std::floor(n/c))-kCells/2;
            const bool first=l.height.empty();
            if (first) { l.height.assign(kCells*kCells,0); l.open.assign(kCells*kCells,{1,0,0}); l.even=l.open; l.of.assign(kCells*kCells,{INT64_MIN,0}); if (host_.ice && k>=kIcy) l.ice.assign(kCells*kCells,0); }
            if (l.x==x && l.y==y && !first) return;
            l.x=x; l.y=y;
            for (int j=0;j<kCells;++j) for (int i=0;i<kCells;++i) if (l.of[std::size_t(wrap(y+j)*kCells+wrap(x+i))]!=std::pair{x+i,y+j}) {
                if (!late && !instant_) late=spent()>.004;
                ask(k,x+i,y+j,!late); if (late && k<kNearLevels) sweep_[std::size_t(k)]=kCells*kCells;
            } };
        // The picture of a beach lies on the learnt ground. While part of that is old and part new it stood up between the two as a jagged wall of water, taller than a man, and learnt a
        // few rows a frame that lasted for seconds. So a few places are asked in every frame, and where one has changed all of them, outwards from the eye; until that is
        // done there is no such picture, and the water simply ends at the ground.
        const auto sweep=[&] {
            if (order_.empty()) { order_.resize(kCells*kCells); for (std::size_t i=0;i<order_.size();++i) order_[i]=std::uint16_t(i);
                std::sort(order_.begin(),order_.end(),[](int a, int b) { const auto far=[](int i) { const int x=2*(i%kCells)-kCells+1, y=2*(i/kCells)-kCells+1; return x*x+y*y; }; return far(a)!=far(b) ? far(a)<far(b) : a<b; }); }
            const auto cellAt=[&](int k, int i) { const auto& l=level_[std::size_t(k)]; if (!l.height.empty()) ask(k,l.x+i%kCells,l.y+i/kCells,true); };
            for (int k=0;k<kNearLevels;++k) for (int i=0;i<kProbes;++i) { probe_=(probe_+5167)%(kCells*kCells); cellAt(k,probe_); }
            const auto from=std::chrono::steady_clock::now(); bool on=false; int n=0;
            for (int k=0;k<kNearLevels;++k) for (int& left=sweep_[std::size_t(k)];left>0;) {
                if (n++%32==0 && std::chrono::duration<double>(std::chrono::steady_clock::now()-from).count()>.0025) { on=true; break; }
                cellAt(k,order_[order_.size()-std::size_t(left--)]); }
            const double dt=std::clamp(std::chrono::duration<double>(from-swept_).count(),0.,.1); swept_=from; unsure_=on ? 1 : std::max(0.,unsure_-dt*2); };
        const auto again=[&](int k) {                                       // tiles of the ground arrive: ask again, a little at a time
            auto& l=level_[std::size_t(k)]; const double c=cell(k); const std::int64_t x=l.x, y=l.y; auto& f=fresh[std::size_t(k)];
            for (int i=0;i<(instant_ ? 0 : kAsks-kProbes*kNearLevels);++i) { l.next=(l.next+1)%(kCells*kCells); ask(k,x+l.next%kCells,y+l.next/kCells,true); }
            for (int i=0,m=l.ice.empty() ? 0 : instant_ ? kCells*kCells : 64;i<m;++i) {
                l.thawed=(l.thawed+1)%(kCells*kCells); const std::int64_t a=x+l.thawed%kCells, b=y+l.thawed/kCells; auto& was=l.ice[std::size_t(wrap(b)*kCells+wrap(a))];
                if (const float now=frozen(double(a)*c,double(b)*c); now!=was) { was=now; news(k); }
            }
            const int winds=!host_.heights ? 0 : instant_ ? f ? kCells*kCells : 0 : l.due>0 ? 64 : 8;
            l.due=std::max(l.due-winds,0);
            for (int i=0;i<winds;++i) {
                l.blown=(l.blown+1)%(kCells*kCells); const std::int64_t a=x+l.blown%kCells, b=y+l.blown/kCells; const std::size_t at=std::size_t(wrap(b)*kCells+wrap(a));
                if (l.height[at]>1) continue;
                const Open o=fetch(k,a,b); if (std::fabs(o.share-l.open[at].share)+std::fabs(o.east-l.open[at].east)+std::fabs(o.north-l.open[at].north)>.01f) {
                    l.open[at]=o; f=true; if (!instant_) for (int q=0;q<25;++q) if (const std::int64_t u=a+q%5-2, v=b+q/5-2; l.of[std::size_t(wrap(v)*kCells+wrap(u))]==std::pair{u,v}) l.even[std::size_t(wrap(v)*kCells+wrap(u))]=evenOut(l,u,v); }
            }
            if (instant_ && winds) for (int j=0;j<kCells;++j) for (int i=0;i<kCells;++i) l.even[std::size_t(wrap(y+j)*kCells+wrap(x+i))]=evenOut(l,x+i,y+j); };
        for (int k=kLevels-1;k>=0;--k) if (seen(k)) { enter(k); if (instant_) again(k); }
        if (instant_ || !host_.heights) { sweep_={}; unsure_=0; } else if (seen(0)) sweep();
        // The levels take turns: one a frame where all is known, and as many as go into two milliseconds where something is new.
        if (!instant_) for (int i=0, turn=turn_++%kLevels;i<kLevels;++i) if (const int k=(turn+i)%kLevels; seen(k) && (i==0 || level_[std::size_t(k)].due>0)) { if (i>0 && spent()>.002) { turn_=k; break; } again(k); }
        for (int k=0;k<kLevels;++k) if (fresh[std::size_t(k)]) {
            const auto& l=level_[std::size_t(k)];
            sent_.resize(kCells*kCells*4); for (std::size_t i=0;i<l.height.size();++i) { const Open& o=l.even[i]; const float v[4]={std::min(l.height[i],kLand),o.share,o.east,o.north}; std::copy(v,v+4,&sent_[i*4]); }
            gfx::TextureUploadDesc u; u.x=k*kCells; u.width=u.height=kCells; u.rowPitchBytes=kCells*16; u.slicePitchBytes=kCells*kCells*16; u.data=sent_.data(); dev.updateTextureRegion(bed_,u);
        }
    }
    // The share of an open sea's waves at a place and the way they come from. Waves grow as the root of the way the wind has over
    // water, up to 40 km here; half of the horizon open is an open beach. Twelve ways, in steps that grow. Under ice waves
    // lose themselves within some hundred metres, a swell somewhat later; what has passed the ice and the water left open in it make the rest.
    // An island comes between one of the ways from one cell to the next, and the share jumps. So cells beside each other look along other ways and in
    // other steps, sixteen kinds in every four by four of them, and evenOut() takes their mean: 48 ways for the work of twelve.
    Open fetch(int k, std::int64_t i, std::int64_t j) const {
        static const auto ways=[] { std::array<std::array<double,2>,48> w; for (int a=0;a<48;++a) w[std::size_t(a)]={std::cos((a+.5)*kPi/24),std::sin((a+.5)*kPi/24)}; return w; }();
        static const std::array<double,4> begin{1,std::pow(1.4,.25),std::pow(1.4,.5),std::pow(1.4,.75)};
        double sum=0, east=0, north=0; const double e=double(i)*cell(k), n=double(j)*cell(k);
        for (std::size_t a=std::size_t(i&3);a<48;a+=4) {
            const auto [x,y]=ways[a]; double way=0, last=0, pass=1;
            for (double d=cell(k)*1.5*begin[std::size_t(j&3)];d<4e4;d*=1.4) { if (heightNear(k,e+x*d,n+y*d,d)>-.05f) break; const double s=icy_ ? double(iceNear(e+x*d,n+y*d,d)) : 0.0; way+=(d-last)*(1-s)*pass; if (s>0) pass*=std::exp(-(d-last)*s/kCalm); last=d; }
            const double w=std::sqrt(std::min(way/28500,1.0)); sum+=w; east+=x*w; north+=y*w;
        }
        const double l=std::max(std::hypot(east,north),.3);
        return {float(std::min(sum/12*2.2,1.0)),float(east/l),float(north/l)};
    }
    // The mean of what the cells around one have found: a whole four by four of them, its rims shared. High land was not asked.
    Open evenOut(const Level& l, std::int64_t i, std::int64_t j) const {
        Open o{0,0,0}; float all=0; const std::size_t own=std::size_t(wrap(j)*kCells+wrap(i));
        for (int b=-2;b<=2;++b) for (int a=-2;a<=2;++a) {
            const std::size_t at=std::size_t(wrap(j+b)*kCells+wrap(i+a)); if (l.of[at]!=std::pair{i+a,j+b} || l.height[at]>1) continue;
            const float w=(a==2 || a==-2 ? .5f : 1.f)*(b==2 || b==-2 ? .5f : 1.f); const Open& p=l.open[at]; o.share+=p.share*w; o.east+=p.east*w; o.north+=p.north*w; all+=w; }
        return all>0 ? Open{o.share/all,o.east/all,o.north/all} : l.open[own];
    }
    // The nearest height known, from the level whose cells suit a look from `d` metres away.
    float heightNear(int k, double e, double n, double d) const {
        for (;k<kLevels;++k) {
            const double c=cell(k); if (c*4<d*.5 && k<kLevels-1) continue;
            const auto& l=level_[std::size_t(k)]; if (l.height.empty()) continue;
            const std::int64_t i=std::int64_t(std::floor(e/c+.5)), j=std::int64_t(std::floor(n/c+.5)); const std::size_t at=std::size_t(wrap(j)*kCells+wrap(i));
            if (l.of[at]==std::pair{i,j}) return l.height[at];
        }
        return -4000;
    }
    float iceNear(double e, double n, double d) const {
        for (int k=kIcy;k<kLevels;++k) {
            const double c=cell(k); if (c*4<d*.5 && k<kLevels-1) continue;
            const auto& l=level_[std::size_t(k)]; if (l.ice.empty()) continue;
            const std::int64_t i=std::int64_t(std::floor(e/c+.5)), j=std::int64_t(std::floor(n/c+.5)); const std::size_t at=std::size_t(wrap(j)*kCells+wrap(i));
            if (l.of[at]==std::pair{i,j}) return l.ice[at];
        }
        return 0;
    }
    float frozen(double e, double n) { const float s=float(std::clamp(host_.ice(there(e,n)),0.0,1.0)); icy_|=s>.004f; return s; }
    static int wrap(std::int64_t i) { return int(i&(kCells-1)); }      // kCells is a power of two
    Vec there(double e, double n) const {
        const double R=model_.radius+model_.level, r2=e*e+n*n;
        const Vec p=waves_.east()*e+waves_.north()*n+origin_*(model_.flat ? R : std::sqrt(std::max(R*R-r2,0.0)));
        return model_.flat ? p*(1/model_.radius) : normalize(p);
    }
    float sound(double e, double n, double step) const {
        return float(std::clamp(host_.heights ? host_.heights(there(e,n),step)-model_.level : -4000.0,-12000.0,12000.0));
    }
    float coarse(int k, double e, double n) const {
        const auto& l=level_[std::size_t(k)]; if (l.height.empty()) return -4000;
        const double c=cell(k), x=e/c, y=n/c, fx=x-std::floor(x), fy=y-std::floor(y); const std::int64_t i=std::int64_t(std::floor(x)), j=std::int64_t(std::floor(y));
        const auto h=[&](int a, int b) { return double(l.height[std::size_t(wrap(j+b)*kCells+wrap(i+a))]); };
        return float((h(0,0)*(1-fx)+h(1,0)*fx)*(1-fy)+(h(0,1)*(1-fx)+h(1,1)*fx)*fy);
    }
    Open openOf(int k, double e, double n) const {
        const auto& l=level_[std::size_t(k)]; if (l.height.empty()) return {};
        const double c=cell(k), x=e/c, y=n/c, fx=x-std::floor(x), fy=y-std::floor(y); const std::int64_t i=std::int64_t(std::floor(x)), j=std::int64_t(std::floor(y)); Open o{0,0,0};
        for (int q=0;q<4;++q) { const auto& p=l.even[std::size_t(wrap(j+(q>>1))*kCells+wrap(i+(q&1)))]; const float w=float((q&1 ? fx : 1-fx)*(q>>1 ? fy : 1-fy)); o.share+=p.share*w; o.east+=p.east*w; o.north+=p.north*w; }
        return o;
    }
    double openAt(Vec place) const { return openOf(0,dot(place,waves_.east()),dot(place,waves_.north())).share; }
    double bedAt(Vec place) const { return coarse(0,dot(place,waves_.east()),dot(place,waves_.north())); }

    void look(const SeaFrame& f, double high, double wave) {
        const double R=model_.radius+model_.level; const Vec up=model_.up(f.eye);
        const Vec a=normalize(waves_.east()-up*dot(waves_.east(),up)), b=cross(up,a);
        std::copy(f.clip.m,f.clip.m+16,u_.clip); std::copy(f.wide,f.wide+4,u_.lens);
        u_.depth={float(f.zNear*f.zFar/(f.zFar-f.zNear)),float(f.zNear/(f.zFar-f.zNear)),0,float(f.unit)};
        u_.x=pack(f.x); u_.y=pack(f.y); u_.z=pack(f.z); u_.rows={f.rowsDown ? 1.f : 0.f,host_.heights ? 0.f : 1.f,float(unsure_),0};
        const double pixel=2*f.wide[1]/f.height, gap=std::max(std::fabs(high-wave),.02);
        u_.up=pack(up,high); u_.a=pack(a,R); u_.b=pack(b,pixel); u_.sun=pack(f.sun,dot(up,f.sun));
        // Rings: each wider than the last by as much as a sector is wide. They end behind the horizon.
        // The flat ring in the middle stays small, or from orbit it cuts through the planet under its own sea.
        // From orbit the waves are in the shader alone: wide rings and wide sectors keep the horizon round to a tenth of a pixel.
        sectors_=(phone_ ? 256 : 512)>>(gap>3e5 ? 2 : gap>5e4 ? 1 : 0); blocks_=sectors_/kBlock;
        const double ratio=2*kPi/sectors_, first=std::floor(std::log(std::clamp(gap*.12,.03,2e4))/ratio), top=std::max(std::fabs(high),0.0)+12;
        const double last=f.reach>0 ? f.reach : R*std::acos(R/(R+top))+R*std::acos(R/(R+12))*.5; rings_=std::clamp(int(std::ceil(std::log(last)/ratio-first))+1,8,kRings);
        // Sectors the view can see. A wave carries the water sideways, by metres in a gale: where the view meets the surface nearer than
        // that, the water there may belong to any sector, also to one behind the eye.
        const Vec look=f.z*-1.0; const double wide=std::atan(std::hypot(f.wide[0]+std::fabs(f.wide[2]),f.wide[1]+std::fabs(f.wide[3])))+.04, tilt=std::asin(std::clamp(dot(look,up),-1.0,1.0));
        int from=0; drawn_=blocks_;
        const double carried=aside_*1.3+1.5, facing=std::max((under_ ? tilt : -tilt)+wide,.05), meets=facing<kPi/2 ? gap/std::tan(facing) : 0;
        if (std::fabs(tilt)+wide<kPi/2-.02 && carried<meets) {
            const double half=std::asin(std::min(1.0,std::sin(wide)/std::cos(tilt)))+.02+std::asin(carried/meets), at=std::atan2(dot(look,b),dot(look,a)), one=2*kPi/blocks_;
            from=int(std::floor((at-half)/one)); drawn_=std::min(blocks_,int(std::floor((at+half)/one))-from+1); from=((from%blocks_)+blocks_)%blocks_;
        }
        u_.grid={float(ratio),float(first),float(last),float(from)}; u_.size={float(f.width),float(f.height),float(sectors_),float(rings_)};
        const double e=dot(f.eye,waves_.east()), n=dot(f.eye,waves_.north());
        for (int k=0;k<kLevels;++k) { const double c=cell(k), x=std::floor(e/c), y=std::floor(n/c); bedAt_[k]={float(e/c-x),float(n/c-y),float(wrap(std::int64_t(x))),float(wrap(std::int64_t(y)))}; }
        // Clear ocean and rich coastal water at 620, 545 and 465 nm (Jerlov 1976, Morel 1988, rounded): loss of daylight per metre of depth, loss along a ray.
        // Rich in cold seas and near their shores, clear in the tropics, clear again far below where nothing grows.
        const auto rise=[](double from, double to, double x) { const double t=std::clamp((x-from)/(to-from),0.0,1.0); return t*t*(3-2*t); };
        const double deep=-bedAt(f.eye), lat=model_.flat ? 34 : std::asin(std::clamp(std::fabs(up.y),0.0,1.0))*180/kPi;
        const double grown=model_.clarity>=0 ? 1-std::min(model_.clarity,1.0) : std::min(1.0,.70*rise(28,58,lat)+.30*rise(120,15,deep)*rise(20,40,lat)+.04);
        const double rich=grown*(1-.88*rise(40,220,-high));
        constexpr double clear[2][3]={{.30,.050,.0215},{.36,.082,.043}}, green[2][3]={{.42,.105,.140},{.66,.27,.33}};
        const auto mix=[&](int w, int i) { return float(clear[w][i]+(green[w][i]-clear[w][i])*rich); };
        // Deep down only light of 475 nm is left. An eye sees azure there and not the blue lamp of a screen, so some of the green stays.
        const double over=std::max(wave-high,0.0); const float blue=mix(0,2), way=float(std::max(over,1.0));
        u_.kd={std::min(mix(0,0),blue+3.f/way),std::min(mix(0,1),blue+.55f/way),blue,float(over)}; u_.lost={mix(1,0),mix(1,1),mix(1,2),under_ ? 1.f : 0.f};
        over_=over; u_.tint={.05f,.50f,.924f,0};
        // The clear sea is the water of the rule; from some 25 m of sight down it is led over to the measured one. Of the light scattered in it the most
        // goes on, so by depth the day fades far more slowly than an object along a ray.
        if (water_.sight>0 && water_.sight<kClearSight) {
            const double k=rise(0,.35,std::log(kClearSight/water_.sight)/std::log(kClearSight)), loss=3.9/std::max(water_.sight,.2); const float* c=water_.color; const double best=std::max({double(c[0]),double(c[1]),double(c[2]),1e-4});
            float* lost[3]{&u_.lost.x,&u_.lost.y,&u_.lost.z}; float* down[3]{&u_.kd.x,&u_.kd.y,&u_.kd.z}; float* tint[3]{&u_.tint.x,&u_.tint.y,&u_.tint.z};
            for (int i=0;i<3;++i) {
                const double more=loss*std::min(std::pow(best/std::max(double(c[i]),1e-4),.4),2.5); const auto to=[&](float& a, double b) { a=float(std::exp(std::lerp(std::log(std::max(double(a),1e-6)),std::log(b),k))); };
                to(*lost[i],std::max(more,double(*lost[i]))); to(*down[i],std::max(more*.16,double(*down[i]))); to(*tint[i],std::clamp(c[i]*7.,.004,.95));
            }
        }
        if (thin_>0) {
            const double k=thin_; const auto to=[&](float a, double b) { return float(std::exp(std::lerp(std::log(std::max(double(a),1e-9)),std::log(b),k))); };
            u_.kd={float(u_.kd.x*(1-k)+1e-5),float(u_.kd.y*(1-k)+1e-5),float(u_.kd.z*(1-k)+1e-5),over>61 ? to(u_.kd.w,61) : u_.kd.w};      // below 60 m no waves play on the bed
            u_.lost={to(u_.lost.x,.0135),to(u_.lost.y,.0068),to(u_.lost.z,.0054),u_.lost.w};
        }
        u_.more={0,0,float(high<2e5 ? 1 : 0),waves_.windy() ? 1.f : 0.f};
        sunHigh_=dot(up,f.sun);
    }
    // The sky around the eye: azimuth from the star across, height up; coarser levels for rougher water.
    void sky(gfx::Device& dev, const SeaFrame& f, double high) {
        const double at=std::min(std::max(high,0.0),3000.0)+2, key=std::round(sunHigh_*4000)*64+std::round(std::log2(at)*8)+f.lightKey;
        if (key==skyFor_) return;
        for (int l=0;l<5;++l) {
            if (!openTargets(dev,{sky_},l)) return;
            drawSky_.use(dev); bindAir(dev,0); const float u[4]={float(sunHigh_),float(at),float(64>>l),float(32>>l)}; dev.setUniforms(1,u,sizeof(u)); dev.draw(3); dev.endPass();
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
    int sectors_=512, blocks_=16, rings_=8, drawn_=0; double skyFor_=-9, sunHigh_=0, thin_=0, over_=0; SeaWater water_; static constexpr double kClearSight=45; bool dry_=false, icy_=false; int count_=0, turn_=0;      // no water up to the horizon
    SeaModel model_; SeaWaves waves_; Vec origin_{}; std::array<Level,kLevels> level_;
    std::array<int,kNearLevels> sweep_{}; std::vector<std::uint16_t> order_; int probe_=0; double unsure_=0; std::chrono::steady_clock::time_point swept_{};      // cells still to be told anew; 1 while the learnt ground is old in part
    gfx::TextureHandle bed_, sky_, foam_, none_; gfx::BufferHandle grid_; gfx::ShaderHandle shader_; gfx::PipelineHandle pipeline_;
    Program drawSky_, drawFoam_, dim_, haze_; std::string error_;
};

} // namespace nemi::render::nereidsea
