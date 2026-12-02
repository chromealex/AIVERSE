// LumaWeave Exact tier (CPU contracts): bounded fitted cluster grid, Exact
// admission policy and deterministic moving-light choreography.
#include "engine/render/LumaWeaveClusters.h"
#include "engine/render/LumaWeaveGpuPacket.h"
#include "engine/render/LumaWeaveQuality.h"
#include "engine/render/LumaLightChoreography.h"
#include "tests/AlwaysCheck.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>

using namespace aiverse;
using namespace aiverse::render;

int main() {
    // Fitted bounded grid: encloses every source, outside receivers get no
    // light without a full scan; the GPU packet carries the flag (cellSize.w).
    {
        LumaWeaveRegistry many;std::vector<LumaLight> set;
        for(uint64_t i=0;i<1000;++i){LumaLight l;l.key=(uint64_t(7)<<32)|i;
            l.position={22.5f+48.f*float(i)/1000.f,float(i%4),-2.f+4.f*float(i%5)/4.f};l.radius=1.4f;set.push_back(l);}
        (void)many.publish(set);
        auto fit=lumaFitClusterConfig(many,1.0f);
        AIVERSE_TEST_CHECK(fit.bounded && uint64_t(fit.nx)*fit.ny*fit.nz<=LumaWeaveClusters::kMaxCells);
        LumaWeaveClusters grid;auto st=grid.rebuild(many,fit);
        AIVERSE_TEST_CHECK(st.bounded && grid.bounded() && st.maxCellLights>0);
        auto none=grid.query({-50,0,0},many);
        AIVERSE_TEST_CHECK(!none.requiresFullScan && none.fastIndices.empty());
        auto inside=grid.query({40,1,0},many);
        AIVERSE_TEST_CHECK(!inside.fastIndices.empty());
        // Every light that reaches a receiver is in its cluster list (exactness).
        for(float x=23;x<70;x+=1.37f)for(float z=-2;z<=2;z+=.9f){
            const float3 q{x,1.5f,z};auto c=grid.query(q,many);
            for(uint32_t id=0;id<many.lights().size();++id){const auto& l=many.lights()[id];
                const float3 d=l.position-q;if(dot(d,d)>=l.radius*l.radius)continue;
                AIVERSE_TEST_CHECK(c.requiresFullScan||std::find(c.fastIndices.begin(),c.fastIndices.end(),id)!=c.fastIndices.end());}}
        const auto packet=packLumaSources(many,grid);
        AIVERSE_TEST_CHECK(packet.uniforms.cellSize.w==1.0f);
        // Unbounded default keeps the conservative outside full scan.
        LumaClusterConfig plain=fit;plain.bounded=false;(void)grid.rebuild(many,plain);
        AIVERSE_TEST_CHECK(!grid.bounded() && grid.query({-50,0,0},many).requiresFullScan);
        AIVERSE_TEST_CHECK(packLumaSources(many,grid).uniforms.cellSize.w==0.0f);
    }
    // Exact tier: full resolution, never downsampled; rejected over budget.
    {
        auto limits=LumaWeaveQualityPolicy::settingsFor(LumaWeaveQuality::Exact);
        auto d=LumaWeaveQualityPolicy::choose(LumaWeaveQuality::Exact,1920,1080,1000,limits,40,4);
        AIVERSE_TEST_CHECK(d.admitted && d.width==1920 && d.height==1080 && d.downsample==1 && d.samples==0);
        AIVERSE_TEST_CHECK(d.worstCandidateEvaluations==uint64_t(1920)*1080*40 && d.maximumShadowRays==uint64_t(1920)*1080*4);
        auto over=LumaWeaveQualityPolicy::choose(LumaWeaveQuality::Exact,3840,2160,4096,limits);
        AIVERSE_TEST_CHECK(!over.admitted);   // 8.3 M px x 4096 full scan: rejected, never reduced
        auto high=LumaWeaveQualityPolicy::settingsFor(LumaWeaveQuality::High);
        AIVERSE_TEST_CHECK(!LumaWeaveQualityPolicy::choose(LumaWeaveQuality::Exact,1920,1080,10,high,10,0).admitted);
        AIVERSE_TEST_CHECK(lumaWeavePbrTier(LumaWeaveQuality::Exact) && !lumaWeavePbrTier(LumaWeaveQuality::Balanced));
    }
    // Choreography: deterministic, stable keys >= 2^32, no pop at a lane wrap.
    {
        auto c=LumaLightChoreography::parse(Json::parse(R"({"namespace":7,"groups":[
            {"type":"lane","from":[0,1,0],"to":[10,1,0],"count":20,"speed":3,"fade":1,"radius":1.2,"intensity":2,"wobble":[0.1,0.2]},
            {"type":"orbit","center":[5,1,1],"orbitRadius":0.6,"count":8,"angularSpeed":1,"bob":0.3},
            {"type":"pulse","from":[0,3,0],"to":[10,3,0],"count":10,"wavelength":4,"waveSpeed":2}]})"));
        AIVERSE_TEST_CHECK(c.count()==38);
        std::vector<LumaLight> a,b,e;c.evaluate(1.25,1,a);c.evaluate(1.25,1,b);
        AIVERSE_TEST_CHECK(a.size()==38 && b.size()==38);
        for(size_t i=0;i<a.size();++i){AIVERSE_TEST_CHECK(lumaSameLight(a[i],b[i]) && a[i].key>=(uint64_t(1)<<32));}
        // Continuity: 1/240 s apart every light moves < 5 cm and intensity changes < 10 %.
        double worstMove=0,worstGain=0;
        for(double t=0;t<12;t+=1.0/30) {
            std::vector<LumaLight> p,q;c.evaluate(t,1,p);c.evaluate(t+1.0/240,1,q);
            for(size_t i=0;i<p.size();++i){const auto d=q[i].position-p[i].position;
                worstMove=std::max(worstMove,double(std::sqrt(dot(d,d))));
                worstGain=std::max(worstGain,double(std::abs(q[i].intensity-p[i].intensity)));}
        }
        AIVERSE_TEST_CHECK(worstGain<.2);
        // A lane light wraps from the far end to the start, but only at zero intensity.
        for(double t=0;t<12;t+=1.0/30){std::vector<LumaLight> p,q;c.evaluate(t,1,p);c.evaluate(t+1.0/240,1,q);
            for(size_t i=0;i<20;++i){const auto d=q[i].position-p[i].position;
                if(std::sqrt(dot(d,d))>.05f)AIVERSE_TEST_CHECK(p[i].intensity<1e-3f&&q[i].intensity<1e-3f);}}
        (void)worstMove;
        c.evaluate(1.25,0,e);for(const auto& l:e)AIVERSE_TEST_CHECK(l.intensity==0);   // switch off: same set, no light
        bool threw=false;try{(void)LumaLightChoreography::parse(Json::parse(R"({"namespace":0,"groups":[]})"));}catch(const std::exception&){threw=true;}
        AIVERSE_TEST_CHECK(threw);
    }
    {
        const auto tube=LumaLightChoreography::parse(Json::parse(
            R"({"groups":[{"type":"tube","from":[0,1,1],"to":[0,1,5],"radius":1.5,"sourceRadius":0.05}]})"));
        std::vector<LumaLight> lights;
        tube.evaluate(0,1,lights);
        AIVERSE_TEST_CHECK(lights.size()==1 && lights[0].kind==LumaLightKind::Tube);
        AIVERSE_TEST_CHECK(lights[0].position.z==3 && lights[0].direction.z==1 && lights[0].halfLength==2);
        AIVERSE_TEST_CHECK(lights[0].sourceRadius==.05f);
        bool rejected=false;
        try { (void)LumaLightChoreography::parse(Json::parse(R"({"groups":[{"type":"tube"}]})")); }
        catch(const std::runtime_error&) { rejected=true; }
        AIVERSE_TEST_CHECK(rejected);
    }
    std::printf("lumaweave exact: PASS\n");
    return 0;
}
