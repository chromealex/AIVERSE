#include <random>
#include <chrono>
#include <cstring>
using namespace nemi; using namespace nemi::game;
struct S { PlanetWorld w; std::vector<std::unique_ptr<PlanetSurface>> own; std::vector<const PlanetSurface*> all; PlanetFlora f; };
static void setup(S& s, std::mt19937& g, int cells, int bodies) {
    auto i=[&](int n){return int(g()%unsigned(n));}; auto u=[&](float a,float b){return a+(b-a)*float(g()%100000)/100000.f;};
    s.f.protos_.resize(1);
    for(int b=0;b<bodies;++b){ PlanetBody p; p.id="body"+std::to_string(i(1000)); p.radius=i(8)?u(3,80):u(3e6f,9e6f); p.faceSize=cells?cells:1+i(14); if(i(12)==0) p.kind=PlanetBody::Kind::Star;
        p.seaLevel=i(2)?u(-2,2):-1e9f; p.floraDensity=i(9)?u(0,1.3f):0; p.floraScale=u(.01f,.2f);
        auto q=std::make_unique<PlanetSurface>(); const int n=p.faceSize; q->n_=n; q->radius_=p.radius; const float up=i(3)?.3f:3.f; const bool flat=i(6)==0;
        q->heights_.resize(6*(n+1)*(n+1)); for(auto& h:q->heights_) h=flat?1.f:float(i(33)-12)/16*up;
        q->flags_.resize(6*n*n); for(auto& f:q->flags_) f=uint8_t(i(5)?1:i(16)); if(i(10)==0) q->flags_.resize(size_t(i(6*n*n+1)));
        if(i(2)){ q->k_=2+i(4); q->m_=n*q->k_; q->dh_.resize(6*(q->m_+1)*(q->m_+1)); for(auto& h:q->dh_) h=u(-1,2)*up; }
        s.w.bodies.push_back(p); s.own.push_back(std::move(q)); s.all.push_back(i(15)?s.own.back().get():nullptr); }
}
void NAME(unsigned seed,std::vector<uint32_t>& o){ std::mt19937 g(seed); S s; setup(s,g,0,1+g()%4); s.f.setWorld(*(gfx::Device*)8,s.w,s.all);
    auto put=[&](float f){uint32_t u;std::memcpy(&u,&f,4);o.push_back(u);};
    for(auto& a:s.f.instances()){o.push_back(a.body);o.push_back(a.proto);put(a.local.x);put(a.local.y);put(a.local.z);put(a.up.x);put(a.up.y);put(a.up.z);put(a.yaw);put(a.scale);}
    for(auto& p:s.f.protos_)p.release(); }
double TIME(int cells){ std::mt19937 g(4); S s; do{ s.w={};s.own.clear();s.all.clear(); setup(s,g,cells,1); }while(!s.w.bodies[0].surface()||s.w.bodies[0].floraDensity<.2f||!s.all[0]||s.own[0]->flags_.size()!=size_t(6*cells*cells));
    double best=1e9; for(int k=0;k<9;++k){ auto a=std::chrono::steady_clock::now(); s.f.setWorld(*(gfx::Device*)8,s.w,s.all); best=std::min(best,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()); } printf("%zu plants ",s.f.instances().size()); return best; }
