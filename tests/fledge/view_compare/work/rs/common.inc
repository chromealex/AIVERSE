#include <random>
#include <cstring>
#include <chrono>
using namespace nemi; using namespace nemi::game;
struct Rnd { std::mt19937 g; int i(int n){ return int(g()%unsigned(n)); } float f(float a,float b){ return a+(b-a)*float(g()%100000)/100000.f; } };
static void setup(RegionSwipe& s, MapGrid& g, Rnd& r, bool scripted, int w, int h, int nunits) {
    g.w=w; g.h=h; g.region.assign(w*h,-1); g.territory.assign(w*h,0);
    const int nr=1+r.i(12), block=1+r.i(5), sea=r.i(3)==0?8:0, players=1+r.i(3);
    std::vector<int> br((w/block+1)*(h/block+1)); for(auto& b:br) b=r.i(20)<sea/2?-1:r.i(nr);
    std::vector<int> own(nr+1); for(auto& o:own) o=r.i(players+1);
    const int noise=r.i(3)?0:6;
    for(int c=0;c<w*h;++c){ int b=br[(c/w/block)*(w/block+1)+c%w/block]; g.region[c]=int16_t(b); g.territory[c]=b<0?0:uint8_t(own[b]); if(noise&&r.i(noise)==0) g.territory[c]=uint8_t(r.i(players+1)); }
    if(r.i(15)==0) g.territory.clear();
    std::string cfg=std::string("{\"mergeConnectedTerritory\":")+(r.i(3)?"true":"false")+",\"showControlFlags\":true,\"regionGroups\":{\"enabledVar\":\"on\",\"groupPrefix\":\"g_\"}}";
    s.config_=Json::parse(cfg); s.grid_=&g; s.me_=uint8_t(1+r.i(2));
    std::map<std::string,Real> vars;
    if(scripted){ vars["on"]=Real::fromInt(1); for(int c=0;c<w*h;++c) if(r.i(3)) vars["g_"+std::to_string(c)]=Real::fromInt(r.i(w*h+4)-1); }
    s.rebuildRegions(vars);
    s.anchors.clear(); s.infoAnchors_.clear(); s.units_.clear(); s.reserveCounts_.clear(); s.reserveOrigins_.clear(); s.gestureStarts_.clear(); s.sources.clear(); s.arrows.clear();
    for(int k=0;k<w*h;++k){ int c=r.i(w*h); int q=s.regions_[c]; if(q<0||s.anchors.count(q)) continue; if(r.i(10)==0) continue;
        RegionSwipe::Anchor a; a.region=q; a.owner=g.territory.empty()?uint8_t(r.i(3)):g.territory[c]; a.point={c%w+.5f,.2f,c/w+.5f}; a.landCells=1; s.anchors[q]=a; if(g.region[c]>=0) s.infoAnchors_[g.region[c]]=a; }
    for(int k=0;k<nunits;++k){ RegionSwipe::PreviewUnit u; u.entity.index=uint32_t(k*7%nunits+(r.i(50)==0?1000:0)); u.entity.gen=uint32_t(r.i(3)); 
        int x=r.i(w*256),z=r.i(h*256); if(r.i(4)==0){x=x/256*256+128;z=z/256*256+128;}
        u.x=Real::fromRatio(x,256); u.z=Real::fromRatio(z,256); u.cell=z/256*w+x/256; u.region=s.regions_[u.cell]; if(r.i(6)==0) u.orderRegion=s.regions_[r.i(w*h)]; u.groupEligible=r.i(3)!=0; s.units_.push_back(u); }
    const int ratios[]={35,50,100,1,75}; s.ratio=ratios[r.i(5)]; s.dragging=true; s.cursor={r.f(0,float(w)),0,r.f(0,float(h))};
    std::vector<int> mine; for(auto& [q,a]:s.anchors) if(a.owner==s.me_||r.i(12)==0) mine.push_back(q);
    for(int k=0;k<5&&!mine.empty();++k){ int q=mine[r.i(int(mine.size()))]; if(std::find(s.sources.begin(),s.sources.end(),q)!=s.sources.end()) continue; s.sources.push_back(q); if(r.i(2)) s.gestureStarts_[q]={r.f(0,float(w)),0,r.f(0,float(h))}; }
    if(scripted) for(auto& [q,a]:s.anchors) if(r.i(2)){ s.reserveCounts_[q]=r.i(20); for(int t:s.originalRegionKeys_) if(r.i(5)) s.reserveOrigins_[{q,t}]=r.i(w*h+2)-1; }
}
static void put(std::vector<uint32_t>& o,float f){ uint32_t u; std::memcpy(&u,&f,4); o.push_back(u); }
static render::Camera cam(Rnd& r,int w,int h){ render::Camera c; c.target={r.f(0,float(w)),0,r.f(0,float(h))}; c.distance=r.f(4,60); c.pitch=r.f(.3f,1.5f); c.yaw=r.f(-3,3); return c; }
void NAME(unsigned seed,std::vector<uint32_t>& o){
    Rnd r{std::mt19937(seed)}; RegionSwipe s; MapGrid g; bool scripted=r.i(2); int w=1+r.i(14),h=1+r.i(14);
    setup(s,g,r,scripted,w,h,r.i(60));
    for(int x:s.regions_)o.push_back(x); for(int x:s.canonicalRegions_)o.push_back(x); for(int x:s.originalRegionKeys_)o.push_back(x); o.push_back(s.scriptedGroups_);
    for(int k=0;k<4;++k){ o.push_back(s.valid()); for(auto& u:s.preview()){o.push_back(uint32_t(u.entity.packed()));o.push_back(uint32_t(u.entity.packed()>>32));} o.push_back(s.count()); s.cursor={r.f(-1,float(w+1)),0,r.f(-1,float(h+1))}; }
    for(auto& [q,a]:s.anchors){ auto b=a; if(r.i(2)) b.point={r.f(0,float(w)),.2f,r.f(0,float(h))}; auto p=s.controlFlagPoint(b); put(o,p.x);put(o,p.y);put(o,p.z); }
    double time=r.i(100000)/997.0; for(int k=r.i(4);k>0;--k) s.arrows.push_back({{r.f(0,14),0,r.f(0,14)},{r.f(0,14),0,r.f(0,14)},time+r.f(-.2f,1.5f)});
    auto c=cam(r,w,h); float W=r.f(50,2000),H=r.f(50,1200);
    std::function<float(float,float)> ground; if(r.i(3)) ground=[](float x,float z){return x*.1f-z*.07f+x*z*.01f;};
    for(auto& t:s.strokes(c,W,H,time,ground)){put(o,t.a.x);put(o,t.a.y);put(o,t.b.x);put(o,t.b.y);put(o,t.width);put(o,t.alpha);put(o,t.highlight);o.push_back(t.shadow);}
    o.push_back(uint32_t(s.arrows.size()));
    for(auto& q:s.controlFlags(c,W,H)){put(o,q.x);put(o,q.y);}
}
double TIME(int what,int n){
    Rnd r{std::mt19937(5)}; RegionSwipe s; MapGrid g; int w=48,h=32; unsigned seed=5;
    do { r.g.seed(seed++); setup(s,g,r,false,w,h,300); s.config_=Json::parse("{\"mergeConnectedTerritory\":true}"); } while(!s.valid()||s.preview().empty()||s.sources.size()<2);
    auto c=cam(r,w,h); c.distance=60; c.target={24,0,16}; c.pitch=1; c.yaw=0; std::function<float(float,float)> ground=[](float x,float z){return x*.01f;}; std::map<std::string,Real> vars; size_t sum=0;
    double best=1e9; for(int k=0;k<7;++k){ auto a=std::chrono::steady_clock::now();
        for(int i=0;i<n;++i){ if(what==0) s.rebuildRegions(vars); if(what==1) sum+=s.valid(); if(what==2){ s.cacheTick_=UINT32_MAX; sum+=s.preview().size(); } if(what==3) sum+=s.strokes(c,1280,800,2,ground).size(); if(what==4) sum+=size_t(s.controlFlagPoint({.region=s.regions_[5],.owner=g.territory[5]}).x); }
        best=std::min(best,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/n); }
    volatile size_t keep=sum; (void)keep; return best;
}
