#pragma once
// CPU-only ARCHON engineering bridge generator (16 constructive schemes x 5 material systems).
// Shares BuildingStyle materials/surfaces, Mesher, addBeam3D, unified semantic LOD0..3
// (extras.aiverseLods) and adaptive targetTriangles STRATA high-poly tessellation.
// Outputs drivable deck colliders, river-pier descriptors for NEREID WaterFlowObstructionComponent,
// floating pontoon descriptors for NEREID WaterBuoyancyComponent, and movable-span passability
// for RoadGraph / NavMesh integration. Zero GPU, Studio, or genre dependencies.
#include "BuildingStructure.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::lib::systems {

enum class BridgeScheme : uint8_t {
    Beam = 0,            // разрезной балочный
    ContinuousBeam = 1,  // неразрезная балка (с вутами над опорами)
    Cantilever = 2,      // балочно-консольный (система Гербера)
    Frame = 3,           // рамный (жёсткие наклонные ноги)
    FrameSuspended = 4,  // рамно-подвесной
    ArchUnder = 5,       // арочный с ездой поверху (в т.ч. каменный виадук)
    ArchThrough = 6,     // арочный с ездой понизу / посередине
    TrussDeck = 7,       // с несущей фермой снизу (езда поверху)
    TrussThrough = 8,    // с несущей фермой сверху (езда понизу)
    CableStayed = 9,     // вантовый (пилоны + веер вант)
    Suspension = 10,     // подвесной с неразрезной балкой жёсткости
    Combined = 11,       // комбинированный (арка + ферма + подвески/ванты)
    MovableBascule = 12, // разводной раскрывающийся (двукрылый)
    MovableLift = 13,    // разводной вертикально-подъёмный
    MovableSwing = 14,   // разводной поворотный на центральной опоре
    Pontoon = 15         // понтонный (на плавучих опорах NEREID)
};

enum class BridgeMaterialSystem : uint8_t {
    Steel = 0,         // металлокаркас (двутавры, фермы, связи, фасонки)
    RcPrestressed = 1, // преднапряжённый монолитный ж/б (коробчатая балка L/18..L/22)
    RcPrecast = 2,     // сборный ж/б (тавровые балки на ригелях-насадках и опорных частях)
    StoneMasonry = 3,  // классическая каменная кладка (клинчатые арки, ледорезы)
    Timber = 4         // деревянный (брус, настил, свайные опоры)
};

inline const char* bridgeSchemeName(BridgeScheme s){
    constexpr const char* kNames[]={
        "beam","continuous-beam","cantilever","frame","frame-suspended",
        "arch-under","arch-through","truss-deck","truss-through",
        "cable-stayed","suspension","combined",
        "movable-bascule","movable-lift","movable-swing","pontoon"
    };
    return uint8_t(s)<16?kNames[uint8_t(s)]:"beam";
}
inline BridgeScheme parseBridgeScheme(const std::string& s){
    for(uint8_t i=0;i<16;++i)if(s==bridgeSchemeName(BridgeScheme(i)))return BridgeScheme(i);
    throw std::invalid_argument("Unknown bridge scheme: '"+s+"'");
}
inline const char* bridgeMaterialName(BridgeMaterialSystem m){
    constexpr const char* kNames[]={"steel","rc-prestressed","rc-precast","stone","timber"};
    return uint8_t(m)<5?kNames[uint8_t(m)]:"steel";
}
inline BridgeMaterialSystem parseBridgeMaterial(const std::string& s){
    if(s=="steel")return BridgeMaterialSystem::Steel;
    if(s=="rc-prestressed"||s=="prestressed")return BridgeMaterialSystem::RcPrestressed;
    if(s=="rc-precast"||s=="precast")return BridgeMaterialSystem::RcPrecast;
    if(s=="stone"||s=="stone-masonry"||s=="masonry")return BridgeMaterialSystem::StoneMasonry;
    if(s=="timber"||s=="wood")return BridgeMaterialSystem::Timber;
    throw std::invalid_argument("Unknown bridge material system: '"+s+"'");
}

struct BridgeSpec {
    BridgeScheme scheme=BridgeScheme::TrussThrough;
    BridgeMaterialSystem material=BridgeMaterialSystem::Steel;
    float length=60.f;          // total bridge length along +X (12..320 m)
    float width=10.f;           // total bridge width along +Z including sidewalks (4..36 m)
    float deckHeight=8.5f;      // top of carriageway surface above riverbed y=0 (2.5..40 m)
    float waterLevel=2.2f;      // NEREID water surface elevation above riverbed (0 = dry gorge)
    float footingDepth=1.8f;    // sub-bed pile/pier plunge depth below y=0 (0..10 m)
    uint32_t spans=0;           // 0 = auto ARCHON span count from scheme & length (1..12)
    float openFraction=0.f;     // movable bridges only: 0 = closed for road traffic, 1 = fully open for ships
    float liftClearance=12.f;   // vertical lift height for MovableLift (4..30 m)
    bool sidewalks=true;
    bool streetLamps=true;
    uint64_t seed=42;
    BuildingDetailMode detail=BuildingDetailMode::Standard;
    uint32_t targetTriangles=0; // 0 = default; >0 scales STRATA physical detail toward requested budget
};

struct BridgePierInfo {
    float x=0.f,z=0.f,bottomY=0.f,topY=0.f,width=1.f,length=1.f;
    bool inWater=false;    // host registers NEREID WaterFlowObstructionComponent
    bool hasCutwater=false;
};
struct BridgePontoonInfo {
    float x=0.f,y=0.f,z=0.f,length=6.f,width=2.6f,draft=0.85f;
    float buoyancyAccel=20.f,immersionHeight=1.4f; // host registers NEREID WaterBuoyancyComponent
};
struct GeneratedBridge {
    StyledStructure structure;
    std::vector<BridgePierInfo> piers;
    std::vector<BridgePontoonInfo> pontoons;
    bool trafficPassable=true;
    float deckTopY=0.f;
    float clearNavigationHeight=0.f;
    float mainSpan=0.f,girderDepth=0.f;
    std::string error;
    explicit operator bool() const noexcept { return error.empty() && !structure.mesh.vertices.empty(); }
};

inline BridgeSpec readBridgeSpec(const Json& j,const std::string& path="bridge"){
    if(!j.isObject())throw JsonError(path+": expected object");
    BridgeSpec s;
    auto num=[&](const char* k,float& out){
        if(!j.has(k))return;
        if(!j[k].isNumber()||!std::isfinite(j[k].toDouble()))throw JsonError(path+"."+k+": expected finite number");
        out=float(j[k].toDouble());
    };
    if(j.has("scheme"))s.scheme=parseBridgeScheme(j.getStr("scheme"));
    if(j.has("material"))s.material=parseBridgeMaterial(j.getStr("material"));
    num("length",s.length);num("width",s.width);num("deckHeight",s.deckHeight);
    num("waterLevel",s.waterLevel);num("footingDepth",s.footingDepth);
    num("openFraction",s.openFraction);num("liftClearance",s.liftClearance);
    if(j.has("spans"))s.spans=uint32_t(std::clamp(int(std::llround(j["spans"].toDouble(0))),0,12));
    if(j.has("seed"))s.seed=uint64_t(std::max<double>(0.,j["seed"].toDouble(42)));
    if(j.has("sidewalks"))s.sidewalks=j.getBool("sidewalks",true);
    if(j.has("streetLamps"))s.streetLamps=j.getBool("streetLamps",true);
    if(j.has("targetTriangles"))s.targetTriangles=uint32_t(std::clamp(int64_t(std::llround(j["targetTriangles"].toDouble(0))),int64_t(0),int64_t(2000000)));
    if(j.has("detail")){
        const auto d=j.getStr("detail");
        if(d=="strata")s.detail=BuildingDetailMode::Strata;
        else if(d=="lod1")s.detail=BuildingDetailMode::Lod1;
        else if(d=="lod2")s.detail=BuildingDetailMode::Lod2;
        else if(d=="lod3")s.detail=BuildingDetailMode::Lod3;
        else s.detail=BuildingDetailMode::Standard;
    }
    return s;
}

namespace bridgeDetail {
using buildingStyleDetail::Mesher;
using buildingStyleDetail::P3;
using buildingStyleDetail::addBeam3D;
using buildingStyleDetail::cutRect;

inline P3 rotX(P3 p,P3 pivot,float rad){
    const float c=std::cos(rad),s=std::sin(rad),dy=p[1]-pivot[1],dz=p[2]-pivot[2];
    return {p[0],pivot[1]+dy*c-dz*s,pivot[2]+dy*s+dz*c};
}
inline P3 rotZ(P3 p,P3 pivot,float rad){
    const float c=std::cos(rad),s=std::sin(rad),dx=p[0]-pivot[0],dy=p[1]-pivot[1];
    return {pivot[0]+dx*c-dy*s,pivot[1]+dx*s+dy*c,p[2]};
}
inline P3 rotY(P3 p,P3 pivot,float rad){
    const float c=std::cos(rad),s=std::sin(rad),dx=p[0]-pivot[0],dz=p[2]-pivot[2];
    return {pivot[0]+dx*c+dz*s,p[1],pivot[2]-dx*s+dz*c};
}
// Rotated box helper for bascule leaves & swing bridge spans.
inline void addRotatedBoxZ(Mesher& m,int mat,float x0,float y0,float z0,float x1,float y1,float z1,P3 pivot,float rad){
    if(mat<0||x1<=x0||y1<=y0||z1<=z0)return;
    std::vector<P3> a{rotZ({x0,y0,z0},pivot,rad),rotZ({x1,y0,z0},pivot,rad),rotZ({x1,y1,z0},pivot,rad),rotZ({x0,y1,z0},pivot,rad)};
    std::vector<P3> b{rotZ({x0,y0,z1},pivot,rad),rotZ({x1,y0,z1},pivot,rad),rotZ({x1,y1,z1},pivot,rad),rotZ({x0,y1,z1},pivot,rad)};
    m.prism(mat,a,b);
}
inline void addRotatedBoxY(Mesher& m,int mat,float x0,float y0,float z0,float x1,float y1,float z1,P3 pivot,float rad){
    if(mat<0||x1<=x0||y1<=y0||z1<=z0)return;
    std::vector<P3> a{rotY({x0,y0,z0},pivot,rad),rotY({x1,y0,z0},pivot,rad),rotY({x1,y0,z1},pivot,rad),rotY({x0,y0,z1},pivot,rad)};
    std::vector<P3> b{rotY({x0,y1,z0},pivot,rad),rotY({x1,y1,z0},pivot,rad),rotY({x1,y1,z1},pivot,rad),rotY({x0,y1,z1},pivot,rad)};
    m.prism(mat,a,b);
}
// Straight 3D rod/cable cylinder-or-prism between arbitrary 3D points a and b.
inline void addCable3D(Mesher& m,int mat,P3 a,P3 b,float radius,int sides=6){
    if(mat<0||radius<0.005f)return;
    const float dx=b[0]-a[0],dy=b[1]-a[1],dz=b[2]-a[2];
    const float len=std::sqrt(dx*dx+dy*dy+dz*dz);
    if(len<0.02f)return;
    const P3 dir{dx/len,dy/len,dz/len};
    const P3 ref=(std::abs(dir[1])<0.92f)?P3{0,1,0}:P3{1,0,0};
    P3 u{ref[1]*dir[2]-ref[2]*dir[1],ref[2]*dir[0]-ref[0]*dir[2],ref[0]*dir[1]-ref[1]*dir[0]};
    const float ul=std::sqrt(u[0]*u[0]+u[1]*u[1]+u[2]*u[2]);
    if(ul<1e-5f)return;
    u={u[0]/ul,u[1]/ul,u[2]/ul};
    const P3 v{dir[1]*u[2]-dir[2]*u[1],dir[2]*u[0]-dir[0]*u[2],dir[0]*u[1]-dir[1]*u[0]};
    constexpr float kTwoPi=6.283185307179586f;
    const int ns=std::clamp(sides,4,16);
    std::vector<P3> r0,r1;r0.reserve(size_t(ns));r1.reserve(size_t(ns));
    for(int i=0;i<ns;++i){
        const float ang=kTwoPi*float(i)/float(ns);
        const float ca=std::cos(ang)*radius,sa=std::sin(ang)*radius;
        const P3 off{u[0]*ca+v[0]*sa,u[1]*ca+v[1]*sa,u[2]*ca+v[2]*sa};
        r0.push_back({a[0]+off[0],a[1]+off[1],a[2]+off[2]});
        r1.push_back({b[0]+off[0],b[1]+off[1],b[2]+off[2]});
    }
    m.prism(mat,r0,r1);
}
// River pier with optional pointed hydrodynamic cutwaters (ледорезы) upstream & downstream!
// When cutwaterTopY < yTop, the pointed cutwater terminates at water/ice-drift level with a sloped
// ice-breaker hood, and a clean rectangular pier shaft carries the superstructure above it.
inline void addBridgePier(Mesher& m,int pierMat,int capMat,float cx,float W,float yBot,float yTop,
                          float thickX,bool cutwater,bool strata,bool simplified,float strataScale,
                          float cutwaterTopY=-1e9f){
    if(yTop<=yBot+0.05f)return;
    const float hx=thickX*0.5f,z0=0.45f,z1=W-0.45f;
    if(cutwater&&!simplified&&yTop>yBot+1.15f){
        const float nose=std::clamp(thickX*0.82f,0.65f,2.2f);
        const float cwTop=(cutwaterTopY>-1e8f)?std::clamp(cutwaterTopY,yBot+0.8f,yTop-0.32f):(yTop-0.32f);
        const bool splitShaft=(cwTop<yTop-0.75f);
        std::vector<P3> bot{
            {cx-hx,yBot,z0},{cx,yBot,z0-nose},{cx+hx,yBot,z0},
            {cx+hx,yBot,z1},{cx,yBot,z1+nose},{cx-hx,yBot,z1}
        };
        auto top=bot;for(auto& p:top)p[1]=cwTop;
        m.prism(pierMat,bot,top);
        // Sloped ice-breaker cap on top of cutwater noses.
        const float hoodH=splitShaft?0.45f:0.32f;
        m.prism(capMat,
            {{cx-hx-0.08f,cwTop,z0-0.06f},{cx,cwTop,z0-nose-0.08f},{cx+hx+0.08f,cwTop,z0-0.06f},
             {cx+hx+0.08f,cwTop,z1+0.06f},{cx,cwTop,z1+nose+0.08f},{cx-hx-0.08f,cwTop,z1+0.06f}},
            {{cx-hx-0.04f,cwTop+hoodH,z0},{cx,cwTop+hoodH,z0-nose*0.18f},{cx+hx+0.04f,cwTop+hoodH,z0},
             {cx+hx+0.04f,cwTop+hoodH,z1},{cx,cwTop+hoodH,z1+nose*0.18f},{cx-hx-0.04f,cwTop+hoodH,z1}});
        if(splitShaft){
            // Clean rectangular upper pier stem & pier cap beam above the ice-breaker zone.
            m.box(pierMat,cx-hx,cwTop+hoodH-0.04f,z0,cx+hx,yTop-0.32f,z1);
            m.box(capMat,cx-hx-0.16f,yTop-0.32f,z0-0.28f,cx+hx+0.16f,yTop,z1+0.28f);
        }
    }else{
        const float capH=std::min(0.32f,(yTop-yBot)*0.35f);
        m.box(pierMat,cx-hx,yBot,z0,cx+hx,yTop-capH,z1);
        m.box(capMat,cx-hx-0.18f,yTop-capH,z0-0.35f,cx+hx+0.18f,yTop,z1+0.35f);
    }
    // STRATA 3D stone courses / formwork rustication bands on piers!
    if(strata&&yTop-yBot>1.5f){
        const float step=std::clamp(0.45f/strataScale,0.16f,0.75f);
        const int nB=std::clamp(int((yTop-0.4f-yBot)/step),2,64);
        for(int bi=0;bi<nB;++bi){
            const float by0=yBot+0.12f+float(bi)*(yTop-0.5f-yBot)/float(nB);
            const float bh=step*0.42f;
            m.box(pierMat,cx-hx-0.03f,by0,z0-0.03f,cx+hx+0.03f,by0+bh,z1+0.03f);
        }
    }
}
// Bank abutment (береговой устой) with wing walls anchoring bridge ends into TerraWeave terrain.
inline void addAbutment(Mesher& m,int mat,int capMat,float xEdge,bool leftEnd,float W,float yBot,float yDeck,bool simplified){
    const float bodyL=2.6f,wingL=3.4f;
    const float x0=leftEnd?(xEdge-bodyL):xEdge,x1=leftEnd?xEdge:(xEdge+bodyL);
    m.box(mat,x0,yBot,-0.35f,x1,yDeck-0.24f,W+0.35f);
    m.box(capMat,x0-0.08f,yDeck-0.24f,-0.45f,x1+0.08f,yDeck,W+0.45f);
    if(!simplified){
        const float wx0=leftEnd?(xEdge-bodyL-wingL):(xEdge+bodyL);
        const float wx1=leftEnd?(xEdge-bodyL):(xEdge+bodyL+wingL);
        const float hLow=yBot+(yDeck-yBot)*0.32f;
        for(float wz:{-0.35f,W-0.15f}){
            std::vector<P3> a{{wx0,yBot,wz},{wx1,yBot,wz},{wx1,leftEnd?yDeck:hLow,wz},{wx0,leftEnd?hLow:yDeck,wz}};
            auto b=a;for(auto& p:b)p[2]+=0.50f;
            m.prism(mat,a,b);
        }
        // Solid sloped embankment retaining backfill closing the abutment cleanly between wing walls!
        std::vector<P3> fA{{wx0,yBot,0.15f},{wx1,yBot,0.15f},{wx1,leftEnd?(yDeck-0.12f):hLow,0.15f},{wx0,leftEnd?hLow:(yDeck-0.12f),0.15f}};
        auto fB=fA;for(auto& p:fB)p[2]=W-0.15f;
        m.prism(capMat,fA,fB);
    }
}
// Openwork railing + optional bridge street lamps along deck span [x0, x1].
inline void addDeckRailings(Mesher& m,int railMat,int lampMat,int glowMat,float x0,float x1,float W,float yDeck,
                            bool stoneParapet,bool lamps,bool isLod2,bool isLod3,bool strata,float strataScale){
    if(isLod3||x1-x0<0.4f)return;
    const float rH=stoneParapet?1.08f:1.05f;
    for(float sz:{0.06f,W-0.22f}){
        if(stoneParapet){
            const float pW=0.34f,zz=(sz<W*0.5f)?0.f:(W-pW);
            m.box(railMat,x0,yDeck,zz,x1,yDeck+rH-0.12f,zz+pW);
            m.box(lampMat>=0?lampMat:railMat,x0,yDeck+rH-0.12f,zz-0.04f,x1,yDeck+rH,zz+pW+0.04f);
            if(!isLod2){
                const int nPil=std::max(2,int(std::round((x1-x0)/7.5f)));
                for(int pi=0;pi<=nPil;++pi){
                    const float px=x0+(x1-x0)*float(pi)/float(nPil);
                    m.box(railMat,px-0.26f,yDeck,zz-0.06f,px+0.26f,yDeck+rH+0.14f,zz+pW+0.06f);
                }
            }
        }else{
            const float zc=(sz<W*0.5f)?0.12f:(W-0.12f);
            m.box(railMat,x0,yDeck+rH-0.06f,zc-0.045f,x1,yDeck+rH,zc+0.045f);
            m.box(railMat,x0,yDeck+rH*0.52f-0.025f,zc-0.03f,x1,yDeck+rH*0.52f+0.025f,zc+0.03f);
            m.box(railMat,x0,yDeck,zc-0.05f,x1,yDeck+0.14f,zc+0.05f);
            if(!isLod2){
                const float pStep=strata?std::clamp(0.45f/strataScale,0.18f,0.9f):1.65f;
                const int nP=std::clamp(int(std::round((x1-x0)/pStep)),2,320);
                for(int pi=0;pi<=nP;++pi){
                    const float px=x0+(x1-x0)*float(pi)/float(nP);
                    m.box(railMat,px-0.03f,yDeck,zc-0.035f,px+0.03f,yDeck+rH,zc+0.035f);
                }
            }
        }
    }
    if(lamps&&!isLod2&&(x1-x0)>=10.f){
        const int nL=std::max(1,int(std::round((x1-x0)/14.f)));
        const int poleMat=lampMat>=0?lampMat:railMat;
        for(int li=1;li<=nL;++li){
            const float lx=x0+(x1-x0)*(float(li)-0.5f)/float(nL);
            for(int side=0;side<2;++side){
                const float lz=side==0?0.18f:(W-0.18f);
                const float inward=side==0?0.75f:-0.75f;
                m.cylinder(poleMat,{lx,yDeck,lz},1,0.065f,4.6f,strata?10:6);
                addBeam3D(m,poleMat,{lx,yDeck+4.45f,lz},{lx,yDeck+4.75f,lz+inward},{0,1,0},0.06f,0.06f,0.01f);
                if(glowMat>=0)
                    m.box(glowMat,lx-0.16f,yDeck+4.66f,lz+inward-0.12f,lx+0.16f,yDeck+4.76f,lz+inward+0.12f);
            }
        }
    }
}
// Standard bridge deck slab (carriageway + sidewalks + curbs + expansion joints) on [x0, x1].
inline void addBridgeDeck(Mesher& m,int roadMat,int walkMat,int curbMat,float x0,float x1,float W,
                          float yTop,float deckThick,bool sidewalks,bool strata,float strataScale){
    if(x1-x0<0.1f)return;
    const float walkW=sidewalks?std::clamp(W*0.16f,0.85f,2.2f):0.f;
    m.box(roadMat,x0,yTop-deckThick,0.f,x1,yTop,W);
    if(sidewalks&&walkW>0.2f){
        m.box(walkMat,x0,yTop,0.f,x1,yTop+0.18f,walkW);
        m.box(walkMat,x0,yTop,W-walkW,x1,yTop+0.18f,W);
        m.box(curbMat,x0,yTop,walkW-0.10f,x1,yTop+0.20f,walkW+0.02f);
        m.box(curbMat,x0,yTop,W-walkW-0.02f,x1,yTop+0.20f,W-walkW+0.10f);
    }
    if(strata){
        // Expansion joints & drainage scuppers along deck edge in STRATA high-poly!
        const float jStep=std::clamp(1.2f/strataScale,0.35f,2.0f);
        const int nj=std::clamp(int((x1-x0)/jStep),2,240);
        for(int ji=1;ji<nj;++ji){
            const float jx=x0+(x1-x0)*float(ji)/float(nj);
            m.box(curbMat,jx-0.025f,yTop-0.01f,0.f,jx+0.025f,yTop+0.015f,W);
        }
    }
}
// Build one Pratt/Warren 2D vertical truss wall in the XY plane at z = zPos, between [x0, x1], [yBot, yTop].
inline void addBridgeTrussWall(Mesher& m,int steelMat,int gussetMat,float x0,float x1,float yBot,float yTop,
                               float zPos,bool strata,bool simplified,float strataScale){
    const float L=x1-x0,H=yTop-yBot;
    if(L<1.f||H<0.5f)return;
    const float chord=std::clamp(H*0.075f,0.18f,0.44f);
    const float web=chord*0.66f;
    const P3 n{0,0,1};
    // Bottom & top chords.
    m.box(steelMat,x0,yBot-chord*0.5f,zPos-chord*0.5f,x1,yBot+chord*0.5f,zPos+chord*0.5f);
    m.box(steelMat,x0,yTop-chord*0.5f,zPos-chord*0.5f,x1,yTop+chord*0.5f,zPos+chord*0.5f);
    if(simplified)return;
    const int panels=std::clamp(int(std::round(L/std::max(2.2f,H*0.95f))),2,28);
    const float pL=L/float(panels);
    for(int i=0;i<=panels;++i){
        const float px=x0+pL*float(i);
        m.box(steelMat,px-web*0.5f,yBot,zPos-web*0.5f,px+web*0.5f,yTop,zPos+web*0.5f);
        if(strata){
            const float gs=chord*1.55f;
            m.box(gussetMat,px-gs*0.5f,yBot-gs*0.35f,zPos-chord*0.56f,px+gs*0.5f,yBot+gs*0.65f,zPos+chord*0.56f);
            m.box(gussetMat,px-gs*0.5f,yTop-gs*0.65f,zPos-chord*0.56f,px+gs*0.5f,yTop+gs*0.35f,zPos+chord*0.56f);
            // Rivet studs on gusset plates scaled by strataScale!
            const int nr=std::clamp(int(std::round(3.f*strataScale)),2,8);
            for(int ri=0;ri<nr;++ri){
                const float rx=px-gs*0.35f+gs*0.70f*float(ri)/float(std::max(1,nr-1));
                m.box(gussetMat,rx-0.018f,yBot+0.04f,zPos-chord*0.60f,rx+0.018f,yBot+0.08f,zPos+chord*0.60f);
                m.box(gussetMat,rx-0.018f,yTop-0.08f,zPos-chord*0.60f,rx+0.018f,yTop-0.04f,zPos+chord*0.60f);
            }
        }
        if(i<panels){
            const float nx=x0+pL*float(i+1);
            const bool rising=(i<panels/2);
            if(rising)addBeam3D(m,steelMat,{px,yBot,zPos},{nx,yTop,zPos},n,web*0.88f,web*0.88f,web*0.44f);
            else addBeam3D(m,steelMat,{px,yTop,zPos},{nx,yBot,zPos},n,web*0.88f,web*0.88f,web*0.44f);
            if(strata)addBeam3D(m,steelMat,{px,rising?yTop:yBot,zPos},{nx,rising?yBot:yTop,zPos},n,web*0.42f,web*0.42f,web*0.21f);
        }
    }
}
// Girder cross-section under deck according to BridgeMaterialSystem!
inline void addSpanGirder(Mesher& m,BridgeMaterialSystem matSys,int mainMat,int secMat,
                          float x0,float x1,float W,float yDeckBot,float hMid,float hEnd0,float hEnd1,
                          bool strata,bool simplified,float strataScale){
    const float L=x1-x0;
    if(L<0.4f)return;
    const int segs=(std::abs(hEnd0-hMid)>0.05f||std::abs(hEnd1-hMid)>0.05f)?(simplified?4:(strata?24:10)):1;
    auto depthAt=[&](float t)->float{
        // Smooth parabolic haunch deepening toward supports!
        if(t<0.5f){
            const float u=1.f-t*2.f;
            return hMid+(hEnd0-hMid)*u*u;
        }
        const float u=(t-0.5f)*2.f;
        return hMid+(hEnd1-hMid)*u*u;
    };
    if(matSys==BridgeMaterialSystem::RcPrestressed){
        // Trapezoidal prestressed concrete box girder (slender haunched section with angled webs!).
        const float topW=W*0.76f,botW=W*0.48f,cz=W*0.5f;
        for(int i=0;i<segs;++i){
            const float t0=float(i)/float(segs),t1=float(i+1)/float(segs);
            const float xa=x0+L*t0,xb=x0+L*t1;
            const float ha=depthAt(t0),hb=depthAt(t1);
            std::vector<P3> r0{{xa,yDeckBot-ha,cz-botW*0.5f},{xa,yDeckBot-ha,cz+botW*0.5f},{xa,yDeckBot,cz+topW*0.5f},{xa,yDeckBot,cz-topW*0.5f}};
            std::vector<P3> r1{{xb,yDeckBot-hb,cz-botW*0.5f},{xb,yDeckBot-hb,cz+botW*0.5f},{xb,yDeckBot,cz+topW*0.5f},{xb,yDeckBot,cz-topW*0.5f}};
            m.prism(mainMat,r0,r1);
        }
    }else if(matSys==BridgeMaterialSystem::RcPrecast){
        // Parallel precast concrete T-beams resting on elastomer bearings!
        const int nBeams=std::clamp(int(std::round(W/2.2f)),2,10);
        const float bw=0.42f;
        for(int bi=0;bi<nBeams;++bi){
            const float bz=0.9f+(W-1.8f)*float(bi)/float(std::max(1,nBeams-1));
            for(int i=0;i<segs;++i){
                const float t0=float(i)/float(segs),t1=float(i+1)/float(segs);
                const float xa=x0+L*t0,xb=x0+L*t1;
                const float ha=depthAt(t0),hb=depthAt(t1);
                std::vector<P3> r0{{xa,yDeckBot-ha,bz-bw*0.5f},{xa,yDeckBot-ha,bz+bw*0.5f},{xa,yDeckBot,bz+bw*0.5f},{xa,yDeckBot,bz-bw*0.5f}};
                std::vector<P3> r1{{xb,yDeckBot-hb,bz-bw*0.5f},{xb,yDeckBot-hb,bz+bw*0.5f},{xb,yDeckBot,bz+bw*0.5f},{xb,yDeckBot,bz-bw*0.5f}};
                m.prism(mainMat,r0,r1);
            }
            // Elastomer bearing pads (опорные части / подферменники) at both span ends!
            if(!simplified){
                m.box(secMat,x0+0.12f,yDeckBot-hEnd0-0.16f,bz-0.30f,x0+0.70f,yDeckBot-hEnd0,bz+0.30f);
                m.box(secMat,x1-0.70f,yDeckBot-hEnd1-0.16f,bz-0.30f,x1-0.12f,yDeckBot-hEnd1,bz+0.30f);
            }
        }
    }else if(matSys==BridgeMaterialSystem::Timber){
        const int nBeams=std::clamp(int(std::round(W/1.35f)),3,12);
        for(int bi=0;bi<nBeams;++bi){
            const float bz=0.55f+(W-1.1f)*float(bi)/float(std::max(1,nBeams-1));
            m.box(mainMat,x0,yDeckBot-hMid,bz-0.16f,x1,yDeckBot,bz+0.16f);
        }
    }else{
        // Steel plate I-girders with bottom flanges + vertical web stiffeners + cross-diaphragms!
        const int nGirders=std::clamp(int(std::round(W/3.0f)),2,8);
        for(int gi=0;gi<nGirders;++gi){
            const float gz=0.85f+(W-1.7f)*float(gi)/float(std::max(1,nGirders-1));
            for(int i=0;i<segs;++i){
                const float t0=float(i)/float(segs),t1=float(i+1)/float(segs);
                const float xa=x0+L*t0,xb=x0+L*t1;
                const float ha=depthAt(t0),hb=depthAt(t1);
                // Web plate + wider bottom flange.
                std::vector<P3> w0{{xa,yDeckBot-ha,gz-0.09f},{xa,yDeckBot-ha,gz+0.09f},{xa,yDeckBot,gz+0.09f},{xa,yDeckBot,gz-0.09f}};
                std::vector<P3> w1{{xb,yDeckBot-hb,gz-0.09f},{xb,yDeckBot-hb,gz+0.09f},{xb,yDeckBot,gz+0.09f},{xb,yDeckBot,gz-0.09f}};
                m.prism(mainMat,w0,w1);
                std::vector<P3> f0{{xa,yDeckBot-ha-0.08f,gz-0.30f},{xa,yDeckBot-ha-0.08f,gz+0.30f},{xa,yDeckBot-ha+0.04f,gz+0.30f},{xa,yDeckBot-ha+0.04f,gz-0.30f}};
                std::vector<P3> f1{{xb,yDeckBot-hb-0.08f,gz-0.30f},{xb,yDeckBot-hb-0.08f,gz+0.30f},{xb,yDeckBot-hb+0.04f,gz+0.30f},{xb,yDeckBot-hb+0.04f,gz-0.30f}};
                m.prism(secMat,f0,f1);
            }
            if(!simplified){
                const float sStep=strata?std::clamp(1.1f/strataScale,0.40f,1.8f):3.2f;
                const int ns=std::clamp(int(L/sStep),2,120);
                for(int si=1;si<ns;++si){
                    const float t=float(si)/float(ns),sx=x0+L*t,sh=depthAt(t);
                    m.box(secMat,sx-0.04f,yDeckBot-sh,gz-0.24f,sx+0.04f,yDeckBot,gz+0.24f);
                }
            }
        }
    }
}
inline Fixed toFixedMm(float v){
    return Fixed::fromRatio(int64_t(std::llround(double(v)*1000.)),1000);
}

inline const char* validateBridgeSpec(const BridgeSpec& spec,uint32_t yaw){
    if(yaw>3)return "Invalid bridge yaw (expected 0..3)";
    if(spec.spans>12)return "Bridge span count outside supported bounds (expected 0..12)";
    if(!std::isfinite(spec.length)||!std::isfinite(spec.width)||!std::isfinite(spec.deckHeight)||
       spec.length<12.f||spec.length>320.f||spec.width<4.f||spec.width>36.f||
       spec.deckHeight<2.0f||spec.deckHeight>45.f||
       !std::isfinite(spec.waterLevel)||spec.waterLevel<0.f||spec.waterLevel>30.f||
       !std::isfinite(spec.footingDepth)||spec.footingDepth<0.f||spec.footingDepth>10.f||
       !std::isfinite(spec.openFraction)||spec.openFraction<0.f||spec.openFraction>1.f||
       !std::isfinite(spec.liftClearance)||spec.liftClearance<4.f||spec.liftClearance>30.f)
        return "Bridge dimensions or parameters outside supported bounds";
    return nullptr;
}

inline float bridgeSpanDepthRatio(BridgeMaterialSystem mat){
    switch(mat){
        case BridgeMaterialSystem::RcPrestressed:return 19.f;
        case BridgeMaterialSystem::RcPrecast:return 13.f;
        case BridgeMaterialSystem::Steel:return 15.f;
        case BridgeMaterialSystem::Timber:return 11.f;
        case BridgeMaterialSystem::StoneMasonry:return 12.f;
    }
    return 12.f;
}

inline uint32_t defaultBridgeSpanCount(const BridgeSpec& spec){
    const float L=spec.length;
    switch(spec.scheme){
        case BridgeScheme::Beam:
        case BridgeScheme::ContinuousBeam:return uint32_t(std::clamp(int(std::round(L/18.f)),1,10));
        case BridgeScheme::Cantilever:
        case BridgeScheme::FrameSuspended:
        case BridgeScheme::MovableBascule:
        case BridgeScheme::MovableLift:return 3u;
        case BridgeScheme::MovableSwing:return 2u;
        case BridgeScheme::Frame:return uint32_t(std::clamp(int(std::round(L/22.f)),1,6));
        case BridgeScheme::ArchUnder:return uint32_t(std::clamp(int(std::round(L/(spec.material==BridgeMaterialSystem::StoneMasonry?14.f:24.f))),1,8));
        case BridgeScheme::ArchThrough:
        case BridgeScheme::TrussDeck:
        case BridgeScheme::TrussThrough:
        case BridgeScheme::Combined:return uint32_t(std::clamp(int(std::round(L/36.f)),1,5));
        case BridgeScheme::CableStayed:
        case BridgeScheme::Suspension:return 3u;
        case BridgeScheme::Pontoon:return 1u;
    }
    return 1u;
}

inline std::vector<float> computeBridgeSpanJoints(const BridgeSpec& spec){
    const float L=spec.length;
    const uint32_t nSpans=std::clamp<uint32_t>(spec.spans==0?defaultBridgeSpanCount(spec):spec.spans,1u,12u);
    const bool wideCenterSpan=
        spec.scheme==BridgeScheme::CableStayed||spec.scheme==BridgeScheme::Suspension||
        spec.scheme==BridgeScheme::Cantilever||spec.scheme==BridgeScheme::FrameSuspended||
        spec.scheme==BridgeScheme::MovableBascule||spec.scheme==BridgeScheme::MovableLift;
    if(wideCenterSpan&&nSpans==3)return {0.f,L*0.22f,L*0.78f,L};
    std::vector<float> joints;
    joints.reserve(size_t(nSpans)+1);
    for(uint32_t i=0;i<=nSpans;++i)joints.push_back(L*float(i)/float(nSpans));
    return joints;
}

// Resolved PBR material indices mapped from BuildingStyle + BridgeMaterialSystem.
struct BridgeMaterialPalette {
    int hull=0,plate=0,dark=0,pad=0;
    int concrete=0,stone=0,timber=0,steel=0,frame=0,glow=-1;
    int road=0,walk=0,pier=0,mainStruct=0,accent=0;
    int glass=-1,hazard=-1;

    static BridgeMaterialPalette resolve(const BuildingStyle& st,
                                         const std::vector<StyleMaterial>& materials,
                                         BridgeMaterialSystem matSys){
        auto findMat=[&](std::initializer_list<const char*> names,int fallback)->int{
            for(const char* nm:names){
                for(size_t i=0;i<materials.size();++i)
                    if(materials[i].id==nm)return int(i);
            }
            return fallback;
        };
        const auto& sm=st.structure;
        BridgeMaterialPalette p;
        p.hull=sm.hull>=0?sm.hull:std::max(0,st.shell);
        p.plate=sm.plate>=0?sm.plate:p.hull;
        p.dark=sm.dark>=0?sm.dark:p.hull;
        p.pad=sm.pad>=0?sm.pad:p.hull;
        p.concrete=findMat({"concrete","plinth","base","stone","pad"},p.pad);
        p.stone=st.facade.groundMaterial>=0?st.facade.groundMaterial:p.concrete;
        p.timber=st.facade.timberMaterial>=0?st.facade.timberMaterial:p.plate;
        p.steel=findMat({"steel","trim","iron","frame"},
                        st.engineering.secondaryMaterial>=0?st.engineering.secondaryMaterial:p.dark);
        p.frame=st.engineering.frameMaterial>=0?st.engineering.frameMaterial:p.plate;
        p.glow=sm.glow>=0?sm.glow:(st.window.lit>=0?st.window.lit:-1);
        p.road=p.pad;
        p.walk=p.concrete;
        p.pier=matSys==BridgeMaterialSystem::StoneMasonry?p.stone
              :matSys==BridgeMaterialSystem::Timber?p.timber:p.concrete;
        p.mainStruct=matSys==BridgeMaterialSystem::StoneMasonry?p.stone
                    :matSys==BridgeMaterialSystem::Timber?p.timber
                    :matSys==BridgeMaterialSystem::Steel?p.steel:p.concrete;
        p.accent=matSys==BridgeMaterialSystem::StoneMasonry?p.frame
                :matSys==BridgeMaterialSystem::Timber?p.dark:p.steel;
        p.glass=st.window.glass;
        p.hazard=st.hazard.material;
        return p;
    }
};

// Derived bridge dimensions, LOD/STRATA detail profile, and span layout.
struct BridgeMetrics {
    float L=0.f,W=0.f,yBed=0.f,deckThick=0.36f,yDeck=0.f,yDeckBot=0.f;
    float maxSpan=0.f,baseGirderH=0.f,strataScale=1.f;
    bool isStrata=false,isLod2=false,isLod3=false,simplified=false;
    bool stoneParapet=false,movable=false;
    std::vector<float> joints;

    static BridgeMetrics compute(const BridgeSpec& spec){
        BridgeMetrics dm;
        dm.isStrata=spec.detail==BuildingDetailMode::Strata;
        dm.isLod2=spec.detail==BuildingDetailMode::Lod2;
        dm.isLod3=spec.detail==BuildingDetailMode::Lod3;
        dm.simplified=dm.isLod2||dm.isLod3;
        dm.strataScale=dm.isStrata
            ?(spec.targetTriangles>0?std::clamp(std::sqrt(float(std::clamp(spec.targetTriangles,15000u,2000000u))/75000.f),0.50f,3.2f):1.0f)
            :1.0f;
        dm.L=spec.length;
        dm.W=spec.width;
        dm.yBed=-spec.footingDepth;
        dm.deckThick=0.36f;
        dm.yDeck=(spec.scheme==BridgeScheme::Pontoon)?(std::max(1.2f,spec.waterLevel)+1.10f):spec.deckHeight;
        dm.yDeckBot=dm.yDeck-dm.deckThick;
        dm.joints=computeBridgeSpanJoints(spec);
        for(size_t i=0;i+1<dm.joints.size();++i)
            dm.maxSpan=std::max(dm.maxSpan,dm.joints[i+1]-dm.joints[i]);
        const float maxGirderClear=std::max(0.45f,(dm.yDeckBot-dm.yBed)-0.35f);
        dm.baseGirderH=std::clamp(dm.maxSpan/bridgeSpanDepthRatio(spec.material),0.45f,std::min(2.6f,maxGirderClear));
        dm.stoneParapet=(spec.material==BridgeMaterialSystem::StoneMasonry);
        dm.movable=(spec.scheme==BridgeScheme::MovableBascule||
                    spec.scheme==BridgeScheme::MovableLift||
                    spec.scheme==BridgeScheme::MovableSwing);
        return dm;
    }
};

// Shared assembly context & fluent structural primitives consumed by all 16 BridgeScheme strategies.
struct BridgeBuilder {
    const BridgeSpec& spec;
    const BridgeMaterialPalette mats;
    const BridgeMetrics metrics;
    Mesher m;
    GeneratedBridge& out;

    BridgeBuilder(const BuildingStyle& st,const BridgeSpec& s,GeneratedBridge& result)
        : spec(s),
          mats(BridgeMaterialPalette::resolve(st,result.structure.mesh.materials,s.material)),
          metrics(BridgeMetrics::compute(s)),
          m(result.structure.mesh.materials.size()),
          out(result){
        out.deckTopY=metrics.yDeck;
        out.structure.constructionSize={metrics.L,metrics.yDeck,metrics.W};
        out.mainSpan=metrics.maxSpan;
        out.girderDepth=metrics.baseGirderH;
        out.clearNavigationHeight=std::max(0.f,metrics.yDeckBot-metrics.baseGirderH-spec.waterLevel);
        out.trafficPassable=(!metrics.movable||spec.openFraction<0.05f);
    }

    void addBox(float x0,float y0,float z0,float x1,float y1,float z1){
        if(x1<=x0||y1<=y0||z1<=z0)return;
        out.structure.boxes.push_back({{toFixedMm(x0),toFixedMm(y0),toFixedMm(z0)},
                                       {toFixedMm(x1),toFixedMm(y1),toFixedMm(z1)}});
    }

    void recordPier(float px,float thickX,float topY,bool cutwater){
        const bool inW=(spec.waterLevel>0.05f&&metrics.yBed<spec.waterLevel&&topY>spec.waterLevel);
        out.piers.push_back({px,metrics.W*0.5f,metrics.yBed,topY,thickX,metrics.W,inW,cutwater});
        addBox(px-thickX*0.5f,metrics.yBed,0.45f,px+thickX*0.5f,topY,metrics.W-0.45f);
    }

    void emitPier(float cx,float pierSpanW,float yTop,float thickX,bool cutwater,float cutwaterTopY=-1e9f){
        addBridgePier(m,mats.pier,mats.accent,cx,pierSpanW,metrics.yBed,yTop,thickX,cutwater,
                      metrics.isStrata,metrics.simplified,metrics.strataScale,cutwaterTopY);
    }

    void emitDeck(float x0,float x1,float yTop){
        addBridgeDeck(m,mats.road,mats.walk,mats.accent,x0,x1,metrics.W,yTop,metrics.deckThick,
                      spec.sidewalks,metrics.isStrata,metrics.strataScale);
    }
    void emitDeck(float x0,float x1){ emitDeck(x0,x1,metrics.yDeck); }

    void emitRailings(float x0,float x1,float yTop,bool parapet){
        addDeckRailings(m,mats.accent,mats.steel,mats.glow,x0,x1,metrics.W,yTop,parapet,
                        spec.streetLamps,metrics.isLod2,metrics.isLod3,metrics.isStrata,metrics.strataScale);
    }
    void emitRailings(float x0,float x1){ emitRailings(x0,x1,metrics.yDeck,metrics.stoneParapet); }

    void emitGirder(BridgeMaterialSystem matSys,int mainM,int secM,
                    float x0,float x1,float hMid,float hEnd0,float hEnd1){
        addSpanGirder(m,matSys,mainM,secM,x0,x1,metrics.W,metrics.yDeckBot,hMid,hEnd0,hEnd1,
                      metrics.isStrata,metrics.simplified,metrics.strataScale);
    }
    void emitGirder(float x0,float x1,float hMid,float hEnd0,float hEnd1){
        emitGirder(spec.material,mats.mainStruct,mats.accent,x0,x1,hMid,hEnd0,hEnd1);
    }

    void emitTrussWall(int mainM,int gussetM,float x0,float x1,float yBot,float yTop,float zPos){
        addBridgeTrussWall(m,mainM,gussetM,x0,x1,yBot,yTop,zPos,
                           metrics.isStrata,metrics.simplified,metrics.strataScale);
    }

    void emitApproachSpan(float x0,float x1){
        emitDeck(x0,x1);
        emitGirder(x0,x1,metrics.baseGirderH,metrics.baseGirderH,metrics.baseGirderH);
        emitRailings(x0,x1);
        addBox(x0,metrics.yDeckBot,0.f,x1,metrics.yDeck,metrics.W);
    }

    void emitAbutmentsAndGates(){
        out.structure.gates.push_back({toFixedMm(-1.5f),toFixedMm(metrics.yDeck),toFixedMm(metrics.W*0.5f)});
        out.structure.gates.push_back({toFixedMm(metrics.L+1.5f),toFixedMm(metrics.yDeck),toFixedMm(metrics.W*0.5f)});
        addAbutment(m,mats.pier,mats.accent,0.f,true,metrics.W,metrics.yBed,metrics.yDeck,metrics.simplified);
        addAbutment(m,mats.pier,mats.accent,metrics.L,false,metrics.W,metrics.yBed,metrics.yDeck,metrics.simplified);
        addBox(-2.6f,metrics.yBed,-0.35f,0.f,metrics.yDeck,metrics.W+0.35f);
        addBox(metrics.L,metrics.yBed,-0.35f,metrics.L+2.6f,metrics.yDeck,metrics.W+0.35f);
    }

    float fixedPierTopY() const {
        if(spec.scheme==BridgeScheme::TrussDeck)
            return metrics.yDeckBot-std::clamp(metrics.maxSpan/8.5f,2.6f,6.5f);
        if(spec.scheme==BridgeScheme::ContinuousBeam||spec.scheme==BridgeScheme::Cantilever)
            return metrics.yDeckBot-metrics.baseGirderH*1.75f;
        return metrics.yDeckBot-metrics.baseGirderH;
    }

    void emitFixedDeckAndPiers(bool customPiers=false){
        emitDeck(0.f,metrics.L);
        emitRailings(0.f,metrics.L);
        addBox(0.f,metrics.yDeckBot,0.f,metrics.L,metrics.yDeck,metrics.W);
        // Side safety railing colliders.
        addBox(0.f,metrics.yDeck,0.f,metrics.L,metrics.yDeck+1.05f,0.25f);
        addBox(0.f,metrics.yDeck,metrics.W-0.25f,metrics.L,metrics.yDeck+1.05f,metrics.W);
        if(customPiers)return;
        const float pTop=std::max(metrics.yBed+1.0f,fixedPierTopY());
        const float pierThick=std::clamp(metrics.maxSpan*0.065f,1.2f,3.4f);
        const bool useCutwater=(spec.waterLevel>0.05f||spec.material==BridgeMaterialSystem::StoneMasonry);
        for(size_t i=1;i+1<metrics.joints.size();++i){
            const float px=metrics.joints[i];
            emitPier(px,metrics.W,pTop,pierThick,useCutwater);
            recordPier(px,pierThick,pTop,useCutwater);
        }
    }

    template <class Fn>
    void forEachSpan(Fn&& fn) const {
        for(size_t si=0;si+1<metrics.joints.size();++si){
            const float x0=metrics.joints[si],x1=metrics.joints[si+1],sp=x1-x0;
            const bool isMainSpan=(sp>=metrics.maxSpan*0.85f);
            fn(si,x0,x1,sp,isMainSpan);
        }
    }

    void finalizeWorldTransform(Vec3 origin,uint32_t yaw){
        const float ox=float(origin.x.toDouble()),oy=float(origin.y.toDouble()),oz=float(origin.z.toDouble());
        bool first=true;
        for(auto& s:m.v){
            const float x=s.pos[0],z=s.pos[2],nx=s.nrm[0],nz=s.nrm[2];
            switch(yaw){
                case 1:s.pos[0]=metrics.W-z;s.pos[2]=x;s.nrm[0]=-nz;s.nrm[2]=nx;break;
                case 2:s.pos[0]=metrics.L-x;s.pos[2]=metrics.W-z;s.nrm[0]=-nx;s.nrm[2]=-nz;break;
                case 3:s.pos[0]=z;s.pos[2]=metrics.L-x;s.nrm[0]=nz;s.nrm[2]=-nx;break;
                default:break;
            }
            s.pos[0]+=ox;s.pos[1]+=oy;s.pos[2]+=oz;
            for(int q=0;q<3;++q){
                if(first||s.pos[q]<out.structure.mesh.boundsMin[q])out.structure.mesh.boundsMin[q]=s.pos[q];
                if(first||s.pos[q]>out.structure.mesh.boundsMax[q])out.structure.mesh.boundsMax[q]=s.pos[q];
            }
            first=false;
        }
        const auto Lf=toFixedMm(metrics.L);
        const auto Wf=toFixedMm(metrics.W);
        for(auto& b:out.structure.boxes){
            auto p=buildingDetail::turn(b.min,yaw,Lf,Wf)+origin;
            auto q=buildingDetail::turn(b.max,yaw,Lf,Wf)+origin;
            b={{fxMin(p.x,q.x),fxMin(p.y,q.y),fxMin(p.z,q.z)},{fxMax(p.x,q.x),fxMax(p.y,q.y),fxMax(p.z,q.z)}};
        }
        for(auto& gp:out.structure.gates)gp=buildingDetail::turn(gp,yaw,Lf,Wf)+origin;
        out.structure.mesh.vertices=std::move(m.v);
        for(size_t i=0;i<m.perMaterial.size();++i)
            if(!m.perMaterial[i].empty())out.structure.mesh.parts.push_back({int(i),std::move(m.perMaterial[i])});
    }
};

// ==================== BRIDGE SCHEME STRATEGIES ====================

inline void buildPontoonScheme(BridgeBuilder& b){
    const auto& dm=b.metrics;
    const float wY=std::max(1.2f,b.spec.waterLevel);
    const float rampLen=std::clamp(dm.L*0.14f,4.5f,10.f);
    const float floatX0=rampLen,floatX1=dm.L-rampLen;
    const float draft=0.85f,freeboard=0.75f;
    const float pBot=wY-draft,pTop=wY+freeboard;
    const int nPont=std::clamp(int(std::round((floatX1-floatX0)/5.2f)),2,48);
    const float step=(floatX1-floatX0)/float(nPont);
    const float pontW=std::min(2.6f,step*0.52f);
    const float pontLen=dm.W+2.8f;
    const float prow=1.45f;
    for(int i=0;i<nPont;++i){
        const float px=floatX0+(float(i)+0.5f)*step;
        const float hx=pontW*0.5f;
        // Pointed-prow floating pontoon hull (upstream & downstream bows!).
        std::vector<P3> bot{
            {px-hx,pBot,-1.0f},{px,pBot+0.25f,-1.0f-prow},{px+hx,pBot,-1.0f},
            {px+hx,pBot,dm.W+1.0f},{px,pBot+0.25f,dm.W+1.0f+prow},{px-hx,pBot,dm.W+1.0f}
        };
        std::vector<P3> top{
            {px-hx,pTop,-1.0f},{px,pTop,-1.0f-prow},{px+hx,pTop,-1.0f},
            {px+hx,pTop,dm.W+1.0f},{px,pTop,dm.W+1.0f+prow},{px-hx,pTop,dm.W+1.0f}
        };
        b.m.prism(b.mats.mainStruct,bot,top);
        // Cross-bolted gunwale & saddle timber/steel beams carrying the roadway deck.
        b.m.box(b.mats.accent,px-hx-0.08f,pTop,0.1f,px+hx+0.08f,dm.yDeckBot,dm.W-0.1f);
        // Mooring anchor piles / bollards every 3rd pontoon.
        if(!dm.simplified&&(i%3==0)){
            b.m.cylinder(b.mats.accent,{px,dm.yBed,-1.0f-prow-0.45f},1,0.18f,pTop+1.6f-dm.yBed,dm.isStrata?12:6);
            b.m.cylinder(b.mats.accent,{px,dm.yBed,dm.W+1.0f+prow+0.45f},1,0.18f,pTop+1.6f-dm.yBed,dm.isStrata?12:6);
        }
        b.out.pontoons.push_back({px,wY,dm.W*0.5f,pontLen,pontW,draft,22.f,draft+freeboard});
        b.addBox(px-hx,pBot,-1.0f,px+hx,pTop,dm.W+1.0f);
    }
    b.emitDeck(0.f,dm.L);
    b.emitGirder(BridgeMaterialSystem::Steel,b.mats.accent,b.mats.steel,0.f,dm.L,0.34f,0.34f,0.34f);
    b.emitRailings(0.f,dm.L,dm.yDeck,false);
    b.addBox(0.f,dm.yDeckBot,0.f,dm.L,dm.yDeck,dm.W);
}

inline void emitBasculeMachineryPier(BridgeBuilder& b,bool isLeft,float px,float pierW,
                                     float leafH,float pivY,float pitFloorY,float cwCapY){
    const auto& dm=b.metrics;
    const float p0=px-pierW*0.5f,p1=px+pierW*0.5f;
    // Lower solid caisson with submerged hydrodynamic cutwaters strictly below pit/water zone.
    b.emitPier(px,dm.W+0.9f,pitFloorY,pierW,true,cwCapY);
    // Thick left/right machinery pit cheek walls rising cleanly to yDeck (open counterweight cavity between z=0.30..W-0.30).
    b.m.box(b.mats.pier,p0,pitFloorY-0.05f,-0.45f,p1,dm.yDeck+0.12f,0.28f);
    b.m.box(b.mats.pier,p0,pitFloorY-0.05f,dm.W-0.28f,p1,dm.yDeck+0.12f,dm.W+0.45f);
    b.m.box(b.mats.accent,p0-0.06f,dm.yDeck+0.12f,-0.50f,p1+0.06f,dm.yDeck+0.24f,0.32f);
    b.m.box(b.mats.accent,p0-0.06f,dm.yDeck+0.12f,dm.W-0.32f,p1+0.06f,dm.yDeck+0.24f,dm.W+0.50f);
    // Back bulkhead wall closing approach side of counterweight pit + front channel sill apron.
    const float bulk0=isLeft?p0:(p1-0.65f),bulk1=isLeft?(p0+0.65f):p1;
    b.m.box(b.mats.pier,bulk0,pitFloorY-0.05f,0.28f,bulk1,dm.yDeckBot-0.02f,dm.W-0.28f);
    const float front0=isLeft?(p1-0.55f):p0,front1=isLeft?p1:(p0+0.55f);
    b.m.box(b.mats.pier,front0,pitFloorY-0.05f,0.28f,front1,std::max(pitFloorY+0.3f,pivY-leafH-0.35f),dm.W-0.28f);
    b.recordPier(px,pierW,dm.yDeck,true);
    // Rectangular concrete control bastion pedestal (+Z side) + detailed square operator control house!
    if(!dm.isLod3){
        const float bx0=px-1.55f,bx1=px+1.55f,bz0=dm.W+0.25f,bz1=dm.W+2.70f;
        // Start bastion strictly above cutwater hood (zero Z-fighting!) with a tapered concrete corbel underneath.
        const float pedBot=std::max(cwCapY+0.52f,pitFloorY-0.12f);
        const float corbBot=std::max(cwCapY+0.48f,pedBot-0.65f);
        if(pedBot-corbBot>0.08f){
            b.m.prism(b.mats.pier,
                {{bx0+0.20f,corbBot,bz0},{bx1-0.20f,corbBot,bz0},{bx1-0.20f,corbBot,dm.W+0.55f},{bx0+0.20f,corbBot,dm.W+0.55f}},
                {{bx0,pedBot,bz0},{bx1,pedBot,bz0},{bx1,pedBot,bz1},{bx0,pedBot,bz1}});
        }
        b.m.box(b.mats.pier,bx0,pedBot,bz0,bx1,dm.yDeck,bz1);
        b.m.box(b.mats.accent,bx0-0.08f,dm.yDeck-0.28f,bz0-0.05f,bx1+0.08f,dm.yDeck+0.08f,bz1+0.08f);
        // Operator control tower: lower solid base + recessed panoramic cab framed by 4 concrete corner piers + cornice roof!
        const float tx0=px-1.30f,tx1=px+1.30f,tz0=dm.W+0.40f,tz1=dm.W+2.52f;
        const float yFloor=dm.yDeck+0.08f,ySill=dm.yDeck+2.75f,yHead=dm.yDeck+4.58f,yRoof=dm.yDeck+5.15f;
        b.m.box(b.mats.pier,tx0,yFloor,tz0,tx1,ySill,tz1);
        // Continuous window sill & lintel bands.
        b.m.box(b.mats.accent,tx0-0.06f,ySill-0.12f,tz0-0.06f,tx1+0.06f,ySill+0.02f,tz1+0.06f);
        b.m.box(b.mats.pier,tx0,yHead,tz0,tx1,yRoof,tz1);
        b.m.box(b.mats.accent,tx0-0.18f,yRoof,tz0-0.18f,tx1+0.18f,yRoof+0.42f,tz1+0.18f);
        // Four robust concrete corner piers framing the panoramic cab windows.
        const float cp=0.32f;
        b.m.box(b.mats.pier,tx0,ySill,tz0,tx0+cp,yHead,tz0+cp);
        b.m.box(b.mats.pier,tx1-cp,ySill,tz0,tx1,yHead,tz0+cp);
        b.m.box(b.mats.pier,tx0,ySill,tz1-cp,tx0+cp,yHead,tz1);
        b.m.box(b.mats.pier,tx1-cp,ySill,tz1-cp,tx1,yHead,tz1);
        // Deeply recessed observation glazing + crisp steel mullions & transom bar (never flush stickers!).
        const float gIn=0.14f;
        if(b.mats.glass>=0)
            b.m.box(b.mats.glass,tx0+gIn,ySill+0.02f,tz0+gIn,tx1-gIn,yHead-0.02f,tz1-gIn);
        if(!dm.simplified){
            const float midH=(ySill+yHead)*0.54f;
            b.m.box(b.mats.steel,tx0+gIn-0.03f,midH-0.03f,tz0+gIn-0.03f,tx1-gIn+0.03f,midH+0.03f,tz1-gIn+0.03f);
            b.m.box(b.mats.steel,px-0.035f,ySill,tz0+gIn-0.03f,px+0.035f,yHead,tz1-gIn+0.03f);
            b.m.box(b.mats.steel,tx0+gIn-0.03f,ySill,(tz0+tz1)*0.5f-0.035f,tx1-gIn+0.03f,yHead,(tz0+tz1)*0.5f+0.035f);
            // Steel operator access door facing the bridge sidewalk (tz0) + threshold step + door frame!
            const float dx0=px-0.48f,dx1=px+0.48f,dy1=yFloor+2.12f;
            b.m.box(b.mats.accent,dx0-0.08f,yFloor,tz0-0.06f,dx1+0.08f,dy1+0.08f,tz0+0.02f);
            b.m.box(b.mats.steel,dx0,yFloor+0.04f,tz0-0.08f,dx1,dy1,tz0-0.01f);
            b.m.box(b.mats.accent,dx1-0.16f,yFloor+0.96f,tz0-0.12f,dx1-0.06f,yFloor+1.16f,tz0-0.07f);
            // Rear steel maintenance ladder ascending to the control house roof.
            const float lx=px+0.68f,lz=tz1+0.12f;
            b.m.box(b.mats.steel,lx-0.24f,yFloor,lz-0.03f,lx-0.18f,yRoof+0.95f,lz+0.03f);
            b.m.box(b.mats.steel,lx+0.18f,yFloor,lz-0.03f,lx+0.24f,yRoof+0.95f,lz+0.03f);
            for(float ry=yFloor+0.35f;ry<yRoof+0.3f;ry+=0.34f)
                b.m.box(b.mats.steel,lx-0.20f,ry-0.02f,lz-0.025f,lx+0.20f,ry+0.02f,lz+0.025f);
        }
    }
}

inline void emitBasculeLeaf(BridgeBuilder& b,float px,float deckX0,float deckX1,float ang,
                            float leafH,float pivY,float cwReach){
    const auto& dm=b.metrics;
    const bool isLeft=(ang>=0.f);
    const P3 piv{px,pivY,dm.W*0.5f};
    addRotatedBoxZ(b.m,b.mats.road,deckX0,dm.yDeckBot,0.32f,deckX1,dm.yDeck,dm.W-0.32f,piv,ang);
    const float gX0=isLeft?(px-cwReach):deckX0;
    const float gX1=isLeft?deckX1:(px+cwReach);
    addRotatedBoxZ(b.m,b.mats.accent,gX0,dm.yDeckBot-leafH,0.36f,gX1,dm.yDeckBot,0.74f,piv,ang);
    addRotatedBoxZ(b.m,b.mats.accent,gX0,dm.yDeckBot-leafH,dm.W-0.74f,gX1,dm.yDeckBot,dm.W-0.36f,piv,ang);
    // Transverse steel floorbeams + diagonal X wind-bracing underneath the rotating leaf!
    if(!dm.isLod3){
        const float spanL=std::max(0.5f,deckX1-deckX0);
        const int nBays=std::clamp(int(std::round(spanL/2.3f)),2,10);
        const float bayL=spanL/float(nBays);
        const float braceY=dm.yDeckBot-leafH*0.68f;
        const float zA=0.72f,zB=dm.W-0.72f;
        for(int bi=0;bi<=nBays;++bi){
            const float fx=deckX0+float(bi)*bayL;
            addRotatedBoxZ(b.m,b.mats.steel,fx-0.11f,braceY,zA,fx+0.11f,dm.yDeckBot-0.02f,zB,piv,ang);
            if(!dm.simplified&&bi<nBays){
                const float fxNext=deckX0+float(bi+1)*bayL;
                const P3 p00=rotZ({fx,braceY+0.08f,zA},piv,ang),p11=rotZ({fxNext,braceY+0.08f,zB},piv,ang);
                const P3 p01=rotZ({fx,braceY+0.08f,zB},piv,ang),p10=rotZ({fxNext,braceY+0.08f,zA},piv,ang);
                const P3 upN=rotZ({piv[0],piv[1]+1.f,piv[2]},piv,ang);
                const P3 nrm{upN[0]-piv[0],upN[1]-piv[1],upN[2]-piv[2]};
                addBeam3D(b.m,b.mats.steel,p00,p11,nrm,0.12f,0.10f,0.02f);
                addBeam3D(b.m,b.mats.steel,p01,p10,nrm,0.12f,0.10f,0.02f);
            }
        }
    }
    const float cwX0=isLeft?(px-cwReach):(px+0.36f),cwX1=isLeft?(px-0.36f):(px+cwReach);
    addRotatedBoxZ(b.m,b.mats.steel,cwX0,pivY-leafH*0.95f,0.44f,cwX1,pivY+0.05f,dm.W-0.44f,piv,ang);
    b.m.cylinder(b.mats.steel,{px,pivY,-0.32f},2,0.30f,dm.W+0.64f,dm.isStrata?14:8);
    if(!dm.simplified){
        addRotatedBoxZ(b.m,b.mats.accent,deckX0,dm.yDeck,0.34f,deckX1,dm.yDeck+1.02f,0.42f,piv,ang);
        addRotatedBoxZ(b.m,b.mats.accent,deckX0,dm.yDeck,dm.W-0.42f,deckX1,dm.yDeck+1.02f,dm.W-0.34f,piv,ang);
    }
}

inline void buildMovableBasculeScheme(BridgeBuilder& b){
    const auto& dm=b.metrics;
    const float xA=dm.joints.size()>=4?dm.joints[1]:dm.L*0.22f;
    const float xB=dm.joints.size()>=4?dm.joints[dm.joints.size()-2]:dm.L*0.78f;
    const float midX=(xA+xB)*0.5f;
    const float pierW=std::clamp(dm.maxSpan*0.16f,3.8f,5.8f);
    float leafH=std::clamp(dm.maxSpan*0.048f,0.75f,1.65f);
    const float pivY=dm.yDeckBot-0.32f;
    float cwReach=std::min(pierW*0.38f,1.85f);
    const float pitFloorY=std::max(dm.yBed+0.40f,pivY-cwReach-1.15f);
    // Guarantee counterweight & tail girder stay strictly inside the pier pit at all opening angles (even on shallow decks).
    const float maxSwing=std::max(0.55f,pivY-pitFloorY-0.08f);
    const float swingR=std::hypot(cwReach,leafH*0.95f);
    if(swingR>maxSwing){
        const float k=maxSwing/swingR;
        cwReach=std::max(0.45f,cwReach*k);
        leafH=std::max(0.32f,leafH*k);
    }
    const float cwCapY=std::min(pitFloorY-0.75f,std::max(b.spec.waterLevel+0.85f,dm.yBed+1.4f));
    const float pivL=xA+pierW*0.24f,pivR=xB-pierW*0.24f;

    emitBasculeMachineryPier(b,true,xA,pierW,leafH,pivY,pitFloorY,cwCapY);
    emitBasculeMachineryPier(b,false,xB,pierW,leafH,pivY,pitFloorY,cwCapY);

    const float appEndL=pivL-0.08f,appStartR=pivR+0.08f;
    b.emitApproachSpan(0.f,appEndL);
    b.emitApproachSpan(appStartR,dm.L);

    const float angle=b.spec.openFraction*1.12f; // up to ~64 deg open
    emitBasculeLeaf(b,pivL,pivL+0.04f,midX-0.04f,angle,leafH,pivY,cwReach);
    emitBasculeLeaf(b,pivR,midX+0.04f,pivR-0.04f,-angle,leafH,pivY,cwReach);

    if(b.out.trafficPassable){
        b.m.box(b.mats.steel,appEndL-0.02f,dm.yDeck-0.04f,0.32f,pivL+0.06f,dm.yDeck+0.01f,dm.W-0.32f);
        b.m.box(b.mats.steel,pivR-0.06f,dm.yDeck-0.04f,0.32f,appStartR+0.02f,dm.yDeck+0.01f,dm.W-0.32f);
        b.addBox(xA,dm.yDeckBot,0.f,xB,dm.yDeck,dm.W);
    }else{
        const int barMat=b.mats.hazard>=0?b.mats.hazard:b.mats.accent;
        for(float bx:{xA-pierW*0.55f,xB+pierW*0.55f}){
            b.m.box(barMat,bx-0.08f,dm.yDeck+0.85f,0.4f,bx+0.08f,dm.yDeck+1.02f,dm.W-0.4f);
            b.addBox(bx-0.15f,dm.yDeck,0.f,bx+0.15f,dm.yDeck+1.4f,dm.W);
        }
        b.out.clearNavigationHeight=std::max(b.out.clearNavigationHeight,(midX-pivL)*std::sin(angle)+dm.yDeck-b.spec.waterLevel);
    }
}

inline void buildMovableLiftScheme(BridgeBuilder& b){
    const auto& dm=b.metrics;
    const float xA=dm.joints.size()>=4?dm.joints[1]:dm.L*0.22f;
    const float xB=dm.joints.size()>=4?dm.joints[dm.joints.size()-2]:dm.L*0.78f;
    const float pierW=std::clamp(dm.maxSpan*0.10f,2.2f,3.8f);
    const float liftClear=std::clamp(b.spec.liftClearance,4.f,30.f);
    const float liftH=b.spec.openFraction*liftClear;
    const float trussH=std::clamp(dm.maxSpan/7.5f,3.6f,8.5f);
    const float towerTop=dm.yDeck+liftClear+trussH+3.5f;
    for(float px:{xA,xB}){
        b.emitPier(px,dm.W,dm.yDeckBot,pierW,true);
        b.recordPier(px,pierW,dm.yDeckBot,true);
        const float tx0=px-1.2f,tx1=px+1.2f;
        for(float tz:{-0.35f,dm.W+0.35f}){
            b.m.box(b.mats.accent,tx0,dm.yDeckBot,tz-0.28f,tx0+0.48f,towerTop,tz+0.28f);
            b.m.box(b.mats.accent,tx1-0.48f,dm.yDeckBot,tz-0.28f,tx1,towerTop,tz+0.28f);
            if(!dm.simplified){
                const int nBr=std::max(3,int((towerTop-dm.yDeck)/4.0f));
                for(int bi=0;bi<nBr;++bi){
                    const float by0=dm.yDeck+float(bi)*(towerTop-dm.yDeck)/float(nBr);
                    const float by1=dm.yDeck+float(bi+1)*(towerTop-dm.yDeck)/float(nBr);
                    addBeam3D(b.m,b.mats.steel,{tx0+0.24f,by0,tz},{tx1-0.24f,by1,tz},{0,0,1},0.16f,0.16f,0.08f);
                    addBeam3D(b.m,b.mats.steel,{tx1-0.24f,by0,tz},{tx0+0.24f,by1,tz},{0,0,1},0.16f,0.16f,0.08f);
                }
            }
        }
        b.m.box(b.mats.mainStruct,tx0-0.2f,towerTop-1.6f,-0.6f,tx1+0.2f,towerTop,dm.W+0.6f);
        const float cwY=towerTop-4.5f-liftH;
        b.m.box(b.mats.steel,px-0.75f,cwY-1.6f,0.6f,px+0.75f,cwY+1.6f,dm.W-0.6f);
        for(float tz:{0.35f,dm.W-0.35f})
            addCable3D(b.m,b.mats.steel,{px,towerTop-1.0f,tz},{px,dm.yDeck+liftH+trussH,tz},0.075f,dm.isStrata?10:6);
    }
    b.emitApproachSpan(0.f,xA);
    b.emitApproachSpan(xB,dm.L);

    const float sy=dm.yDeck+liftH;
    b.emitDeck(xA+0.15f,xB-0.15f,sy);
    b.emitTrussWall(b.mats.accent,b.mats.steel,xA+0.2f,xB-0.2f,sy-0.3f,sy+trussH,0.22f);
    b.emitTrussWall(b.mats.accent,b.mats.steel,xA+0.2f,xB-0.2f,sy-0.3f,sy+trussH,dm.W-0.22f);
    if(!dm.isLod3){
        const int nTop=std::max(2,int((xB-xA)/6.f));
        for(int ti=0;ti<=nTop;++ti){
            const float tx=xA+0.2f+(xB-xA-0.4f)*float(ti)/float(nTop);
            b.m.box(b.mats.accent,tx-0.18f,sy+trussH-0.18f,0.22f,tx+0.18f,sy+trussH+0.18f,dm.W-0.22f);
        }
    }
    if(b.out.trafficPassable)b.addBox(xA,dm.yDeckBot,0.f,xB,dm.yDeck,dm.W);
    else b.out.clearNavigationHeight=std::max(0.f,sy-dm.deckThick-b.spec.waterLevel);
}

inline void buildMovableSwingScheme(BridgeBuilder& b){
    const auto& dm=b.metrics;
    const float midX=dm.L*0.5f,pivotR=std::clamp(dm.W*0.48f,2.8f,6.5f);
    b.m.cylinder(b.mats.pier,{midX,dm.yBed,dm.W*0.5f},1,pivotR,dm.yDeckBot-0.6f-dm.yBed,dm.isStrata?28:16);
    b.m.cylinder(b.mats.accent,{midX,dm.yDeckBot-0.6f,dm.W*0.5f},1,pivotR*0.86f,0.55f,dm.isStrata?28:16);
    b.recordPier(midX,pivotR*2.f,dm.yDeckBot,false);

    const float swingL=dm.L*0.64f,sX0=midX-swingL*0.5f,sX1=midX+swingL*0.5f;
    b.emitApproachSpan(0.f,sX0);
    b.emitApproachSpan(sX1,dm.L);

    const float rotRad=b.spec.openFraction*1.46f; // up to ~84 deg open!
    const P3 piv{midX,dm.yDeck,dm.W*0.5f};
    const float trH=std::clamp(swingL*0.14f,3.2f,7.5f);
    addRotatedBoxY(b.m,b.mats.road,sX0+0.1f,dm.yDeckBot,0.f,sX1-0.1f,dm.yDeck,dm.W,piv,rotRad);
    for(float sz:{0.25f,dm.W-0.25f}){
        addRotatedBoxY(b.m,b.mats.accent,sX0+0.2f,dm.yDeck-0.2f,sz-0.18f,sX1-0.2f,dm.yDeck+0.2f,sz+0.18f,piv,rotRad);
        addRotatedBoxY(b.m,b.mats.accent,midX-swingL*0.28f,dm.yDeck+trH-0.2f,sz-0.18f,midX+swingL*0.28f,dm.yDeck+trH+0.2f,sz+0.18f,piv,rotRad);
        const P3 a0=rotY({sX0+0.3f,dm.yDeck,sz},piv,rotRad),a1=rotY({midX-swingL*0.28f,dm.yDeck+trH,sz},piv,rotRad);
        const P3 b0=rotY({sX1-0.3f,dm.yDeck,sz},piv,rotRad),b1=rotY({midX+swingL*0.28f,dm.yDeck+trH,sz},piv,rotRad);
        addBeam3D(b.m,b.mats.accent,a0,a1,{0,1,0},0.28f,0.28f,0.14f);
        addBeam3D(b.m,b.mats.accent,b0,b1,{0,1,0},0.28f,0.28f,0.14f);
        for(int pi=-3;pi<=3;++pi){
            const float vx=midX+float(pi)*(swingL*0.09f);
            addRotatedBoxY(b.m,b.mats.steel,vx-0.12f,dm.yDeck,sz-0.12f,vx+0.12f,dm.yDeck+trH,sz+0.12f,piv,rotRad);
        }
    }
    if(b.out.trafficPassable)b.addBox(sX0,dm.yDeckBot,0.f,sX1,dm.yDeck,dm.W);
    else b.out.clearNavigationHeight=60.f;
}

inline void buildBeamScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const float h=b.metrics.baseGirderH;
    b.forEachSpan([&](size_t,float x0,float x1,float,bool){
        b.emitGirder(x0+0.06f,x1-0.06f,h,h,h);
    });
}

inline void buildContinuousBeamScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const float h=b.metrics.baseGirderH;
    const size_t nJoints=b.metrics.joints.size();
    b.forEachSpan([&](size_t si,float x0,float x1,float,bool){
        const float h0=(si==0)?h:(h*1.75f);
        const float h1=(si+2==nJoints)?h:(h*1.75f);
        b.emitGirder(x0,x1,h*0.85f,h0,h1);
    });
}

inline void buildCantileverScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const float h=b.metrics.baseGirderH;
    const size_t nJoints=b.metrics.joints.size();
    b.forEachSpan([&](size_t si,float x0,float x1,float sp,bool isMainSpan){
        if(isMainSpan&&nJoints>=4){
            const float cLen=sp*0.30f;
            b.emitGirder(x0,x0+cLen,h*0.9f,h*2.25f,h*0.95f);
            b.emitGirder(x1-cLen,x1,h*0.9f,h*0.95f,h*2.25f);
            b.emitGirder(b.spec.material,b.mats.accent,b.mats.steel,x0+cLen+0.08f,x1-cLen-0.08f,h*0.82f,h*0.82f,h*0.82f);
        }else{
            const float h0=(si==0)?h*0.95f:h*2.25f;
            const float h1=(si+2==nJoints)?h*0.95f:h*2.25f;
            b.emitGirder(x0,x1,h*1.1f,h0,h1);
        }
    });
}

inline void buildFrameScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers(true);
    const auto& dm=b.metrics;
    const float h=dm.baseGirderH;
    const bool suspended=(b.spec.scheme==BridgeScheme::FrameSuspended);
    b.forEachSpan([&](size_t,float x0,float x1,float sp,bool isMainSpan){
        const float legSpan=sp*0.24f;
        const float legW=std::clamp(sp*0.055f,0.75f,1.8f);
        const float footOffset=std::min(legSpan*0.65f,(dm.yDeck-dm.yBed)*0.45f);
        for(float lz:{1.0f,dm.W-1.0f}){
            addBeam3D(b.m,b.mats.mainStruct,{x0+0.6f,dm.yBed,lz},{x0+footOffset+0.6f,dm.yDeckBot-h*0.4f,lz},{0,0,1},legW,1.1f,0.55f);
            addBeam3D(b.m,b.mats.mainStruct,{x1-0.6f,dm.yBed,lz},{x1-footOffset-0.6f,dm.yDeckBot-h*0.4f,lz},{0,0,1},legW,1.1f,0.55f);
        }
        const float plinthTop=std::min(dm.yDeckBot-1.f,b.spec.waterLevel+0.8f);
        b.m.box(b.mats.mainStruct,x0+0.1f,dm.yBed,0.4f,x0+1.2f,plinthTop,dm.W-0.4f);
        b.m.box(b.mats.mainStruct,x1-1.2f,dm.yBed,0.4f,x1-0.1f,plinthTop,dm.W-0.4f);
        b.recordPier(x0+0.6f,1.2f,dm.yDeckBot,false);
        if(suspended&&isMainSpan){
            const float s0=x0+sp*0.30f,s1=x1-sp*0.30f;
            b.emitGirder(x0,s0,h*0.95f,h*1.45f,h*0.95f);
            b.emitGirder(s1,x1,h*0.95f,h*0.95f,h*1.45f);
            b.emitGirder(b.spec.material,b.mats.accent,b.mats.steel,s0+0.08f,s1-0.08f,h*0.78f,h*0.78f,h*0.78f);
        }else{
            b.emitGirder(x0,x1,h*0.85f,h*1.40f,h*1.40f);
        }
    });
}

inline void buildArchUnderScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const auto& dm=b.metrics;
    const bool masonry=(b.spec.material==BridgeMaterialSystem::StoneMasonry);
    b.forEachSpan([&](size_t,float x0,float x1,float sp,bool){
        const float xm=(x0+x1)*0.5f;
        const float springY=std::max(b.spec.waterLevel+0.35f,dm.yDeckBot-std::min(sp*0.38f,dm.yDeckBot-0.6f));
        const float crownY=dm.yDeckBot-0.55f,rise=std::max(1.0f,crownY-springY);
        const int nSeg=dm.simplified?8:(dm.isStrata?std::clamp(int(std::round(24.f*dm.strataScale)),16,64):16);
        const float ringT=std::clamp(sp*0.048f,0.45f,1.35f);
        auto archY=[&](float t){const float u=2.f*t-1.f;return springY+rise*(1.f-u*u);};
        for(int k=0;k<nSeg;++k){
            const float t0=float(k)/float(nSeg),t1=float(k+1)/float(nSeg);
            const float xa=x0+sp*t0,xb=x0+sp*t1,ya=archY(t0),yb=archY(t1);
            if(masonry){
                std::vector<P3> v0{{xa,ya-ringT,0.18f},{xb,yb-ringT,0.18f},{xb,yb,0.18f},{xa,ya,0.18f}};
                auto v1=v0;for(auto& p:v1)p[2]=dm.W-0.18f;
                b.m.prism(b.mats.accent,v0,v1);
                std::vector<P3> sp0{{xa,ya,0.22f},{xb,yb,0.22f},{xb,dm.yDeckBot,0.22f},{xa,dm.yDeckBot,0.22f}};
                auto sp1=sp0;for(auto& p:sp1)p[2]=dm.W-0.22f;
                b.m.prism(b.mats.mainStruct,sp0,sp1);
                if(!dm.simplified){
                    for(float fz:{0.06f,dm.W-0.30f}){
                        std::vector<P3> b0{{xa,ya-ringT-0.06f,fz},{xb,yb-ringT-0.06f,fz},{xb,yb+0.12f,fz},{xa,ya+0.12f,fz}};
                        auto b1=b0;for(auto& p:b1)p[2]+=0.24f;
                        b.m.prism(b.mats.accent,b0,b1);
                    }
                }
            }else{
                for(float rz:{0.85f,dm.W-0.85f}){
                    std::vector<P3> r0{{xa,ya-ringT,rz-0.42f},{xb,yb-ringT,rz-0.42f},{xb,yb,rz-0.42f},{xa,ya,rz-0.42f}};
                    auto r1=r0;for(auto& p:r1)p[2]+=0.84f;
                    b.m.prism(b.mats.mainStruct,r0,r1);
                }
                if(!dm.simplified&&k>0&&k<nSeg&&(k%2==0)&&dm.yDeckBot-ya>0.5f){
                    for(float rz:{0.85f,dm.W-0.85f})
                        b.m.box(b.mats.accent,xa-0.22f,ya-0.1f,rz-0.22f,xa+0.22f,dm.yDeckBot,rz+0.22f);
                }
            }
        }
        if(masonry&&!dm.simplified)
            b.m.box(b.mats.accent,xm-0.32f,crownY-ringT-0.12f,0.f,xm+0.32f,crownY+0.24f,dm.W);
        if(!masonry){
            const float h=dm.baseGirderH*0.7f;
            b.emitGirder(x0,x1,h,h,h);
        }
    });
}

inline void buildArchThroughScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const auto& dm=b.metrics;
    const float h=dm.baseGirderH*0.85f;
    b.forEachSpan([&](size_t,float x0,float x1,float sp,bool){
        b.emitGirder(x0,x1,h,h,h);
        const float archRise=std::clamp(sp*0.24f,4.5f,22.f);
        const int nSeg=dm.simplified?10:(dm.isStrata?std::clamp(int(std::round(28.f*dm.strataScale)),20,64):18);
        const float ribH=std::clamp(sp*0.025f,0.45f,1.3f);
        auto archY=[&](float t){const float u=2.f*t-1.f;return dm.yDeck+archRise*(1.f-u*u);};
        for(int k=0;k<nSeg;++k){
            const float t0=float(k)/float(nSeg),t1=float(k+1)/float(nSeg);
            const float xa=x0+sp*t0,xb=x0+sp*t1,ya=archY(t0),yb=archY(t1);
            for(float rz:{0.35f,dm.W-0.35f})
                addBeam3D(b.m,b.mats.mainStruct,{xa,ya,rz},{xb,yb,rz},{0,0,1},ribH,0.55f,0.28f);
            if(!dm.isLod3&&k>0&&k<nSeg){
                for(float rz:{0.35f,dm.W-0.35f})
                    addCable3D(b.m,b.mats.steel,{xa,ya,rz},{xa,dm.yDeckBot,rz},0.075f,dm.isStrata?10:6);
                if(!dm.isLod2&&ya>dm.yDeck+4.8f&&(k%2==0))
                    b.m.box(b.mats.accent,xa-0.18f,ya-0.18f,0.35f,xa+0.18f,ya+0.18f,dm.W-0.35f);
            }
        }
    });
}

inline void buildTrussDeckScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const auto& dm=b.metrics;
    b.forEachSpan([&](size_t,float x0,float x1,float sp,bool){
        const float trH=std::clamp(sp/8.5f,2.6f,6.5f);
        b.emitTrussWall(b.mats.mainStruct,b.mats.accent,x0+0.3f,x1-0.3f,dm.yDeckBot-trH,dm.yDeckBot,0.85f);
        b.emitTrussWall(b.mats.mainStruct,b.mats.accent,x0+0.3f,x1-0.3f,dm.yDeckBot-trH,dm.yDeckBot,dm.W-0.85f);
        if(!dm.simplified){
            const int nCross=std::max(3,int(sp/5.f));
            for(int ci=0;ci<=nCross;++ci){
                const float cx=x0+0.3f+(sp-0.6f)*float(ci)/float(nCross);
                b.m.box(b.mats.accent,cx-0.14f,dm.yDeckBot-trH-0.14f,0.85f,cx+0.14f,dm.yDeckBot-trH+0.14f,dm.W-0.85f);
                b.m.box(b.mats.accent,cx-0.14f,dm.yDeckBot-0.28f,0.85f,cx+0.14f,dm.yDeckBot,dm.W-0.85f);
            }
        }
    });
}

inline void buildTrussThroughScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const auto& dm=b.metrics;
    b.forEachSpan([&](size_t,float x0,float x1,float sp,bool){
        const float trH=std::clamp(sp/7.8f,4.5f,9.5f);
        b.emitGirder(BridgeMaterialSystem::Steel,b.mats.accent,b.mats.steel,x0,x1,0.65f,0.65f,0.65f);
        b.emitTrussWall(b.mats.mainStruct,b.mats.accent,x0+0.3f,x1-0.3f,dm.yDeck-0.25f,dm.yDeck+trH,0.25f);
        b.emitTrussWall(b.mats.mainStruct,b.mats.accent,x0+0.3f,x1-0.3f,dm.yDeck-0.25f,dm.yDeck+trH,dm.W-0.25f);
        if(!dm.isLod3){
            const int nTop=std::max(3,int(sp/5.5f));
            for(int ti=0;ti<=nTop;++ti){
                const float tx=x0+0.3f+(sp-0.6f)*float(ti)/float(nTop);
                b.m.box(b.mats.accent,tx-0.18f,dm.yDeck+trH-0.18f,0.25f,tx+0.18f,dm.yDeck+trH+0.18f,dm.W-0.25f);
                if(!dm.isLod2&&ti<nTop){
                    const float nx=x0+0.3f+(sp-0.6f)*float(ti+1)/float(nTop);
                    addBeam3D(b.m,b.mats.steel,{tx,dm.yDeck+trH,0.35f},{nx,dm.yDeck+trH,dm.W-0.35f},{0,1,0},0.14f,0.14f,0.07f);
                    addBeam3D(b.m,b.mats.steel,{tx,dm.yDeck+trH,dm.W-0.35f},{nx,dm.yDeck+trH,0.35f},{0,1,0},0.14f,0.14f,0.07f);
                }
            }
        }
    });
}

inline void buildCableStayedScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const auto& dm=b.metrics;
    const float h=dm.baseGirderH*0.72f;
    b.forEachSpan([&](size_t,float x0,float x1,float,bool){
        b.emitGirder(x0,x1,h,h,h);
    });
    const float pylonTop=dm.yDeck+std::clamp(dm.maxSpan*0.34f,10.f,42.f);
    const float legT=std::clamp(dm.maxSpan*0.028f,0.85f,2.2f);
    for(size_t i=1;i+1<dm.joints.size();++i){
        const float px=dm.joints[i];
        for(float pz:{-0.35f,dm.W+0.35f})
            b.m.box(b.mats.mainStruct,px-legT*0.5f,dm.yDeckBot-dm.baseGirderH,pz-legT*0.45f,px+legT*0.5f,pylonTop,pz+legT*0.45f);
        b.m.box(b.mats.accent,px-legT*0.45f,pylonTop-legT*1.1f,-0.45f,px+legT*0.45f,pylonTop-legT*0.2f,dm.W+0.45f);
        const float midBeamY=dm.yDeck+std::max(5.2f,(pylonTop-dm.yDeck)*0.45f);
        b.m.box(b.mats.accent,px-legT*0.40f,midBeamY,-0.45f,px+legT*0.40f,midBeamY+legT*0.75f,dm.W+0.45f);

        const float leftReach=px-dm.joints[i-1],rightReach=dm.joints[i+1]-px;
        const int nCables=dm.isLod3?3:(dm.isLod2?5:(dm.isStrata?std::clamp(int(std::round(11.f*dm.strataScale)),8,24):9));
        for(int sideDir:{-1,1}){
            const float reach=(sideDir<0?leftReach:rightReach)*0.48f;
            for(int ci=1;ci<=nCables;++ci){
                const float f=float(ci)/float(nCables);
                const float ax=px+float(sideDir)*(2.0f+reach*f);
                if(ax<0.5f||ax>dm.L-0.5f)continue;
                const float ay=pylonTop-0.8f-(1.f-f)*(pylonTop-dm.yDeck)*0.36f;
                for(float pz:{0.18f,dm.W-0.18f})
                    addCable3D(b.m,b.mats.steel,{px,ay,pz},{ax,dm.yDeck,pz},dm.isStrata?0.095f:0.085f,dm.isStrata?10:6);
            }
        }
    }
}

inline void buildSuspensionScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const auto& dm=b.metrics;
    const float stiffH=std::clamp(dm.maxSpan*0.038f,1.4f,3.2f);
    b.forEachSpan([&](size_t,float x0,float x1,float,bool){
        b.emitTrussWall(b.mats.mainStruct,b.mats.accent,x0,x1,dm.yDeckBot-stiffH,dm.yDeckBot,0.45f);
        b.emitTrussWall(b.mats.mainStruct,b.mats.accent,x0,x1,dm.yDeckBot-stiffH,dm.yDeckBot,dm.W-0.45f);
    });
    const bool customTowers=(dm.joints.size()<4);
    const float xA=customTowers?(dm.L*0.22f):dm.joints[1];
    const float xB=customTowers?(dm.L*0.78f):dm.joints[dm.joints.size()-2];
    const float mainL=xB-xA;
    if(customTowers){
        const float pTop=std::max(dm.yBed+1.0f,b.fixedPierTopY());
        const float pierThick=std::clamp(mainL*0.065f,1.2f,3.4f);
        const bool useCutwater=(b.spec.waterLevel>0.05f||b.spec.material==BridgeMaterialSystem::StoneMasonry);
        for(float px:{xA,xB}){b.emitPier(px,dm.W,pTop,pierThick,useCutwater);b.recordPier(px,pierThick,pTop,useCutwater);}
    }
    const float towerTop=dm.yDeck+std::clamp(mainL*0.26f,10.f,38.f);
    const float legT=std::clamp(mainL*0.025f,0.95f,2.4f);
    // Massive concrete shore cable anchorage blocks at x=0 and x=L!
    b.m.box(b.mats.pier,-4.2f,dm.yBed,-1.2f,0.5f,dm.yDeck+2.2f,dm.W+1.2f);
    b.m.box(b.mats.pier,dm.L-0.5f,dm.yBed,-1.2f,dm.L+4.2f,dm.yDeck+2.2f,dm.W+1.2f);
    for(float px:{xA,xB}){
        for(float pz:{-0.35f,dm.W+0.35f})
            b.m.box(b.mats.mainStruct,px-legT*0.5f,dm.yDeckBot-dm.baseGirderH,pz-legT*0.45f,px+legT*0.5f,towerTop,pz+legT*0.45f);
        for(float frac:{0.48f,0.78f,0.96f}){
            const float cy=dm.yDeck+(towerTop-dm.yDeck)*frac;
            b.m.box(b.mats.accent,px-legT*0.42f,cy-legT*0.45f,-0.45f,px+legT*0.42f,cy+legT*0.45f,dm.W+0.45f);
        }
    }
    const float sag=std::clamp((towerTop-dm.yDeck)*0.84f,4.f,30.f);
    const int nSeg=dm.simplified?10:(dm.isStrata?std::clamp(int(std::round(28.f*dm.strataScale)),20,64):20);
    const float cableR=std::clamp(mainL*0.0055f,0.18f,0.48f);
    auto evalCable=[&](float x)->float{
        if(x<=xA){
            const float t=std::clamp(x/std::max(1.f,xA),0.f,1.f);
            return (dm.yDeck+1.6f)+(towerTop-dm.yDeck-1.6f)*t*t;
        }
        if(x>=xB){
            const float t=std::clamp((dm.L-x)/std::max(1.f,dm.L-xB),0.f,1.f);
            return (dm.yDeck+1.6f)+(towerTop-dm.yDeck-1.6f)*t*t;
        }
        const float u=2.f*(x-xA)/std::max(1.f,mainL)-1.f;
        return (towerTop-sag)+sag*u*u;
    };
    const int totalSegs=nSeg*2;
    for(int k=0;k<totalSegs;++k){
        const float xa=dm.L*float(k)/float(totalSegs),xb=dm.L*float(k+1)/float(totalSegs);
        const float ya=evalCable(xa),yb=evalCable(xb);
        for(float pz:{0.18f,dm.W-0.18f}){
            addCable3D(b.m,b.mats.accent,{xa,ya,pz},{xb,yb,pz},cableR,dm.isStrata?12:6);
            if(!dm.isLod3&&k>0&&k<totalSegs&&ya>dm.yDeck+0.8f&&std::abs(xa-xA)>1.5f&&std::abs(xa-xB)>1.5f)
                addCable3D(b.m,b.mats.steel,{xa,ya,pz},{xa,dm.yDeckBot,pz},0.06f,dm.isStrata?8:4);
        }
    }
}

inline void buildCombinedScheme(BridgeBuilder& b){
    b.emitFixedDeckAndPiers();
    const auto& dm=b.metrics;
    b.forEachSpan([&](size_t,float x0,float x1,float sp,bool){
        const float trH=std::clamp(sp*0.055f,1.6f,3.2f);
        b.emitTrussWall(b.mats.accent,b.mats.steel,x0+0.2f,x1-0.2f,dm.yDeckBot-trH,dm.yDeckBot,0.55f);
        b.emitTrussWall(b.mats.accent,b.mats.steel,x0+0.2f,x1-0.2f,dm.yDeckBot-trH,dm.yDeckBot,dm.W-0.55f);
        const float archRise=std::clamp(sp*0.26f,5.f,24.f);
        const int nSeg=dm.simplified?10:(dm.isStrata?28:18);
        auto archY=[&](float t){const float u=2.f*t-1.f;return dm.yDeck+archRise*(1.f-u*u);};
        for(int k=0;k<nSeg;++k){
            const float t0=float(k)/float(nSeg),t1=float(k+1)/float(nSeg);
            const float xa=x0+sp*t0,xb=x0+sp*t1,ya=archY(t0),yb=archY(t1);
            for(float rz:{0.35f,dm.W-0.35f})
                addBeam3D(b.m,b.mats.mainStruct,{xa,ya,rz},{xb,yb,rz},{0,0,1},0.65f,0.50f,0.25f);
            if(!dm.isLod3&&k>0&&k<nSeg){
                const float xDeckAnchor=x0+sp*std::clamp(t0+(t0<0.5f?0.05f:-0.05f),0.05f,0.95f);
                for(float rz:{0.35f,dm.W-0.35f}){
                    addCable3D(b.m,b.mats.steel,{xa,ya,rz},{xa,dm.yDeckBot,rz},0.07f,dm.isStrata?10:6);
                    if(!dm.isLod2)addCable3D(b.m,b.mats.steel,{xa,ya,rz},{xDeckAnchor,dm.yDeckBot,rz},0.055f,6);
                }
                if(!dm.isLod2&&ya>dm.yDeck+5.0f&&(k%2==0))
                    b.m.box(b.mats.accent,xa-0.16f,ya-0.16f,0.35f,xa+0.16f,ya+0.16f,dm.W-0.35f);
            }
        }
    });
}

using BridgeSchemeStrategy = void(*)(BridgeBuilder&);

inline constexpr std::array<BridgeSchemeStrategy,16> kBridgeSchemeStrategies{{
    &buildBeamScheme,           // 0: Beam
    &buildContinuousBeamScheme, // 1: ContinuousBeam
    &buildCantileverScheme,     // 2: Cantilever
    &buildFrameScheme,          // 3: Frame
    &buildFrameScheme,          // 4: FrameSuspended
    &buildArchUnderScheme,      // 5: ArchUnder
    &buildArchThroughScheme,    // 6: ArchThrough
    &buildTrussDeckScheme,      // 7: TrussDeck
    &buildTrussThroughScheme,   // 8: TrussThrough
    &buildCableStayedScheme,    // 9: CableStayed
    &buildSuspensionScheme,     // 10: Suspension
    &buildCombinedScheme,       // 11: Combined
    &buildMovableBasculeScheme, // 12: MovableBascule
    &buildMovableLiftScheme,    // 13: MovableLift
    &buildMovableSwingScheme,   // 14: MovableSwing
    &buildPontoonScheme         // 15: Pontoon
}};

} // namespace bridgeDetail

inline GeneratedBridge generateBridge(const BuildingStyle& st,const BridgeSpec& spec,
                                      Vec3 origin={},uint32_t yaw=0){
    using namespace bridgeDetail;
    GeneratedBridge out;
    if(const char* err=validateBridgeSpec(spec,yaw)){out.error=err;return out;}

    out.structure.mesh.materials=st.materials;
    if(out.structure.mesh.materials.empty()){out.error="Bridge style requires materials";return out;}
    Random rng(spec.seed,0x627269646765ULL);
    if(!st.palettes.empty()){
        const auto& p=st.palettes[rng.below(uint32_t(st.palettes.size()))];
        for(const auto& [mi,col]:p){
            if(mi<0||size_t(mi)>=out.structure.mesh.materials.size())continue;
            auto& mt=out.structure.mesh.materials[size_t(mi)];
            if(mt.emissive[0]+mt.emissive[1]+mt.emissive[2]>0)mt.emissive=col;else mt.color=col;
        }
    }

    BridgeBuilder builder(st,spec,out);
    builder.emitAbutmentsAndGates();
    const size_t schemeIdx=size_t(spec.scheme);
    kBridgeSchemeStrategies[schemeIdx<kBridgeSchemeStrategies.size()?schemeIdx:0](builder);
    builder.finalizeWorldTransform(origin,yaw);
    return out;
}

// Unified semantic LOD1..LOD3 chain packed into base.structure.visualLods for BuildingGlbWriter::addSemanticLods()!
inline void generateBridgeVisualLods(const BuildingStyle& st,const BridgeSpec& spec,
                                     GeneratedBridge& base,Vec3 origin={},uint32_t yaw=0){
    if(!base)return;
    base.structure.visualLods.clear();
    size_t previous=base.structure.mesh.triangles();
    constexpr std::array<std::pair<BuildingDetailMode,float>,3> levels{{
        {BuildingDetailMode::Lod1,240.f},
        {BuildingDetailMode::Lod2,110.f},
        {BuildingDetailMode::Lod3,50.f}
    }};
    uint32_t levelNum=1;
    for(const auto& [mode,maxPx]:levels){
        BridgeSpec lodSpec=spec;
        lodSpec.detail=mode;lodSpec.targetTriangles=0;
        auto cand=generateBridge(st,lodSpec,origin,yaw);
        if(!cand||!cand.structure.mesh.triangles()||
           cand.structure.mesh.triangles()>=previous||
           cand.structure.mesh.materials!=base.structure.mesh.materials)continue;
        previous=cand.structure.mesh.triangles();
        base.structure.visualLods.push_back({levelNum++,maxPx,std::move(cand.structure.mesh)});
    }
}

} // namespace aiverse::lib::systems
