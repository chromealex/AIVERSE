#pragma once
// MACRO review overlay; the underlying runtime renderer is unchanged.
// Estimates come from the immutable, authored primary Model before upload.
// Actual tier counters and asynchronous GPU timestamps are kept separate.
#include "engine/render/MacroFrustumEstimate.h"
#include "engine/render/Model.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/Prisma.h"
#include "engine/render/ImGuiLayer.h"
#include "engine/data/Json.h"
#include "imgui.h"
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>

namespace aiverse::bench {
struct MacroReviewHud {
    using Clock=std::chrono::steady_clock;
    render::ImGuiLayer ui;
    bool ready=false,shown=true,sourceValid=false;
    std::string reason="no granular chart snapshot";
    struct MaterialGroup {
        std::string label;
        std::vector<size_t> materials;
        std::array<uint64_t,4> tiers{};
    };
    std::vector<MaterialGroup> groups;
    std::vector<std::string> materialNames;
    std::vector<size_t> sourceMaterials;
    std::vector<render::macro::GrainEstimateTriangle> source;
    void setMaterialGroups(const render::Model& model,const Json& definitions){
        groups.clear();materialNames.clear();
        for(const auto& mat:model.materials)materialNames.push_back(mat.name);
        for(const auto& definition:definitions.items()){
            MaterialGroup group;group.label=definition.getStr("label");
            for(const auto& value:definition["materials"].items()){
                auto it=std::find(materialNames.begin(),materialNames.end(),value.str());
                if(it==materialNames.end())throw std::runtime_error("unknown review grain material");
                group.materials.push_back(size_t(it-materialNames.begin()));
            }
            if(group.label.empty()||group.materials.empty())throw std::runtime_error("empty review grain group");
            groups.push_back(std::move(group));
        }
    }
    std::string centreMaterial()const{
        if(!estimate.centreTriangle || *estimate.centreTriangle>=sourceMaterials.size())return {};
        auto index=sourceMaterials[*estimate.centreTriangle];
        return index<materialNames.size()?materialNames[index]:std::string{};
    }
    render::macro::GrainFrustumEstimate estimate;
    std::array<uint64_t,4> sandTiers{},allTiers{};
    uint64_t frames=0,drawCalls=0,submittedModelTriangles=0;
    int width=0,height=0;
    bool macroOn=false,sky=false,temporal=false,focus=false,gi=false;
    float speed=0,nearMetres=0,shadowTexel=0;
    double fps=0,frameMs=0,estimateMs=0,gpuMs=0;
    bool gpuValid=false;
    uint64_t gpuSamples=0,gpuRejected=0,pendingTag=0;
    gfx::GpuTimingRouter::Subscriber subscriber=0;
    Clock::time_point lastFrame{},lastEstimate{},lastRequest{},lastGpu{};
    static constexpr size_t maxSourceTriangles=100000;
    static constexpr auto interval=std::chrono::milliseconds(250);
    static constexpr auto stale=std::chrono::seconds(2);
    static render::macro::EstimatePoint point(render::float3 p){return {p.x,p.y,p.z};}
    bool reject(const char* why){source.clear();sourceValid=false;estimate={};reason=why;return false;}

    // All-or-nothing snapshot: no false partial estimate when the source
    // is malformed, animated, or exceeds the diagnostic CPU budget.
    bool snapshot(const render::Model& model){
        using namespace render;
        source.clear();sourceMaterials.clear();sourceValid=false;estimate={};
        if(model.bindWorld.size()!=model.nodes.size())return reject("unfinalized model");
        for(size_t n=0;n<model.nodes.size();++n){
            const auto& node=model.nodes[n];
            if(node.mesh<0)continue;
            if(size_t(node.mesh)>=model.meshes.size())return reject("invalid mesh");
            const auto& world=model.bindWorld[n];
            for(const auto& primitive:model.meshes[size_t(node.mesh)].primitives){
                if(primitive.material<0||size_t(primitive.material)>=model.materials.size())return reject("invalid material");
                const auto& m=model.materials[size_t(primitive.material)];
                const auto& mix=m.macroParticleMix;
                const Material* partner=mix.material>=0&&size_t(mix.material)<model.materials.size()&&mix.fraction>0.f
                    ?&model.materials[size_t(mix.material)]:nullptr;
                const auto granular=[](const Material& mat){return mat.macro.mode==macro::MaterialMode::Granular;};
                if(!granular(m)&&(!partner||!granular(*partner)))continue;
                const auto supported=[](const Material& mat){
                    return !mat.shaderGraph&&mat.alpha==AlphaMode::Opaque&&!mat.transparent;
                };
                if(node.skin>=0||primitive.morphTargets||!supported(m)||
                   (partner&&(!supported(*partner)||partner->doubleSided!=m.doubleSided)))
                    return reject("unsupported dynamic or nonopaque granular source");
                const auto chartScale=[](const Material& mat){
                    return std::abs(double(mat.uvScale.x)*mat.uvScale.y*mat.macro.tileMetresU*mat.macro.tileMetresV);
                };
                const auto& reference=granular(m)?m:*partner;
                const double scale=chartScale(reference);
                // Both layers use source UV0, but each may have a different
                // physical chart area. Express both rates on one reference chart.
                const auto rate=[&](const Material& mat){
                    if(!granular(mat))return 0.;
                    const double cell=mat.macro.grain.cellMetres,density=mat.macro.density,uvScale=chartScale(mat);
                    if(!std::isfinite(cell)||cell<=0||!std::isfinite(density)||density<0||density>1||
                       !std::isfinite(uvScale)||uvScale<=0||!std::isfinite(mat.uvRotation))return -1.;
                    return density/(cell*cell)*uvScale/scale;
                };
                const double sites=rate(m),second=partner?rate(*partner):0.;
                if(!std::isfinite(scale)||scale<=0||!std::isfinite(sites)||sites<0||
                   !std::isfinite(second)||second<0)return reject("invalid granular chart rate");
                const size_t first=primitive.firstIndex,count=primitive.indexCount;
                if(first>model.indices.size()||count>model.indices.size()-first||count%3)
                    return reject("invalid source indices");
                if(count/3>maxSourceTriangles-source.size())return reject("granular snapshot exceeds 100k triangles");
                for(size_t i=first;i<first+count;i+=3){
                    macro::GrainEstimateTriangle t;std::array<float2,3> uv{};
                    if(partner)t.mixedSitesPerChartM2.emplace();
                    for(size_t j=0;j<3;++j){
                        const auto index=model.indices[i+j];
                        if(index>=model.vertices.size())return reject("invalid vertex");
                        const auto& v=model.vertices[index];
                        t.points[j]=point(world.transformPoint(v.pos));uv[j]=v.uv;
                        if(partner){
                            const double weight=mix.fraction*(mix.vertexAlpha?double(v.color>>24)/255.:1.);
                            (*t.mixedSitesPerChartM2)[j]=(1.-weight)*sites+weight*second;
                        }
                        if(!macro::estimateFinite(t.points[j])||!std::isfinite(uv[j].x)||!std::isfinite(uv[j].y))
                            return reject("nonfinite granular chart");
                    }
                    // UV offset and rotation preserve area; scale and the
                    // physical tile dimensions set chart-square-metres.
                    const double ux=double(uv[1].x)-uv[0].x,uy=double(uv[1].y)-uv[0].y;
                    const double vx=double(uv[2].x)-uv[0].x,vy=double(uv[2].y)-uv[0].y;
                    t.chartArea=.5*std::abs(ux*vy-uy*vx)*scale;
                    t.sitesPerChartM2=sites;t.doubleSided=m.doubleSided;
                    if(t.mixedSitesPerChartM2&&std::all_of(t.mixedSitesPerChartM2->begin(),
                       t.mixedSitesPerChartM2->end(),[](double rate){return rate==0.;}))continue;
                    if(!std::isfinite(t.chartArea))return reject("nonfinite chart area");
                    if(t.chartArea>0){source.push_back(t);sourceMaterials.push_back(size_t(primitive.material));}
                }
            }
        }
        if(source.empty())return reject("no granular chart triangles");
        sourceValid=true;reason.clear();return true;
    }
    void init(gfx::Device& d,const char* font){
        ready=ui.init(d,font,17.f);
        if(!ready){std::fprintf(stderr,"[macro-hud] UI unavailable; diagnostics remain in report\n");ui.shutdown();}
    }
    void toggle(){shown=!shown;lastEstimate={};}
    void cameraCut(){lastEstimate={};}
    // Called after the existing Device timing router's single poll.
    void poll(gfx::Device& d){
        if(!subscriber)return;
        auto& router=d.gpuTimingRouter();const auto now=Clock::now();
        for(const auto& t:router.take(subscriber)){
            if(t.tag!=pendingTag)continue;
            pendingTag=0;
            gpuValid=t.valid&&std::isfinite(t.milliseconds)&&t.milliseconds>=0;
            if(gpuValid){gpuMs=t.milliseconds;lastGpu=now;++gpuSamples;}
            else ++gpuRejected;
        }
        if(pendingTag&&now-lastRequest>stale){
            router.cancel(subscriber,pendingTag);pendingTag=0;gpuValid=false;++gpuRejected;
        }
    }
    // Sample at most four times per second, with one outstanding request.
    // No waiting, synchronization or destructive backend timing reads.
    void requestGpu(gfx::Device& d,uint64_t tag){
        const auto now=Clock::now();
        if(pendingTag||(lastRequest!=Clock::time_point{}&&now-lastRequest<interval))return;
        lastRequest=now;
        auto& router=d.gpuTimingRouter();
        if(!subscriber)subscriber=router.subscribe();
        if(subscriber&&router.request(d,subscriber,tag))pendingTag=tag;
        else ++gpuRejected;
    }
    bool freshGpu(Clock::time_point now=Clock::now())const{
        return gpuValid&&lastGpu!=Clock::time_point{}&&now-lastGpu<=stale;
    }
    void refreshEstimate(const render::Camera& camera,int w,int h,bool staticSource){
        const auto now=Clock::now();
        if(lastEstimate!=Clock::time_point{}&&now-lastEstimate<interval)return;
        lastEstimate=now;estimate={};estimateMs=0;
        if(!sourceValid||!staticSource)return;
        if(camera.ortho||camera.obliqueClip||camera.useFrustumTangents||
            camera.lensShift.x!=0||camera.lensShift.y!=0||w<=0||h<=0)return;
        render::macro::GrainEstimateView v;
        v.eye=point(camera.eye());const auto view=camera.view();
        v.right={view.at(0,0),view.at(0,1),view.at(0,2)};
        v.up={view.at(1,0),view.at(1,1),view.at(1,2)};
        v.forward={-view.at(2,0),-view.at(2,1),-view.at(2,2)};
        v.tanY=std::tan(double(camera.fovY)*.5);
        v.tanX=v.tanY*camera.projectionAspect(float(w)/float(h));
        v.nearMetres=camera.zNear;v.farMetres=camera.zFar;v.width=w;v.height=h;
        const auto begin=Clock::now();
        estimate=render::macro::estimateGrainsInFrustum(source,v);
        estimateMs=std::chrono::duration<double,std::milli>(Clock::now()-begin).count();
    }
    static std::string count(double value){
        if(!std::isfinite(value)||value<0)return "n/a";
        char b[80];
        if(value>=1.e16){std::snprintf(b,sizeof b,"%.4g",value);return b;}
        std::snprintf(b,sizeof b,"%.0f",value);
        std::string s=b;
        for(int i=int(s.size())-3;i>0;i-=3)s.insert(size_t(i)," ");
        return s;
    }
    static int highest(const std::array<uint64_t,4>& t){
        for(int i=3;i>=0;--i)if(t[size_t(i)])return i;
        return -1;
    }
    static const char* tierName(int t){
        static const char* names[]={"Base","MACRO 1","MACRO 2","MACRO 3"};
        return t>=0&&t<4?names[t]:"No draw";
    }
    static std::string submittedTiers(const std::array<uint64_t,4>& counts){
        std::string result;
        for(int tier=0;tier<4;++tier){
            if(!counts[size_t(tier)])continue;
            if(!result.empty())result+=" + ";
            result+=tierName(tier);
        }
        return result.empty()?"No draw":result;
    }
    void frame(const render::Camera& camera,int w,int h,const render::Renderer3D& renderer,
               const render::Prisma& post,float flySpeed,bool enabled,bool staticSource){
        const auto now=Clock::now();
        double dt=1./60.;
        if(lastFrame!=Clock::time_point{}){
            dt=std::chrono::duration<double>(now-lastFrame).count();
            if(std::isfinite(dt)&&dt>0){
                const double ms=dt*1000.;
                frameMs=frameMs>0?frameMs+.15*(ms-frameMs):ms;
                fps=1000./frameMs;
            }
        }
        lastFrame=now;++frames;width=w;height=h;
        speed=flySpeed;nearMetres=camera.zNear;macroOn=enabled;
        shadowTexel=renderer.shadowWorldTexelMetres();
        sandTiers=renderer.macroGranularDetailDraws();allTiers=renderer.macroDetailDraws();
        const auto& materialTiers=renderer.inspectedMacroTiers();
        for(auto& group:groups){
            group.tiers={};
            for(auto index:group.materials)if(index<materialTiers.size())
                for(size_t t=0;t<4;++t)group.tiers[t]+=materialTiers[index][t];
            if(group.label=="Sand")sandTiers=group.tiers; // compatibility for earlier review reports
        }
        drawCalls=renderer.drawCalls();submittedModelTriangles=renderer.modelStats().triangles;
        sky=post.stats().physicalSkyEncoded;temporal=post.stats().temporalResolved;
        focus=post.stats().macroFocusEncoded;gi=renderer.dynamicGiOverlayEnabled();
        refreshEstimate(camera,w,h,staticSource);
        if(!ready||!shown)return;
        ui.newFrame(std::clamp(dt,.001,.25));
        const auto* vp=ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(ImVec2(vp->Pos.x+14,vp->Pos.y+14),ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(.83f);
        const ImGuiWindowFlags flags=ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoSavedSettings|
            ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoFocusOnAppearing|
            ImGuiWindowFlags_NoNav|ImGuiWindowFlags_NoInputs;
        if(ImGui::Begin("##macro-inspector",nullptr,flags)){
            ImGui::TextColored(ImVec4(.65f,.86f,1.f,1.f),"MACRO  /  LIVE REVIEW");
            ImGui::SameLine();ImGui::TextDisabled("F2 hide");
            ImGui::Separator();
            if(fps>0)ImGui::Text("%.1f FPS  |  frame %.2f ms",fps,frameMs);
            else ImGui::TextUnformatted("FPS: sampling...");
            if(freshGpu(now))ImGui::Text("GPU whole frame: %.2f ms",gpuMs);
            else ImGui::TextDisabled("GPU whole frame: waiting / unavailable");
            ImGui::Text("Native view: %d x %d",w,h);
            ImGui::Spacing();
            ImGui::TextUnformatted("Granular chart in frustum (estimate)");
            if(estimate.valid){
                ImGui::TextColored(ImVec4(1.f,.82f,.47f,1.f),"~ %s grain sites",count(estimate.expectedSites).c_str());
                if(estimate.worldAreaM2<.001)ImGui::Text("Surface: %.2f mm2",estimate.worldAreaM2*1.e6);
                else ImGui::Text("Surface: %.4f m2",estimate.worldAreaM2);
                ImGui::Text("Projected footprint: %s px",count(estimate.projectedPixels).c_str());
                if(estimate.centreChartMetres>0)
                    ImGui::Text("Ground chart before occlusion: %s (%.2f mm)",centreMaterial().c_str(),estimate.centreChartMetres*1000.);
                else ImGui::TextDisabled("Centre ray: no granular chart");
                ImGui::TextDisabled("Before occlusion / LOD; not unique hits");
            }else ImGui::TextDisabled("%s",sourceValid?"Unsupported view/source pose":reason.c_str());
            ImGui::Separator();
            ImGui::Text("Scene peak: %s",macroOn?tierName(highest(allTiers)):"Off");
            ImGui::TextDisabled("Encoded submissions  Base / M1 / M2 / M3");
            if(groups.empty())ImGui::Text("Granular draws: %s",submittedTiers(sandTiers).c_str());
            for(const auto& group:groups){
                const auto& t=group.tiers;
                ImGui::Text("%s  %llu / %llu / %llu / %llu  (%s)",group.label.c_str(),
                    (unsigned long long)t[0],(unsigned long long)t[1],(unsigned long long)t[2],
                    (unsigned long long)t[3],macroOn?submittedTiers(t).c_str():"Off");
            }
            ImGui::Text("All      %llu / %llu / %llu / %llu",(unsigned long long)allTiers[0],
                (unsigned long long)allTiers[1],(unsigned long long)allTiers[2],(unsigned long long)allTiers[3]);
            ImGui::Text("Draw calls: %s | model tris: %s",count(double(drawCalls)).c_str(),count(double(submittedModelTriangles)).c_str());
            ImGui::Text("Sky %s  GI %s  TAA %s  Focus %s",sky?"ON":"--",gi?"ON":"--",temporal?"ON":"--",focus?"ON":"--");
            ImGui::Text("Flight: %.3f mm/s | near: %.3f mm",speed*1000.,nearMetres*1000.);
            ImGui::Text("Shadow texel: %.3f mm",shadowTexel*1000.);
            ImGui::TextDisabled("CPU estimate %.2f ms / 4 Hz",estimateMs);
        }
        ImGui::End();ui.render();
    }
    Json report()const{
        Json j=Json::object();
        j.set("source",Json::string("primary static granular chart triangles; six-plane frustum estimate, pre-occlusion and pre-LOD"));
        j.set("sourceValid",Json::fromBool(sourceValid));j.set("sourceTriangles",Json::number(int64_t(source.size())));
        j.set("sourceError",Json::string(reason));j.set("estimateValid",Json::fromBool(estimate.valid));
        j.set("expectedGrainSites",estimate.valid?Json::number(estimate.expectedSites,3):Json());
        j.set("surfaceM2",estimate.valid?Json::number(estimate.worldAreaM2,9):Json());
        j.set("chartAreaM2",estimate.valid?Json::number(estimate.chartAreaM2,9):Json());
        j.set("projectedFootprintPixels",estimate.valid?Json::number(estimate.projectedPixels,3):Json());
        j.set("centreChartMetres",estimate.valid&&estimate.centreChartMetres>0?Json::number(estimate.centreChartMetres,7):Json());
        j.set("estimateCpuMs",Json::number(estimateMs,6));
        j.set("frames",Json::number(int64_t(frames)));j.set("fps",fps>0?Json::number(fps,3):Json());
        j.set("frameMs",frameMs>0?Json::number(frameMs,3):Json());
        j.set("gpuWholeFrameMs",freshGpu()?Json::number(gpuMs,6):Json());
        j.set("gpuSamples",Json::number(int64_t(gpuSamples)));j.set("gpuRejected",Json::number(int64_t(gpuRejected)));
        j.set("uiReady",Json::fromBool(ready));j.set("width",Json::number(int64_t(width)));j.set("height",Json::number(int64_t(height)));
        j.set("centreChartMaterial",Json::string(centreMaterial()));
        Json groupCounts=Json::object();
        for(const auto& group:groups){
            Json counts=Json::array();
            for(auto n:group.tiers)counts.push(Json::number(int64_t(n)));
            groupCounts.set(group.label,counts);
        }
        j.set("materialGroupDetailDraws",groupCounts);
        Json sand=Json::array(),all=Json::array();
        for(auto n:sandTiers)sand.push(Json::number(int64_t(n)));
        for(auto n:allTiers)all.push(Json::number(int64_t(n)));
        j.set("sandDrawTierSummary",Json::string(macroOn?submittedTiers(sandTiers):"Off"));
        j.set("sandDetailDraws",sand);j.set("allDetailDraws",all);
        j.set("drawCalls",Json::number(int64_t(drawCalls)));
        j.set("submittedModelTriangles",Json::number(int64_t(submittedModelTriangles)));
        j.set("macroOn",Json::fromBool(macroOn));j.set("physicalSkyEncoded",Json::fromBool(sky));
        j.set("dynamicGiBound",Json::fromBool(gi));j.set("temporalResolved",Json::fromBool(temporal));
        j.set("macroFocusEncoded",Json::fromBool(focus));
        return j;
    }
    void shutdown(gfx::Device& d){
        if(subscriber)d.gpuTimingRouter().unsubscribe(subscriber);
        subscriber=0;pendingTag=0;
        if(ready)ui.shutdown();ready=false;
    }
};
}
