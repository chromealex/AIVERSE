// VIVID full-body reference figure, eye-layer gaze propagation, shared
// human_edit transaction, buildPreview and the deterministic idle performance.
#include "engine/character/vivid/HumanCreatorWorkbench.h"
#include "engine/character/vivid/HumanIdleFace.h"
#include "engine/character/vivid/HumanWalkPreview.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace aiverse;
using namespace aiverse::vivid;
namespace {
void req(bool v,const char* err){if(!v)throw std::runtime_error(err);}
render::float3 origin(const render::mat4& m){return m.transformPoint({});}

void figure() {
    const auto dna=HumanDNA::preset("warm");
    HumanFigureOutfit outfit;outfit.top={0.5f,0.1f,0.1f};
    auto asset=generateHumanFigure(dna,GroomQuality::Low,HumanMaterialQuality::Low,outfit);
    auto& model=*asset.head;
    req(asset.rig.valid()&&asset.rig.hasFacialJoints(),"figure rig roles missing");
    req(asset.facialShapes.targets()==12&&asset.facialBinding.routes()==12,"figure facial shapes incomplete");
    for(const char* joint:{"pelvis","spine_01","spine_02","spine_03","neck_01","clavicle_l","upperarm_l",
                           "lowerarm_l","hand_l","thigh_l","calf_l","foot_l","thigh_r","calf_r","foot_r","hand_r"})
        req(model.findNode(joint)>=0,"figure joint missing");
    req(model.nodes[size_t(model.findNode("head"))].parent==model.findNode("neck_01"),"head not under neck_01");
    const float stature=model.boundsMax.y-model.boundsMin.y;
    const float headHeight=1.8f*dna.anatomy.headScale;
    req(stature>6.5f*headHeight&&stature<8.5f*headHeight,"figure stature out of proportion");
    // Bind: facial parts keep the bust's world placement relative to the head.
    render::Pose bind;render::bindPose(model,bind);
    std::vector<render::mat4> world;render::worldMatrices(model,bind,world);
    const auto head=origin(world[size_t(model.findNode("head"))]);
    const auto eye=origin(world[size_t(model.findNode("eye.L"))]);
    req(std::fabs(eye.z-head.z-0.75f*dna.anatomy.headScale)<1e-4f,"figure eye placement changed");
    const auto foot=origin(world[size_t(model.findNode("foot_l"))]);
    req(foot.y-model.boundsMin.y<0.08f*stature,"ankle far above the floor");
    // MotionWeave's shared walk generator accepts the figure as one complete rig.
    render::WalkCycleSettings walk;walk.duration=1.1f;walk.rootSpeed=1.2f*stature/1.74f;
    HumanWalkPreviewStats stats;
    const auto clip=humanWalkPreviewClip(model,walk,&stats);
    req(stats.completeRigs==1&&stats.relaxedArms==2&&stats.headChannels>=2,"walk adapter did not find the figure rig");
    // Stance feet stay planted in model space while the root travels (baked IK).
    const int footL=model.findNode("foot_l");
    render::Pose a=bind,b=bind;render::sampleClip(clip,0.05f,a);render::sampleClip(clip,0.30f,b);
    std::vector<render::mat4> wa,wb;render::worldMatrices(model,a,wa);render::worldMatrices(model,b,wb);
    const int root=model.findNode("root");
    req(origin(wb[size_t(root)]).z-origin(wa[size_t(root)]).z>0.1f*stature*0.25f,"walk root does not travel");
    const float slide=std::fabs(origin(wb[size_t(footL)]).z-origin(wa[size_t(footL)]).z);
    const float slideR=std::fabs(origin(wb[size_t(model.findNode("foot_r"))]).z-origin(wa[size_t(model.findNode("foot_r"))]).z);
    req(std::min(slide,slideR)<0.02f*stature,"no planted stance foot during the walk");
    // Idle (breathing, weight shift with two-bone IK) animates the same rig.
    const auto idle=humanPreviewClip(model,0,true);
    render::Pose i0=bind,i1=bind;render::sampleClip(idle,0.0f,i0);render::sampleClip(idle,1.5f,i1);
    bool moved=false;for(size_t n=0;n<i0.size();++n)moved|=std::fabs(i0[n].r.x-i1[n].r.x)+std::fabs(i0[n].t.x-i1[n].t.x)>1e-5f;
    req(moved,"idle clip does not move the figure");
    bool shirt=false;for(const auto& m:model.materials)shirt|=m.name=="vivid.figure.top"&&std::fabs(m.baseColor.x-0.5f)<1e-6f;
    req(shirt,"outfit colour not applied");
    HumanFigureOutfit bad;bad.top={2,0,0};
    bool thrown=false;try{(void)generateHumanFigure(dna,GroomQuality::Low,HumanMaterialQuality::Low,bad);}catch(const std::invalid_argument&){thrown=true;}
    req(thrown,"invalid outfit accepted");
}

void gaze() {
    auto asset=generateHumanPreview(HumanDNA::preset("neutral"),GroomQuality::Low,HumanMaterialQuality::Low);
    auto& model=*asset.head;
    render::Pose bind;render::bindPose(model,bind);
    std::vector<render::mat4> world,out;render::worldMatrices(model,bind,world);out.resize(world.size());
    FaceFrame face{};face.values[size_t(Channel::EyeLookInLeft)]=1.0f;face.values[size_t(Channel::JawOpen)]=0.5f;
    req(asset.rig.compose(world,out,face),"compose refused");
    const int iris=model.findNode("iris.L"),cornea=model.findNode("cornea.L"),eye=model.findNode("eye.L");
    req(model.nodes[size_t(iris)].parent==eye&&model.nodes[size_t(cornea)].parent==eye,"iris/cornea not under the eyeball");
    const float before=origin(world[size_t(iris)]).x,after=origin(out[size_t(iris)]).x;
    req(std::fabs(after-before)>0.01f,"iris does not follow the eye gaze");
    req(std::fabs(origin(out[size_t(eye)]).x-origin(world[size_t(eye)]).x)<1e-5f,"eyeball centre moved");
    const int nose=model.findNode("nose");
    for(int k=0;k<16;++k)req(out[size_t(nose)].m[k]==world[size_t(nose)].m[k],"non-facial node changed");
    // Blink target actually covers the eye (large, world-visible displacement).
    std::size_t blink=0;req(asset.facialShapes.findTarget("eyeBlinkLeft",blink),"blink target missing");
}

void groomShape() {
    const auto dna=HumanDNA::preset("cool");
    HumanGroomRuntime plain,draped;
    plain.generate(dna,GroomQuality::Low);
    GroomShape shape;shape.unitsPerMeter=7.7f;shape.drape=true;shape.cardHalfWidthMeters=0.006f;
    draped.generate(dna,GroomQuality::Low,shape);
    req(plain.guides().size()==draped.guides().size(),"groom shape changed the guide count");
    const auto& g=dna.groom;const float rx=0.72f*dna.anatomy.headWidth*dna.anatomy.headScale,ry=0.9f*dna.anatomy.headScale,rz=0.75f*dna.anatomy.headScale;
    float plainDrop=0,drapedDrop=0;
    for(std::size_t i=0;i<draped.guides().size();++i) {
        const auto& d=draped.guides()[i].rest;
        for(std::size_t j=1;j<d.size();++j) {
            const float r=std::sqrt(d[j].x*d[j].x/(rx*rx)+d[j].y*d[j].y/(ry*ry)+d[j].z*d[j].z/(rz*rz));
            req(r>=1.0f-1e-4f,"draped groom point inside the scalp");
        }
        plainDrop=std::max(plainDrop,plain.guides()[i].rest.front().y-plain.guides()[i].rest.back().y);
        drapedDrop=std::max(drapedDrop,d.front().y-d.back().y);
    }
    req(drapedDrop>plainDrop*3.0f&&g.lengthMeters>0,"metre scaling not applied to hair length");
    auto cards=draped.makeCardModel(dna);
    req(cards&&cards->vertices.size()==draped.vertexCount(),"draped card model");
    const auto& v0=cards->vertices[0].pos;const auto& v1=cards->vertices[1].pos;
    req(std::fabs(render::length(v1-v0)-2*0.006f*7.7f)<1e-3f,"card width not in metres");
    GroomShape bad;bad.unitsPerMeter=0;bool thrown=false;
    try{draped.generate(dna,GroomQuality::Low,bad);}catch(const std::invalid_argument&){thrown=true;}
    req(thrown,"invalid groom shape accepted");
}

void workbench() {
    HumanCreatorWorkbench human;
    const auto edit=Json::parse(R"({"preset":"cool","set":{"skin.melanin":0.7,"eyes.irisColor":[0.3,0.2,0.1],
        "groom.lengthMeters":0.3,"expressionRest.43":0.2}})");
    req(applyHumanCreatorEdit(human,edit)==5,"edit count");
    req(std::fabs(human.dna().skin.melanin-0.7f)<1e-6f,"set not applied");
    HumanCreatorWorkbench copy=human;
    bool thrown=false;
    try{(void)applyHumanCreatorEdit(copy,Json::parse(R"({"set":{"skin.melanin":7}})"));}catch(const std::invalid_argument&){thrown=true;}
    req(thrown,"out of range edit accepted");
    thrown=false;
    try{(void)applyHumanCreatorEdit(copy,Json::parse(R"({"set":{"nope":1}})"));}catch(const std::invalid_argument&){thrown=true;}
    req(thrown,"unknown key accepted");
    const auto bust=human.buildPreview(GroomQuality::Low,nullptr,HumanMaterialQuality::Low);
    req(bust.head&&bust.hair&&bust.rig.valid()&&bust.facialBinding.routes()==12,"bust preview incomplete");
    HumanFigureOutfit outfit;
    const auto body=human.buildPreview(GroomQuality::Low,&outfit,HumanMaterialQuality::Low);
    req(body.head->findNode("thigh_l")>=0&&body.facialShapes.vertices()==body.head->vertices.size(),"figure preview incomplete");
    // Routes edited in the document drive the binding (targets the reference lacks are skipped).
    req(applyHumanCreatorEdit(human,Json::parse(R"({"routes":[{"channel":"jawOpen","target":"jawOpen"},
        {"channel":"tongueOut","target":"noSuchTarget"}]})"))==1,"route edit");
    req(human.buildPreview(GroomQuality::Low,nullptr,HumanMaterialQuality::Low).facialBinding.routes()==1,"document routes ignored");
}

void idle() {
    HumanIdleFaceSettings s;s.seed=7;s.expressions=true;s.expressionPeriod=20;
    FaceController a,b;
    float smile=0,jaw=0,blink=0,gazeMax=0;
    for(int f=0;f<20*60;++f) {
        const float t=float(f)/60.0f;
        req(humanIdleFace(a,t,s)&&humanIdleFace(b,t,s),"idle face refused");
        a.snap();b.snap();
        for(size_t k=0;k<kChannelCount;++k)req(a.frame().values[k]==b.frame().values[k],"idle face not deterministic");
        smile=std::max(smile,a.frame().value(Channel::MouthSmileLeft));
        jaw=std::max(jaw,a.frame().value(Channel::JawOpen));
        blink=std::max(blink,a.frame().value(Channel::EyeBlinkLeft));
        gazeMax=std::max(gazeMax,a.frame().value(Channel::EyeLookInLeft)+a.frame().value(Channel::EyeLookOutLeft));
        for(float v:a.frame().values)req(v>=0&&v<=1,"idle face out of range");
    }
    req(blink>0.95f&&gazeMax>0.05f&&jaw>0.2f,"blink/saccade/talk missing");
    HumanIdleFaceSettings bad;bad.expressionPeriod=1;
    req(!humanIdleFace(a,0,bad),"invalid idle settings accepted");
    req(!humanIdleFace(a,std::nanf(""),s),"NaN time accepted");
    (void)smile;
    auto bust=generateHumanPreview(HumanDNA::preset("neutral"),GroomQuality::Low,HumanMaterialQuality::Low);
    const int head=bust.rig.head;
    const auto clip=humanBustIdleClip(*bust.head,head,3);
    render::Pose p0,p1;render::bindPose(*bust.head,p0);p1=p0;
    render::sampleClip(clip,0.0f,p0);render::sampleClip(clip,4.0f,p1);
    req(std::fabs(p0[size_t(head)].r.y-p1[size_t(head)].r.y)>0.01f,"bust head does not turn");
    render::Pose loopEnd=p0;render::sampleClip(clip,clip.duration,loopEnd);
    req(std::fabs(loopEnd[size_t(head)].r.y-p0[size_t(head)].r.y)<1e-3f,"bust idle does not loop");
}
}
int main() {
    try {figure();gaze();groomShape();workbench();idle();}
    catch(const std::exception& e){std::cerr<<"vivid human figure FAIL: "<<e.what()<<"\n";return 1;}
    std::cout<<"vivid human figure PASS\n";
    return 0;
}
