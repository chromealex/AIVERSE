
// Old code of the MARKUP window against the new one, on random input.
#include "engine/markup/MarkupWindow.h"
#include "engine/markup/MarkupRepro.h"
#include "engine/i18n/Localization.h"
#include <cstdarg>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <random>
#include <iostream>
#include "imgui.h"
namespace nemi::client {
#define MarkupView OldView
}
#undef MarkupView
#include "oldview.h"
using namespace nemi;
#undef IM_ASSERT
struct Rec{ std::vector<markup::PaintPiece> v; ImVec2 c;float cr,ca,cb;int cn;
 using P=markup::PaintPiece; static markup::Point m(ImVec2 a){return {a.x,a.y};}
 void put(int w,ImU32 c,ImVec2 a,ImVec2 b,ImVec2 cc={},ImVec2 d={},float wide=0,float soft=0,int s=0){v.push_back({w,c,m(a),m(b),m(cc),m(d),wide,soft,s});}
 void AddLine(ImVec2 a,ImVec2 b,ImU32 c,float t){put(P::Line,c,a,b,{},{},t);}
 void AddRect(ImVec2 a,ImVec2 b,ImU32 c,float r,int,float t){put(P::Box,c,a,b,{},{},t,r);}
 void AddRectFilled(ImVec2 a,ImVec2 b,ImU32 c,float r=0){put(P::Box,c,a,b,{},{},0,r);}
 void AddQuadFilled(ImVec2 a,ImVec2 b,ImVec2 cc,ImVec2 d,ImU32 c){put(P::Four,c,a,b,cc,d);}
 void AddTriangleFilled(ImVec2 a,ImVec2 b,ImVec2 cc,ImU32 c){put(P::Three,c,a,b,cc);}
 void AddEllipse(ImVec2 a,ImVec2 r,ImU32 c,float,int n,float t){put(P::Round,c,a,r,{},{},t,0,n);}
 void AddEllipseFilled(ImVec2 a,ImVec2 r,ImU32 c,float,int n){put(P::Round,c,a,r,{},{},0,0,n);}
 void AddCircle(ImVec2 a,float r,ImU32 c,int n,float t){put(P::Round,c,a,{r,r},{},{},t,0,n);}
 void AddCircleFilled(ImVec2 a,float r,ImU32 c,int n=0){put(P::Round,c,a,{r,r},{},{},0,0,n);}
 void PathArcTo(ImVec2 a,float r,float x,float y,int n){c=a;cr=r;ca=x;cb=y;cn=n;}
 void PathStroke(ImU32 k,int,float t){put(P::Arc,k,c,{cr,0},{ca,cb},{},t,0,cn);}
 void AddText(ImVec2 a,ImU32 c,const char* s){put(P::Number,c,a,{},{},{},0,0,atoi(s));}
};
static float EM=10,LINE=12;struct{ImVec2 ItemSpacing;}STYLE;
static std::vector<std::string> said;
static void wrapped(const char* f,...){char b[4096];va_list a;va_start(a,f);vsnprintf(b,sizeof b,f,a);va_end(a);said.push_back(b);}
static constexpr ImU32 Accent=IM_COL32(254,111,3,255);
namespace ImGui2{ static float GetFontSize(){return EM;} static ImVec2 CalcTextSize(const char*){return {0,0};}
 static void TextWrapped(const char* f,...){char b[4096];va_list a;va_start(a,f);vsnprintf(b,sizeof b,f,a);va_end(a);said.push_back(b);}
 static void Text(const char* f,...){char b[4096];va_list a;va_start(a,f);vsnprintf(b,sizeof b,f,a);va_end(a);said.push_back(b);}
 static void TextUnformatted(const char* s){said.push_back(s);} }
#define ImGui ImGui2
#define ImDrawList Rec
struct Old{
    static void stroke(ImDrawList* dl,const markup::Stroke& s,ImVec2 origin,ImVec2 size,int number=0) {
        if (s.points.empty()) return;
        const auto map=[&](markup::Point p){return ImVec2(origin.x+p.x*size.x,origin.y+p.y*size.y);};
        const auto a=map(s.points.front()),b=map(s.points.back());
        const float w=ImGui::GetFontSize()*.17f;
        // Two passes: soft glow, then the crisp accent line.
        for (int pass=0;pass<2;++pass) {
            const ImU32 color=pass?Accent:IM_COL32(254,111,3,70);
            const float t=pass?w:w*3.2f;
            if (s.tool==markup::Tool::Pen) {
                for (std::size_t i=1;i<s.points.size();++i)
                    dl->AddLine(map(s.points[i-1]),map(s.points[i]),color,t);
            } else if (s.tool==markup::Tool::Rectangle) {
                const ImVec2 lo(std::min(a.x,b.x),std::min(a.y,b.y)),hi(std::max(a.x,b.x),std::max(a.y,b.y));
                if(!pass)dl->AddRectFilled(lo,hi,IM_COL32(254,111,3,26),w*2.5f);
                dl->AddRect(lo,hi,color,w*2.5f,0,t);
            } else if (s.tool==markup::Tool::Ellipse) {
                const ImVec2 center((a.x+b.x)*.5f,(a.y+b.y)*.5f);
                const ImVec2 r(std::abs(a.x-b.x)*.5f,std::abs(a.y-b.y)*.5f);
                if(!pass)dl->AddEllipseFilled(center,r,IM_COL32(254,111,3,26),0,64);
                dl->AddEllipse(center,r,color,0,64,t);
            } else {
                const float dx=b.x-a.x,dy=b.y-a.y,len=std::hypot(dx,dy);
                if (len>1.f) {
                    const float ux=dx/len,uy=dy/len,head=w*5.f;
                    const ImVec2 base(b.x-head*ux,b.y-head*uy);
                    dl->AddLine(a,base,color,t);
                    dl->AddTriangleFilled(b,ImVec2(base.x+head*.45f*uy,base.y-head*.45f*ux),
                        ImVec2(base.x-head*.45f*uy,base.y+head*.45f*ux),color);
                }
            }
        }
        if (number>0) {
            // Numbered badge at the mark's top-left corner (the agent text numbers regions the same way).
            const ImVec2 at=s.tool==markup::Tool::Rectangle||s.tool==markup::Tool::Ellipse?
                ImVec2(std::min(a.x,b.x),std::min(a.y,b.y)):a;
            const float r=ImGui::GetFontSize()*.62f;
            dl->AddCircleFilled(ImVec2(at.x+1,at.y+2),r+1,IM_COL32(0,0,0,110));
            dl->AddCircleFilled(at,r+1.5f,IM_COL32_WHITE);
            dl->AddCircleFilled(at,r,Accent);
            char label[16];std::snprintf(label,sizeof label,"%d",number);
            const auto ts=ImGui::CalcTextSize(label);
            dl->AddText(ImVec2(at.x-ts.x*.5f,at.y-ts.y*.5f),IM_COL32_WHITE,label);
        }
    }
    static std::string historyLabel(const std::string& value,std::initializer_list<std::string_view> allowed) {
        for(auto x:allowed)if(value==x)return value;
        return "unknown";
    }
    static void drawBridgeHistoryState(const Json& state) {
        const auto status=historyLabel(state.getStr("status"),{"queued","accepted","rejected","rolled_back","failed","relaunch"});
        const auto carry=historyLabel(state["carry_over"].getStr("state"),{"none","proposed","applied","carried_over","refused"});
        ImGui::TextWrapped("Bridge snapshot: %s; project carry-over: %s",status.c_str(),carry.c_str());
        // Build ids and commits are identifiers, never file paths or markup.
        const auto safeId=[](const std::string& id){
            if(id.empty()||id.size()>64)return false;
            for(char c:id)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||
                               c=='-'||c=='_'||c=='.'||c=='+'))return false;
            return true;
        };
        const auto build=state["carry_over"].getStr("build");
        const auto commit=state["carry_over"].getStr("commit");
        if(safeId(build))ImGui::TextWrapped("Build: %s",build.c_str());
        if(safeId(commit))ImGui::TextWrapped("Commit: %s",commit.c_str());
        const auto& options=state["options"];
        if(options.isArray()&&options.size()<=2&&!options.items().empty()) {
            std::string text;
            for(const auto& o:options.items()) {
                if(!text.empty())text+=", ";
                text+=historyLabel(o.str(),{"preview","relaunch"});
            }
            ImGui::TextWrapped("Offered: %s",text.c_str());
        }
        const auto option=state.getStr("option");
        if(!option.empty())ImGui::TextWrapped("Selected: %s",historyLabel(option,{"preview","relaunch"}).c_str());
        const auto& logic=state["logic"];
        if(logic.isObject()) {
            const auto label=historyLabel(logic.getStr("state"),{"pending","live_data","live_module","live_module_static",
                "live_twin","live_twin_static","preview_only","hot_relaunch_required","relaunched","rejected","rolled_back","failed"});
            ImGui::TextWrapped("Logic: %s",label.c_str());
            if(label=="live_twin") {
                // The Lua twin runs now; the C++ stays the source and is owed the same edit.
                const auto port=historyLabel(logic.getStr("cpp_port"),{"required","recorded","committed","in_build","refused"});
                ImGui::TextWrapped("C++ port: %s",port.c_str());
                const auto& tp=logic["twin_parity"];
                if(tp.isObject()&&tp.getBool("ok")&&tp["ticks"].isNumber())
                    ImGui::Text("Lua twin = C++ for %lld ticks",static_cast<long long>(tp.getInt("ticks")));
            }
            if(label=="live_module"&&logic.getInt("version",0)>0)
                ImGui::Text("Module version: %lld",static_cast<long long>(logic.getInt("version")));
            if(logic.getBool("previous_kept"))ImGui::TextUnformatted("Previous module retained.");
            if(logic.getBool("next_build_only"))ImGui::TextUnformatted("C++ change in a later build only.");
            const auto& parity=logic["parity"];
            if(parity.isObject()) {
                if(!parity.getBool("restored")||!parity.getBool("comparable")||parity["equal"].type()!=Json::Type::Bool)
                    ImGui::TextUnformatted("Lua/C++ parity: not comparable or not reported.");
                else {
                    ImGui::Text("Lua/C++ parity: %s",parity.getBool("equal")?"match":"differs");
                    if(parity["differences"].isArray())ImGui::Text("Reported differences: %zu",parity["differences"].size());
                }
            }
        }
    }

 enum class Icon { Pen, Box, Oval, Arrow, Redact, Undo, Clip, Refresh, Camera };
 static void icon(Rec* dl,Icon icon,bool on,bool under,ImVec2 lo,ImVec2 hi,float side){
        const float rr=side*.26f;
        if(on)dl->AddRectFilled(lo,hi,Accent,rr);
        else if(under)dl->AddRectFilled(lo,hi,IM_COL32(255,255,255,24),rr);
        const ImU32 c=on?IM_COL32_WHITE:IM_COL32(214,220,230,255);
        const float t=std::max(1.5f,side*.055f);
        const ImVec2 m((lo.x+hi.x)*.5f,(lo.y+hi.y)*.5f);
        const float k=side*.22f;
        switch(icon) {
        case Icon::Pen:
            dl->AddLine(ImVec2(m.x-k,m.y+k),ImVec2(m.x+k*.75f,m.y-k*.75f),c,t*1.6f);
            dl->AddTriangleFilled(ImVec2(m.x-k*1.15f,m.y+k*1.15f),ImVec2(m.x-k*.55f,m.y+k*.95f),ImVec2(m.x-k*.95f,m.y+k*.55f),c);break;
        case Icon::Box: dl->AddRect(ImVec2(m.x-k,m.y-k*.8f),ImVec2(m.x+k,m.y+k*.8f),c,k*.25f,0,t);break;
        case Icon::Oval: dl->AddEllipse(m,ImVec2(k*1.05f,k*.8f),c,0,32,t);break;
        case Icon::Arrow:
            dl->AddLine(ImVec2(m.x-k,m.y+k),ImVec2(m.x+k*.55f,m.y-k*.55f),c,t);
            dl->AddTriangleFilled(ImVec2(m.x+k,m.y-k),ImVec2(m.x+k*.15f,m.y-k*.85f),ImVec2(m.x+k*.85f,m.y-k*.15f),c);break;
        case Icon::Redact:
            dl->AddRectFilled(ImVec2(m.x-k,m.y-k*.55f),ImVec2(m.x+k,m.y+k*.55f),c,k*.15f);
            dl->AddRectFilled(ImVec2(m.x-k*.7f,m.y-k*.2f),ImVec2(m.x+k*.7f,m.y+k*.2f),on?Accent:IM_COL32(18,21,27,255));break;
        case Icon::Undo:
            dl->PathArcTo(m,k*.85f,3.1416f*1.05f,3.1416f*2.35f,16);dl->PathStroke(c,0,t);
            dl->AddTriangleFilled(ImVec2(m.x-k*1.25f,m.y-k*.05f),ImVec2(m.x-k*.45f,m.y-k*.05f),ImVec2(m.x-k*.85f,m.y+k*.55f),c);break;
        case Icon::Clip:
            dl->AddRect(ImVec2(m.x-k,m.y-k*.7f),ImVec2(m.x+k,m.y+k*.7f),c,k*.15f,0,t);
            dl->AddCircleFilled(m,k*.32f,on?IM_COL32_WHITE:IM_COL32(255,80,80,255));break;
        case Icon::Refresh:
            dl->PathArcTo(m,k*.85f,-0.4f,4.6f,18);dl->PathStroke(c,0,t);
            dl->AddTriangleFilled(ImVec2(m.x+k*.85f,m.y-k*.05f),ImVec2(m.x+k*.4f,m.y-k*.55f),ImVec2(m.x+k*1.3f,m.y-k*.55f),c);break;
        case Icon::Camera:
            // Four-way move glyph: the map camera.
            dl->AddLine(ImVec2(m.x-k,m.y),ImVec2(m.x+k,m.y),c,t);dl->AddLine(ImVec2(m.x,m.y-k),ImVec2(m.x,m.y+k),c,t);
            for(int d=0;d<4;++d){const float sx=d==0?1.f:d==1?-1.f:0.f,sy=d==2?1.f:d==3?-1.f:0.f;
                const ImVec2 tip(m.x+sx*k*1.1f,m.y+sy*k*1.1f);
                dl->AddTriangleFilled(tip,ImVec2(tip.x-sx*k*.45f+sy*k*.35f,tip.y-sy*k*.45f+sx*k*.35f),
                    ImVec2(tip.x-sx*k*.45f-sy*k*.35f,tip.y-sy*k*.45f-sx*k*.35f),c);}
            break;
        }
 }
 static void open(Rec* dl,markup::ViewRect r){const ImVec2 a(float(r.x),float(r.y)),b(float(r.x+r.width),float(r.y+r.height));
        // Translucent round glass button with a pencil (Debug only); the game stays visible beneath it.
        const ImVec2 m((a.x+b.x)*.5f,(a.y+b.y)*.5f);
        const float R=float(r.width)*.5f,k=R*.56f;
        dl->AddCircleFilled(m,R,IM_COL32(18,20,27,92),48);
        dl->AddCircle(m,R-.5f,IM_COL32(255,255,255,46),48,1.f);
        // Pencil, tip down-left: body, accent band, tip.
        const ImVec2 u(.7071f,-.7071f),n(.7071f,.7071f);   // along the pencil / across it
        const float w=k*.36f;
        const auto at=[&](float along,float across){return ImVec2(m.x+u.x*along+n.x*across,m.y+u.y*along+n.y*across);};
        const ImU32 body=IM_COL32(255,255,255,200),accent=IM_COL32(254,111,3,215);
        dl->AddQuadFilled(at(-k*.45f,-w),at(k*.85f,-w),at(k*.85f,w),at(-k*.45f,w),body);
        dl->AddQuadFilled(at(k*.85f,-w),at(k*1.15f,-w),at(k*1.15f,w),at(k*.85f,w),accent);
        dl->AddTriangleFilled(at(-k*.45f,-w),at(-k*.45f,w),at(-k*1.15f,0),body);
 }
 static std::string g1(){std::string t,*text=&t;
            *text+="\nSupported live correction: Material; target material:TYPE:CHOICE:INDEX; payload UTF-8 JSON with exact publication/version strings, baseColor (linear RGB), roughness and metallic in [0,1]. Shared appearance, not a per-entity edit.\n";
            *text+="Supported texture correction: Texture; same material target; payload {publication,version,graph}. Texture Graph v1, size <=512, <=32 procedural nodes, outputs color, normal, metallicRoughness, ao, emissive. No external files or custom kernels. CPU/GPU Auto; supported procedural graphs can use CPU generation when resident GPU compute is unavailable.\n";
            *text+="Ready-made textures: Kind Texture, same target and exact publication/version; LPIMG1 binary packet via tools/agent_bridge/pack_texture.py, outer payload_base64. Opaque PBR only; PNG (JPEG for color/emissive), equal square 8..1024, 8 MiB encoded and 4 Mi texels aggregate. See docs/livepatch.md.\n";
            *text+="ShaderGraph correction: Kind ShaderGraph; same material target and exact publication/version; payload {publication,version,graph}; material-domain Shader Graph v1, <=48 nodes, <=4 base texture samples, fragment outputs color, roughness, metallic, occlusion, emission, normal. Existing opaque PBR or compatible graph only; no external texture dependencies or vertex outputs. Custom code: node {\"op\":\"expression\",\"inputs\":[up to 4 node ids],\"expr\":\"...\"} with inputs a b c d, pi, time, + - * /, swizzles .x/.rgba, functions sin cos tan abs sign floor ceil fract sqrt exp exp2 log log2 normalize saturate length dot min max step pow mod atan2 mix clamp smoothstep vec4(); compiled for every backend. See docs/livepatch.md.\n";
            *text+="PRISMA correction: Kind PresentationSettings; target prisma:PUBLICATION from current primary-camera encoded effects. Exact JSON {publication,version,effect,values}; values is a nonempty partial map of absolute catalog numeric/RGB fields from that effect. Enable/disable/add/remove go through prisma-stack, not here; no HDR mode, resource paths, history, shader graph or camera edits. Zero AO/SSR intensity not accepted in this stage. Exposure is colorGrade exposure in stops, not automatic metering. Preview requires that the edited pass encodes.\n";
            *text+="PRISMA stack: Kind PresentationSettings, prisma-stack:PUBLICATION, exact JSON {publication,version,effects}. effects maps a catalog effect id to true (enable; add with defaults when absent), false (disable, stays in the stack), null (remove) or an object of values (add or replace, strict catalog parse). Only ids from 'PRISMA effects that can be added' may be added; the post graph, external upscaler and ray-traced reflections can only be disabled/removed. Order is the fixed physical pipeline order; for a custom order replace the frame compositor through prisma-graph. Preview verifies a rendered frame of this view with the new stack; per-effect encoded tells whether each pass actually ran.\n";
            *text+="PRISMA HDR output: Kind PresentationSettings, prisma-output:PUBLICATION, exact JSON {publication,version,values}. Partial values: toneMapping boolean (existing ACES-like operator), manualExposure boolean and manualEV [-12,12] stops only when manualAvailable=true. manualEV requires effective manual mode. Requires encoded HDR composite and exposure pass if edited.\n";
            *text+="PRISMA post graph: Kind PresentationSettings, prisma-graph:PUBLICATION, exact JSON {publication,version,shaderGraph} or {publication,version,compositor}, at most 64 KiB. shaderGraph replaces the listed encoded postfx Shader Graph effect (domain postfx, <=64 nodes, <=4 already resident textures, color output); compositor replaces the listed fully encoded frame compositor (existing compositor schema, <=12 passes, only cameraInputs already listed). No adding/removing the compositor (effects: prisma-stack), new texture paths or camera dependencies. Candidate pipelines are built before publish; preview verifies the exact new graph or full compositor pass count encodes.\n";
            *text+="PRISMA HDR format: Kind PresentationSettings, prisma-hdr:PUBLICATION, exact JSON {publication,version,mode}; mode on/off/auto. Only listed compatible fixed-resolution views, alternate color preflight and verified actual format/composite required. HDR-only exposure is omitted in SDR. Resize/quality changes or fallback do not verify; external HDR environment override, temporal/upscale/compositor and unsupported effects excluded.\n";
            *text+="SPECTRAFX correction: Kind Effect; target effect:ID from active CPU billboard list or gpu-effect:PUBLICATION from dedicated GPU/twin or shared GPU source list; JSON {publication,version,tint,size}, exact decimal-string identity, absolute RGBA multipliers [0,1] and size [0.25,4]. Whole eligible effect, render-only, not emission or simulation; shared plain GPU billboard sources supported; graph GPU/CPU-owned procedural, expanded and compatible custom-material sources are listed with sizeFixed=true (size must equal 1, exact particle count unknown). No crystals, trails, lights or meshes. Gas volumes and eligible coupled gas/particle pairs: target volume-effect:PUBLICATION from volume list; same payload, size must equal 1, one optical tint/opacity applied to both contributions of a coupled pair; no grid, particle or coupling changes. Independent volumetric particle graphs: volume-particle-effect:PUBLICATION, same payload, size=1, optical tint/opacity only. See docs/livepatch.md.\n";
            *text+="Emission: Kind Effect, emission-effect:PUBLICATION, exact JSON {publication,version,burstsPerSecond,particleLifetime,particleSpeed}. Absolute rate [0,120], lifetime [.01,60] seconds, speed [0,500]. Future births only; unchanged paused image, no graph/VM replacement or existing particle change.\n";
            *text+="Scheduler spawn: Kind Effect, spawn-effect:PUBLICATION, exact JSON {publication,version,particlesPerSecond,particlesPerMeter,particleLifetime,particleSpeed,spread}. Both rates [0,100000] particles (not bursts), lifetime (0,3600] seconds, speed [0,10000], spread [0,1]. Future births only, same paused-frame rule. Startup burst, seed, caps and current pose unchanged.\n";
            *text+="Program migration: Kind Effect, program-effect:PUBLICATION, exact JSON {publication,version,program}. Program is bounded validated particleProgram v1 Spawn/Update only; cannot introduce parameter lanes. Up to four retained private generations per eligible CPU/GPU-owned source, no raw shader or graph resource paths. ParticleProgram expressions support bounded {curve:[[t,value],...],t:expression} with 2..8 ordered normalized keys; default input ageNormalized. Curves can drive size, velocity components and tint, within GPU VM budgets. New births only; old particles retain old VM. One source appearance applies to all retained generations; each must draw or have a published empty stream before optical preview verification. Paused program-edit image unchanged; rollback before the next normal presentation frame.\n";
            *text+="Graph migration: Kind Effect, graph-effect:PUBLICATION, exact JSON {publication,version,graph,overrides}. Full v1/v2 graph, max 16 KiB plus 4 KiB overrides; GPU-compatible single emitter only; deterministic legacy sizeOverLife/color/drag curves supported without collision or random ranges. Existing names/slots retained, bounds may widen, new declared lanes get defaults; Data Interfaces unchanged. No external resources, collision, volume or unsupported GPU modules. If graphIsBase=true the listed graph is authoring reference; currentProgram is authoritative. New births only; rollback before normal frame.\n";
            *text+="New types from scratch: Kind Logic, target types, exact JSON {\"add\":{\"<new id>\":{<rules type block with its view block: shape or model, scale, materials...>}},\"spawn\":[{\"type\",\"owner\",\"x\",\"z\"}]} (spawn optional, <=16 types, <=64 spawns, <=256 KiB). New ids only, appended after the listed ones; existing types are edited with look:/model:/rules. The match reopens at the same paused tick with the extended rules (state hash checked), then the spawns are recorded as object edits; rollback reopens the previous rules. A new type's model can be uploaded first with Kind Model or reference a project file. See docs/livepatch.md Stage 46.\n";
            *text+="Entity effects: Kind Effect, target fx-entities, exact JSON {version,spectraFx}: version = the listed layer version (decimal string), spectraFx = a docs/spectrafx-entity-effects.md block {entities:{SELECTOR:{attach:[...],on:{...}}}} or null to clear. The layer is read after rules and map: a selector's attach list replaces the inherited one (attach:[] removes), on cues replace or switch off (null). Selectors: *, unit, structure, projectile, type:ID, player:N, weapon:ID, ability:ID. Effect names must resolve to fx/gpu/NAME.gpu.json or fx/NAME.json (upload new files first with Kind Asset). Presentation only; attachments restart quietly (no spawned cues); particles move after Resume.\n";
            *text+="Game logic correction: Kind Logic. Targets: rules (rules tuning JSON), native:ID (module config JSON), lua:ID (the module's Lua twin: payload = the whole native/[MODULE/]ID.twin.lua source, deterministic simulation Lua, or static for the C++ hooks again), code:ID (desktop Debug hot reload only). A lua:ID edit is the preview form and owes a C++ port once accepted: make the same change in the module's C++, record one project patch with that C++ and native/[MODULE/]ID.twin.lua holding exactly the accepted bytes, build, and mark it carried_over with the passing nemi_headless --lua-twin-parity report of that build (carry_over.py --parity-cmd; Stage 45). On builds that cannot load code offer options preview,relaunch. Effects of logic show after Resume. See docs/livepatch.md Stage 39.\n";
 return t;}
 static std::string g2(){std::string t,*text=&t;
            *text+="Look correction: Kind Material, target look:TYPE_ID; payload {\"set\":{KEY:VALUE},\"remove\":[KEY]} over the type view authoring keys shape (built-in procedural shape), scale, color, materials ({\"*\":NAME} or {SLOT:NAME|{...}} with NAME from materials.json), assign (node glob -> material), variant, team, offset, yaw, height, forward, fit, center. Whole type, reloaded through the appearance hot-reload; a failed stage keeps the old look. One object only: target entity-look:INDEX:GEN, payload {type,variant,scale,materials:{SLOT|\"*\":NAME|null}} (NAME from materials.json; null clears).\n";
            *text+="Object correction: Kind Object, target entity:INDEX:GEN (or world for spawn); payload {\"ops\":[...]}, at most 16 ops, all or nothing: set {component,field,value} for listed fields (Unit.type, Owner.player, Transform.pos, Unit.hp, ...), remove (entity), spawn {type,owner,point} on world; any registered persistent ECS component: add-component {component[,value|hex]}, set-component {component, slots {INDEX:INT} | value [INT...] | hex}, remove-component {component}. Slots are the component's io(Archive) primitives in order (Fixed = raw integer, 8-byte slots signed); keep the slot shape, use hex to change container lengths. Values must re-encode identically and pass the persistent ECS validators.\n";
            *text+="UI correction: Kind Ui, target ui:NAME (':' separates folders: ui:hud.rml, ui:screens:shop.rml, ui:hud:score.rml); payload = the whole new UTF-8 text of that RML, RCSS or document-loaded Lua file, at most 256 KiB (not ui/main.lua). Documents reload in place; rollback restores the previous text. Running instance only: record the file change with livepatch_record_project_patch.\n";
 return t;}
 static void say(const std::string& s){said.push_back(s);}
 using Report=markup::CauseReport;using Kind=Report::Kind;using Args=i18n::Args;using Language=i18n::Localization;
    static void drawChain(const Report& report,const Report::Node& start,const Language& loc) {
        auto id=start.parent;
        if(!id)say(loc.tr("markup.trace.unobserved"));
        while(id) {
            const auto* node=report.find(id);
            if(!node) { say(loc.tr("markup.trace.expired",Args().num("id",id)));break; }
            Args a;
            a.num("tick",node->tick).num("index",node->index).num("type",node->type);
            switch(node->kind) {
                case Kind::Delivery: {
                    const auto* system=report.find(node->context);
                    while(system&&system->kind==Kind::Delivery)system=report.find(system->context);
                    if(system&&system->kind==Kind::System)
                        say(loc.tr("markup.trace.delivery",a.str("system",system->system)));
                    else if(!system&&node->context)
                        say(loc.tr("markup.trace.expired",a.num("id",node->context)));
                    else say(loc.tr("markup.trace.handler",a.num("id",node->context)));
                    if(!node->parent)say(loc.tr("markup.trace.missingEvent"));
                    break;
                }
                case Kind::System:
                    say(loc.tr("markup.trace.system",a.str("system",node->system)));
                    say(loc.tr("markup.trace.inputs"));
                    break;
                case Kind::Event:
                    say(loc.tr("markup.trace.event",a));
                    if(node->a.valid())wrapped("A  %s",markup::entityTarget(node->a.packed())->c_str());
                    if(node->b.valid())wrapped("B  %s",markup::entityTarget(node->b.packed())->c_str());
                    if(!node->parent)say(loc.tr("markup.trace.missingProducer"));
                    break;
                case Kind::Command:
                    say(loc.tr("markup.trace.command",a.num("slot",node->player).num("seq",node->seq)));
                    if(!node->parent)say(loc.tr("markup.trace.submitter"));
                    break;
                case Kind::Change:break;
            }
            id=node->parent;
        }
        if(start.previous) {
            const auto* earlier=report.find(start.previous);
            if(earlier)say(loc.tr("markup.trace.previous",Args().num("tick",earlier->tick).num("id",earlier->id)));
            else say(loc.tr("markup.trace.missingPrevious"));
        }
    }


 struct In{float left,top,right,bottom;};struct Key{int width,height;};
 static markup::WindowLayout layout(ImVec2 display,In in,float kb,Key key_,bool touch){
        const bool portrait=display.y>display.x*1.1f;
        const float em=EM,pad=em*(touch&&!portrait?.45f:.8f);
        // Narrow screens (phone portrait) stack the composer and shorten labels.
        const bool narrow=display.x<em*34;
        const bool sideTools=touch&&!portrait;
        // Tool buttons shrink to fit one row on a narrow screen (8 buttons with spacing).
        const float topH=LINE*(sideTools?1.1f:1.35f)+em*(sideTools?.9f:1.2f)+pad;
        // Phone landscape: tools become a right rail spanning below the top bar to the bottom.
        const float toolSide=sideTools?
            std::min(LINE*1.1f,(display.y-in.top-in.bottom-topH-pad-kb-em*1.2f)/8.f-STYLE.ItemSpacing.y):
            std::min(LINE*1.35f,(display.x-in.left-in.right-2*pad-em*1.2f)/8.f-STYLE.ItemSpacing.x);
        const float bar=toolSide+em*1.2f;
        const bool shortScreen=display.y<em*22;
        const float composerH=narrow?LINE*3.4f+em*1.4f:
            sideTools?LINE*1.25f+em*.9f:
            shortScreen?LINE*1.6f+em:LINE*(touch?2.2f:2.f)+em;
        // Portrait lists mark notes under the frame. A fixed reservation keeps the frame from
        // moving while the user draws (the list scrolls past three marks).
        // Phone landscape (touch, tools on the right rail): short labels in the top bar so the status pill
        // and the frame actions never meet, and the Agent panel starts closed (it opens over the frame).
        const bool compact=narrow||sideTools;
        const std::size_t noteRows=portrait?3:0;
        const float notesH=noteRows?float(noteRows)*(LINE+STYLE.ItemSpacing.y)+em+pad:0;
        ImVec2 areaMin(in.left,in.top),areaMax(display.x-in.right,display.y-in.bottom);
        if(portrait) {
            areaMin.y+=LINE+pad*2.5f;
            areaMax.y-=bar+composerH+pad*3+kb+notesH;
        } else if(sideTools) {
            // Phone landscape: the frame sits between the top bar, the composer and the tool rail,
            // so no panel covers the picture of the game.
            areaMin.y+=topH;
            areaMax.y-=composerH+pad*2+kb;
            areaMax.x-=bar+pad;
        }
        const ImVec2 area(std::max(1.f,areaMax.x-areaMin.x),std::max(1.f,areaMax.y-areaMin.y));
        const float scale=std::max(0.001f,std::min(area.x/float(key_.width),area.y/float(key_.height)));
        const ImVec2 size(float(key_.width)*scale,float(key_.height)*scale);
        const ImVec2 fitOrigin(areaMin.x+(area.x-size.x)*.5f,portrait?areaMin.y:areaMin.y+(area.y-size.y)*.5f);

  const float composerBottom=display.y-in.bottom-pad-kb;const float toolbarBottom=composerBottom-composerH-pad;
  const float railW=sideTools?bar+pad:0;
  const float w=sideTools?display.x-in.left-in.right-2*pad-railW:std::min(display.x-in.left-in.right-2*pad,portrait?1e9f:std::max(em*28,display.x*.55f));
  const float bh=LINE*(sideTools?1.1f:shortScreen?1.15f:touch?1.6f:1.45f);
  const float top=sideTools?in.top+topH:in.top+pad*2+LINE*1.35f+em;
  const ImVec2 sz=portrait?ImVec2(display.x-in.left-in.right-2*pad,std::max(em*8,toolbarBottom-bar-pad-top)):
                ImVec2(std::min(em*24,display.x*.4f),std::max(em*8,(sideTools?composerBottom-composerH:toolbarBottom-bar)-pad-top));
  return {portrait,narrow,sideTools,compact,pad,topH,toolSide,bar,composerH,notesH,fitOrigin.x,fitOrigin.y,size.x,size.y,composerBottom,toolbarBottom,w,bh,top,sz.x,sz.y};
 }
};
#undef ImGui
#undef ImDrawList
static std::mt19937_64 rng(5);static double u(){return std::uniform_real_distribution<>(0,1)(rng);}
static float f(double a,double b){return float(a+(b-a)*u());} static int n(int k){return int(rng()%k);}
static long total=0,differ=0;static double worst=0;
static bool shown_=false;
static void eq(bool ok,const char* what){++total;if(!ok){if(++differ<20)std::cout<<"differs: "<<what<<"\n";}}
static bool close(double a,double b){if(a==b)return true;const double d=std::abs(a-b)/std::max({1.,std::abs(a),std::abs(b)});worst=std::max(worst,d);return d<1e-5;}
static void pieces(const std::vector<markup::PaintPiece>& a,const std::vector<markup::PaintPiece>& b,const char* w){
 bool ok=a.size()==b.size();
 for(size_t i=0;ok&&i<a.size();++i){const auto&x=a[i];const auto&y=b[i];ok=x.what==y.what&&x.colour==y.colour&&x.sides==y.sides&&close(x.wide,y.wide)&&close(x.soft,y.soft)
  &&close(x.a.x,y.a.x)&&close(x.a.y,y.a.y)&&close(x.b.x,y.b.x)&&close(x.b.y,y.b.y)&&close(x.c.x,y.c.x)&&close(x.c.y,y.c.y)&&close(x.d.x,y.d.x)&&close(x.d.y,y.d.y);}
 eq(ok,w);}
static Json J(const char* s){return Json::string(s);}static Json J(double d){return Json::number(d);}static Json J(){return {};}static Json J(bool b){return Json::fromBool(b);}
static Json word(std::initializer_list<const char*> l){switch(n(12)){case 0:return J("odd");case 1:return J(3.0);case 2:return J();default:return J(*(l.begin()+n(int(l.size()))));}}
static Json yes(){switch(n(8)){case 0:return J(1.0);case 1:return J();case 2:case 3:return J(false);default:return J(true);}}
struct Fake{Entity entity;std::string component,field;LiveEditValue kind;ExecutionTrace::Stop status;std::uint32_t start,end,gaps,evicted;std::vector<ExecutionTrace::Node> nodes;};
static_assert(sizeof(Fake)==sizeof(markup::CauseReport));
static Entity ent(){return n(8)?Entity::fromPacked(uint64_t(n(4))|uint64_t(n(2))<<32):kNullEntity;}
static std::vector<std::string> newChain(const markup::CauseReport& r,const markup::CauseReport::Node& start,const i18n::Localization& loc){
    std::vector<std::string> out;
    for(const auto& told:r.trail(start)) {
        if(told[0]=='='){out.push_back(told.substr(1));continue;}
        std::vector<std::string> words;
        for(std::size_t at=0;at!=std::string::npos;){const auto end=told.find('\n',at);words.push_back(told.substr(at,end-at));at=end==std::string::npos?end:end+1;}
        i18n::Args a;
        for(std::size_t i=1;i+1<words.size();i+=2){if(words[i][0]=='#')a.num(words[i].substr(1),std::stoll(words[i+1]));else a.str(words[i],words[i+1]);}
        out.push_back(loc.tr(words[0],a));
    }
    return out;
}
#include <fstream>
#include <sstream>
#include <chrono>
int main(int c,char** v){
 const int N=atoi(v[1]);
 i18n::Localization loc;{std::ifstream i(v[2]);std::stringstream s;s<<i.rdbuf();loc.addTable("en",Json::parse(s.str()));loc.setLanguage("en");}
 for(int k=0;k<N;++k){
  markup::Stroke s;s.tool=markup::Tool(n(4));for(int i=n(9);i--;)s.points.push_back({f(-.2,1.2),f(-.2,1.2)});if(n(9)==0&&!s.points.empty())s.points.push_back(s.points[0]);
  EM=f(6,40);const ImVec2 o(f(-900,900),f(-900,900)),z(f(1,4000),f(1,3000));int num=n(4)?n(40):0;Rec r;Old::stroke(&r,s,o,z,num);
  pieces(r.v,markup::paintMark(s,{o.x,o.y,z.x,z.y},EM,num),"mark");
  Rec q;const int ic=n(9);const bool on=n(2),un=n(2);const float side=f(8,90),x=f(0,900),y=f(0,900);Old::icon(&q,Old::Icon(ic),on,un,{x,y},{x+side,y+side},side);
  pieces(q.v,markup::paintIcon(markup::Icon(ic),on,un,{x,y},{x+side,y+side},side),"icon");
  Rec w;const markup::ViewRect b{f(0,900),f(0,900),48,48};Old::open(&w,b);pieces(w.v,markup::paintOpener(b),"opener");
  const float t=f(1,9),cx=f(0,900),cy=f(0,900);const bool fold=n(2);Rec d;if(fold)d.AddTriangleFilled(ImVec2(cx-t,cy+t*.5f),ImVec2(cx+t,cy+t*.5f),ImVec2(cx,cy-t*.6f),7);else d.AddTriangleFilled(ImVec2(cx-t,cy-t*.5f),ImVec2(cx+t,cy-t*.5f),ImVec2(cx,cy+t*.6f),7);
  pieces(d.v,markup::paintFold({cx,cy},t,fold,7),"fold");
  // near
  nemi::client::OldView ov;markup::NearView nv{1,.5f,.5f};markup::ViewRect fit{f(0,300),f(0,300),f(0,900),f(0,900)};if(n(30)==0)fit.width=n(2)?0:NAN;
  for(int i=0;i<12;++i){if(n(2)){float a=n(20)?f(.3,3):n(2)?-1.f:INFINITY;double p=n(30)?f(-100,1300):NAN,g=f(-100,1300);ov.zoomAt(fit,a,p,g);markup::nearer(nv,fit,a,p,g);}
   else{double p=n(30)?f(-300,300):INFINITY,g=f(-300,300);ov.pan(fit,p,g);markup::pullView(nv,fit,p,g);}
   auto e=ov.apply(fit),h=markup::nearShown(nv,fit);eq(std::array<float,3>{ov.zoom,ov.cx,ov.cy}==nv&&(!std::isfinite(fit.width)||(e.x==h.x&&e.y==h.y&&e.width==h.width&&e.height==h.height)),"near");}
  // layout
  LINE=EM*f(1.1,1.9);STYLE.ItemSpacing={f(2,12),f(2,12)};const ImVec2 disp(f(200,3000),f(200,3000));Old::In in{f(0,60),f(0,60),f(0,60),f(0,60)};float kb=n(3)?0:f(100,500);Old::Key key{1+n(4000),1+n(3000)};const bool touch=n(2);
  auto A=Old::layout(disp,in,kb,key,touch);auto B=markup::windowLayout({disp.x,disp.y,in.left,in.top,in.right,in.bottom,kb,EM,LINE,STYLE.ItemSpacing.x,STYLE.ItemSpacing.y,key.width,key.height,touch});
  bool ok=A.portrait==B.portrait&&A.narrow==B.narrow&&A.rail==B.rail&&A.compact==B.compact;const float*pa=&A.gap,*pb=&B.gap;for(int i=0;i<17;++i)ok=ok&&close(pa[i],pb[i]);eq(ok,"layout");
  {const float d=48.f,top=in.top,bottom=disp.y-in.bottom;markup::ViewRect e{std::max(0.f,disp.x-in.right-d-10.f),std::max(top+8.f,top+(bottom-top)*.42f-d*.5f),d,d},h=markup::openerPlace(disp.x,disp.y,in.top,in.right,in.bottom);eq(e.x==h.x&&e.y==h.y&&e.width==h.width&&e.height==h.height,"opener place");}
  // bridge
  Json j=Json::object(),carry=Json::object();j.set("status",word({"queued","accepted","failed"}));carry.set("state",word({"none","applied"}));if(n(2))carry.set("build",word({"b-1.2+3","a/b"}));if(n(2))carry.set("commit",word({"abc_1","",
   "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"}));if(n(9))j.set("carry_over",carry);
  if(n(2)){Json l=Json::array();for(int i=n(4);i--;)l.push(word({"preview","relaunch"}));j.set("options",l);}if(n(2))j.set("option",word({"preview","","relaunch"}));
  if(n(4)){Json g=Json::object();g.set("state",word({"live_twin","live_module","pending","failed"}));g.set("cpp_port",word({"required","in_build"}));Json tp=Json::object();tp.set("ok",yes());tp.set("ticks",n(4)?J(double(n(9000))):J("x"));if(n(4))g.set("twin_parity",tp);
   if(n(3))g.set("version",n(9)?J(double(n(5)-1)):J("x"));g.set("previous_kept",yes());g.set("next_build_only",yes());Json p=Json::object();p.set("restored",yes());p.set("comparable",yes());p.set("equal",yes());if(n(2)){Json q=Json::array();for(int i=n(4);i--;)q.push(J("d"));p.set("differences",q);}if(n(3))g.set("parity",p);j.set("logic",n(9)?g:J("s"));}
  said.clear();Old::drawBridgeHistoryState(j);const auto got=markup::bridgeEditLines(j.dump());eq(said==got,"bridge");
  if(said!=got&&!shown_){shown_=true;std::cout<<j.dump(-1)<<"\n";for(auto&s:said)std::cout<<"  old "<<s<<"\n";for(auto&s:got)std::cout<<"  new "<<s<<"\n";}
  // trail
  Fake F{Entity::fromPacked(3),"Unit","hp",LiveEditValue(0),ExecutionTrace::Stop::User,1,2,0,0,{}};uint32_t id=1+n(50);const int cnt=1+n(30);for(int i=0;i<cnt;++i){ExecutionTrace::Node x;x.id=id+i;x.parent=n(4)?std::max(0,int(x.id)-1-n(9)):0;x.context=n(3)?std::max(0,int(x.id)-1-n(9)):0;x.previous=n(3)?0:std::max(0,int(x.id)-1-n(30));x.tick=n(900);x.seq=n(9);x.index=n(9);x.kind=ExecutionTrace::Kind(n(5));x.type=uint16_t(n(900));x.player=uint8_t(n(9));x.system=n(5)?"combat":"";x.a=ent();x.b=ent();F.nodes.push_back(x);}
  const auto& R=reinterpret_cast<const markup::CauseReport&>(F);for(const auto& x:F.nodes){said.clear();Old::drawChain(R,x,loc);const auto g=newChain(R,x,loc);eq(said==g,"trail");if(said!=g&&!shown_){shown_=true;for(auto&s:said)std::cout<<"  old "<<s<<"\n";for(auto&s:g)std::cout<<"  new "<<s<<"\n";}}
 }
 eq(Old::g1()==markup::guideToLooks(),"looks");eq(Old::g2()==markup::guideToThings(),"things");
 std::cout<<"all "<<total<<" differ "<<differ<<" worst "<<worst<<"\n";
 using K=std::chrono::steady_clock;Rec r;markup::Stroke s{markup::Tool::Pen,{}};for(int i=0;i<200;++i)s.points.push_back({f(0,1),f(0,1)});
 auto a=K::now();for(int i=0;i<2000;++i){r.v.clear();Old::stroke(&r,s,{0,0},{9,9},1);}auto b=K::now();for(int i=0;i<2000;++i)markup::paintMark(s,{0,0,9,9},10,1);auto e=K::now();
 std::cout<<"pen of 200 points, us: old "<<std::chrono::duration<double,std::micro>(b-a).count()/2000<<" new "<<std::chrono::duration<double,std::micro>(e-b).count()/2000<<"\n";
}
