#ifdef NEMI_CAPTURE_RIG_ONLY
#include "engine/animation/capture/FingerSolver.h"
#else
#include "engine/animation/capture/CaptureVideo.h"
#include "engine/animation/capture/FaceJson.h"
#include "engine/animation/capture/FootContacts.h"
#include "engine/animation/capture/LandmarkJson.h"
#include "engine/animation/capture/Lifting.h"
#include "engine/animation/capture/LiveCapture.h"
#include "engine/animation/capture/NeuralPoseEstimator.h"
#include "engine/animation/capture/GpuCapture.h"
#endif
#include <bit>
#include <cstdio>
using namespace nemi; using namespace nemi::animation::capture; using render::float3; using render::quat; using std::string; using std::vector;
struct Dice{uint64_t state,sum;};
Dice dice(int s){return{88172645463325252ull+uint64_t(s)*7919,1469598103934665603ull};}
int pick(Dice&d,int m){uint64_t x=d.state;x^=x<<13;x^=x>>7;x^=x<<17;d.state=x;return int((x>>20)%uint64_t(m));}
float part(Dice&d){return float(pick(d,4097))/4096.f;}
void add(Dice&d,int64_t v){d.sum=(d.sum^uint64_t(v&0xffffffff))*1099511628211ull;}
int64_t bits(float x){return std::bit_cast<uint32_t>(x);}
void addf(Dice&d,const float*p,size_t n){add(d,int64_t(n));for(size_t i=0;i<n;i++)add(d,p[i]==p[i]?bits(p[i]):1);}
void addv(Dice&d,const vector<float>&v){addf(d,v.data(),v.size());}
#ifndef NEMI_CAPTURE_RIG_ONLY
void addv4(Dice&d,const vector<GpuVec4>&v){addf(d,(const float*)v.data(),v.size()*4);}
#endif
void text(Dice&d,const string&s){for(char c:s)add(d,uint8_t(c));}
const float STAND[]={0.0, 0.95, 0.0, 0.0, 1.45, 0.0, 0.0, 1.65, 0.02, 0.1, 0.92, 0.0, 0.11, 0.5, 0.03, 0.11, 0.09, 0.0, 0.11, 0.03, -0.05, 0.12, 0.02, 0.15, -0.1, 0.92,
	0.0, -0.11, 0.5, 0.03, -0.11, 0.09, 0.0, -0.11, 0.03, -0.05, -0.12, 0.02, 0.15, 0.18, 1.42, 0.0, 0.22, 1.15, -0.02, 0.24, 0.9, 0.05, 0.25, 0.82, 0.08,
	-0.18, 1.42, 0.0, -0.22, 1.15, -0.02, -0.24, 0.9, 0.05, -0.25, 0.82, 0.08, 0.0, 1.62, 0.12, 0.03, 1.66, 0.1, -0.03, 1.66, 0.1, 0.07, 1.64, 0.0, -0.07, 1.64,
	0.0};
CaptureTrack take(Dice&d,bool image,int frames,bool hands){
 CaptureTrack t;t.space=image?CaptureSpace::Image:CaptureSpace::World;t.fps=24.f+float(pick(d,4))*2.f;t.imageWidth=1280;t.imageHeight=720;t.source="coco17";
 float size=image?300.f:1.f,x0=image?640.f:0.f,time=0;
 for(int i=0;i<frames;i++){CaptureFrame f;f.time=time;time+=0.03125f*float(1+pick(d,2));float lift=float(pick(d,65))/512.f;int foot=i/6%2;
  for(int j=0;j<26;j++){float p[3];for(int k=0;k<3;k++){float shake=float(pick(d,65)-32)/2048.f;float v=STAND[3*j+k]+shake;if(k==0)v+=float(i)/64.f;
    if(k==1&&((foot==0&&j>=4&&j<=7)||(foot==1&&j>=9&&j<=12)))v+=lift;p[k]=k==2&&image?0.f:v*size+(k==0?x0:0.f);}
   f.position[j]={p[0],p[1],p[2]};if(pick(d,12)==0)f.confidence[j]=0.125f;else f.confidence[j]=0.5f+part(d)/2.f;}
  t.frames.push_back(f);}
 if(hands){t.hands.resize(frames);for(int h=0;h<2*frames;h++){HandPose&o=t.hands[h/2][h%2];bool gone=pick(d,7)==0;int flat=pick(d,9);
  for(int p=0;p<21;p++){int f=p==0?0:(p-1)/4,k=p==0?0:(p-1)%4+1;float x=float(f-2)/32.f+float(pick(d,17))/2048.f;float y=-float(k)/16.f-(flat==p?0.f:float(pick(d,33))/1024.f);float z=float(pick(d,65)-32)/1024.f;o.point[p]={x,y,z};}
  for(float&c:o.confidence)c=gone?0.125f:0.75f;}}
 return t;}
#ifndef NEMI_CAPTURE_RIG_ONLY
void add_take(Dice&d,const CaptureTrack&t){add(d,t.space==CaptureSpace::Image);add(d,t.handSpace==CaptureSpace::Image);add(d,t.imageWidth);add(d,t.imageHeight);text(d,t.source);addf(d,&t.fps,1);add(d,int64_t(t.frames.size()));
 for(auto&f:t.frames){const float*p=(const float*)&f;for(int k=0;k<105;k++)add(d,bits(p[k]));for(auto m:f.flags)add(d,m);}
 addf(d,(const float*)t.hands.data(),t.hands.size()*168);}
void takes(){Dice d=dice(1);
 for(int k=0;k<24;k++){bool image=k%3==1;int n=k==7?2:20+pick(d,40);CaptureTrack t=take(d,image,n,k%4==0);
  CleanupSettings r;r.causal=k%5==4;r.normalizeBones=!image&&k%2==0;r.maxGapFrames=1+pick(d,12);
  auto c=cleanTrack(t,r);add(d,c.rejected);add(d,c.filled);add(d,c.missing);float q[]={c.jitterBefore,c.jitterAfter,t.duration()};addf(d,q,3);addf(d,c.boneLength.data(),26);
  if(image){LiftSettings l;l.subjectHeight=1.5f+part(d)/2.f;l.calibrateLimbs=k%2==0;if(k%6==4)l.boneLength[4]=0.5f;int w=t.imageWidth;if(k==22)t.imageWidth=0;
   auto a=liftTrack(t,l);t.imageWidth=w;if(a.ok){float q[]={a.focalPixels,a.meanDepth};addf(d,q,2);add(d,a.yawMirrored);}else text(d,a.error);}
  int wish=pick(d,8);FootSettings fs;fs.lock=wish&1;fs.alignGround=wish&2;fs.hipCentred=wish&4;auto s=processFeet(t,fs);
  add(d,s.ground.inliers);add(d,s.contactSegments);add(d,s.lockReverted);add(d,int64_t(s.contacts.left.size()));float g[]={s.ground.normal.x,s.ground.normal.y,s.ground.normal.z,s.ground.height,s.slideBefore,s.slideAfter,s.penetrationAfter};addf(d,g,7);
  for(size_t i=0;i<s.contacts.left.size();i++)add(d,s.contacts.left[i]+2*s.contacts.right[i]);
  add_take(d,t);auto again=parseLandmarkJson(toJson(t).dump());if(!again.ok)puts(again.error.c_str());add_take(d,again.track);}
 printf("SUM_TAKE %llu\n",(unsigned long long)d.sum);
 d=dice(2);vector<vector<float3>>list;for(int i=0;i<40;i++){vector<float3>p;if(pick(d,9)!=0)for(int k=0;k<68;k++){float x=float(pick(d,512)+7*k);float y=float(pick(d,512)+5*(k%11));p.push_back({x,y,0});}list.push_back(p);}
 vector<float>times;for(int i=0;i<30;i++)times.push_back(float(i)/32.f);
 auto t=faceFromLandmarks68(list,times,30);auto dump=[&](FaceTrack&t){addf(d,(float*)t.frames.data(),t.frames.size()*54);};dump(t);smoothFace(t,0.05f);dump(t);auto again=parseFaceJson(toJson(t),10.f);dump(again.track);addf(d,&again.track.fps,1);
 auto v=faceParameters(t.frames[3]);for(auto*n:kFaceChannelNames)addf(d,&v[n],1);printf("SUM_FACE %llu\n",(unsigned long long)d.sum);}
#endif
const int UPS[]={-1, 0, 1, 2, 3, 4, 3, 6, 7, 8, 3, 10, 11, 12, 0, 14, 15, 16, 0, 18, 19, 20};
const float WAYS[]={0.0, 0.95, 0.0, 0.0, 0.1, 0.0, 0.0, 0.15, 0.0, 0.0, 0.1, 0.0, 0.0, 0.15, 0.0, 0.0, 0.1, 0.0, 0.05, 0.1, 0.0, 0.12, 0.0, 0.0, 0.05, -0.27, 0.0, 0.02, -0.25, 0.0,
	-0.05, 0.1, 0.0, -0.12, 0.0, 0.0, -0.05, -0.27, 0.0, -0.02, -0.25, 0.0, 0.1, -0.03, 0.0, 0.0, -0.42, 0.0, 0.0, -0.41, 0.0, 0.0, -0.06, 0.15, -0.1, -0.03, 0.0, 0.0, -0.42, 0.0, 0.0,
	-0.41, 0.0, 0.0, -0.06, 0.15};
struct Bones{render::Model m;std::map<string,string>roles;};
int node(Bones&b,string n,int up,float x,float y,float z){render::Node o;o.name=n;o.parent=up;o.t={x,y,z};b.m.nodes.push_back(o);int i=int(b.m.nodes.size())-1;if(up>=0)b.m.nodes[up].children.push_back(i);return i;}
Bones bones(Dice&d,int kind){Bones b;bool above=kind==1||kind==6;if(above)node(b,"root",-1,0.25f,0.5f,-0.125f);int first=int(b.m.nodes.size());float size=0.75f+part(d)/2.f;
 for(int r=0;r<22;r++){float wide=kind==4?0.f:1.f;int up=UPS[r];string n=kSolveRoleNames[r];node(b,"b_"+n,up<0?first-1:first+up,WAYS[3*r]*size*wide,WAYS[3*r+1]*size,WAYS[3*r+2]*size);b.roles[n]="b_"+n;}
 const char*F[]={"Thumb","Index","Middle","Ring","Little"};
 for(int s=0;s<2;s++)for(int f=0;f<5;f++){int up=first+(s==0?9:13);for(int k=0;k<3;k++){if(f==4&&k==2)continue;string n=kind==5?"x"+std::to_string(s)+std::to_string(f)+std::to_string(k):F[f]+std::to_string(k+1)+(s==0?"_L":"_R");up=node(b,n,up,float(f-2)/64.f,-0.03125f*float(k==0?2:1),0.f);}}
 for(auto&n:b.m.nodes){int q=pick(d,6);if(kind!=0&&q<3)n.r=q==0?quat{0.6f,0,0,0.8f}:q==1?quat{0,0.28f,0,0.96f}:quat{0,0,-0.6f,0.8f};}
 if(above)b.m.nodes[0].s={1.25f,1.25f,1.25f};
 if(kind==2)for(string n:{"Spine","UpperChest","Neck","LeftToes","RightHand"})if(pick(d,2)==0)b.roles[n]="";
 if(kind==3)b.roles["LeftUpperArm"]="nobody";if(kind==6)b.roles["Hips"]="root/b_Hips";
 for(size_t i=0;i<b.m.nodes.size();i++)if(b.m.nodes[i].parent<0)b.m.order.push_back(int(i));for(size_t a=0;a<b.m.order.size();a++)for(int c:b.m.nodes[b.m.order[a]].children)b.m.order.push_back(c);
 return b;}
void rigs(){Dice d=dice(3);for(int k=0;k<42;k++){Bones b=bones(d,k%7);int n=12+pick(d,12);CaptureTrack t=take(d,false,n,k%3!=1);PoseSolveSettings s;s.rootMotion=RootMotion(pick(d,3));bool fingers=k%5!=3;s.scale=k%4==3?0.75f:0;s.fps=k%6==5?60.f:0;s.clipName=k==9?"":"capture";
  if(k==11&&!t.hands.empty())t.hands.pop_back();if(k==12)t.space=CaptureSpace::Image;if(k==13){t.frames.clear();t.hands.clear();}
  auto r=fingers?solveTrackWithFingers(t,b.m,b.roles,s):solveTrack(t,b.m,b.roles,s);text(d,r.error);for(auto&m:r.missingRoles)text(d,m);if(!r.ok)continue;
  float q[]={r.scale,r.clip.duration,r.clip.sourceFps};addf(d,q,3);text(d,r.clip.name);
  for(auto&p:r.poses)for(auto&n:p)addf(d,(const float*)&n,10);
  for(auto&c:r.clip.channels){add(d,c.node);add(d,c.path==render::AnimChannel::Translation?0:c.path==render::AnimChannel::Rotation?1:2);addv(d,c.times);addv(d,c.values);}}
 printf("SUM_RIG %llu\n",(unsigned long long)d.sum);
#ifdef NEMI_CAPTURE_RIG_ONLY
}
int main() { rigs(); }
#else
 d=dice(4);const int K[]={0,1,2,5,6};for(int k=0;k<14;k++){Bones b=bones(d,K[k%5]);auto rb=bindRig(b.m,b.roles);CaptureTrack t=take(d,false,k==5?0:9,true);auto rows=gpuPackTrack(t);addv4(d,rows);addv(d,gpuPackTimes(t));
  if(t.frames.size()){for(auto&r:rows)for(float&x:r)x+=1.f;gpuUnpackTrack(t,rows);add_take(d,t);}
  std::array<float,26>L;for(int j=0;j<26;j++)L[j]=float(j)/8.f;addv4(d,gpuPackBones(L));auto g=gpuPackRig(*rb);addv4(d,g.rig);addv4(d,g.nodeRot);for(auto&n:g.nodes)for(auto x:n)add(d,x);
  int l=rb->at(SolveRole::LeftHand),r=rb->at(SolveRole::RightHand);addv4(d,gpuPackFingerRig(b.m,suggestFingerChains(b.m,l,r),l,r));
  if(t.frames.size()){vector<GpuVec4>h;for(size_t i=0;i<t.frames.size();i++)gpuPackHands(h,{i%3!=0?&t.hands[i][0]:nullptr,(i+1)%3!=0?&t.hands[i][1]:nullptr});addv4(d,h);}
  FootContacts c;for(size_t i=0;i<t.frames.size();i++)c.left.push_back(pick(d,3)>0);for(size_t i=0;i<t.frames.size();i++)c.right.push_back(pick(d,3)>0);addv4(d,gpuPackFootTargets(t,c,{}));
  vector<vector<float3>>faces;for(int i=0;i<k%4;i++){vector<float3>p;if(i!=1)for(int x=0;x<68;x++){float a=part(d),b=part(d),c=part(d);p.push_back({a,b,c});}faces.push_back(p);}addv4(d,gpuPackFace68(faces));
  FaceTrack f;f.frames.resize(k%3);for(auto&q:f.frames){float*p=(float*)&q;for(int i=0;i<54;i++)p[i]=part(d);}auto v=gpuPackFaceTrack(f);addv4(d,v);for(auto&r:v)for(float&x:r)x+=0.5f;gpuUnpackFaceTrack(f,v);addf(d,(float*)f.frames.data(),f.frames.size()*54);}
 printf("SUM_ROWS %llu\n",(unsigned long long)d.sum);}
neural::NeuralModel network(int K,bool maps,int wide,int high){neural::NeuralModel m;m.opset=17;m.inputs.push_back({"input",neural::DType::Float,{1,3,high,wide},{}});
 neural::TensorData w;w.name="w";w.shape={K,3,1,1};w.type=neural::DType::Float;for(int k=0;k<K;k++)for(int c=0;c<3;c++)w.floats.push_back(c==k%3?1.f:0.f);m.initializers.push_back(w);
 auto N=[&](string op,vector<string>in,string out,vector<neural::Attribute>a){neural::Node n;n.opType=op;n.inputs=in;n.outputs={out};n.attributes=a;m.nodes.push_back(n);};
 auto I=[](string n,vector<int64_t>v){neural::Attribute a;a.name=n;a.kind=neural::Attribute::Kind::Ints;a.ints=v;return a;};neural::Attribute z;z.name="keepdims";z.kind=neural::Attribute::Kind::Int;
 N("Conv",{"input","w"},"feat",{});if(maps){m.outputs.push_back({"heatmaps",neural::DType::Float,{1,K,high/4,wide/4},{}});N("AveragePool",{"feat"},"heatmaps",{I("kernel_shape",{4,4}),I("strides",{4,4})});return m;}
 m.outputs.push_back({"simcc_x",neural::DType::Float,{1,K,wide},{}});m.outputs.push_back({"simcc_y",neural::DType::Float,{1,K,high},{}});N("ReduceMax",{"feat"},"simcc_x",{I("axes",{2}),z});N("ReduceMax",{"feat"},"simcc_y",{I("axes",{3}),z});return m;}
struct Shot{video::VideoFrame f;int turn=0;bool bad=false;};
video::VideoFrame view(Dice&d,int64_t at){const int wide=96,high=72;int x=20+pick(d,50);int y=20+pick(d,30);bool empty=pick(d,6)==0;int far[6];for(int&q:far)q=pick(d,17)-8;video::VideoFrame f;f.width=wide;f.height=high;f.ptsUs=at;f.rgba.resize(wide*high);
 for(int i=0;i<wide*high;i++){uint32_t c=0xff000000u;for(int k=0;k<3;k++){int a=i%wide-x-far[2*k],b=i/wide-y-far[2*k+1];if(!empty)c|=uint32_t(std::max(0,250-2*(a*a+b*b)))<<(8*k);}f.rgba[i]=c;}return f;}
ImageView vi(const video::VideoFrame&f,int turn){return{f.rgba.data(),f.width,f.height,turn,f.ptsUs};}
void seen(Dice&d,const EstimateResult&e){add(d,e.person);addf(d,(const float*)e.body.points.data(),e.body.points.size()*3);addv(d,e.body.confidence);addf(d,&e.box.cx,4);addf(d,(const float*)e.face68.data(),e.face68.size()*3);if(e.hasHands){const float*p=(const float*)e.hands.data();for(int i=0;i<168;i++)add(d,bits(p[i]));}}
NeuralPoseSettings trial(Dice&d,int k){NeuralPoseSettings s;bool maps=k%3==2;s.set=k%4==3?wholeBody133():coco17();s.decoder=maps?PoseDecoder::Heatmap:PoseDecoder::SimCC;s.tensor={0,0,{0,2,4},{255,250,240},k%5==4};s.simccRatio=1;s.padding=1.f+part(d);s.minScore=maps?0.05f:0.3f;s.minTrackPoints=4+pick(d,4);s.track=k%5!=1;return s;}
void open(Dice&d,int k,PoseEstimator&e){auto s=trial(d,k);string err;if(!openNeuralPose(e,network(int(s.set.pointCount),k%3==2,48,64),s,&err)){puts(err.c_str());exit(1);}}
void eyes(){Dice d=dice(5);string err;registerNeuralPoseEstimator();
 for(int k=0;k<12;k++){PoseEstimator e;open(d,k,e);EstimateResult r;for(int i=0;i<6;i++){int turn=90*pick(d,4);auto f=view(d,i);if(!estimatePose(e,vi(f,turn),r,&err))puts(err.c_str());seen(d,r);addf(d,&e.next.cx,4);if(i==4)e.next={};}
  estimatePose(e,{},r,&err);text(d,err);}
 NeuralPoseSettings s;s.set=wholeBody133();for(bool maps:{false,true}){PoseEstimator e;err="";if(openNeuralPose(e,network(17,maps,48,64),s,&err))puts("opened");text(d,err);}
 s.decoder=PoseDecoder::Heatmap;for(bool maps:{false,true}){PoseEstimator e;err="";if(openNeuralPose(e,network(17,maps,48,64),s,&err))puts("opened");text(d,err);}
 string p="tests/neural/fixtures/";
 for(EstimatorOptions o:{EstimatorOptions{{"model","nothing.onnx"}},{{"preset","rtmpose-coco17"}},{{"preset","x"}},{{"model",p+"cnn_pose.onnx"},{"preset","vitpose-coco17"}},{{"model",p+"cnn_pose.onnx"},{"min_score","0.1"}},{{"model",p+"image_ops.onnx"},{"backend","gpu"}},{{"model",p+"mlp_policy.onnx"}}}){
  err="";auto e=createPoseEstimator("neural",o,&err);if(e){auto f=view(d,0);EstimateResult r;if(!estimatePose(*e,vi(f,0),r,&err))puts(err.c_str());seen(d,r);}else{fprintf(stderr,"%s\n",err.c_str());text(d,err);}}
 printf("SUM_EYE %llu\n",(unsigned long long)d.sum);}
void spoil(video::VideoFrame&f){f.layout=video::PixelLayout(1);f.rgba.clear();f.yuv={};}
void lives(){Dice d=dice(6);for(int k=0;k<8;k++){PoseEstimator e;open(d,k,e);LiveMocapSettings s;s.smooth=k!=2;s.maxRecordFrames=k==5?6:0;s.rotation=k==3?270:0;LiveMocap l(e,s);int64_t at=1000*int64_t(pick(d,100));
  for(int i=0;i<22;i++){at+=int64_t(pick(d,5))*11111;int what=pick(d,12);if(what==0)l.reset();if(i==4)l.startRecording();auto f=view(d,at);if(what==1)spoil(f);string err;if(!l.push(f,&err))text(d,err);
   add(d,l.hasPerson());const float*p=(const float*)&l.current();for(int x=0;x<105;x++)add(d,bits(p[x]));add(d,l.imageWidth());add(d,l.imageHeight());add(d,l.pictures());add(d,l.people());add(d,int64_t(l.recordedFrames()));if(i==16)add_take(d,l.stopRecording());}}
 printf("SUM_LIVE %llu\n",(unsigned long long)d.sum);
 d=dice(7);for(int k=0;k<16;k++){PoseEstimator e;open(d,k,e);int many=k==9?0:10+pick(d,10);int now=0;vector<video::VideoFrame>shots;for(int i=0;i<many;i++){shots.push_back(view(d,int64_t(i)*1000000/30));if(k==10&&i==5)spoil(shots.back());}
  video::VideoFrameReader m;m.t.rotation=90*(k%4);m.dur=int64_t(many)*1000000/30;m.back=many>0?"test":"";m.nx=[&](video::VideoFrame&f){if(now>=many)return false;f=shots[now++];return true;};m.sk=[&](int64_t u){now=int(u*30/1000000);return u<900000;};
  VideoCaptureSettings p;if(k%3==1)p.startUs=100000;if(k%4==1)p.endUs=300000;if(k%5==2)p.stride=2;if(k==6)p.maxFrames=4;if(k==11)p.startUs=950000;if(k==12)p.stride=0;if(k==13){p.startUs=1000;p.endUs=1001;}
  p.progress=[&](int a,int b){add(d,a);add(d,b);return !(k==7&&a==3);};auto r=captureFromVideo(m,e,p);
  if(!r.ok){fprintf(stderr,"%d %s\n",k,r.error.c_str());text(d,r.error);continue;}
  add_take(d,r.track);for(size_t i=0;i<r.keypoints.size();i++){EstimateResult q;q.body=r.keypoints[i];q.person=!q.body.points.empty();add(d,q.person);addf(d,(const float*)q.body.points.data(),q.body.points.size()*3);addv(d,q.body.confidence);}
  for(auto x:r.videoPtsUs)add(d,x);if(!r.face.frames.empty())addf(d,(float*)r.face.frames.data(),r.face.frames.size()*54);if(!r.hands.empty()){const float*q=(const float*)r.hands.data();for(size_t i=0;i<r.hands.size()*168;i++)add(d,bits(q[i]));}add(d,r.people);text(d,r.backend);}
 printf("SUM_FILM %llu\n",(unsigned long long)d.sum);}
int main(){setvbuf(stdout,0,_IONBF,0);takes();rigs();eyes();lives();}
bool nemi::video::VideoFrame::makeRgba(){return false;}
#endif
