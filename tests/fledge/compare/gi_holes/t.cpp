// Triangles with holes, grains and relief that cast shadows: what is valid, where rays meet them and the words that go to the card. The recorded
// results are those of the C++ before.
#include "engine/render/GiCpuAlphaVisibility.h"
#include "engine/render/LumaGpuAlphaPacket.h"
#include "engine/render/MacroUploadedRelief.h"
#ifdef CAST_PACK
#include "engine/render/LumaGpuReliefPacket.h"
#endif
#include "engine/render/LumaCastRows.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
extern "C" bool gi_trial_holes(fl_arr_GiTri tris, fl_arr_CastCover covers, fl_arr_CastPicture pictures, fl_arr_CastLevel levels, fl_arr_u8 bytes, fl_arr_CastRelief reliefs, fl_arr_f32 heights, fl_arr_f32 normals, fl_arr_f32 rays, fl_arr_f32 a9);
using namespace nemi;
using namespace nemi::render;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static bool chance(uint32_t percent) { return below(100) < percent; }
static float real(double lo, double hi) { return float(lo + (hi - lo) * (below(1u << 24u) / double(1u << 24u))); }

static uint32_t hash = 2166136261u;
static void add(uint32_t bits) {
    for (int i = 0; i < 4; ++i) hash = (hash ^ ((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(float v) {
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    add(v != v ? 1u : bits);
}
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (hash != want) std::printf("FAIL %s: %08x, want %08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}
static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

static std::shared_ptr<const GiCpuAlphaImage> picture() {
    GiCpuAlphaImage im;
    im.filter = GiCpuAlphaFilter(below(3));
    im.repeatU = chance(50);
    im.repeatV = chance(50);
    uint32_t w = 1 + below(16), h = 1 + below(16);
    const uint32_t most = im.filter == GiCpuAlphaFilter::Trilinear ? 1 + below(5) : 1;
    for (uint32_t i = 0; i < most; ++i) {
        GiCpuAlphaLevel l{w, h, {}};
        for (uint32_t j = 0; j < w * h; ++j) l.alpha.push_back(chance(30) ? uint8_t(0) : chance(40) ? uint8_t(255) : uint8_t(below(256)));
        im.levels.push_back(std::move(l));
        if (w == 1 && h == 1) break;
        w = std::max(1u, w / 2), h = std::max(1u, h / 2);
    }
    return std::make_shared<const GiCpuAlphaImage>(std::move(im));
}

struct Ground {
    std::shared_ptr<UploadedMacroHeightGeneration> sent;
    macro::RayReliefSource source;
};
static Ground ground() {
    Ground g;
    auto sent = std::make_shared<UploadedMacroHeightGeneration>();
    auto& p = g.source.material;
    p.mode = macro::MaterialMode::NormalHeight;
    const bool wide = chance(50);
    if (wide) p.mode = macro::MaterialMode::Normal;
    p.maxDetail = 3;
    p.tileMetresU = real(.05, .3);
    p.tileMetresV = real(.05, .3);
    p.maxDisplacementMetres = real(.001, .01);
    p.density = 0;
    if (chance(40)) {
        g.source.mode = macro::RayReliefMode::Composite;
        p.density = real(.2, 1);
        p.grain.seed = below(1u << 30u);
        p.grain.cellMetres = real(.004, .02);
        p.grain.maxDiameter = p.grain.cellMetres * .9f;
        p.grain.minDiameter = p.grain.cellMetres * .4f;
        p.grain.maxHeight = std::min(p.grain.cellMetres * .4f, p.maxDisplacementMetres);
    }
    sent->width = 2 + below(12);
    sent->height = 2 + below(12);
    sent->encoding = wide ? UploadedMacroHeightEncoding::SignedRG16 : UploadedMacroHeightEncoding::RedUNorm8;
    sent->repeat = true;
    sent->nearest = wide;
    if (wide) {
        auto from = std::make_shared<MacroNormalReliefSource>();
        from->tileMetresU = p.tileMetresU;
        from->tileMetresV = p.tileMetresV;
        from->maxDisplacementMetres = p.maxDisplacementMetres;
        sent->derivation = from;
    }
    for (uint32_t i = 0; i < sent->width * sent->height * (wide ? 2u : 1u); ++i) sent->channels.push_back(uint8_t(below(256)));
    g.source.tile = macro::decodeUploadedMacroHeight(*sent, p);
    if (g.source.tile)
        for (const float h : g.source.tile->heights) add(h);
    else add(77u);
    g.sent = std::move(sent);
    return g;
}

struct Scene {
    std::vector<GiGpuBvhTri> triangles;
    std::vector<GiCpuAlphaTriangle> coverage;
    std::vector<std::shared_ptr<const GiCpuAlphaImage>> images;
    std::vector<macro::RayReliefSource> reliefs;
    std::vector<Ground> grounds;
};

static Scene scene(uint32_t count) {
    Scene s;
    const uint32_t pictures = below(4);
    for (uint32_t i = 0; i < pictures; ++i) s.images.push_back(picture());
    if (chance(60)) {
        const uint32_t n = 1 + below(3);
        for (uint32_t i = 0; i < n; ++i) {
            Ground g = ground();
            if (!g.source.tile) continue;
            s.reliefs.push_back(g.source);
            s.grounds.push_back(std::move(g));
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        float3 u{real(-1, 1), real(-1, 1), real(-.3, .3)};
        u = normalize(u);
        float3 v = normalize(cross(float3{real(-.2, .2), real(-.2, .2), 1}, u));
        const float w = real(.1, 1), h = real(.1, 1);
        const float3 a{real(-2, 2), real(-2, 2), real(0, 3)}, b = a + u * w, c = a + v * h;
        GiGpuBvhTri t{{a.x, a.y, a.z, 0}, {b.x, b.y, b.z, 0}, {c.x, c.y, c.z, 0}, {real(0, 1), real(0, 1), real(0, 1), 0}};
        GiCpuAlphaTriangle cov;
        const float2 at{real(-3, 3), real(-3, 3)};
        const uint32_t kind = below(4);
        if (kind == 1 && !s.images.empty()) {
            cov.image = below(uint32_t(s.images.size()));
            for (auto& uv : cov.uv) uv.x = real(-3, 3), uv.y = real(-3, 3);
            for (auto& one : cov.vertexAlpha) one = chance(50) ? 1.f : real(0, 1);
            cov.baseAlpha = real(.5, 1);
            cov.cutoff = real(0, .8);
        } else if (kind == 2) {
            cov.image = GiCpuAlphaTriangle::Grain;
            auto& g = cov.grain.grain;
            g.seed = uint64_t(below(1u << 30u)) << 20u;
            g.cellMetres = real(.005, .05);
            g.maxDiameter = g.cellMetres * real(.6, 1);
            g.minDiameter = g.maxDiameter * real(.3, 1);
            g.maxHeight = g.cellMetres * real(.1, .5);
            g.minAspect = real(.3, 1);
            cov.grain.density = real(.1, 1);
            cov.uv = {float2{at.x, at.y}, float2{at.x + w, at.y}, float2{at.x, at.y + h}};
        } else if (kind == 3 && !s.reliefs.empty()) {
            cov.image = GiCpuAlphaTriangle::Relief;
            cov.reliefSource = below(uint32_t(s.reliefs.size()));
            const auto& p = s.reliefs[cov.reliefSource].material;
            cov.uv = {float2{at.x / p.tileMetresU, at.y / p.tileMetresV}, float2{(at.x + w) / p.tileMetresU, at.y / p.tileMetresV},
                      float2{at.x / p.tileMetresU, (at.y + h) / p.tileMetresV}};
        }
        s.triangles.push_back(t);
        s.coverage.push_back(cov);
    }
    return s;
}

static void spoil(Scene& s) {
    const float wrong[] = {NAN, INFINITY, -1.f, 1e9f, 0.f, 2.f, 20000.f};
    const float bad = wrong[below(7)];
    auto& c = s.coverage[below(uint32_t(s.coverage.size()))];
    auto& t = s.triangles[below(uint32_t(s.triangles.size()))];
    switch (below(14)) {
    case 0: c.uv[below(3)].x = bad; break;
    case 1: c.baseAlpha = bad; break;
    case 2: c.cutoff = bad; break;
    case 3: c.vertexAlpha[below(3)] = bad; break;
    case 4: t.a.x = bad; break;
    case 5: t.albedo.y = bad; break;
    case 6: c.image = below(5); break;
    case 7: c.reliefSource = below(5); break;
    case 8: c.grain.grain.cellMetres = bad; break;
    case 9: c.grain.grain.layoutVersion = uint8_t(below(12)); break;
    case 10: c.grain.density = bad; break;
    case 11: s.coverage.pop_back(); break;
    case 12: c.image = chance(50) ? GiCpuAlphaTriangle::Relief : GiCpuAlphaTriangle::Grain; break;
    default:
        if (!s.images.empty()) {
            GiCpuAlphaImage im = *s.images[0];
            switch (below(6)) {
            case 0: im.filter = GiCpuAlphaFilter(3); break;
            case 1: im.levels[0].width += 1; break;
            case 2: im.levels.clear(); break;
            case 3: im.levels[0].alpha.pop_back(); break;
            case 4: im.levels.push_back({1, 1, {7}}); break;
            default: im.levels[0].height = 0; break;
            }
            s.images[0] = chance(20) ? nullptr : std::make_shared<const GiCpuAlphaImage>(std::move(im));
        }
    }
}


template <class L,class T> L arr(std::vector<T>& v){ return {(decltype(L{}.ptr))v.data(),int64_t(v.size())}; }
int some(uint64_t v){ return int(std::min<uint64_t>(v,1u<<30)); }
CastCover flat(const GiCpuAlphaTriangle& c,size_t at){ const auto& g=c.grain.grain; auto v=[](float2 u){return vec2{u.x,u.y};};
  CastCover o{g.seed,g.cellMetres,g.minDiameter,g.maxDiameter,g.maxHeight,g.minAspect,c.grain.density,g.microShadowStrength,int32_t(g.layoutVersion),v(c.uv[0]),v(c.uv[1]),v(c.uv[2]),c.vertexAlpha[0],c.vertexAlpha[1],c.vertexAlpha[2],c.baseAlpha,c.cutoff,0,some(c.image),int32_t(at)};
  if(c.image==GiCpuAlphaTriangle::Grain)o.kind=-2; if(c.image==GiCpuAlphaTriangle::Relief)o.kind=-3,o.source=some(c.reliefSource); return o; }
int main(int argc,char** argv){ int from=atoi(argv[1]),to=atoi(argv[2]); long good=0,hits=0,rays=0,grainy=0,bumpy=0; double tc=0,tf=0;
  for(int s=from;s<to;++s){ state=uint64_t(s)*0x9E3779B97F4A7C15ull|1; Scene q=scene(1+below(s%40==0?3000:60)); if(chance(30))spoil(q); if(q.coverage.size()!=q.triangles.size())continue;
    std::vector<CastCover> covers; for(size_t i=0;i<q.coverage.size();++i)if(q.coverage[i].image!=GiCpuAlphaTriangle::Opaque)covers.push_back(flat(q.coverage[i],i));
    std::vector<CastPicture> pics; std::vector<CastLevel> lev; std::vector<uint8_t> by; for(auto& im:q.images){ if(!im){pics.push_back({0,0,0,int(lev.size()),0});continue;} pics.push_back({int(im->filter),im->repeatU,im->repeatV,int(lev.size()),int(im->levels.size())}); for(auto& l:im->levels){ lev.push_back({int64_t(l.alpha.size()),int(l.width),int(l.height)}); by.insert(by.end(),l.alpha.begin(),l.alpha.end()); } }
    CastRows cr({},{},0); std::vector<float> hs,ns; for(auto& r:q.reliefs){ cr.add(r); for(float x:r.tile->heights)hs.push_back(x); for(auto& n:r.tile->normals){ns.push_back(n.x);ns.push_back(n.y);ns.push_back(n.z);} }
    std::vector<float> ray; int n=60; for(int i=0;i<n;++i){ float3 o{real(-2,2),real(-2,2),real(-1,4)}; auto& t=q.triangles[below(uint32_t(q.triangles.size()))]; float3 to{(t.a.x+t.b.x+t.c.x)/3,(t.a.y+t.b.y+t.c.y)/3,(t.a.z+t.b.z+t.c.z)/3}; float3 w=normalize(to-o); if(chance(3))w=w*2.f; float lim=chance(3)?-1.f:real(.5,9),lod=chance(2)?NAN:real(-1,5),c0=chance(3)?-1.f:real(0,.01),c1=real(0,.05); if(chance(1))o.x=INFINITY; for(float x:{o.x,o.y,o.z,w.x,w.y,w.z,lim,lod,c0,c1})ray.push_back(x); }
    std::vector<float> x(5+n*9),y(5+n*9); double t0=now();
    auto h=GiCpuAlphaVisibility::buildShared(q.triangles,q.coverage,q.images,q.reliefs); if(h){ x[0]=float(h->alphaBytes());x[1]=float(h->reliefBytes());x[2]=h->maxRayPadding();x[3]=float(h->grainTriangleCount());x[4]=float(h->reliefTriangleCount());
      for(int i=0;i<n;++i){ float* r=&ray[i*10]; auto k=h->traceWithCone({r[0],r[1],r[2]},{r[3],r[4],r[5]},r[6],r[7],{r[8],r[9]}); if(!k)continue; float* o=&x[5+i*9]; o[0]=1;o[1]=k->distance;o[2]=k->normal.x;o[3]=k->normal.y;o[4]=k->normal.z;o[5]=k->albedo.x;o[6]=k->albedo.z;o[7]=float(k->trianglesVisited);o[8]=float(k->nodesVisited); hits+=k->distance<r[6]; ++rays; } }
    double t1=now(); std::vector<GiTri> tr(q.triangles.size()); memcpy(tr.data(),q.triangles.data(),tr.size()*sizeof(GiTri));
    bool f=gi_trial_holes(arr<fl_arr_GiTri>(tr),arr<fl_arr_CastCover>(covers),arr<fl_arr_CastPicture>(pics),arr<fl_arr_CastLevel>(lev),arr<fl_arr_u8>(by),arr<fl_arr_CastRelief>(cr.reliefs),arr<fl_arr_f32>(hs),arr<fl_arr_f32>(ns),arr<fl_arr_f32>(ray),arr<fl_arr_f32>(y)); tc+=t1-t0; tf+=now()-t1;
    bool same=f==bool(h); for(size_t i=0;i<x.size();++i)same=same&&x[i]==y[i]; if(!same){ printf("holes %d DIFFERENT %d %d\n",s,bool(h),f); for(size_t i=0;i<x.size();++i)if(x[i]!=y[i]){printf(" %zu: %g %g\n",i,x[i],y[i]);break;} return 1; }
    good+=f; grainy+=long(x[3]); bumpy+=long(x[4]); }
  printf("holes: same, good %ld hits %ld rays %ld grains %ld reliefs %ld ms %.0f %.0f\n",good,hits,rays,grainy,bumpy,tc*1e3,tf*1e3); }
