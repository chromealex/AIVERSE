#include "engine/character/vivid/HumanFaceShape.h"
#include <nemilib/modeling/Modeling.h>
#include <iostream>
#include "engine/character/vivid/HumanPortraitHair.h"
#include "engine/character/vivid/HumanPortraitMotion.h"
#if NEMI_VIVID_CONTACT
#include "engine/character/vivid/FaceContact.h"
#endif
using namespace nemi;
void check(bool v,const char* why){if(!v)throw std::runtime_error(why);}
int main(){try{
 {
  render::Model m;
  m.nodes.emplace_back().mesh=0;
  auto& mesh=m.meshes.emplace_back();
  mesh.name="VividHead";
  mesh.morphTargetNames={"VIVID_TRANSFER_8","VIVID_TRANSFER_58","VIVID_TRANSFER_90",
                         "VIVID_BLINK_8","VIVID_BLINK_24","VIVID_BLINK_58","VIVID_BLINK_90"};
  m.materials.emplace_back().name="VIVID_TRANSFER_Skin";
  m.materials.emplace_back().name="VIVID_AGE_Chestnut";
  mesh.primitives.emplace_back().material=0;
  auto& p=mesh.primitives.emplace_back();
  p.material=1;p.vertexCount=18;p.morphTargets=7;
  p.morphDeltas.resize(18*7*6);
  for(int n:{4,5})for(int i=0;i<n;++i)for(int side:{-1,1}){
   auto& v=m.vertices.emplace_back();
   v.pos={side*.0001f,i*.005f,0};v.uv.x=float(i)/(n-1);
  }
  m.finalize();
  vivid::HumanPortraitHair::separate(m);
  check(m.findNode("Groom")==1 && m.meshes[0].primitives.size()==1,"catalog split");
  vivid::HumanPortraitBlink lids;
  check(lids.bind(m,{}),"catalog lids");
  auto gpu=m;
  vivid::HumanPortraitHair hair;
  check(hair.bind(gpu,lids),"ribbon bind");
  const auto& d=gpu.meshes[1].primitives.front().morphDeltas;
  check(d.size()==4*18*6 && m.meshes[1].primitives.front().morphTargets==7,"source preserved");
  for(int age=0;age<4;++age){
   const auto a=d.begin()+age*18*6;
   check(a[0]==0&&a[6]==0&&a[36]>.003f&&a[36]==a[42],"fixed root and paired tips");
   check(std::all_of(a+48,a+108,[](float x){return x==0;}),"fixed brow");
  }
  for(int i=0;i<120;++i)check(hair.step(35,0,0,1./120),"guide step");
  float dry=hair.bend();
  check(dry>0 && hair.step(-35,0,0,0) && hair.bend()==dry,"pause");
  auto pose=hair.overlay(nullptr,lids);
  check(pose && pose->at(1).w[1]==dry*lids.ageWeights()[1],"age pose");
  check(hair.step(35,1,0,0) && hair.bend()<dry,"wet damping");
  for(int i=0;i<120;++i)check(hair.step(-35,0,0,1./120),"reverse step");
  check(hair.bend()<0 && hair.step(-35,0,1,0) && hair.bend()==0,"reverse and frost");
  check(!hair.step(NAN,0,0,0)&&hair.step(0,0,0,0)&&!hair.overlay(nullptr,lids),"dry reset");
  auto& skin=gpu.meshes.front().primitives.front();
  auto& fibers=gpu.meshes[1].primitives.front();
  auto& names=gpu.meshes.front().morphTargetNames;
  for(int i=0;i<3;i++)names[i]="VIVID_ID_"+std::to_string(i);
  for(unsigned j=8;j<18;++j)gpu.vertices[j].pos={.03f,.024f,.02f};
  for(unsigned j:{0,2,4,8,10,12,14})
   gpu.indices.insert(gpu.indices.end(),{j,j+1,j+2,j+1,j+3,j+2});
  fibers.indexCount=unsigned(gpu.indices.size());
  skin.firstVertex=18;skin.vertexCount=4;skin.morphTargets=7;
  skin.morphDeltas.resize(4*6*7);
  for(render::float3 point: {render::float3{0,-.07f,.02f},{.026f,-.068f,.02f},
                            {.03f,.024f,.02f},{0,-.095f,.023f}}){
   auto& v=gpu.vertices.emplace_back();v.pos=point;v.nrm={0,0,1};
   v.uv={point.y<-.08f?.93f:.909f,.51684f+point.x};
  }
  vivid::HumanPortraitMotion motion;
  auto bad=gpu;
  bad.indices.back()=0;
  check(!motion.bind(bad,lids)&&bad.meshes[0].primitives.size()==1,"cross-run index rejected");
  {
   auto oral=gpu;
   oral.materials.emplace_back().name="VIVID_OralCavity";
   const int teeth=int(oral.materials.size());
   oral.materials.emplace_back().name="Teeth";
   auto& part=oral.meshes[0].primitives.emplace_back();
   part.material=teeth;part.firstVertex=unsigned(oral.vertices.size());
   part.vertexCount=3;part.morphTargets=7;part.morphDeltas.resize(126);
   for(float w:{0.f,.5f,1.f}){
    auto& v=oral.vertices.emplace_back();
    v.pos={0,-.07f,.015f};v.uv={w,0};v.nrm={0,0,1};
   }
   vivid::HumanPortraitMotion jaw;
   check(jaw.bind(oral,lids),"oral bind");
   const auto& d=oral.meshes[0].primitives[1].morphDeltas;
   check(d[37]==0 && d[49]<-.014f && d[43]==d[49]*.5f && d[52]<-.18f,
         "upper incisor fixed, partial tongue, lower incisor hinge and normal");
  }
  check(motion.bind(gpu,lids),"muscle bind");
  const auto& face=gpu.meshes[0].primitives;
  check(face.size()==2 && gpu.meshes[1].primitives.front().vertexCount==8,"scalp split");
  const auto& move=face[0].morphDeltas;
  check(move[6]>.009f && move[7]>.01f && move[8]<0,"zygomatic pull");
  check(move[37]>.007f && move[67]<-.016f,"forehead and jaw");
  const auto& brow=face[1].morphDeltas;
  check(brow[61]==move[37] && brow[61]==brow[115],"brow follows skin");
  vivid::FaceFrame f;
  using C=vivid::Channel;
  f.values[size_t(C::JawOpen)]=.35f;
  f.values[size_t(C::BrowInnerUp)]=1;
  auto blink=lids.sample(.75f);
  auto raised=motion.overlay(blink,f,lids);
  check(raised && raised->front().w[2]>.2f && raised->front().w[1]>.2f &&
        raised->front().w[4]==blink->front().w[4],"expression and blink");
  f={};
  f.values[size_t(C::EyeWideLeft)]=f.values[size_t(C::EyeWideRight)]=.8f;
  auto wide=motion.overlay(nullptr,f,lids);
  check(wide && std::abs(lids.closure(*wide)+.128f)<1e-5f,"isolated AU5 lift");
  auto clip=*lids.sample(.75f);
  check(!motion.apply(clip,f,lids,0,false) && std::abs(lids.closure(clip)-.75f)<1e-5f,"authored clip");
  auto shut=motion.overlay(lids.sample(1),f,lids);
  check(shut && std::abs(lids.closure(*shut)-1)<1e-5f,"blink overrides lift");
  f={};
  f.values[size_t(C::EyeSquintLeft)]=f.values[size_t(C::EyeSquintRight)]=.45f;
  auto narrowed=motion.overlay(lids.sample(.5f),f,lids);
  check(narrowed && std::abs(lids.closure(*narrowed)-.5864f)<1e-5f,"AU7 remaining aperture");
  check(!motion.overlay(nullptr,{},lids),"motion reset");
 }
 {
  render::Model head;
  head.nodes.emplace_back().mesh=0;
  head.nodes[0].weights[1]=.33f;
  auto& mesh=head.meshes.emplace_back();
  mesh.name="VividHead";
  mesh.morphTargetNames={"VIVID_BLINK_90","other","VIVID_BLINK_58","VIVID_BLINK_8","VIVID_BLINK_24"};
  vivid::HumanPortraitBlink lids;
  check(lids.bind(head,{{"VIVID_AGE_24",.75f}}),"blink binding");
  auto w=lids.sample(.5f)->front().w;
  check(w[0]==0&&w[1]==.33f&&w[2]==.125f&&w[3]==0&&w[4]==.375f,"relative blink blend");
  check(!lids.sample(0)&&lids.sample(1)->front().w[4]==.75f,"blink reset");
  {
   auto m=head;
   m.materials.emplace_back().name="Lashes";
   m.nodes.emplace_back();
   m.nodes[1].name="Lashes";m.nodes[1].mesh=1;m.nodes[1].parent=0;
   m.meshes.push_back(mesh);
   auto& child=m.meshes.back();
   child.primitives.emplace_back().material=0;
   for(int age:{8,24,58,90}){
    child.morphTargetNames.push_back("VIVID_WET_OPEN_"+std::to_string(age));
    child.morphTargetNames.push_back("VIVID_WET_CLOSED_"+std::to_string(age));
   }
   m.finalize();
   vivid::HumanPortraitBlink coupled;
   check(vivid::portraitSelection(m,nullptr)!=nullptr,"groom hid standalone portrait");
   check(coupled.bind(m,{{"VIVID_AGE_24",.75f}}) && coupled.hasWetLashes(),"lash bind");
   const auto open=*coupled.sample(0,1);
   check(open[1].w[7]==.75f && open[1].w[9]==.25f && open[1].w[8]==0,"wet rest");
   auto raised=open;
   check(coupled.express(raised,-.12f,1) && raised[1].w[4]==raised[0].w[4] &&
         raised[1].w[4]<0 && raised[1].w[7]==.75f && raised[1].w[8]==0,"wet lifted rim");
   auto narrowed=open;
   check(coupled.express(narrowed,.25f,1) && narrowed[1].w[4]==.1875f &&
         narrowed[1].w[8]==.1875f && narrowed[1].w[7]==.5625f,"wet squint");
   auto mid=*coupled.sample(.5f,.5f);
   check(mid[1].w[4]==mid[0].w[4] && mid[1].w[7]==.1875f && mid[1].w[8]==.1875f &&
         mid[1].w[9]==.0625f && mid[1].w[10]==.0625f,"partial wet closure");
   mid[0].w[4]=.75f;mid[1].w[1]=.9f;
   check(coupled.applyLashes(mid,1) && mid[1].w[7]==0 && mid[1].w[8]==.75f &&
         mid[1].w[1]==.9f && mid[0].w[4]==.75f,"authored wet closure");
   check(!coupled.sample(0,0) && coupled.sample(1,0)->at(1).w[8]==0,"dry reset");
   m.meshes.back().morphTargetNames.pop_back();
   check(!coupled.bind(m,{}) && !coupled.hasWetLashes(),"partial wet channel set");
  }
  const render::float3 camera{.4f,.02f,1.4f};
  check(length(lids.fixation(camera,false)-render::float3{.1111945f,-.000159f,1.496416f})<1e-6f,"adult fixation");
  check(length(lids.fixation(camera,true)-camera)==0,"live tracking");
  {
   vivid::HumanPortraitBlink test;
   check(length(test.fixation(camera,false)-camera)==0,"unbound default");
   check(test.bind(head,{{"VIVID_AGE_90",1}}) &&
         length(test.fixation(camera,false)-render::float3{.1108645f,-.000844f,1.493851f})<1e-6f,"elder fixation");
   check(test.bind(head,{{"VIVID_AGE_8",.5f}}) &&
         length(test.fixation(camera,false)-render::float3{.111563625f,.00067355f,1.49831795f})<1e-6f,"interpolated fixation");
  }
  render::Pose animated(1);
  animated[0].w[1]=.9f;
  animated[0].t.x=.5f;
  check(lids.apply(animated,1)&&animated[0].w[4]==.75f&&animated[0].w[2]==.25f,"animated eyelids");
  check(lids.apply(animated,0)&&animated[0].w[4]==0&&animated[0].w[2]==0,"animated eyes reopen");
  check(animated[0].t.x==.5f&&animated[0].w[1]==.9f,"overlay changed animation");
  check(lids.bind(head,{{"VIVID_AGE_8",1}})&&lids.apply(animated,1)&&animated[0].w[3]==1&&animated[0].w[4]==0,"rebind after age edit");
  {
   auto m=head;
   m.materials.resize(3);
   m.materials[0].name="VIVID_AGE_Skin";
   m.materials[1].name="LeftEye";
   m.materials[2].name="RightEye";
   auto& parts=m.meshes[0].primitives;
   parts.resize(3);
   for(float sign:{-1.f,1.f})
    for(int col=-1;col<=1;++col)
     for(float y:{.004f,-.004f})
      m.vertices.emplace_back().pos={sign*(.032f+col*.00528f),y,.012f};
   parts[0].vertexCount=12;
   for(int i:{1,2}) {
    parts[i].firstVertex=unsigned(m.vertices.size());
    parts[i].vertexCount=3;
    parts[i].material=i;
    for(float x:{.02f,.032f,.044f})
     m.vertices.emplace_back().pos={i==1?x:-x,0,.012f};
   }
   {
    auto preview=m;
    // The test eye's lateral equator lies at z=12 mm.
    for(int i:{13,16})preview.vertices[i].pos.z+=.013f;
    auto rigged=preview;
    rigged.nodes[0].skin=0;
    check(vivid::fitHumanPortraitEyes(rigged,lids) &&
          rigged.vertices[13].pos.x==preview.vertices[13].pos.x,"posed a rigged eye");
    check(vivid::fitHumanPortraitEyes(preview,lids),"static Studio fixation");
    const auto target=lids.fixation({},false);
    for(int i:{13,16}){
     float sign=i==13?1.f:-1.f;
     const render::float3 pivot{sign*.032f,0,.012f};
     const auto ray=preview.vertices[i].pos-pivot;
     const float visual=std::atan2(ray.x,ray.z)-sign*5.5f*.01745329252f;
     check(std::abs(pivot.x+std::tan(visual)*(target.z-pivot.z)-target.x)<1e-5f,
           "eyes do not converge on the portrait target");
    }
   }
   check(lids.fitEyeMargins(m),"missing posed margins");
   const auto before=m.vertices[13].color;
   check((before&65535)==0xa0a0 && ((before>>16)&255)==188,"child aperture or travel");
   m.vertices[13].pos.y=.001f;
   check(lids.bind(m,{}) && lids.fitEyeMargins(m),"adult margin refit");
   const auto after=m.vertices[13].color;
   check((after&65535)==0xa898 && ((after>>16)&255)==217,"gaze or age did not update");
   check(m.vertices[0].color==0xffffffffu,"fitting changed the skin");
  }
  mesh.morphTargetNames.push_back("VIVID_TRANSFER_58");
  const auto mature=vivid::portraitCatalogMatureWeight();
#if NEMI_VIVID_AGE
  check(std::abs(mature-.2458963f)<1e-5f,"catalog age curve");
#endif
  check(lids.bind(head,{})&&lids.apply(animated,1)&&animated[0].w[2]==mature&&
        animated[0].w[4]==1-mature,"catalog neutral blink");
  for(int slot:{0,2,3,4}) {
   std::map<std::string,float> age{{"VIVID_TRANSFER_58",(slot==2?1.f:0.f)-mature}};
   if(slot==0)age["VIVID_TRANSFER_90"]=1;
   if(slot==3)age["VIVID_TRANSFER_8"]=1;
   check(lids.bind(head,age)&&lids.apply(animated,.5f),"catalog blink anchor");
   for(int i:{0,2,3,4})check(std::abs(animated[0].w[i]-(slot==i?.5f:0.f))<1e-6f,"wrong catalog blink");
  }
  check(!lids.bind(head,{{"VIVID_TRANSFER_8",1.2f}})&&!lids.available(),"invalid catalog age blend");
  mesh.morphTargetNames.pop_back();
  animated.clear();
  check(!lids.apply(animated,1),"stale actor pose");
  mesh.morphTargetNames.pop_back();
  check(!lids.bind(head,{})&&!lids.sample(1),"incomplete blink anchors");
 }
 for(bool paired:{false,true}){
  render::Model eyes;
  eyes.meshes.emplace_back().name="VividHead";
  auto& parts=eyes.meshes[0].primitives;
  for(int side=0;side<2;++side){
   const float x=side?-.03f:.03f;
   if(!paired||!side){
    auto& p=parts.emplace_back();
    p.firstVertex=eyes.vertices.size();
    p.material=int(eyes.materials.size());
    eyes.materials.emplace_back().name=paired?"Eyes":side?"RightEye":"LeftEye";
    p.vertexCount=paired?6:3;
   }
   for(float d:{-.012f,.012f,0.f}){
    auto& v=eyes.vertices.emplace_back();
    v.pos={x+d,0,d==0?.013f:0.f};
    v.nrm={0,0,1};
   }
  }
  eyes.vertices.emplace_back().pos={.03f,0,.014f};
  check(!vivid::aimHumanPortraitEyes(eyes,{0,0,-1}),"target behind head");
  check(vivid::aimHumanPortraitEyes(eyes,{0,0,1}),"missing eye pair");
  for(int side=0;side<2;++side){
   auto& v=eyes.vertices[2+3*side];
   float sign=side?-1.f:1.f;
   auto r=v.pos-render::float3{sign*.03f,0,0};
   check(std::abs(length(r)-.013f)<1e-6f && length(r-v.nrm*.013f)<1e-6f,"eye orbit");
   check((paired?v.nrm.x*sign<0:v.nrm.x*sign>0),"convergence and optical offset");
   check(std::abs(v.tangent.x*v.nrm.x+v.tangent.z*v.nrm.z)<1e-6f,"eye tangent");
  }
  check(eyes.vertices.back().pos.z==.014f,"moved lid");
 }
#if NEMI_VIVID_CONTACT
 {
  std::array<float,144> pressure{};
  std::fill_n(pressure.begin(),24,1.f);
  const auto samples=vivid::sampleCheek(pressure,{},true);
  const auto& held=samples.at(23);
  check(held.offset.z<-.003f && held.forceN>0 && held.blanch>.9f,"missing cheek contact");
  check(std::abs(samples.back().offset.z)<.001f && samples.back().blanch<.1f,"cheek did not recover");
  for(auto& step:samples)check(step.minVolumeRatio>0,"cheek inversion");
  std::array<vivid::CheekTouch,144> gesture{};
  for(int i=0;i<24;++i)gesture[i]={1.f,i/23.f,-i/23.f,true};
  const auto pulled=vivid::sampleCheekGesture(gesture,{},true);
  const auto shift=pulled[23].offset;
  check(shift.x>.003f && shift.y<-.003f && shift.z<-.0049f,"grip lost direction");
  check(length(pulled.back().offset)<.001f && pulled.back().blanch<.1f,"grip failed to release");
  for(auto& step:pulled)check(step.minVolumeRatio>0,"grip inverted tissue");
  vivid::CheekMotion motion;
  check(!vivid::advanceCheek(motion,gesture[0],{},true,1./240),"partial tick advanced");
  for(size_t i=0;i<gesture.size();++i){
   check(vivid::advanceCheek(motion,gesture[i],{},true,i?1./120:1./240),"missed tissue tick");
   check(length(motion.sample.offset-pulled[i].offset)<1e-7f &&
         std::abs(motion.sample.blanch-pulled[i].blanch)<1e-6f,"split changed volume state");
  }
  for(int i=0;i<10;++i)vivid::advanceCheek(motion,{}, {},true,.1);
  check(!motion.remaining && motion.tissue.current.empty() && motion.sample.blanch==0,"recovery did not stop");
  check(!vivid::advanceCheek(motion,{}, {},true,.1),"idle patch ran");
  vivid::advanceCheek(motion,gesture[23],{},true,5.);
  const auto heldSample=motion.sample;
  vivid::advanceCheek(motion,{}, {},true,1./120);
  check(motion.sample.blanch>0 && motion.sample.blanch<=heldSample.blanch,"release lost color history");
  vivid::advanceCheek(motion,gesture[23],{},true,1./120);
  check(motion.remaining==240 && motion.sample.blanch>.9f,"re-grab lost state");
  gesture[7].x=std::numeric_limits<float>::quiet_NaN();
  bool rejected=false;
  try{(void)vivid::sampleCheekGesture(gesture,{},true);}catch(const std::invalid_argument&){rejected=true;}
  check(rejected,"invalid grip accepted");
  vivid::HumanAppearance look;
  look.values["portrait.pressLeft"]=.8f;
  vivid::CheekTouch picked;
  check(vivid::portraitTouch({.54f,.51f},{.58f,.46f},picked,true)==1 && picked.held,"studio cheek missed");
  check(!vivid::portraitTouch({.46f,.51f},{.58f,.46f},picked,true) && !picked.held,"studio nose hit");
  vivid::HumanFaceShape measured;
  vivid::appendCheekContact(measured,held,true,58.f);
  check(std::abs(measured.landmarks.front().from.y-.592f)<1e-5f,"studio cheek anchor");
  auto pressed=vivid::resolveHumanAge({},&look);
  check(pressed.landmarks.size()==1 && pressed.landmarks[0].to.z<pressed.landmarks[0].from.z,"missing cheek landmark");
 }
#endif
 auto doc=modeling::emptyDocument();doc.set("nodes",Json::parse(R"([{"id":"head","geometry":{"kind":"box"}}])"));
 auto base=modeling::build(doc),edited=modeling::build(doc);vivid::HumanFaceShape shape;shape.meshes={base.model->meshes[0].name};
 check(vivid::HumanFaceShape::fromJson(shape.toJson()).toJson()==shape.toJson(),"face recipe roundtrip");
#if NEMI_VIVID_AGE
 {
  vivid::HumanAppearance look;
  check(vivid::resolveHumanAge(shape,&look).toJson()==shape.toJson(),"age changed neutral recipe");
  look.values["portrait.age"]=8;
  auto child=vivid::resolveHumanAge(shape,&look);
  vivid::HumanFaceShape portrait;
  portrait.meshes={"VividHead"};
  {
   auto source=*base.model;
   auto& mesh=source.meshes.front();
   mesh.name="VividHead";
   mesh.morphTargetNames={"VIVID_AGE_90","VIVID_AGE_8","VIVID_ID_actor","VIVID_AGE_24"};
   for(auto& part:mesh.primitives){
    part.morphTargets=4;
    part.morphDeltas.resize(size_t(part.vertexCount)*24);
    for(size_t i=0;i<part.vertexCount;++i){
     part.morphDeltas[6*(part.vertexCount+i)]=.02f;
     part.morphDeltas[6*(2*part.vertexCount+i)+1]=.03f;
    }
   }
   auto actor=portrait;
   actor.identities["actor"]=1;
   {
    auto catalog=source;
    auto& names=catalog.meshes.front().morphTargetNames;
    names={"VIVID_TRANSFER_90","VIVID_TRANSFER_8","VIVID_ID_actor","VIVID_TRANSFER_58"};
    auto profile=look;
    profile.values["portrait.age"]=34;
    auto bind=vivid::resolveHumanAge(actor,&profile,&catalog);
    check(bind.ageTargets.empty() && bind.values.empty(),"catalog neutral changed");
    profile.values["portrait.age"]=24;
    auto adult=vivid::resolveHumanAge(actor,&profile,&catalog);
    check(adult.ageTargets.at("VIVID_TRANSFER_58")<0 && adult.identities==actor.identities,"catalog bind offset");
    vivid::applyHumanFaceShape(catalog,adult);
    names.pop_back();
    bool rejected=false;
    try{(void)vivid::resolveHumanAge(actor,&profile,&catalog);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected,"partial catalog anchors accepted");
   }
   auto resolved=vivid::resolveHumanAge(actor,&look,&source);
   check(resolved.toJson()==actor.toJson() && resolved.ageTargets.size()==1,"age polluted sculpt");
   for(bool catalog:{false,true}){
    auto groom=source;
    auto& p=groom.meshes.front().primitives.front();
    groom.materials.resize(groom.materials.size()+2);
    p.material=int(groom.materials.size())-1;
    groom.materials[p.material].name=catalog?"VIVID_AGE_Chestnut":"Chestnut";
    groom.materials[p.material-1].name=catalog?"VIVID_TRANSFER_Skin":"VIVID_AGE_Skin";
    for(size_t i=0;i<4;i++){
     auto& v=groom.vertices.at(p.firstVertex+i);
     v.uv={0.f,i%2?.51f:.5f};
     v.tangent={1,0,0,-1};
     v.nrm={0,0,1};
     auto* d=p.morphDeltas.data()+6*(p.vertexCount+i);
     d[3]=i<2?(i==0?-.5f:.5f):0.f;
     d[4]=d[5]=0.f;
    }
    vivid::applyHumanFaceShape(groom,resolved);
    for(size_t i=0;i<4;i++){
     const auto t=groom.vertices.at(p.firstVertex+i).tangent;
     check(t.w==-1 && (i<2 ? t.y>.999f : t.x>.999f),"Aged fibre tangent or flat brow fallback");
    }
   }
   const auto before=source.vertices.front().pos;
   vivid::applyHumanFaceShape(source,resolved);
   const auto delta=source.vertices.front().pos-before;
   check(std::abs(delta.x-.02f)<1e-5f && std::abs(delta.y-.03f)<1e-5f,"identity and age must coexist");
   // Static preview must use the export field, including derivative-only
   // taps, simultaneous brushes, a release and a new identity capture.
   const auto frame=vivid::humanFacePickSurface(source,portrait);
   const auto id=*std::max_element(source.indices.begin(),source.indices.end(),
       [&](auto a,auto b){return source.vertices[a].pos.y<source.vertices[b].pos.y;});
   const auto v=source.vertices.at(id).pos;
   const auto extent=frame.hi-frame.lo;
   const render::float3 center{(v.x-frame.lo.x)/extent.x,(v.y-frame.lo.y)/extent.y,(v.z-frame.lo.z)/extent.z};
   auto region=portrait;
   const auto edge=center+render::float3{.01001f,0,0};
   region.landmarks={{center,center,.15f,1},{edge,edge,.01f,1}};
   vivid::HumanFaceBrushPreview preview;
   preview.capture(source,region);
   {
    auto split=source;
    size_t parent=0;
    while(split.nodes.at(parent).mesh!=0)++parent;
    render::Node hair;
    hair.parent=int(parent);hair.mesh=int(split.meshes.size());hair.name="Groom";
    split.nodes.push_back(hair);
    split.meshes.push_back(source.meshes.front());
    split.materials.emplace_back();
    split.materials.back().name="VIVID_AGE_Ash";
    for(auto& p:split.meshes.back().primitives)p.material=int(split.materials.size()-1);
    split.finalize();
    const auto index=split.nodes.size()-1;
    vivid::HumanFaceBrushPreview coupled;
    check(vivid::isPortraitGroom(split,index),"lost groom child");
    coupled.capture(split,region);
    split.bindWorld[index].m[12]+=.1f;
    bool rejected=false;
    try{coupled.capture(split,region);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected,"accepted an offset groom");
   }
   std::vector<render::ModelVertex> output;
   for(int mask:{1,2,3,0}){
    auto sample=portrait;
    for(int i=0;i<2;++i)if(mask&(1<<i)){
     auto l=region.landmarks[i];
     l.to.z-=.03f;
     sample.landmarks.push_back(l);
    }
    auto coverage=region;
    if(mask==2)coverage.landmarks.erase(coverage.landmarks.begin());
    if(mask==3 || mask==0)coverage.identities=sample.identities=actor.identities;
    if(mask!=0)coverage.ageTargets=sample.ageTargets=resolved.ageTargets;
    preview.capture(source,coverage);
    auto full=source;
    vivid::applyHumanFaceShape(full,sample);
    const auto [low,high]=preview.sample(sample.landmarks,output);
    check(low.z<=output[id].pos.z && high.z>=output[id].pos.z,"contact bounds");
    check(output.size()==full.vertices.size(),"preview size");
    if(mask==1)check(output[id].pos.z<v.z,"brush did not move the selected point");
    for(size_t i=0;i<output.size();++i){
     const auto& a=full.vertices[i];const auto& b=output[i];
     check(length(a.pos-b.pos)<1e-7f && length(a.nrm-b.nrm)<1e-7f &&
           a.tangent.x==b.tangent.x && a.tangent.y==b.tangent.y &&
           a.tangent.z==b.tangent.z && a.tangent.w==b.tangent.w,"sparse brush drift");
    }
   }
   auto last=region;
   last.landmarks.resize(32,region.landmarks.front());
   last.landmarks.back()=region.landmarks.front();
   for(size_t i=0;i<31;++i)last.landmarks[i].from={.5f,.5f,.5f};
   preview.capture(source,last);
   auto stroke=last.landmarks.back();
   stroke.to.z-=.03f;
   preview.sample({stroke},output);
   check(output[id].pos.z<v.z,"highest brush bit ignored");
   auto invalid=last;
   invalid.landmarks.push_back(stroke);
   bool overflow=false;
   try{preview.capture(source,invalid);}catch(const std::invalid_argument&){overflow=true;}
   check(overflow,"portrait mask overflow");
   preview.sample({stroke},output);
   auto outside=region.landmarks.front();
   outside.radius+=.01f;
   bool rejected=false;
   try{preview.sample({outside},output);}catch(const std::invalid_argument&){rejected=true;}
   check(rejected,"stale brush cache");
   source.vertices[id].pos.z+=.02f;
   preview.capture(source,region);
   preview.sample({},output);
   check(output[id].pos.z==source.vertices[id].pos.z,"stale neutral pose");
   source.meshes.front().morphTargetNames.pop_back();
   bool missing=false;
   try{(void)vivid::resolveHumanAge(actor,&look,&source);}catch(const std::invalid_argument&){missing=true;}
   check(missing,"incomplete measured age set accepted");
  }
  portrait.values["chinWidth"]=.05f;
  auto young=vivid::resolveHumanAge(portrait,&look);
  check(young.landmarks.size()==6 && young.landmarks[2].to.z>young.landmarks[2].from.z &&
        young.landmarks[2].to.z==young.landmarks[3].to.z,"missing paired lid relief");
  check(young.values.at("chinWidth")<0 && young.values.at("chinForward")<0,"missing chin taper");
  check(young.landmarks[4].to.x<young.landmarks[4].from.x &&
        young.landmarks[5].to.x>young.landmarks[5].from.x &&
        young.landmarks[4].to.z>young.landmarks[4].from.z,"missing lower cheek volume");
  check(!child.values.count("chinWidth"),"catalog correction leaked to generic mesh");
  look.values["portrait.age"]=16;
  const auto middle=vivid::resolveHumanAge(portrait,&look);
  check(middle.landmarks.at(2).weight==.5f && middle.landmarks.at(4).weight==.5f,
        "juvenile landmarks diluted overlapping brushes");
  look.values["portrait.age"]=24;
  auto adult=vivid::resolveHumanAge(portrait,&look);
  check(adult.landmarks.size()==2 && adult.values.at("chinWidth")==.05f &&
        !adult.values.count("chinForward"),"juvenile adjustment changed adult identity");
  look.values["portrait.age"]=90;
  auto elder=vivid::resolveHumanAge(shape,&look);
  check(child.landmarks.size()==2 && elder.landmarks.size()==2 &&
        child.landmarks[0].to.y>elder.landmarks[0].to.y,"age failed to move cheek tissue");
  check(child.values.at("lowerFaceHeight")<-.15f && elder.values.at("lowerFaceHeight")==0,
        "juvenile compression leaked into elder recipe");
  for(float y:{0.f,.2f,.35f,.58f,.8f}){
   auto sample=modeling::build(doc);
   auto& m=*sample.model;
   const auto lo=m.boundsMin,extent=m.boundsMax-lo;
   const auto id=m.indices.front();
   const render::float3 start{lo.x+.5f*extent.x,lo.y+y*extent.y,m.boundsMax.z};
   m.vertices[id].pos=start;
   auto edit=shape;
   edit.values["lowerFaceHeight"]=child.values.at("lowerFaceHeight");
   vivid::applyHumanFaceShape(m,edit);
   const float lift=(m.vertices[id].pos.y-start.y)/extent.y;
   check(y>0 && y<.58f ? lift>.04f : std::abs(lift)<1e-5f,"lower face pivot or collar moved");
  }
  auto full=shape;
  full.landmarks.resize(1024,{{.5f,.5f,.5f},{.5f,.5f,.5f},.2f,1.f});
  check(vivid::resolveHumanAge(full,&look).landmarks.size()==1024,"age exceeded landmark budget");
  check(child.values.at("jawWidth")<elder.values.at("jawWidth") && shape.values.empty(),"age bridge lost identity");
  auto a=modeling::build(doc),b=modeling::build(doc);
  vivid::applyHumanFaceShape(*a.model,child);
  vivid::applyHumanFaceShape(*b.model,elder);
  check(a.model->indices==b.model->indices && a.model->vertices.size()==b.model->vertices.size(),"age changed topology");
  check(a.model->boundsMax.x!=b.model->boundsMax.x,"age failed to move vertices");
 }
#endif
 vivid::applyHumanFaceShape(*edited.model,shape);check(edited.model->vertices[0].pos.x==base.model->vertices[0].pos.x,"neutral shape changed source");
 shape.values["width"]=.2f;vivid::applyHumanFaceShape(*edited.model,shape);check(edited.model->vertices.size()==base.model->vertices.size()&&edited.model->indices==base.model->indices,"face edit changed topology");check(edited.model->boundsMax.x>base.model->boundsMax.x,"width control has no effect");
 for(const auto& key:{"noseBridge","noseTip","browForward","chinWidth"}) {
  auto sample=modeling::build(doc);
  auto& m=*sample.model;
  const auto lo=m.boundsMin,extent=m.boundsMax-lo;
  const std::string control=key;
  const float x=control=="browForward"?.68f:control=="chinWidth"?.60f:.5f;
  const float y=control=="noseBridge"?.62f:control=="noseTip"?.49f:control=="browForward"?.735f:.25f;
  const auto id=m.indices.front();
  auto& vertex=m.vertices[id];
  const render::float3 start{lo.x+x*extent.x,lo.y+y*extent.y,m.boundsMax.z};
  vertex.pos=start;
  auto edit=shape;edit.values={{key,.025f}};
  vivid::applyHumanFaceShape(m,edit);
  const auto d=m.vertices[id].pos-start;
  check((control=="chinWidth"?d.x:control=="noseTip"?d.y:d.z)>.0001f,"missing localized face displacement");
  check(m.indices==base.model->indices,"profile changed indices");
 }
 {
  auto result=modeling::build(doc);
  auto& m=*result.model;
  auto& mesh=m.meshes[0];
  mesh.morphTargetNames={"VIVID_ID_one","VIVID_ID_two"};
  for(auto& p:mesh.primitives){
   p.morphTargets=2;p.morphDeltas.assign(size_t(p.vertexCount)*12,0);
   for(size_t i=0;i<p.vertexCount;++i){
    p.morphDeltas[i*6]=.2f;
    p.morphDeltas[(p.vertexCount+i)*6+1]=.4f;
   }
  }
  {
   auto dressed=m;
   auto& head=dressed.meshes.front();
   head.name="VividHead";
   head.morphTargetNames={"VIVID_AGE_8","VIVID_AGE_24","VIVID_AGE_90"};
   auto& skin=head.primitives.front();
   skin.indexCount=3;
   const auto hidden=skin.firstVertex+skin.vertexCount-1;
   dressed.vertices.at(hidden).pos.y=-4.f;
   vivid::HumanFaceShape selection;selection.meshes={"VividHead"};
   const auto surface=vivid::humanFacePickSurface(dressed,selection);
   check(surface.lo.y==-4.f && surface.triangles.size()==3,"garment changed face frame or exposed covered triangles");
  }
  auto alias=mesh.primitives.front();
  alias.morphAliasMesh=0;alias.morphAliasPrimitive=0;alias.morphDeltas.clear();
  mesh.primitives.push_back(alias);
  auto identity=shape;identity.values.clear();
  identity.identities={{"two",.75f},{"one",.25f}};
  const auto saved=vivid::HumanFaceShape::fromJson(identity.toJson());
  check(saved.identities==identity.identities,"lost identity weights");
  {
   auto eyes=m;
   eyes.meshes[0].name="VividHead";
   eyes.materials.at(0).name="Eyes";
   for(auto& p:eyes.meshes[0].primitives)p.material=0;
   auto selected=saved;selected.meshes={"VividHead"};
   auto& v=eyes.vertices;
   v[0].pos.x=-.03f;v[0].uv={.706f,.297f};
   v[1].pos.x=-.03f;v[1].uv={.93f,.93f};
   v[2].pos.x=.03f;v[2].uv={.294f,.703f};
   vivid::applyHumanFaceShape(eyes,selected);
   check(std::abs(v[0].uv.x-v[2].uv.x)<1e-5f && std::abs(v[0].uv.y-v[2].uv.y)<1e-5f &&
         v[1].uv.x==.93f && v[1].uv.y==.93f,"paired iris or cornea UV");
  }
  {
   auto eye=m;
   auto& part=eye.meshes[0].primitives[0];
   eye.meshes[0].name="VividHead";eye.materials[0].name="Eyes";part.material=0;
   part.firstIndex=0;part.indexCount=3;eye.indices={0,1,2};
   auto& v=eye.vertices;
   for(int i=0;i<3;++i){
    v[i].pos={.02f+.02f*(i==1),.02f*(i==2),.02f};
    v[i].uv={.935f,.932f};v[i].nrm={.6f,0,.8f};v[i].tangent={1,0,0,1};
   }
   v[3].pos={.025f,.005f,.017f};v[3].uv={.32f,.703f};
   v[3].nrm={-.6f,0,.8f};v[3].tangent={.8f,0,.6f,-1};
   v[4]=v[3];v[4].pos.z=.023f;
   v[5]=v[3];v[5].uv={.5f,.703f};
   auto selected=saved;selected.meshes={"VividHead"};
   vivid::applyHumanFaceShape(eye,selected);
   const auto& p=eye.vertices[3];
   check(std::abs(p.nrm.x-.6f)<1e-5f && p.tangent.w==-1 &&
         std::abs(p.tangent.x*p.nrm.x+p.tangent.z*p.nrm.z)<1e-5f,"Corneal projection or tangent frame");
   check(eye.vertices[4].nrm.x<0 && eye.vertices[5].nrm.x<0 &&
         std::abs(p.pos.z-.017f)<1e-6f,"Cornea moved geometry or changed unrelated surface");
  }
  const auto before=m.vertices.front().pos;
  vivid::applyHumanFaceShape(m,saved);
  auto delta=m.vertices.front().pos-before;
  check(std::abs(delta.x-.05f)<1e-5f&&std::abs(delta.y-.3f)<1e-5f,"wrong identity blend");
  auto sculpted=m;
  auto sculpt=saved;sculpt.values={{"noseTip",.01f},{"lidOpening",.003f}};
  vivid::applyHumanFaceShape(sculpted,sculpt);
  check(sculpted.meshes[0].primitives.back().morphDeltas.empty(),"alias got duplicate deltas");
  for(const auto& bad:{"missing","two"}){
   identity.identities={{"one",.75f},{bad,std::string(bad)=="missing"?.25f:.5f}};
   bool failed=false;
   try{vivid::applyHumanFaceShape(m,identity);}catch(const std::exception&){failed=true;}
   check(failed&&m.vertices.front().pos.x==before.x+delta.x,"bad identity changed source");
  }
 }
 {
  auto actor=modeling::build(doc);
  auto& m=*actor.model;
  m.meshes.front().name="VividHead";
  vivid::HumanFaceShape brush;brush.meshes={"VividHead"};
  brush.landmarks={{{.5f,0,.5f},{.6f,0,.5f},1,1}};
  const auto original=m.vertices;
  const float floor=m.boundsMin.y;
  check(brush.isPortraitLibrary()&&!shape.isPortraitLibrary(),"portrait detection");
  vivid::applyHumanFaceShape(m,brush);
  size_t rim=0;
  for(size_t i=0;i<original.size();++i)if(original[i].pos.y==floor){
   ++rim;
   const auto& v=m.vertices[i];
   check(v.nrm.x==original[i].nrm.x && v.nrm.y==original[i].nrm.y && v.nrm.z==original[i].nrm.z &&
         v.tangent.x==original[i].tangent.x && v.tangent.y==original[i].tangent.y &&
         v.tangent.z==original[i].tangent.z && v.tangent.w==original[i].tangent.w,
         "inactive neck brush changed the tangent frame");
   check(std::abs(m.vertices[i].pos.x-original[i].pos.x)<1e-6f,"sculpt opened neck seam");
  }
  check(rim>0,"missing test neck");
 }
 auto photo=modeling::build(doc);shape.values.clear();shape.landmarks={{{1,1,1},{.8f,1,1},.5f,1}};vivid::applyHumanFaceShape(*photo.model,shape);bool moved=false;for(size_t i=0;i<photo.model->vertices.size();++i){auto a=base.model->vertices[i].pos,b=photo.model->vertices[i].pos;check(std::abs(a.z-b.z)<1e-5f,"front-photo landmark invented depth");moved|=std::abs(a.x-b.x)>1e-3f;}check(moved,"photo landmark has no effect");
 shape.landmarks.clear();auto fit=vivid::faceShapeFromScan(*base.model,*edited.model,shape,.4f,1);check(fit.landmarks.size()>=4,"scan correspondences missing");check(vivid::HumanFaceShape::fromJson(fit.toJson()).landmarks.size()==fit.landmarks.size(),"scan output invalid");
 auto bad=shape.toJson();bad.member("values").set("width",Json::number(100.));bool rejected=false;try{vivid::HumanFaceShape::fromJson(bad);}catch(...){rejected=true;}check(rejected,"out of range face edit accepted");
 {// viewport sculpt: ray hit in normalized head space + push landmark
  vivid::HumanFaceShape sel;sel.meshes={base.model->meshes[0].name};const auto lo=base.model->boundsMin,hi=base.model->boundsMax;
  const render::float3 c{(lo.x+hi.x)*.5f,(lo.y+hi.y)*.5f,(lo.z+hi.z)*.5f};vivid::HumanFaceHit hit;
  check(vivid::raycastHumanFace(*base.model,sel,{c.x,c.y,hi.z+5},{0,0,-1},hit),"sculpt ray missed the front face");
  check(std::abs(hit.point.z-1)<1e-3f&&std::abs(hit.point.x-.5f)<1e-3f&&hit.normal.z>.99f,"sculpt hit/normal not normalized to the face box");
  check(!vivid::raycastHumanFace(*base.model,sel,{hi.x+5,hi.y+5,hi.z+5},{0,0,-1},hit),"sculpt ray outside the head hit something");
  check(vivid::raycastHumanFace(*base.model,sel,{c.x,c.y,hi.z+5},{0,0,-1},hit),"sculpt ray");
  auto pushed=modeling::build(doc);sel.landmarks={vivid::humanSculptLandmark(hit,1.f,.1f)};vivid::applyHumanFaceShape(*pushed.model,sel);
  float out=0;for(size_t i=0;i<base.model->vertices.size();++i)out=std::max(out,pushed.model->vertices[i].pos.z-base.model->vertices[i].pos.z);check(out>1e-4f,"push stroke did not move the surface out");
  bool bad=false;try{(void)vivid::humanSculptLandmark(hit,2.f,.1f);}catch(...){bad=true;}check(bad,"oversized brush accepted");}
 std::cout<<"face shape, topology, scan fit and photo depth checks PASS\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
