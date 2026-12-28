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
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <functional>

namespace nemi::render::nereidsea {

struct SeaHost {
    /// GLSL (PortableShader.h) `vec3 place(vec3)`, metres from the eye over `unit` to the space of the clip matrix, and `float unplace(float)`, its way back along a ray.
    std::string place="vec3 place(vec3 p){ return p; }\nfloat unplace(float d){ return d; }\n";
    /// GLSL of the air; its textures start at slot `first`, its block is U2. Light in one linear measure:
    ///   vec3 airSun(float r,float mu)                      the star, r from the centre, mu sine of its height
    ///   vec3 airSky(float mu)                              the whole sky on level ground
    ///   void airHaze(vec3 d,float t,out vec3 L,out vec3 T) what t metres of air add and let through
    ///   vec3 seaSky(vec3 d,vec3 s,float at)                the sky along d, y up, star at s, eye `at` metres high
    ///   vec3 seaOut(vec3 L)                                to what the scene pass keeps
    ///   vec3 seaScene(vec3 c)                              and back; only for a host whose `sees` is true
    std::function<std::string(int first)> air;
    std::function<void(gfx::Device&,int first)> bindAir;
    int airTextures=0;
    /// Height of the ground over the radius at a unit direction, seen in steps of so many metres. May change while tiles
    /// arrive. Without it the depth is taken from the pictures: no shoal in the waves themselves.
    std::function<double(Vec direction,double step)> heights;
    /// Share of the water under ice, 0..1, round a unit direction, over a kilometre or so; may be missing, may change. Ice takes the waves
    /// away: they die out some hundred metres behind its edge, and between floes the wind has no water to run over.
    std::function<double(Vec direction)> ice;
    /// true: SeaFrame::sheet is the picture of the scene without the sea, in its own light. false: a sheet of the ground, colour and
    /// height over the sea (6e4: nothing there), which works at any distance.
    bool sees=false;
    /// true: `air` also has `vec3 seaLamp(vec3 p,vec3 n)`, what a lamp of the host casts on a surface at p, metres from the eye, and
    /// `vec3 seaLampShine(vec3 p,vec3 n,float k)`, its reflection in water, k the sharpness.
    bool lamp=false;
    /// true: g of SeaFrame::marks is how thick the water stands with silt, 0 clear, 1 the mouth of a great river. Such water has its own colour, that
    /// of the mud in it, and hides its bed within a few metres. Only for the water seen from above: a diver's view has one clarity, SeaModel's.
    bool murk=false;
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
    gfx::TextureHandle depth,sheet,marks;   // marks, r: small ice, g: silt, if the host says `murk`, a: 0 where a body floats (it has walls, no bed); may be missing, as the sheet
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

        const std::string head=host_.place+kLook+SeaWaves::glsl(0)+kBed, pixel=optics(), vertex=head+kVertex, fragment=pixel+kSurface;
        const std::string glsl=portableGlsl(vertex), pixels=portableGlsl(fragment), msl=portableMsl(vertex,fragment);
        gfx::ShaderDesc s; s.glslVertex=glsl.c_str(); s.glslFragment=pixels.c_str(); s.msl=msl.c_str(); s.textureSlots=textures(); s.uniformSlots=3; s.label="sea"; shader_=dev.createShader(s);
        if (!shader_.valid()) { error_="sea: "+dev.lastError(); return false; }
        gfx::PipelineDesc p; p.shader=shader_; p.indexType=gfx::IndexType::UInt16; p.cull=gfx::CullMode::None; p.blend=gfx::BlendMode::Premultiplied; p.label="sea"; pipeline_=dev.createPipeline(p);
        const std::vector<gfx::PixelFormat> scene{gfx::PixelFormat::RGBA8};           // the RHI fits it to the pass
        const auto over=[&](const char* text, gfx::BlendMode blend) { return Program::Desc{pixel+text,textures(),3,scene,blend,false}; };
        if (!pipeline_.valid() || !drawSky_.init(dev,"sea sky",{host_.air(0)+kSky,host_.airTextures,3}) || !drawFoam_.init(dev,"sea foam",{std::string(kNoiseGlsl)+kFoam,0,1,{gfx::PixelFormat::RGBA8}}) ||
            !dim_.init(dev,"sea dims",over(kDim,gfx::BlendMode::Multiply)) || !haze_.init(dev,"sea haze",over(kHaze,gfx::BlendMode::Additive))) {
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
    /// water is what SeaHost::murk says. Without a sight the rule of the latitudes stands.
    void water(const SeaWater& w) { water_=w; }
    /// The depth whose light is drawn: depth(), less where the water is thin.
    double litDepth() const { return u_.kd.w; }
    Vec lossDown() const { return {u_.kd.x,u_.kd.y,u_.kd.z}; }
    Vec lossAlong() const { return {u_.lost.x,u_.lost.y,u_.lost.z}; }
    const SeaModel& model() const { return model_; }
    const std::string& error() const { return error_; }

    // For whoever is drawn in the water of this sea after it: the same light, the same loss of it.
    /// Head of a fragment shader: seaCaustic, sunUnder, daylight, waterGlow, lensRay, groundFar, sheetAt, the block U0; output `o`.
    /// It takes the blocks U0, U1, U2 and the texture slots before textures().
    std::string optics() const { return std::string("#define SEA_FRAGMENT\n")+(host_.murk ? "#define SEA_MURK\n#define SEA_MURK_SHEET\n" : "")+host_.place+kLook+SeaWaves::glsl(0)+kBed+kSheets+host_.air(kOwn)+(host_.lamp ? "" : kNoLamp)+(host_.sees ? kSeen : kGiven)+kLight; }
    int textures() const { return kOwn+host_.airTextures; }
    /// Between prepare() and the end of the frame, while shown().
    void bind(gfx::Device& dev,const SeaFrame& f) const {
        waves_.bind(dev,0); dev.setTexture(2,bed_); dev.setTexture(3,sky_); dev.setTexture(4,foam_);
        dev.setTexture(5,f.depth); dev.setTexture(6,f.sheet.valid() ? f.sheet : none_); dev.setTexture(7,f.marks.valid() ? f.marks : none_);
        bindAir(dev,kOwn); dev.setUniforms(0,&u_,sizeof(u_));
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
        u_.more.x=f.sheet.valid()||host_.sees ? 1.f : 0.f; u_.more.y=f.marks.valid() ? 1.f : 0.f;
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
        for (int k=0;k<kLevels;++k) { const double c=cell(k), x=std::floor(e/c), y=std::floor(n/c); u_.bed[k]={float(e/c-x),float(n/c-y),float(wrap(std::int64_t(x))),float(wrap(std::int64_t(y)))}; }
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
            drawSky_.use(dev); bindAir(dev,0); const float u[4]={float(sunHigh_),float(at),0,0}; dev.setUniforms(1,u,sizeof(u)); dev.draw(3); dev.endPass();
        }
        skyFor_=key;
    }
    bool foam(gfx::Device& dev) {
        for (int l=0;l<9;++l) { if (!openTargets(dev,{foam_},l)) return false; drawFoam_.use(dev); const float u[4]={float(512>>l),float(std::min(1<<l,8)),0,0}; dev.setUniforms(0,u,sizeof(u)); dev.draw(3); dev.endPass(); }
        return true;
    }

    void bindAir(gfx::Device& dev,int first) const { if (host_.bindAir) host_.bindAir(dev,first); }

    std::vector<float> sent_;
    struct { float clip[16]; float lens[4]; float4 x, y, z, depth, up, a, b, sun, grid, size, bed[kLevels], kd, lost, more, rows, tint; } u_{};
    static constexpr int kOwn=8;
    SeaHost host_; bool phone_=false, instant_=false, shown_=false, foamy_=false, under_=false, set_=false; double aside_=0;
    int sectors_=512, blocks_=16, rings_=8, drawn_=0; double skyFor_=-9, sunHigh_=0, thin_=0, over_=0; SeaWater water_; static constexpr double kClearSight=45; bool dry_=false, icy_=false; int count_=0, turn_=0;      // no water up to the horizon
    SeaModel model_; SeaWaves waves_; Vec origin_{}; std::array<Level,kLevels> level_;
    std::array<int,kNearLevels> sweep_{}; std::vector<std::uint16_t> order_; int probe_=0; double unsure_=0; std::chrono::steady_clock::time_point swept_{};      // cells still to be told anew; 1 while the learnt ground is old in part
    gfx::TextureHandle bed_, sky_, foam_, none_; gfx::BufferHandle grid_; gfx::ShaderHandle shader_; gfx::PipelineHandle pipeline_;
    Program drawSky_, drawFoam_, dim_, haze_; std::string error_;

    // All places are metres from the eye in the body's axes.
    static constexpr const char* kLook=R"(
layout(std140) uniform U0 { mat4 uClipOf; vec4 uLens,uX,uY,uZ,uClip,uUp,uA,uB,uSun,uGrid,uSize,uBed[6],uKd,uLost,uMore,uRows,uTint; };
// up.w: height of the eye over the still sea, a.w: radius of the sea, b.w: a pixel at one metre, sun.w: height of the star, kd.w: water over the eye, lost.w: the eye is under water, rows.x: pictures stand on their head, rows.y: no heights but those of the pictures
vec2 seaRows(vec2 uv){ return uRows.x>0.5?vec2(uv.x,1.-uv.y):uv; }    // between a place in a picture and the same place in the view, y up
vec3 lensRay(vec2 uv){ vec2 s=(uv*2.-1.-uLens.zw)*uLens.xy; return normalize(uX.xyz*s.x+uY.xyz*s.y-uZ.xyz); }
float lensAlong(vec3 d){ return max(-dot(d,uZ.xyz),1e-4); }
// Metres to what the depth of a picture shows along a ray; back: one less depth.
float lensFar(float back,float along){ return back<=0.?1e30:unplace(uClip.x/(back+uClip.y)/along)*uClip.w; }
)";
    static constexpr const char* kBed=R"(
uniform highp sampler2D tex2;
float bedLevel(vec2 q,int l){ float c=2.*exp2(float(2*l)); vec2 u=q/c+uBed[l].xy, f=floor(u); ivec2 i=ivec2(f)+ivec2(uBed[l].zw)+128, o=ivec2(l*128,0); u-=f;
  return mix(mix(texelFetch(tex2,(i&127)+o,0).r,texelFetch(tex2,((i+ivec2(1,0))&127)+o,0).r,u.x),mix(texelFetch(tex2,((i+ivec2(0,1))&127)+o,0).r,texelFetch(tex2,((i+ivec2(1,1))&127)+o,0).r,u.x),u.y); }
// Which level holds a place; its fraction leads over to the next.
float bedOf(vec2 q,float step){ float d=max(abs(q.x),abs(q.y)), a=log2(max(d,1.)/104.)*.5+1., b=log2(max(step,2.)/2.)*.5; return clamp(max(a,b),0.,5.); }
float bedAt(vec2 q,float level){ int l=int(floor(level)); float t=smoothstep(.65,1.,level-float(l)); float h=bedLevel(q,l); return t>0.&&l<5?mix(h,bedLevel(q,l+1),t):h; }
// x: the share of an open sea's waves, y: of its surf. That breaks only where the bed rises away from the open sea: one front after another, no rings round a hole.
vec4 openLevel(vec2 q,int l){ float c=2.*exp2(float(2*l)); vec2 u=q/c+uBed[l].xy, f=floor(u); ivec2 i=ivec2(f)+ivec2(uBed[l].zw)+128, o=ivec2(l*128,0); u-=f;
  return mix(mix(texelFetch(tex2,(i&127)+o,0),texelFetch(tex2,((i+ivec2(1,0))&127)+o,0),u.x),mix(texelFetch(tex2,((i+ivec2(0,1))&127)+o,0),texelFetch(tex2,((i+ivec2(1,1))&127)+o,0),u.x),u.y); }
vec2 seaOpen(vec2 q,float level,vec2 rise){ int l=int(floor(level)); float t=smoothstep(.65,1.,level-float(l)); vec4 o=openLevel(q,l); if(t>0.&&l<5) o=mix(o,openLevel(q,l+1),t);
  return vec2(o.y,smoothstep(.35,.8,o.y)*smoothstep(-.7,.5,-dot(rise,o.zw)/(length(rise)+.004))); }
// Land has no run of the wind of its own: a beach of height h takes that of the water before it.
// A mean of five places in a fan: from one place alone a beach that bends had wet sand end as if cut with a knife.
vec2 beachOpen(vec2 q,float level,vec2 rise,float h){ float b=max(length(rise),.03), far=clamp(h,0.,2.)/b+6.; vec2 o=vec2(0.), a=-rise/b, s=vec2(-a.y,a.x);
  for(int i=0;i<5;i++){ float k=float(i)-2.; o+=seaOpen(q+(a*(1.-.09*k*k)+s*k*.45)*far*(1.+.2*abs(k)),level,rise); } return o*.2; }
// The bed without its small forms and without the corners of the cells: height, slope east and north.
vec3 bedSoft(vec2 q,float level){ float e=exp2(2.*floor(level)); float a=bedAt(q+vec2(-e,-e),level), b=bedAt(q+vec2(e,-e),level), c=bedAt(q+vec2(-e,e),level), d=bedAt(q+vec2(e,e),level); return vec3((a+b+c+d)*.25,(b+d-a-c)/(4.*e),(c+d-a-b)/(4.*e)); }
)";
    static constexpr const char* kVertex=R"(
out vec3 vStill; out vec3 vPos; out float vSand; out vec2 vLie;       // sand: here the mesh only carries the picture of a beach; lie: height of the waves where no beach is worked out, share of that beach
void main(){ int r=gl_VertexID/33, s=gl_VertexID%33+(int(uGrid.w)+gl_InstanceID)*32; float arc=r==0?0.:min(exp((uGrid.y+float(r))*uGrid.x),uGrid.z), az=6.28318531*float(s)/uSize.z;
  float R=uA.w, t=arc/R, t2=t*t;
  // A graphics card may take sin() to a two thousandth only, and near the eye the angle at the middle of a body is far below that: rings fell together in steps of metres.
  float along=t<.25?arc*(1.-t2*(1.-t2*.05)/6.):R*sin(t), down=t<.25?arc*t*.5*(1.-t2*(1.-t2/30.)/12.):R*(1.-cos(t));
  vec3 side=uA.xyz*cos(az)+uB.xyz*sin(az), p=side*along-uUp.xyz*(uUp.w+down), up=normalize(uUp.xyz*(R-down)+side*along);
  float l=length(p), space=max(arc*uGrid.x,.02), nearer=0.; vec3 m=vec3(0.); vSand=0.; vLie=vec2(0.,1.);
  if(l<2e4&&uMore.z>0.){ vec2 q=seaQ(p); float lv=bedOf(q,space), d=-bedAt(q,lv), dc=20.; vec2 rise=vec2(0.); if(d<20.&&space<8.){ vec3 b=bedSoft(q,min(lv+1.,5.)); dc=-b.x; rise=b.yz; } vec2 open=d<.3?beachOpen(q,lv,rise,-d):seaOpen(q,lv,rise); m=seaMove(q,d,dc,space,open,length(rise))*smoothstep(2e4,8e3,l);
    // Up the sand, as far as a wave runs, the mesh lies close over the ground: what the water does there is worked out for the ground itself.
    if(d<.9&&space<8.&&uMore.x>0.){ float b=length(rise), reach=seaReach(b,open.y), top=(1.-uRows.z)*2.6*reach*smoothstep(16.,9.,l*l*uB.w/max(uUp.w,.3)), z=-d;
      // Behind a bank the surf runs up by millimetres and the swell still lifts the sea by more: the mesh stays water there, or a flat bank is flooded cell by cell.
      float lift=smoothstep(.008,.02,reach); vLie=vec2(m.z*(1.-smoothstep(.02,.05,reach)),smoothstep(.02,.05,reach));
      if(lift>0.&&top>.01&&z<top){ float on=smoothstep(.4,.1,d)*lift; vSand=smoothstep(.7,.4,d)+smoothstep(.1,-.05,d); m.xy*=1.-on;
        // Under an eye that lies on the sand as well, or it looks at bare sand below the film.
        float lie=z+(.08+space*(.03+.6*min(b,.3)))*on, eye=uUp.w-.03; if(z<eye) lie=min(lie,mix(z,eye,.7)); m.z=mix(m.z,max(m.z,lie),lift); nearer=lift*mix(.5*smoothstep(.9,.5,d),1.,on)*min(.3+.02*l,.3*l); } } }
  vStill=p; vPos=p+wEast.xyz*m.x+wNorth.xyz*m.y+up*m.z; vec3 g=place(vPos*(1.-nearer/max(length(vPos),1e-3))/uClip.w);       // nearer along its own ray: the drawn sand has small forms the bed around the eye does not know
  gl_Position=uClipOf*vec4(g,1.);
  gl_Position.z-=gl_Position.w*8e-7*smoothstep(800.,3000.,l);
  gl_Position.z=min(gl_Position.z,gl_Position.w*.9999995); }     // far away the depth can not tell the sea from its shore, the sheet of the ground does
)";
    static constexpr const char* kSheets=R"(
uniform highp samplerDepth tex5; uniform highp sampler2D tex6; uniform sampler2D tex3,tex4,tex7;
layout(location=0) out vec4 o;
vec3 skyAt(vec3 R,vec3 up,float lod){ float z=dot(R,up); vec3 h=R-up*z, s=uSun.xyz-up*dot(uSun.xyz,up); float a=acos(clamp(dot(h,s)/max(length(h)*length(s),1e-6),-1.,1.))/3.14159265; return textureLod(tex3,vec2(a,sqrt(asin(clamp(z,.0004,1.))/1.5707963)),lod).rgb; }
// How far the ground is that a pixel sees. The depth of a plane is even across the picture, so it is mixed unless an edge runs there.
float groundFar(vec2 uv,vec3 d){ vec2 z=vec2(textureSize(tex5,0)), q=uv*z-.5, f=floor(q); q-=f; vec4 h; for(int i=0;i<4;i++) h[i]=1.-texelFetch(tex5,clamp(ivec2(f)+ivec2(i&1,i>>1),ivec2(0),ivec2(z)-1),0).r;
  float lo=min(min(h.x,h.y),min(h.z,h.w)), hi=max(max(h.x,h.y),max(h.z,h.w)), b=mix(mix(h.x,h.y,q.x),mix(h.z,h.w,q.x),q.y); if(hi>lo*1.15) b=q.y<.5?(q.x<.5?h.x:h.y):(q.x<.5?h.z:h.w); return lensFar(b,lensAlong(d)); }
// Height of the ground among four points of its sheet. A ray that meets the sea close under the horizon passes over the deep bed and sees no
// ground at all: such points say nothing of a shore. -61 where all four are so: open sea.
float shoreMix(vec4 h,vec2 q){ vec4 w=vec4((1.-q.x)*(1.-q.y),q.x*(1.-q.y),(1.-q.x)*q.y,q.x*q.y)*(1.-step(vec4(5e4),h)); float n=w.x+w.y+w.z+w.w; return n<1e-3?-61.:dot(clamp(h,-60.,60.),w)/n; }
// Does a point of the picture with ground of height h say anything of the water at `dist`? Not where no ground is seen, and not where land lies
// far behind: the ray passes over the deep and meets an island, or its shallows, under the horizon. Nor land far before it, or a little before it and high: a rock is no shore of the sea behind it.
bool farPoint(vec2 uv,float h,vec3 d,float dist){ if(h>5e4) return false; if(h<-90.||dist>2e5) return true; ivec2 z=textureSize(tex5,0); float steep=max(-dot(d,normalize(uUp.xyz*(uUp.w+uA.w)+d*dist)),.002);
  float t=lensFar(1.-texelFetch(tex5,clamp(ivec2(uv*vec2(z)),ivec2(0),z-1),0).r,lensAlong(d)); return h>0.&&t<dist*(h>4.?.985:.85)?false:t<dist*1.05+max(-h,0.)*1.3/steep; }
// The ground of this very point of the picture stands far before the water at `dist`: there it hides the sea.
bool landBefore(vec2 uv,vec3 d,float dist){ ivec2 z=textureSize(tex5,0); return lensFar(1.-texelFetch(tex5,clamp(ivec2(uv*vec2(z)),ivec2(0),z-1),0).r,lensAlong(d))<dist*.85; }
)";
    // The ground as a sheet of its own: colour, height over the sea.
    static constexpr const char* kGiven=R"(vec4 sheetAt(vec2 uv){ return textureLod(tex6,uv,0.); }
// The same far away, at metres `dist` along d: mixed only from points that say something of the shore there, see farPoint().
vec4 sheetFar(vec2 uv,vec3 d,float dist,out float shore){ vec2 z=vec2(textureSize(tex6,0)), q=uv*z-.5, f=floor(q); q-=f; vec4 s=vec4(0.), h=vec4(6e4); float n=0.; for(int i=0;i<4;i++){ ivec2 c=clamp(ivec2(f)+ivec2(i&1,i>>1),ivec2(0),ivec2(z)-1); vec4 t=texelFetch(tex6,c,0); if(farPoint((vec2(c)+.5)/z,t.a,d,dist)){ float w=((i&1)==1?q.x:1.-q.x)*(i>1?q.y:1.-q.y); s+=t*w; n+=w; h[i]=t.a; } } shore=shoreMix(h,q); return n<1e-3?vec4(0.,0.,0.,6e4):s/n; }
float shoreAt(vec2 uv){ vec2 z=vec2(textureSize(tex6,0)), q=uv*z-.5, f=floor(q); q-=f; vec4 h; for(int i=0;i<4;i++) h[i]=texelFetch(tex6,clamp(ivec2(f)+ivec2(i&1,i>>1),ivec2(0),ivec2(z)-1),0).a; return shoreMix(h,q); }
vec3 seaBed(vec3 rgb,vec3 Ed){ return rgb/3.14159*Ed; }
vec3 murkOf(vec4 s){ return s.a>-3e3&&s.a<4.?s.rgb:vec3(.108,.107,.072); }
)";
    static constexpr const char* kNoLamp="vec3 seaLamp(vec3 p,vec3 n){ return vec3(0.); }\nvec3 seaLampShine(vec3 p,vec3 n,float k){ return vec3(0.); }\n";
    static constexpr const char* kSeen=R"(
// No sheet of the ground: its height comes from the depth of the picture, its light from the picture, as the air has lit it.
float seenHeight(ivec2 i,ivec2 z){ i=clamp(i,ivec2(0),z-1); vec3 d=lensRay(seaRows((vec2(i)+.5)/vec2(z))); float back=1.-texelFetch(tex5,i,0).r; if(back<=1e-7) return 6e4; float t=lensFar(back,lensAlong(d)), c=dot(d,uUp.xyz)*t; return uUp.w+c+(t*t-c*c)/(2.*uA.w); }
vec4 sheetAt(vec2 uv){ ivec2 z=textureSize(tex5,0); return vec4(textureLod(tex6,uv,0.).rgb,seenHeight(ivec2(uv*vec2(z)),z)); }
float shoreAt(vec2 uv){ ivec2 z=textureSize(tex5,0); vec2 q=uv*vec2(z)-.5, f=floor(q); q-=f; vec4 h; for(int i=0;i<4;i++) h[i]=seenHeight(ivec2(f)+ivec2(i&1,i>>1),z); return shoreMix(h,q); }
vec4 sheetFar(vec2 uv,vec3 d,float dist,out float shore){ vec4 s=sheetAt(uv); bool on=farPoint(uv,s.a,d,dist); shore=on?shoreAt(uv):-61.; return on?s:vec4(0.,0.,0.,6e4); }
vec3 seaBed(vec3 rgb,vec3 Ed){ return seaScene(rgb); }
vec3 murkOf(vec4 s){ return vec3(.108,.107,.072); }
)";
    static constexpr const char* kLight=R"(
// How the waves gather the light at a depth dw under a place of the surface; foot: size of a pixel there. Light bent by a slope lands a quarter of the depth times that slope aside.
// A short wave brings its light together a little way under itself; below that its rays have crossed and lie even. So the deeper the bed, the longer the shortest wave that still draws
// on it: with all of them the place on the surface a ray came through is no longer one, and the net tears into bright sheets with hard folds.
float seaCaustic(vec2 q,float dw,float foot){ vec2 c0=q, cq=q; float bend=.25*min(dw,40.)*wState.x, wide=max(foot,dw*.03); vec2 lod=vec2(log2(max(wide*wTurn[2].z,1.)),log2(max(wide*wTurn[3].z,1.))); mat2 G=mat2(1.);
  for(int k=0;k<3;k++) cq=c0+bend*(textureLod(SEA_SLOPE,vec3(seaUv(cq,2),2.),lod.x).xy+textureLod(SEA_SLOPE,vec3(seaUv(cq,3),3.),lod.y).xy);    // where on the surface the light of this place came through
  for(int i=2;i<4;i++){ float l=lod[i-2], e=(i==2?58.7:9.31)/170.*exp2(l); vec2 a=textureLod(SEA_SLOPE,vec3(seaUv(cq,i),float(i)),l).xy, b=textureLod(SEA_SLOPE,vec3(seaUv(cq+vec2(e,0.),i),float(i)),l).xy, c=textureLod(SEA_SLOPE,vec3(seaUv(cq+vec2(0.,e),i),float(i)),l).xy; G-=mat2(b-a,c-a)*(bend/e); }
  return .42+.62*min(1./(max(foot*2.,0.)+abs(G[0][0]*G[1][1]-G[0][1]*G[1][0])+.13),4.); }
// The star's light under water, from the body: bent towards the vertical.
vec3 sunUnder(vec3 up){ float mu=dot(up,uSun.xyz); vec3 s=(uSun.xyz-up*mu)*.75; return normalize(s+up*sqrt(max(1.-dot(s,s),.05))); }
vec3 daylight(float r,float mu){ return airSun(r,mu)*max(mu,0.)*.95+airSky(mu); }
// Light the water throws to an eye in it, along a ray: closed form, for daylight that fades with depth. depth: of the water over the eye.
// Up it is far brighter than down, as light under water is: a third more or less for every ten degrees near the horizon.
vec3 waterGlow(vec3 d,float t,float depth,vec3 up,vec3 E0){ vec3 E=E0*exp(-uKd.rgb*depth), e=max(uLost.rgb-uKd.rgb*dot(d,up),uLost.rgb*.12), b=uLost.rgb*uTint.rgb*exp(1.25*dot(d,up)/(1.+max(dot(d,up),0.))); float g=.86, c=dot(d,sunUnder(up)), k=1.+g*g-2.*g*c, beam=.78*exp(-depth*.018)*smoothstep(.02,.3,dot(up,uSun.xyz));
  return E*b*(1.+beam*(1.-g*g)/(k*sqrt(k))*.24)*(1.-exp(-e*t))/e*.0796; }
)";
    static constexpr const char* kSurface=R"(
in vec3 vStill; in vec3 vPos; in float vSand; in vec2 vLie;
// shoreAt() from points that say something of the water at `dist`, see farPoint().
float shoreFar(vec2 uv,vec3 d,float dist){ vec2 z=vec2(textureSize(tex6,0)), q=uv*z-.5, f=floor(q); q-=f; vec4 h=vec4(6e4); for(int i=0;i<4;i++){ vec2 c=(clamp(f+vec2(i&1,i>>1),vec2(0.),z-1.)+.5)/z; float a=sheetAt(c).a; if(farPoint(c,a,d,dist)) h[i]=a; } return shoreMix(h,q); }
// Where the picture shows the bed that lies under the place p of the still sea: the ray that meets the water there meets a bed kilometres behind it,
// and every tile and shelf of that one was a block of another colour on the water. h: of the bed the ray meets. z: how sure, 0 outside the picture or behind an island.
vec3 seaUnder(vec3 p,vec3 up,float h,vec2 uv){ vec2 r=uv; float in_=0.; vec3 B=p; h=h>5e4?-60.:min(h,-.5);
  for(int i=0;i<3;i++){ B=p+up*h; vec3 b=vec3(dot(B,uX.xyz),dot(B,uY.xyz),dot(B,uZ.xyz)); vec2 u=(b.xy/max(-b.z,1e-3)/uLens.xy+uLens.zw)*.5+.5, e=min(u,1.-u); in_=smoothstep(.002,.05,min(e.x,e.y)); if(in_<=0.) return vec3(uv,0.);
    r=clamp(seaRows(u),.002,.998); float a=sheetAt(r).a; if(a>-.02) return vec3(uv,0.); h=max(a,-9e3); }
  return vec3(r,in_*smoothstep(.35,.15,abs(groundFar(r,normalize(B))/length(B)-1.))); }
// A beach under w=seaSwash(): laid over the ground as it is, with its shadows. p: place on the water, slope: of its surface.
vec4 beach(vec2 p,vec2 slope,vec4 w,float pix,vec3 V,vec3 up,float mu,float dist){
  float r=uA.w, sh=smoothstep(-.02,.02,mu); vec3 N=normalize(up-wEast.xyz*slope.x-wNorth.xyz*slope.y), E=airSun(r,mu), S=airSky(mu)+seaLamp(-V*dist,up); float nv=clamp(dot(N,V),.004,1.);
  float fr=(.02+.98*pow(1.-nv,5.))*w.w; vec3 R=reflect(-V,N); R=normalize(R+up*max(0.,.01-dot(R,up))*1.4); vec3 H=normalize(V+uSun.xyz); float ch=max(dot(N,H),1e-3), c2=ch*ch, a2=mix(.03,.006,w.w), D=exp(-(1.-c2)/(c2*a2))/(3.14159*a2*c2*c2);
  vec3 shine=skyAt(R,up,1.5)*fr+E*min(D*(.02+.98*pow(1.-max(dot(V,H),0.),5.))/(4.*max(nv,.1)*max(mu,.1))*max(dot(N,uSun.xyz),0.),6.)*sh*w.w;
  float fo=min(w.y,1.), c=0., thick=.8; if(fo>.004){ vec2 f=p+wAt[6].xy*12.; float t1=texture(tex4,f/3.).r, t2=texture(tex4,f.yx/12.+.3).r, t3=texture(tex4,f/.75).g, near=smoothstep(.02,.004,pix), k=mix(t1*.62+t2*.38,t1*.5+t2*.3+t3*.28,near); c=smoothstep(.95-fo,1.25-fo*.85,k+.10)*smoothstep(0.,.12,fo); c=mix(c,fo*fo*.8*(.45+t2),smoothstep(.6,3.,pix))*.94; thick=mix(.85,.58+.45*k*k+.20*t2*t3+.12*t1,smoothstep(.15,.03,pix)); }
  vec3 white=vec3(.62,.64,.65)*thick*(E*max(mu*.72+.28,0.)*sh+S)/3.14159, silt=vec3(.20,.20,.16)*(E*max(mu,0.)+S)/3.14159; float mud=1.-exp(-w.x*6.), dark=1.-.42*w.z;
  float a=1.-dark*(1.-mud)*(1.-min(fr,1.))*(1.-c); if(a<=.002) return vec4(0.); vec3 L=((silt*mud*(1.-fr)+shine)*(1.-c)+white*c)/a, hL,hT; airHaze(-V,dist,hL,hT); return vec4(seaOut(L*hT+hL)*a,a); }
// From below: the round window of the sky, a mirror of the deep around it.
vec3 fromBelow(vec3 up,vec3 V,vec3 M,float dist,float rough){
  vec3 d=-V, E0=daylight(uA.w,dot(up,uSun.xyz)), r=refract(d,-M,1.333), m=reflect(d,M); m-=up*max(dot(m,up)+.02,0.); vec3 under=waterGlow(normalize(m),1e3,0.,up,E0)*1.15, L=under;
  vec3 side=d-up*dot(d,up); side/=max(length(side),1e-4); L=vec3(0.);                     // slopes too small to see soften the edge of the window
  for(int i=0;i<5;i++){ vec3 N=normalize(M+side*(float(i)-2.)*rough*.8); r=refract(d,-N,1.333); vec3 l=under; if(dot(r,r)>.5){ float ci=max(dot(d,N),0.), ct=dot(r,N), a=(1.333*ci-ct)/(1.333*ci+ct), b=(1.333*ct-ci)/(1.333*ct+ci), F=clamp(.5*(a*a+b*b),0.,1.), cs=max(dot(r,uSun.xyz),0.);
    vec3 S=skyAt(r,up,1.)+airSun(uA.w,dot(up,uSun.xyz))*.3183*(pow(cs,900.)*60.+pow(cs,60.)*2.6+pow(cs,8.)*.3); l=mix(S*1.07,under,F); } L+=l*.2; }
  return L*exp(-uLost.rgb*dist)+waterGlow(d,dist,uKd.w,up,E0); }
void main(){ vec3 vP=vPos, calm=vStill, V=-normalize(vPos), up=normalize(uUp.xyz*(uUp.w+uA.w)+vStill); vec2 uv=gl_FragCoord.xy/uSize.xy;
  // Between the sand and the sea the mesh comes down from the bank like a sheet of glass before the water. What is seen through it is the water where the ray meets the still sea.
  // Where it meets the ground first, or looks up, there is none: the mesh may stand higher than the eye.
  float mesh=length(vPos), wet=1.; if(vSand>0.&&uLost.w<.5){ float s=smoothstep(1.,1.9,vSand), nv0=dot(up,V), sea=max(uUp.w-vLie.x,.01)/max(nv0,.002), bank=groundFar(uv,-V), t=min(sea,bank), over=sea-bank, w=clamp(fwidth(over),.002,1.); if(nv0<.002) over=1e3; wet=1.-s*smoothstep(-w,w,over); if(t>mesh){ vP=-V*mix(mesh,t,s); calm=mix(vStill,-V*t,s); } }
  float dist=length(vP), pix=dist*uB.w; vec2 q=seaQ(calm);
  bool below=uLost.w>.5; float mu=dot(up,uSun.xyz), r=uA.w;
  // Near and flat to the water the depth comes from the bed around the eye, from above from the ground's sheet: it is finer there.
  // Where the picture shows no ground (a small island on an endless sea), the bed is the one the host told.
  float shore=-60.; vec4 sheet=vec4(0.); if(uMore.x>0.){ if(dist>80.){ sheet=sheetFar(uv,-V,dist,shore); float own=shoreAt(uv); if(own>0.&&textureSize(tex5,0).x>=int(uSize.x*.9)&&landBefore(uv,-V,dist)) shore=sheet.a=own; } else { sheet=sheetAt(uv); shore=shoreAt(uv); } } vec3 col=uMore.x>0.&&dist>200.?seaUnder(calm,up,sheet.a,uv):vec3(uv,0.); col.z*=smoothstep(200.,500.,dist); if(col.z>0.){ vec4 s=sheetAt(col.xy); sheet=sheet.a>5e4?s:mix(sheet,s,col.z); }
  bool none=sheet.a>5e4; if(none) sheet=vec4(0.,0.,0.,-4e3);
  float far=uMore.x>0.?max(max(smoothstep(4e3,8e3,dist),1.-uMore.z),none?0.:smoothstep(.12,.35,dot(up,V))*smoothstep(80.,300.,dist)):0., dep=4e3, dc=4e3; if(uRows.y>0.5) far=1.; vec2 rise=vec2(0.), open=vec2(1.);
  if(far<1.){ float lv=bedOf(q,pix); dep=-bedAt(q,lv); if(dep<20.&&dist<4e3){ vec3 b=bedSoft(q,min(max(lv,.5)+1.,5.)); dc=-b.x; rise=b.yz; } }
  if(uRows.y<=0.5&&uMore.z>0.&&dist<2e4){ float lv=bedOf(q,pix); open=mix(seaOpen(q,lv,dist<4e3?bedSoft(q,min(max(lv,.5)+1.,5.)).yz:vec2(0.)),vec2(1.),smoothstep(1e4,2e4,dist)); }
  float nu=max(dot(up,V),.002); if(uMore.x<=0.) sheet=vec4(.32,.27,.19,-dep); if(far>0.){ dep=mix(dep,-sheet.a,far); vec2 z=3.5/vec2(textureSize(tex6,0)); dc=mix(dc,-.25*(shoreFar(uv+z,-V,dist)+shoreFar(uv-z,-V,dist)+shoreFar(uv+vec2(z.x,-z.y),-V,dist)+shoreFar(uv+vec2(-z.x,z.y),-V,dist)),far); }
  float fall=max(fwidth(dep),fwidth(dc));      // of the bed from one point of the picture to the next
  // Shallows calm the waves close by; a pixel of a hundred metres holds open water too, or the sun's path breaks off at every shelf.
  float ice=uMore.y>0.?textureLod(tex7,uv,0.).r:0., still=1.-smoothstep(0.,.35,ice), foam; vec4 sl=seaSlope(q,max(dep,60.*smoothstep(20.,200.,pix)+.02),pix,open.x,foam), sf=seaSurf(q,dc,dep)*open.y; { float near=smoothstep(3.,.6,pix)*(1.-far); sl.xy-=clamp(rise*sf.w,-.7,.7)*near; 
    float face=.12*8.98*sqrt(wNorth.w*max(dc,.02))*max(nu,.05)/pix; foam+=mix(.10*sf.z,sf.y,smoothstep(.5,2.,face))*smoothstep(6.,1.5,pix); }      // fronts thinner than a pixel: their mean
  // Surf lies on a beach. On a wall, and where the picture goes from a rock to the water behind it, the shallows are a line thinner than a pixel: white dashes.
  if(far>0.) foam*=mix(1.,smoothstep(1.2,.5,fall*nu/pix),far);
  sl*=still; foam*=still;
  vec3 M=normalize(up-wEast.xyz*sl.x-wNorth.xyz*sl.y), L;
  // The last way of a wave, on the sand itself: a film of water with its foam, going up and back, and the wet sand it leaves.
  // Only up sand: the bed round the eye knows no land higher than two metres, so the foot of a wall is flat to it. The picture tells how steep the ground is.
  float gentle=1.; if(vSand>0.&&uMore.x>0.){ vec3 P=-V*groundFar(uv,-V), n=cross(dFdx(P),dFdy(P)); gentle=smoothstep(.72,.88,abs(dot(n,up))/max(length(n),1e-12)); }
  float sand=0.; vec4 run=vec4(0.); if(!below&&uMore.x>0.&&uMore.z>0.&&!none&&vSand>0.&&shore>-.17){ float t=groundFar(uv,-V); vec2 g=seaQ(-V*t), slip, slope; float gp=t*uB.w, lv=bedOf(g,gp); slope=bedSoft(g,min(max(lv,.5)+1.,5.)).yz;
    float h=mix(shore,bedAt(g,lv),.8); vec4 w=seaSwash(g,h,slope,beachOpen(g,lv,slope,h).y,gp,slip);      // mostly the bed: every ripple of the sand would cut a tooth into the edge
     // Where that way fades out behind a bank, sand above the waves is dry: the mesh over it is no water, or its cells stand on the beach as dark teeth.
     sand=smoothstep(-.17,.03,shore)*smoothstep(0.,.3,vSand); float edge=max(length(slope)*gp*2.,.004); wet*=1.-sand*smoothstep(-edge,edge,shore-vLie.x); sand*=vLie.y; if(sand>0.) run=beach(g-slip,slope+sl.xy*.12*min(w.x*12.,1.),w,gp,V,up,mu,dist); run*=smoothstep(8.5,5.,mesh*mesh*uB.w/max(uUp.w,.3))*gentle; if(sand>=1.){ if(run.a<=.002) discard; o=run; return; } }
  if(below){ o=vec4(seaOut(fromBelow(up,V,M,dist,sqrt((sl.z+sl.w)*.5)+.01)),1.); return; }
  // The sheet may have half the points of the picture: from orbit the water reaches one of them over the shore, for the ground leaves it a gap there.
  float cov=1.; if(uMore.x>0.){ float w=clamp(fwidth(shore)*.6,.02,30.); float edge=shore; if(dist>3e4){ vec2 z=1.2/vec2(textureSize(tex6,0)); for(int i=0;i<4;i++){ float e=shoreAt(uv+z*vec2(i<2?1.:-1.,(i&1)==0?1.:-1.)); if(e>-60.5) edge=min(edge,e); } w=clamp(w,.02,8.); }
    cov=mix(1.,smoothstep(w,-w,edge),smoothstep(500.,2600.,dist));
    // Close by the ground itself cuts the water, a pixel at a time: its last pixel is half water, told by how far behind it the ground lies.
    // A beach adds no more to that than a pixel covers of the still sea. What jumps farther is the joint of two tiles of the bed, and water there got a dashed line of holes.
    if(dist<500.&&!none){ float gap=groundFar(uv,-V)-dist, g=min(fwidth(gap),pix/max(dot(up,V),.002)); if(textureSize(tex5,0).x>=int(uSize.x*.9)) cov*=mix(smoothstep(0.,max(g,1e-4),gap),1.,smoothstep(300.,500.,dist)); }
    cov*=wet; if(cov<=0.){ if(run.a*sand<=.002) discard; o=run*sand; return; } }
  float var=sl.z+sl.w+1e-5, sg=sqrt(var*.5), nv=dot(M,V); vec3 E=airSun(r,mu), skyE=airSky(mu)+seaLamp(vP,up); float sh=smoothstep(-.02,.02,mu);
  // Seen edge-on, the slopes that lean to the eye fill the view: the mirror looks higher into the sky than flat water would.
  vec3 Vh=V-up*dot(V,up); Vh/=max(length(Vh),1e-4); float lean=var*.5/(max(nv,0.)+sg*.8+1e-4); vec3 W=normalize(M+Vh*(lean+max(.01-nv,0.)*1.1)); nv=clamp(dot(W,V),.004,1.);
  float fr=.02+.98*pow(1.-nv,5.*exp(-2.69*sg))/(1.+22.7*pow(sg,1.5)); vec3 R=reflect(-V,W); R=normalize(R+up*max(0.,.01-dot(R,up))*1.4); vec3 mir=skyAt(R,up,clamp(log2(1.+sg*28.),0.,4.));
  float a2=var+3e-5; vec3 H=normalize(V+uSun.xyz); float ch=max(dot(M,H),1e-3), c2=ch*ch, D=exp(-(1.-c2)/(c2*a2))/(3.14159*a2*c2*c2), ns=max(dot(M,uSun.xyz),0.), F=.02+.98*pow(1.-max(dot(V,H),0.),5.);
  float gl0=max(nu,sg*.75), gs=max(mu,sg*.75); vec3 glit=E*min(F*D*step(0.,dot(M,uSun.xyz)+sg*2.)/(4.*gl0*gs+.004)*max(ns,sg*.35),24.)*sh;
  // Under the surface: the glow of the water itself, and the bed where light still comes back from it.
  vec3 Ed=E*max(mu,0.)*.95+skyE, k=vec3(.34,.055,.022), deepC=vec3(.0028,.0125,.0245)*mix(vec3(1.),vec3(1.5,1.6,.95),smoothstep(120.,8.,dep));
#ifdef SEA_MURK
  // Silt: blue goes first now, and what comes back is the colour of the mud. The losses of clear and of thick water are led over by their logarithms.
  float murk=uMore.y>0.?mix(textureLod(tex7,uv,0.).g,textureLod(tex7,col.xy,0.).g,col.z):0.; k*=exp(vec3(.9,2.5,4.1)*murk); deepC=mix(deepC,murkOf(sheet),murk);
#endif
  float swell=dot(vP-calm,up), crest=clamp((swell+.25)*1.1,0.,1.6)*wState.x; vec3 thin=vec3(.004,.034,.026)*crest*(pow(max(dot(-V,normalize(uSun.xyz-up*mu+1e-4)),0.),3.)*1.1+.12)*(1.-.6*nv);
#ifdef SEA_MURK
  thin*=1.-murk;
#endif
  vec3 body=(deepC+vec3(.02,.075,.07)*clamp(foam,0.,1.)*.45)/3.14159*Ed+thin*(E+skyE)/3.14159, Lw=body; float film=1.;
  // Bodies afloat (a of the marks is 0: icebergs, undersides of floes) have walls, no bed: the bent ray walks through the picture until it meets one.
  bool solid=uMore.y>0.&&dist<6e3&&sheet.a>-3e3&&sheet.a<4.&&textureLod(tex7,uv,0.).a<.5;
  if(solid){ vec3 Rr=refract(-V,normalize(mix(M,up,mix(.6,1.,smoothstep(20.,400.,dist)))),.75); float t=.12, was=0., hitAt=-1., edge=1.; vec4 s=vec4(0.);
    for(int i=0;i<20;i++){ vec3 B=vP+Rr*t; vec3 b=vec3(dot(B,uX.xyz),dot(B,uY.xyz),dot(B,uZ.xyz)); vec2 u1=(b.xy/max(-b.z,1e-3)/uLens.xy+uLens.zw)*.5+.5; if(any(lessThan(u1,vec2(0.)))||any(greaterThan(u1,vec2(1.)))) break;
      vec2 u2=seaRows(u1); bool within=textureLod(tex7,u2,0.).a<.5&&length(B)>groundFar(u2,normalize(B)); if(within){ s=sheetAt(u2); hitAt=t; edge=min(min(u1.x,1.-u1.x),min(u1.y,1.-u1.y)); } if(i>13||(within&&i<13)) { if(i<14) i=13; if(within) t=(was+t)*.5; else { was=t; t=hitAt>0.?(t+hitAt)*.5:t; } if(hitAt<0.) break; } else { was=t; t*=1.65; if(t>70.) break; } }
    // Near the edge of the picture, and past it, the wall straight behind the water stands for the one the bent ray would meet.
    float back=clamp(groundFar(uv,normalize(vP))-dist,.05,70.), bent=hitAt>0.?smoothstep(.0,.08,edge):0.; s=mix(sheet,s,bent); hitAt=mix(back,hitAt,bent);
    { float dv=max(swell-max(s.a,-80.),0.); Lw=seaBed(s.rgb,Ed)*.8*exp(-(k+vec3(0.,.006,.016))*(dv*1.1+hitAt)-.02*hitAt)*smoothstep(60.,8.,hitAt)+body*(1.-exp(-(k*2.+.03)*max(dv,hitAt*.5))); } }
  // A crest in the shallows may stand against the sky: then the picture shows no bed, and sand is taken for it.
  else if(dep<90.||sheet.a>-90.){ float d1=max(dep,0.); vec3 lit=(sheet.a<-3e3?vec3(.32,.27,.19)/3.14159*Ed:seaBed(sheet.rgb,Ed))*exp(-k*2.1*d1), farL=lit+body*(1.-exp(-(k*2.+.03)*d1)); Lw=farL;
    float nearB=smoothstep(2600.,1200.,dist)*uMore.x; if(nearB>0.){ vec3 Rr=refract(-V,M,.75); float ct=max(-dot(Rr,up),.25); vec3 B=vP+Rr*min(max(d1+swell,0.)/ct,60.); vec3 b=vec3(dot(B,uX.xyz),dot(B,uY.xyz),dot(B,uZ.xyz)); vec2 u1=(b.xy/max(-b.z,1e-3)/uLens.xy+uLens.zw)*.5+.5;
      vec2 in1=min(u1,1.-u1); u1=mix(uv,clamp(seaRows(u1),.002,.998),smoothstep(.002,.05,min(in1.x,in1.y)));                     // what lies outside the picture gives way to the bed straight behind
      vec4 s=sheetAt(u1); if(s.a>swell) s=sheet;                      // land before the water, or the sky
      float dv=max(swell-s.a,0.), way=dv/ct; if(s.a<-3e3) nearB=0.; float dm=max(d1+swell,0.); nearB*=smoothstep(3.,1.6,dv/(dm+.4))*max(smoothstep(.02,.2,dv/(dm+.05)),smoothstep(.6,.2,dm));      // a crest against the sky, the beach, or the far deep, has no bed of its own behind it
      vec2 at=seaQ(vP+Rr*way); vec2 step2=fwidth(at); float foot=clamp(max(step2.x,step2.y)*.7,(dist+way)*uB.w*.5/max(nu,.08),1.), cau=dv>.02&&foot<.35?mix(1.,seaCaustic(at+seaQ(uSun.xyz)*dv*.75,dv,foot),smoothstep(.35,.06,foot)*smoothstep(0.,.25,dv)*exp(-dv*.06)*smoothstep(.02,.2,mu)):1.;
      film=mix(1.,smoothstep(0.,.03+pix*.5,dv),nearB); foam+=smoothstep(.10,.015,dv)*sf.z*.55*nearB*(1.-smoothstep(.45,.25,dep)*smoothstep(.01,.05,seaReach(length(rise),open.y))); Lw=mix(Lw,seaBed(s.rgb,Ed)*cau*mix(1.,.62,smoothstep(0.,.05,dv))*exp(-k*dv*1.1-(k+.02)*way)+body*(1.-exp(-(k*2.+.03)*dv)),nearB); } }
  L=Lw*(1.-fr)+(mir*fr+glit)*mix(.35,1.,film);
  float fo=min(max(foam,0.),mix(.86,1.,smoothstep(.01,.2,pix))); if(fo>.004){ vec2 p=q+wAt[6].xy*12.; float t1=texture(tex4,p/3.+sl.xy*.03).r, t2=texture(tex4,p.yx/12.+.3).r, t3=texture(tex4,p/.75).g, near=smoothstep(.02,.004,pix), w=mix(t1*.62+t2*.38,(t1*.5+t2*.3)+t3*.28,near), c=smoothstep(.95-fo,1.25-fo*.85,w+.10)*smoothstep(0.,.12,fo); c=mix(c,fo*fo*.8*(.45+t2),smoothstep(.6,3.,pix));
    // Light goes through foam and comes out on its far side.
    vec3 Nf=normalize(mix(up,M,1.3)); float thick=mix(.85,.58+.45*w*w+.20*t2*t3+.12*t1,smoothstep(.15,.03,pix)); L=mix(L,vec3(.62,.64,.65)*thick*(E*max(dot(Nf,uSun.xyz)*.72+.28,0.)*sh+skyE)/3.14159,c*.94); }
  L=mix(L,vec3(.62,.68,.72)*Ed/3.14159,ice*smoothstep(.5,4.,pix)); L+=seaLampShine(vP,M,clamp(1./var,12.,400.)); vec3 hL,hT;
  // Between the points of a coarse mesh the surface sags by a hundred metres and the air over it grows thicker: from orbit that is a net over the sea.
  float sag=r<5e8?(r-length(uUp.xyz*(uUp.w+r)+calm))/max(dot(up,V),.12)*smoothstep(2e4,1e5,dist):0.;     // a plane does not sag
  airHaze(-V,max(dist-sag,dist*.5),hL,hT); L=L*hT+hL;
  o=mix(vec4(seaOut(L)*cov,cov),run,sand); }
)";
    // The eye under water: what it sees loses its light on the way down to it and on the way to the eye, then the water's own glow.
    static constexpr const char* kDim=R"(
in vec2 vUv;
void main(){ vec3 d=lensRay(vUv); float t=min(groundFar(seaRows(vUv),d),1e4); vec3 p=d*t; float z=max(uKd.w-dot(p,uUp.xyz),0.), foot=t*uB.w, cau=1.; vec3 s=sunUnder(uUp.xyz), n=cross(dFdx(p),dFdy(p)); n*=(dot(n,d)>0.?-1.:1.)/max(length(n),1e-9); float face=dot(n,uUp.xyz), lit=dot(n,s);     // the light net lies on what looks up and to the light, not on the underside of a boat or the far wall of a berg
  if(z>.05&&z<60.&&t<200.) cau=mix(1.,seaCaustic(seaQ(p+s*(z/max(dot(s,uUp.xyz),.35))),z,foot),smoothstep(0.,.4,z)*exp(-z*(.03+.15*uLost.y))*smoothstep(.6,.15,foot)*smoothstep(.02,.2,uSun.w)*smoothstep(-.2,.3,face)*smoothstep(0.,.25,lit));
  o=vec4(rtsEncodeScene(exp(-uLost.rgb*t-uKd.rgb*z)*cau),1.); }
)";
    static constexpr const char* kHaze=R"(
in vec2 vUv;
void main(){ vec3 d=lensRay(vUv); float t=min(groundFar(seaRows(vUv),d),1e4); o=vec4(seaOut(waterGlow(d,t,uKd.w,uUp.xyz,daylight(uA.w,uSun.w))),1.); }
)";
    static constexpr const char* kSky=R"(
layout(std140) uniform U1 { vec4 uAt; };
in vec2 vUv; layout(location=0) out vec4 o;
void main(){ float mu=uAt.x, az=vUv.x*3.14159265, el=vUv.y*vUv.y*1.5707963; o=vec4(seaSky(vec3(cos(el)*cos(az),sin(el),cos(el)*sin(az)),vec3(sqrt(max(0.,1.-mu*mu)),mu,0.),uAt.y),1.); }
)";
    // Foam: walls between bubbles of three sizes; thin foam keeps only the walls.
    static constexpr const char* kFoam=R"(
layout(std140) uniform U0 { vec4 uAt; };   // side of the level, points of it in one of its own
in vec2 vUv; layout(location=0) out vec4 o; uint h2(ivec2 p,int m,uint s){ p=ivec2((p.x%m+m)%m,(p.y%m+m)%m); return hsh(ivec3(p,m),s); }
vec2 cells(vec2 u,int m,uint s){ vec2 f=u*float(m), c=floor(f); f-=c; float a=9., b=9.; for(int y=-1;y<=1;y++) for(int x=-1;x<=1;x++){ vec3 r=h3(h2(ivec2(c)+ivec2(x,y),m,s)); float d=length(vec2(x,y)+r.xy-f); if(d<a){ b=a; a=d; } else if(d<b) b=d; } return vec2(a,b-a); }
vec2 foam(vec2 v){ vec2 w=vec2(cells(v,5,1u).x,cells(v+.37,5,2u).x)-.4, u=v+w*.035; vec2 a=cells(u,9,3u), b=cells(u+w*.02,23,4u), c=cells(u,61,5u), d=cells(u,130,6u); float l=1.-smoothstep(0.,.30,a.y), m=1.-smoothstep(0.,.34,b.y), n=1.-smoothstep(0.,.45,c.y), e=1.-smoothstep(.0,.5,d.y), big=1.-smoothstep(.1,.8,cells(v,4,7u).x);
  return vec2(clamp(l*.34+m*.27+n*.20+e*.10+big*.22,0.,1.),n*.6+e*.4); }
void main(){ vec2 s=vec2(0.); int k=int(uAt.y); for(int j=0;j<k;j++) for(int i=0;i<k;i++) s+=foam((floor(gl_FragCoord.xy)+(vec2(i,j)+.5)/float(k))/uAt.x); o=vec4(s/float(k*k),0.,1.); }
)";
};

} // namespace nemi::render::nereidsea
