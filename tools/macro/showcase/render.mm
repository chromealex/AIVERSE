#import <Metal/Metal.h>
#import <CoreText/CoreText.h>
#include <cstdio>
#include <vector>
#include <cmath>
#include <simd/simd.h>
#include <algorithm>
using V=simd_float3;using U=simd_float2;
struct Pt{V v;U uv;};
struct Sample{float u,v,nx,ny,nz,wire,depth,angle;};
struct Triangle{Pt a,b,c;};
std::vector<Triangle> mesh;
template<class F>void grid(int n,int m,F f){
for(int j=0;j<m;j++)for(int i=0;i<n;i++){
auto a=f(float(i)/n,float(j)/m),b=f(float(i+1)/n,float(j)/m),c=f(float(i+1)/n,float(j+1)/m),d=f(float(i)/n,float(j+1)/m);
mesh.push_back({a,b,c});mesh.push_back({a,c,d});
}}
float ramp(float a,float b,float x){x=std::clamp((x-a)/(b-a),0.f,1.f);return x*x*(3-2*x);}
float drift(float x,float y){
 float a=21*x-12*y+1.26f*sinf(7*y+3*x)+.52f*sinf(8*x-5*y)+.63f;
 float ripple=.79f*cosf(a)+.19f*cosf(2*a+.51f)+.062f*cosf(3*a+.74f);
 return .021f*ripple*(.89f+.16f*sinf(9*y))+.007f*sinf(6*x+9*y)+.002f*sinf(37*x+12*y);
}
void model(int k){
mesh.clear();
constexpr float pi=3.14159265f;
if(k==0||k==1||k==4||k==7||k==10||k==14){
grid(k==7?56:k==4?40:k==1?4:16,k==7?72:k==4?30:k==0?38:22,[=](float u,float v){
float x=2*u-1,y=2*v-1,z=0;
float w=1,h=1;
if(k==0){x*=.57f*powf(sinf(pi*v)+.0001f,.70f)*(.88f+.12f*cosf(v*34+x*.6f));z=.17f*(1-fabsf(x)*1.6f)+.08f*sinf(6*v);x+=y*.15f;w=42;h=77;}
if(k==1){x*=.148f*powf(1.001f-v,.42f)*(.85f+.15f*sinf(pi*v));z=.15f*(1-fabsf(7*x))+.36f*v*v;x+=.32f*v*v-.13f;w=5;h=43;}
if(k==4){y*=.80f;z=drift(x,y);w=40;h=32;}
if(k==7){z=.106f*sinf(y*9+x*2.8f+1.6f*sinf(x*3.3f-y))+.061f*cosf(14*y-2*x)+.03f*cosf(6*x+y*2);y*=.87f;w=74;h=58;}
if(k==10){x*=.87f;z=0;w=348;h=400;}
if(k==14){x*=.71f;z=.08f*cosf(x*4)+.44f*powf(std::max(0.f,(y+x*.6f-.68f)/.75f),2);w=28;h=39;}
return Pt{{x,y,z},{u*w,v*h}};});return;}
if(k==2||k==5||k==6||k==11||k==13||k==15){
grid(k==5?40:32,k==5?24:16,[=](float u,float v){
float a=(u-.5f)*2*pi,y=v*2-1,r=.52f,z=0;float w=130,h=80;
if(k==2){r=.55f+.035f*cosf(a*7+y)+.03f*sinf(a*4-2*y)-.05f*y;w=350;h=190;}
if(k==5){r=.96f*sinf(pi*v)*(.99f+.044f*sinf(3*a+4*v)+.022f*cosf(4*a-4*v));y=-.77f*cosf(v*pi)+.14f*sinf(a)*sinf(pi*v);return Pt{{r*sinf(a)+.095f*y,y,.74f*r*cosf(a)},{105*u,55*v}};}
if(k==6){r=.62f-.095f*ramp(.77f,.95f,fabsf(y))+.04f*ramp(.95f,.99f,fabsf(y));w=98;h=55;}
if(k==11){r=.35f+.43f*expf(-3.6f*(y+.30f)*(y+.30f))+.09f*powf(v,14);w=260;h=116;}
if(k==13){r=.61f+.075f*y;y*=.89f;w=73;h=35;}
if(k==15){float b=v*2*pi;r=.72f+.263f*cosf(b);return Pt{{r*sinf(a),r*cosf(a),.32f*sinf(b)},{u*130,v*34}};}
return Pt{{r*sinf(a),y,r*cosf(a)},{u*w,v*h}};});
if(k!=5&&k!=15)for(int side:{-1,1}){int off=side==1?32*15*2:0;for(int i=0;i<32;i++){auto tri=mesh[off+i*2];Pt a=side==1?mesh[off+i*2+1].c:tri.a,b=side==1?tri.c:tri.b;a.uv=U{a.v.x,a.v.z}*35;b.uv=U{b.v.x,b.v.z}*35;mesh.push_back({a,b,{{0,a.v.y,0},{0,0}}});}}
return;}
V half=k==16?V{1.25f,.77f,.075f}:k==3?V{.68f,.96f,.11f}:k==8?V{.61f,.93f,.49f}:k==9?V{1,.45f,.44f}:V{.72f,.95f,.14f};
float mm=k==16?68:k==3?37:k==8?96:k==9?87:54;
for(int axis=0;axis<3;axis++)for(int sign:{-1,1}){
int l=(axis+1)%3,h=(axis+2)%3;
grid(4,4,[=](float u,float v){V p={0,0,0};p[axis]=sign;p[l]=u*2-1;p[h]=v*2-1;p*=half;return Pt{p,{p[l]*mm,p[h]*mm}};});}
}
void raster(Sample* data,int k,float t){
float yaw=-.46f+t*.65f,pitch=.32f-.14f*t;
if(k==10){yaw=0;pitch=.65f+.56f*t;}if(k==7){pitch=.29f+.23f*t;yaw=-.21f+.31f*t;}
if(k==4){yaw=0;pitch=.72f+.37f*t;}
if(k==16){pitch=.91f-.3f*t;yaw=-.13f+.18f*t;}
if(k==15)pitch=.48f-.22f*t;
auto rot=[=](V p){float x=cosf(yaw)*p.x+sinf(yaw)*p.z,z=-sinf(yaw)*p.x+cosf(yaw)*p.z;return V{x,cosf(pitch)*p.y-sinf(pitch)*z,sinf(pitch)*p.y+cosf(pitch)*z};};
float u=t*t*(3-2*t),zoom=exp2f((k==1?3.45f:k==3?3.95f:k==14||k==15?5.15f:k==5?3.0f:k==4?3.13f:k==16?4.18f:k==12?5.f:k==7?2.52f:k==10?3.48f:3.95f)*u);
V center=rot(k==15?V{.72f,0,.3f}:V{0,0,k==0?.17f:k==1?.21f:k==2?.55f:k==16?.075f:k==3?.11f:k==5?.70f:k==6?.62f:k==8?.49f:k==9?.44f:k==11?.66f:k==12?.14f:k==13?.61f:k==14?.08f:.0f});
if(k==4)center=rot(V{.026f,-.018f,.012f});if(k==1)center=rot(V{-.05f,0,.24f});
for(int panel=0;panel<2;panel++){
int x0=panel?800:52,x1=panel?1518:770;
float scale=(k==16?236.f:276.f)*zoom;
auto tr=[=](V p){V a=rot(p);return V{(x0+x1)*.5f+scale*(a.x-(center.x*u)),567-scale*(a.y-(center.y*u)),a.z};};
for(auto tri:mesh){
V a=tr(tri.a.v),b=tr(tri.b.v),c=tr(tri.c.v),f=b-a,g=c-a;
float det=f.x*g.y-f.y*g.x;if(fabsf(det)<1e-5)continue;
V n=simd_normalize(simd_cross(rot(tri.b.v-tri.a.v),rot(tri.c.v-tri.a.v)));if(n.z<0)n=-n;
U du=(tri.b.uv-tri.a.uv),dv=(tri.c.uv-tri.a.uv);
float footprint=std::max(simd_length((du*g.y-dv*f.y)/det),simd_length((dv*f.x-du*g.x)/det));
int l=std::max(x0,int(floorf(std::min({a.x,b.x,c.x})))),r=std::min(x1,int(ceilf(std::max({a.x,b.x,c.x}))));
int top=std::max(218,int(floorf(std::min({a.y,b.y,c.y})))),bot=std::min(916,int(ceilf(std::max({a.y,b.y,c.y}))));
float e1=fabsf(det)/hypotf(g.x,g.y),e2=fabsf(det)/hypotf(f.x,f.y),e3=fabsf(det)/hypotf(g.x-f.x,g.y-f.y);
for(int j=top;j<bot;j++)for(int i=l;i<r;i++){
float x=i+.5f-a.x,y=j+.5f-a.y,v=(x*g.y-y*g.x)/det,w=(y*f.x-x*f.y)/det,h=1-v-w;
if(v<-.000002f||w<-.000002f||h<-.000002f)continue;
auto& p=data[j*1920+i];float z=a.z+v*f.z+w*g.z+4;if(z<=p.depth)continue;
U uv=tri.a.uv*h+tri.b.uv*v+tri.c.uv*w;
p={uv.x,uv.y,n.x,n.y,n.z,std::min({v*e1,w*e2,h*e3}),z,footprint};
}}}}


float hash2(int x,int y){unsigned a=(unsigned)x*73856093u^(unsigned)y*19349663u;a^=a>>16;a*=0x7feb352du;a^=a>>15;a*=0x846ca68bu;a^=a>>16;return (a&0xffffff)/16777216.f;}
float noise(float x,float y,int n){x*=n;y*=n;int i=floorf(x),j=floorf(y);float u=ramp(0,1,x-i),v=ramp(0,1,y-j);
auto h=[=](int a,int b){return hash2(((i+a)%n+n)%n,((j+b)%n+n)%n);};
return (1-v)*((1-u)*h(0,0)+u*h(1,0))+v*((1-u)*h(0,1)+u*h(1,1));}
void maps(int k,std::vector<float>&map,std::vector<unsigned char>& col,std::vector<unsigned char>& norm,float*p,float*pal){
float b=p[2];for(int y=0;y<256;y++)for(int x=0;x<256;x++){
int idx=y*256+x;float u=x/256.f,v=y/256.f;
float l=noise(u,v,6),m=noise(u,v,15),a=noise(u,v,49),fine=noise(u,v,118),grain=hash2(x,y);
float h=map[idx]/b;V color={pal[0],pal[1],pal[2]};
color*=.94f+.07f*l+.055f*fine+.065f*(grain-.5f);
if(k==5||k==10){
float xx=u+.035f*m+.008f*a,yy=v+.032f*l+.008f*fine;
float mineral=noise(xx,yy,17)*.58f+noise(xx,yy,37)*.25f+.11f*fine+.06f*grain;
float mica=ramp(.35,.426,mineral),quartz=ramp(.55,.615,mineral);
color=V{.145,.142,.15}+(V{.52,.50,.47}*mica+V{.26,.28,.3}*quartz)*(.65f+.55f*a);
if(m>.56f&&mineral>.44f)color*=V{1.11,.91,.83};
color*=.84f+.30f*grain;
h=.035f*h+.22f*(l-.5f)+.14f*(m-.5f)+.09f*(a-.5f)+.06f*(fine-.5f)+.018f*(grain-.5f)-.048f*(1-mica);
if(k==10){color=color*.41f+V{.08f,.08f,.08f};h*=1.6f;}
}else if(k==3||k==16){
float bend=.085f*noise(u,v,3)+.012f*m+.002f*fine;
float rings=powf(.5f+.5f*cosf(6.283185f*(7*v+12*bend)),5);
float pores=noise(u*.0f+floorf(u*32)/32,v+bend,111);
float streak=noise(u,v+bend,63);
float val=.87f+.23f*l+.18f*streak-.24f*rings-.24f*ramp(.68,.88,pores)+.065f*h;
color*=val;if(k==16)color*=V{.85,.73,.70};
h=.24f*h+.073f*streak-.12f*rings-.08f*ramp(.69,.89,pores);
}else if(k==4){h=.08f*h+.21f*(m-.5f)+.08f*(fine-.5f);color*=.85f+.24f*grain;}
else if(k==2){h=.65f*h+.16f*(m-.5f)+.07f*(a-.5f)+.035f*(grain-.5f);color*=.80f+.27f*m+.18f*grain+.27f*h;}
else if(k==15){h=.16f*h+.046f*(fine-.5f)+.055f*(a-.5f);color*=.79f+.2f*grain;}
else if(k==14){h=.5f*h+.07f*(a-.5f)+.05f*(grain-.5f);}
else if(k>=8){color*=.85f+.19f*m+.13f*grain;h=.73f*h+.032f*(fine-.5f);}
map[idx]=b*h;
for(int c=0;c<3;++c)col[4*idx+c]=std::clamp(color[c],0.f,1.f)*255;col[4*idx+3]=255;}
for(int y=0;y<256;y++)for(int x=0;x<256;x++){
auto get=[&](int i,int j){return map[(i&255)+((j&255)<<8)];};
V n=simd_normalize(V{(get(x-1,y)-get(x+1,y))*128/p[0],(get(x,y-1)-get(x,y+1))*128/p[1],1});
int i=4*(x+y*256);for(int c=0;c<3;c++)norm[i+c]=(n[c]*.5f+.5f)*255+.5f;norm[i+3]=255;}}
void scans(int k, std::vector<float>& h,std::vector<unsigned char>& c,std::vector<unsigned char>& n,float bound){
const char* assets[]={"","","jolcham_oak_bark_01","rough_wood","coast_sand_01","rock_surface","","rough_linen","concrete_wall_004","","asphalt_02","clay_plaster","brown_leather","","","rubber_tiles","wood_table"};
if(!assets[k][0])return;
std::vector<unsigned char> src(256*256*3);
for(int j=0;j<3;j++){
const char* role=j==0?"Diffuse":j==1?"nor_gl":"Displacement";
char path[256];snprintf(path,sizeof(path),"scans/%s_%s.raw",assets[k],role);
auto f=fopen(path,"rb");if(!f||fread(src.data(),1,src.size(),f)!=src.size()){fprintf(stderr,"Missing %s",path);exit(7);}fclose(f);
for(int i=0;i<256*256;i++){
if(j==2)h[i]=h[i]*.29f+bound*.58f*(src[i*3]/127.5f-1);
else for(int channel=0;channel<3;++channel){
auto& dst=(j==0?c:n)[4*i+channel];
float amount=j==0?.91f:.72f;if(k==5)amount=.59f;if(k==8||k==15)amount=.23f;if(k==7)amount=.45f;dst=roundf(dst*(1-amount)+src[i*3+channel]*amount);
}}}}
void grains(Sample* data,float t){
float scale=276*exp2f(3.13f*t*t*(3-2*t)),angle=.72f+.37f*t,C=cosf(angle),S=sinf(angle);
struct Grain {float x,y,z,r,key;};
static const auto bed=[]{
 std::vector<Grain> grains;grains.reserve(515000);
 for(int i=0;i<515000;i++){
 float x=hash2(i,1)*2-1,y=(hash2(i,2)*2-1)*.8f;
 float r=.00079f+.00177f*hash2(i,3)+.00134f*powf(hash2(i,17),45.f);
 float h=drift(x,y),z=h+.0045f+r*.81f+.0035f*(hash2(i,4)-.5f)+.001f*sinf(x*119+y*111);
 float nx=(drift(x-.002f,y)-drift(x+.002f,y))*250;
 float ny=(drift(x,y-.002f)-drift(x,y+.002f))*250;
 float sun=std::clamp((.43f-.89f*nx+.3f*ny)/sqrtf(1+nx*nx+ny*ny),0.f,1.f);
 grains.push_back({x,y,z,r,floorf(sun*120.f)+.001f+.998f*hash2(i,5)});
 }
 return grains;
}();
float ease=t*t*(3-2*t);
for(int i=0;i<int(bed.size());i++){
auto [x,y,z,r,key]=bed[i];
float cx=1159+scale*(x-.026f*ease),cy=567-scale*((y+.018f*ease)*C-(z-.012f*ease)*S),rx=r*scale,ry=rx*(.66f+.51f*hash2(i,8)),q=hash2(i,9)-.5f;
if(cx+rx<800||cx-rx>=1518||cy+ry*1.6f<218||cy-ry*1.6f>=916)continue;
float seed=.001f+.998f*hash2(i,5);
for(int j=std::max(218,int(cy-1.6f*ry));j<std::min(916,int(cy+1.6f*ry+1));j++)
for(int l=std::max(800,int(cx-rx));l<std::min(1518,int(cx+rx+1));l++){
float u=(l+.5f-cx)/rx,v=(cy-j-.5f)/ry+q*u,rr=u*u+v*v;if(rr>1.14f)continue;
float irregular=1.f+.14f*sinf(atan2f(v,u)*(3+i%5)+seed*47)+.072f*cosf(u*9-v*5+seed*43);
rr*=irregular;if(rr>1)continue;
float w=sqrtf(1-rr),d=4+y*S+C*z+r*w;
Sample &s=data[j*1920+l];if(s.depth>=d)continue;
float facet=.21f*sinf(15*u+4*v+seed*42)*cosf(v*11);
V n=simd_normalize(V{u+facet,v+.09f*sinf(12*u-9*v),w+.05f});
s={20*(1+x+r*u),20*(.8f+y+r*v),n.x,n.y,n.z,-key,d,20/scale};
}}}


void road(Sample* a,float t){
float scale=276*exp2f(3.48f*t*t*(3-2*t)),pitch=.65f+.56f*t,C=cosf(pitch),S=sinf(pitch);
for(int i=0;i<59000;i++){
float x=(hash2(i,11)*2-1)*.87f,y=hash2(i,12)*2-1;
float r=i<33500?.004f+.021f*powf(hash2(i,13),2.7f):.0024f+.004f*hash2(i,13),h=.001f+.004f*hash2(i,14)+.16f*r;
float px=1159+x*scale,py=567-y*scale*C,rad=r*scale;
if(px+rad<800||px-rad>1518||py+rad*1.6f<218||py-rad>916)continue;
float seed=.001f+.997f*hash2(i,20),phi=seed*6.28f,co=cosf(phi),si=sinf(phi),aspect=.55f+.5f*hash2(i,19);
for(int j=std::max(218,int(py-rad));j<std::min(916,int(py+rad*1.65f+1));j++)
for(int l=std::max(800,int(px-rad*1.3f));l<std::min(1518,int(px+rad*1.3f+1));l++){
float u=(l+.5f-px)/rad,v=(py-j-.5f+.65f*h*S*scale)/(rad*C+.24f*h*scale);
float f=u*co+v*si,g=(v*co-u*si)/aspect,d=std::max({fabsf(f),fabsf(.61f*f+.85f*g),fabsf(g-.44f*f),fabsf(.90f*f-.48f*g)});
float k=d+.052f*sinf(9*f+seed*26)*cosf(7*g)+.034f*sinf(16*g+f);
if(k>=1)continue;
float b=ramp(.51f,1,k),slope=.13f*cosf(seed*89),slopeY=.16f*sinf(seed*42);
float height=h*(1-b*.85f+slope*u+slopeY*v+.039f*sinf(8*f+5*g));
float depth=4+(567-j-.5f)/scale*S/C+height/C;
auto &p=a[j*1920+l];if(p.depth>=depth)continue;
float edge=1.3f*ramp(.51f,.93f,k);
V n=simd_normalize(V{u*edge-slope+.06f*cosf(8*f),v*edge-slopeY+.045f*sinf(9*g),1});
p={174+200*(x+u*r),200*(1+y+v*r),n.x,n.y,n.z,-seed,depth,200/scale};
}}}

const int W=1920,H=1080;
void label(CGContextRef c,NSString *s,float x,float y,float size,bool bold){
 CTFontRef f=CTFontCreateWithName(bold?CFSTR("HelveticaNeue-Bold"):CFSTR("HelveticaNeue"),size,NULL);
 CGColorRef color=CGColorCreateGenericRGB(1,1,1,1);
 NSAttributedString* a=[[NSAttributedString alloc]initWithString:s attributes:@{(__bridge id)kCTFontAttributeName:(__bridge id)f,(__bridge id)kCTForegroundColorAttributeName:(__bridge id)color}];
 CTLineRef line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)a);CGContextSetTextPosition(c,x,H-y);CTLineDraw(line,c);CFRelease(line);CFRelease(f);CGColorRelease(color);
}
int main(int argc,char**argv){@autoreleasepool{
int frames=argc>1?atoi(argv[1]):96;
id<MTLDevice>d=MTLCreateSystemDefaultDevice(); id<MTLCommandQueue>q=[d newCommandQueue]; NSError* err=nil;
const char*src=R"MSL(
#include <metal_stdlib>
using namespace metal;
float hashDetail(float2 p){
float3 h=fract(float3(p.xyx)*float3(.1031,.1030,.0973));h+=dot(h,h.yzx+33.33);return fract((h.x+h.y)*h.z);}
float detail(float2 p){float2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
return mix(mix(hashDetail(i),hashDetail(i+float2(1,0)),f.x),mix(hashDetail(i+float2(0,1)),hashDetail(i+1.),f.x),f.y);}
constexpr sampler s(coord::normalized,address::repeat,filter::linear,mip_filter::linear);
kernel void draw(texture2d<float,access::sample> tex [[texture(0)]],texture2d<float,access::sample> texColor [[texture(1)]],texture2d<float,access::sample> texNormal [[texture(2)]],device uchar4* out [[buffer(0)]],device const uchar4* text [[buffer(1)]],constant float4* p [[buffer(2)]],device const float4* data [[buffer(3)]],uint2 id [[thread_position_in_grid]]){
uint index=id.y*1920+id.x;
int kind=int(p[2].x);float4 m=data[index*2],m2=data[index*2+1];
float2 tile=p[0].xy;
float t=p[0].w,b=p[0].z;
float3 rgb=float3(.035,.068,.068);
bool left=id.x>=52&&id.x<770,mid=id.x>=800&&id.x<1518;
bool inPanel=(left||mid)&&id.y>=218&&id.y<916;
if(inPanel)rgb+=float3(.072,.092,.094)*(1.-.63*length((float2(id)-float2(left?411.:1159.,565.))/float2(403.,427.)));
int row=(int(id.y)-218)/232;
bool swatch=id.x>=1550&&id.x<1726&&id.y>=218&&row<3&&(id.y-218)%232<176;
if((inPanel&&m2.z>0)||swatch){
float3 base=swatch?float3(0,0,1):float3(m.zw,m2.x);
if(kind==5&&!swatch){
float2 uvRock=m.xy/float2(105,55);
float a=(uvRock.x-.5)*6.2831853;float bRock=uvRock.y*3.1415927;
float3 nRock=float3(sin(a)*sin(bRock),-cos(bRock),cos(a)*sin(bRock));
float yawR=-.46+t*.65,pitchR=.32-.14*t;
float zR=-sin(yawR)*nRock.x+cos(yawR)*nRock.z;
base=normalize(float3(cos(yawR)*nRock.x+sin(yawR)*nRock.z,cos(pitchR)*nRock.y-sin(pitchR)*zR,sin(pitchR)*nRock.y+cos(pitchR)*zR));}
float2 pos=swatch?float2(float(id.x-1550),float((id.y-218)%232))/176.:m.xy/tile;
if(!swatch){
if(kind==5||kind==10)pos+=.017*float2(detail(m.xy*.84),detail(m.yx*.52));
if(kind==3||kind==16){
pos=(kind==3?m.yx:m.xy)/tile*.23+float2(.43,.45);
pos.y+=.014*detail(m.xy*float2(.18,.5));}
}
float2 ray=swatch?float2(0):(-base.xy/max(.28,base.z)+float2(-.12,-.21))/tile;
float lod=swatch?0.0:clamp(log2(max(.00001,m2.w)*256./tile.x)-.45,0.,7.);float z=b,step=2*b/24.;
for(int i=0;i<24;i++){if(z<=tex.sample(s,pos+ray*z,level(lod)).r)break;z-=step;}
float lo=z,hi=z+step;
for(int i=0;i<4;i++){float mid=(lo+hi)*.5;if(mid>tex.sample(s,pos+mid*ray,level(lod)).r)hi=mid;else lo=mid;}
float2 hit=pos+lo*ray;
float e=exp2(lod)/256.;
float nx=(tex.sample(s,hit+float2(e,0),level(lod)).r-tex.sample(s,hit-float2(e,0),level(lod)).r)/(2*e*tile.x);
float ny=(tex.sample(s,hit+float2(0,e),level(lod)).r-tex.sample(s,hit-float2(0,e),level(lod)).r)/(2*e*tile.y);
float3 localN=normalize(texNormal.sample(s,hit,level(lod)).xyz*2.-1.);nx=-localN.x/max(localN.z,.15);ny=-localN.y/max(localN.z,.15);
float3 N=normalize(base+float3(-nx,-ny,0)),L=normalize(float3(cos(2.2+t*1.12),sin(2.2+t*1.12),.85));
float shadow=1;
for(int i=1;i<=9;i++){float u=float(i)/9.,r=b*(u*.2+u*u*3.8);float delta=tex.sample(s,hit+L.xy*r/tile,level(lod)).r-lo-L.z*r;shadow=min(shadow,1.-.7*smoothstep(b*.018,b*.19,delta));}
float illum=.27+1.18*max(0.,dot(N,L))*shadow+.11*max(0.,N.y);
if(mid&&!swatch){float2 p2=m.xy;
float gain=(1.-smoothstep(.026,.12,m2.w))*(kind==5||kind==10?.55:kind==8||kind==9||kind==11?.37:.17);
float2 fq=kind==3||kind==16?float2(2.,27.):float2(13.);
float2 q2=p2*fq;
float gx=detail(q2+float2(.32,0))-detail(q2-float2(.32,0)),gy=detail(q2+float2(0,.32))-detail(q2-float2(0,.32));
N=normalize(N+float3(gx,gy,0)*gain);
illum=.25+1.27*max(0.,dot(N,L))*shadow+.12*max(0.,N.y);
}
float3 pigment=texColor.sample(s,hit,level(lod)).rgb*(.94+.16*clamp(lo/b,-1.,1.));rgb=pigment*sqrt(illum);
float gloss=pow(max(0.,dot(N,normalize(L+normalize(float3(ray*tile,1))))),24.);
rgb+=p[1].w*gloss*shadow;
if(mid&&!swatch){
float2 q=m.xy;
float strength=1.-smoothstep(.017,.11,m2.w);
if(kind==5||kind==10){
float g=detail(q*5.4)*.52+detail(q*12.)*.31+detail(q*27.)*.17;
float chip=smoothstep(.58,.66,g)-smoothstep(.63,.79,1.-g);
rgb*=1.+strength*(.24*chip+.24*(detail(q*33.)-.5));
rgb+=strength*.09*smoothstep(.75,.9,g);
}
if(kind==3||kind==16){
bool weather=kind==3;
float2 wood=weather?float2(q.y,-q.x):q;
float2 knot=wood-(weather?float2(.22,-.18):float2(-1.35,.32));
float2 v=knot*float2(.78,1.16);
float rad=length(v),theta=atan2(v.y,v.x);
float noisy=detail(wood*7.)-.5;
float knotR=weather?.57:.53;
float radius=rad+noisy*.028+.028*sin(theta*3.+.5)+.013*sin(theta*9.);
float surround=exp(-dot(v*float2(.53,.78),v*float2(.53,.78)));
float yy=knot.y+.078*sin(wood.x*1.15+wood.y*.45)+.062*(detail(wood*float2(.8,1.5))-.5);
float flow=yy+.68*surround*tanh(yy*3.6);
float phase=flow*(weather?4.7:5.7)+.34*detail(wood*float2(.34,1.68))+.08*noisy+.32*detail(float2(.09*wood.x,flow*1.4));
float band=abs(fract(phase)-.5);
float ridge=1.-smoothstep(.022,.134,band);
float age=detail(float2(wood.x*.28,floor(phase)*.72));
float crack=(1.-smoothstep(.008,.054,band))*smoothstep(.43,.73,age);
float f=detail(float2(wood.x*1.9,flow*95.))*.58+detail(float2(wood.x*4.4,flow*177.))*.42;
float flecks=detail(wood*69.)-.5;
float pores=detail(float2(wood.x*5.6,flow*62.+.4*noisy));
float grain=.91+.43*(f-.5)+.32*flecks+.20*noisy-(.07+.24*age)*ridge-(weather?.64:.29)*crack;
grain-=.33*smoothstep(.73,.9,pores);
grain+=.18*(detail(wood*float2(.67,4.5))-.5);
float slit=abs(fract(flow*1.54+.08*noisy+.17*detail(wood*float2(.3,2.)))-.5);
grain-=(weather?.55:.24)*(1.-smoothstep(.006,.036,slit))*smoothstep(.32,.64,detail(wood*float2(.57,3.)));
grain+=.085*sin(phase*6.283+.45)*(.3+age);
float3 tone=weather?float3(.74,.69,.60):float3(.72,.495,.29);
float lum=dot(pigment,float3(.3,.56,.14));
float3 plank=tone*(.64+.86*lum)*grain;
float rings=.5+.5*sin(48.*radius+2.8*noisy+1.42*sin(3.*theta)+.72*flecks);
float edge=(1.-smoothstep(.007,.064,abs(radius-knotR+.032*noisy)))*smoothstep(.19,.68,detail(wood*3.)+.12*noisy);
float inner=1.-smoothstep(knotR-.095,knotR+.09,radius);
float split=(1.-smoothstep(.025,.095,abs(sin(theta*3.+.63+.064*sin(radius*17.)))))*smoothstep(.19,.56,radius);
plank=mix(plank,tone*(.42+.16*rings+.33*noisy+.33*flecks-.38*split+.29*radius),inner);
plank*=1.-.58*edge;
float visible=1.-smoothstep(.045,.24,m2.w);
rgb=mix(tone*(.49+lum*.82),plank,visible)*sqrt(illum);
}
if(kind==0||kind==1||kind==2||kind==12||kind==14){
float2 orient=(kind==1||kind==2)?float2(50.,6.):float2(42.,42.);
rgb*=1.+strength*.145*(detail(q*orient)-.5);}
}
if(kind==4&&!swatch&&mid&&m2.y<0){
float seed=fract(-m2.y),sun=floor(-m2.y)/120.;
float3 quartz=mix(float3(.67,.38,.14),float3(1.,.91,.72),pow(seed,.69));
if(seed<.018)quartz=float3(.19,.14,.097);
if(seed>.97)quartz=float3(.995,.985,.94);
if(seed>.22&&seed<.26)quartz=float3(.71,.36,.10);
float3 sunDir=normalize(float3(-.91,.36+.14*t,.41));
float grainLight=max(0.,dot(base,sunDir));
float sparkle=pow(max(0.,dot(base,normalize(sunDir+float3(0,0,1)))),58.);
float occ=0.,cast=0.;
for(int j=0;j<12;j++){
float a=j*2.39996,rad=(.00072+.00033*float(j))/max(.000001,m2.w)*20.;
int2 at=int2(id)+int2(round(float2(cos(a),sin(a))*rad));
at=clamp(at,int2(800,218),int2(1517,915));
float diff=data[(at.x+at.y*1920)*2+1].z-m2.z;
occ+=smoothstep(.00018,.003,diff);
int2 sun=clamp(int2(id)+int2(round(float2(sunDir.x,-sunDir.y)*rad)),int2(800,218),int2(1517,915));
cast+=smoothstep(.00022,.0018,data[(sun.x+sun.y*1920)*2+1].z-m2.z-rad*m2.w*.034);
}
quartz=mix(quartz,texColor.sample(s,hit,level(lod)).rgb,.095);
float transmission=.15+.16*pow(1.-base.z,2.);
float direct=(.3+.72*grainLight)*(1.-.057*cast);
rgb=quartz*(.37+transmission+direct*(.19+.94*sun))*(1.-.038*occ);
rgb*=float3(1.,.89+.13*sun,.76+.24*sun);
rgb+=sparkle*(.23+1.25*sun)*(1.-.06*cast)+.07*(detail(m.xy*38.)-.5);
}
if(mid&&!swatch&&kind==5){
float2 q=m.xy;
float fine=detail(q*14.),coarse=detail(q*1.36), fleck=detail(q*6.5);
float2 cell=q*.82;float hole=0.,lip=0.;
for(int iy=-1;iy<=1;iy++)for(int ix=-1;ix<=1;ix++){
float2 c=floor(cell)+float2(ix,iy);float rnd=hashDetail(c);
float d=length((cell-c-float2(hashDetail(c+27.),hashDetail(c+8.)))*float2(1.,1.38));
float r=.014+.119*pow(rnd,18.);
hole=max(hole,1.-smoothstep(.52*r,r+.009,d));lip=max(lip,1.-smoothstep(.0,.019,abs(d-r)));}
float3 tint=mix(float3(.49,.49,.48),float3(.79,.70,.61),detail(q*.19));
tint=mix(tint,pigment,.27);
float pebble=.88+.21*coarse+.38*(fine-.5)+.19*(fleck-.5)+.37*(detail(q*32.)-.5);
pebble+=.24*smoothstep(.76,.91,fleck)-.18*smoothstep(.71,.86,fine);
float lambert=max(0.,dot(base,normalize(float3(-.53,.72,.64))));
rgb=tint*pebble*(.31+.75*sqrt(lambert)+.08*base.z)*(1.-.84*hole+.10*lip);
}
if(mid&&!swatch&&kind==7){
float2 q=m.xy;
float2 uvq=q/float2(74.,58.)*2.-1.;
float x=uvq.x,y=uvq.y;
float fold=cos(y*9.+x*2.8+1.6*sin(x*3.3-y));
float sx=.106*fold*(2.8+5.28*cos(x*3.3-y))+.122*sin(14.*y-2.*x)-.18*sin(6.*x+y*2.);
float sy=(.106*fold*(9.-1.6*cos(x*3.3-y))-.854*sin(14.*y-2.*x)-.06*sin(6.*x+y*2.))/.87;
float2 st=float2(q.x*1.68+.055*sin(q.y*1.66)+.05*detail(q*.7),q.y*3.7+.1*detail(q*1.2));
float u=fract(st.x)-.5;
float yarn=st.y-.91*abs(u);
float rib=cos(6.283*u),loop=cos(yarn*6.283);
float fiber=detail(q*float2(46.,22.));
float3 NN=normalize(float3(-sx+.43*sin(6.283*u)+.11*sign(u)*sin(yarn*6.283),-sy+.073*sin(6.283*yarn),1.));
float lit=max(0.,dot(NN,normalize(float3(-.46,.78,.56))));
float fabric=.83+.155*rib+.033*loop+.23*(fiber-.5)+.045*sin(39.*u+6.*yarn);
float3 dye=mix(pigment,float3(.76,.52,.326),.65);
rgb=dye*fabric*(.47+.82*lit)+.085*pow(1.-NN.z,2.)+smoothstep(.84,.98,fiber)*.16;
}
if(mid&&!swatch&&kind==10){
float2 q=m.xy;
float grain=detail(q*3.2)*.57+.43*detail(q*9.1);
float occ=0.,nearby=0.;
float pitch=.65+.56*t;
for(int j=0;j<16;j++){
float angle=2.39996*j;
int2 delta=int2(round((.42+.18*j)*float2(cos(angle),sin(angle)*.65)/m2.w));
int2 loc=clamp(int2(id)+delta,int2(800,218),int2(1517,915));
float dz=(data[(loc.x+1920*loc.y)*2+1].z-m2.z+float(delta.y)*m2.w*.005*tan(pitch))*cos(pitch);
occ+=smoothstep(.00013,.0024,dz);nearby+=smoothstep(.001,.004,dz);}
float seed=max(.0,-m2.y);
float3 n=normalize(base+float3((grain-.5)*.45,.25*(detail(q*5.7)-.5),0.));
float3 light=normalize(float3(-.46+.41*t,.85,.39));
float3 eye=float3(0,-sin(pitch),cos(pitch));
float3 hv=normalize(eye+light);
float wet=pow(max(0.,dot(n,hv)),64.);
float spark=pow(max(0.,dot(n,normalize(float3(.27,.18,1.)))),145.)*smoothstep(.52,.85,grain);
float oc=clamp(1.-occ*.047-nearby*.016,.14,1.);
float3 asphalt=mix(float3(.15,.164,.183),pigment,.3);
float3 stone=asphalt*(.68+.55*seed+.48*(grain-.5))*(.58+.69*max(0.,dot(n,light)));
float3 sky=float3(.24,.30,.404)*(.15+.94*wet+.36*n.z);
rgb=(m2.y<0?(stone+sky+float3(.99,.81,.64)*spark):asphalt*.52)*oc;
}

if(left)rgb=mix(float3(.61,.95,.81),mix(float3(.12,.14,.14),texColor.sample(s,pos,level(lod)).rgb,.47)*(.5+.6*base.z),smoothstep(.24,1.22,m2.y));
if(swatch)rgb=row==0?pigment:(row==1?.5+.5*localN:float3(.5+.5*lo/b));
}
if(id.y==158||id.y==946)rgb=float3(.19,.23,.22);
if(id.x>=52&&id.x<66&&id.y>=43&&id.y<57)rgb=float3(.78,.95,.49);
float4 txt=float4(text[id.y*1920+id.x])/255.;rgb=rgb*(1.-txt.a)+txt.rgb;
if(id.y>=1034&&id.y<1037&&id.x>=76&&id.x<1844){uint k=(id.x-76)/104;if((id.x-76)%104<96)rgb=mix(rgb,(float(k)<=p[2].x?float3(.74,.93,.58):float3(.68)),(float(k)<=p[2].x?.95:.33));}
out[id.y*1920+id.x]=uchar4(float4(saturate(rgb),1)*255.);
}
kernel void focus(device uchar4* out [[buffer(0)]],device const uchar4* input [[buffer(1)]],constant float4* p [[buffer(2)]],uint2 id [[thread_position_in_grid]]){
uint i=id.x+1920*id.y;
float t=p[0].w;
float radius=(p[2].x==10?12.:p[2].x==7?8.:p[2].x==4?10.:3.5)*smoothstep(.32,.92,t)*smoothstep(.11,1.,abs((float(id.y)-568.+.12*(float(id.x)-1159.))/348.));
if(id.x<800||id.x>=1518||id.y<218||id.y>=916||radius<.7){out[i]=input[i];return;}
float3 sum=float3(0.);
for(int j=0;j<48;j++){float a=2.399963*float(j);int2 xy=clamp(int2(id)+int2(round(float2(cos(a),sin(a))*sqrt((j+.5)/48.)*radius)),int2(800,218),int2(1517,915));float3 v=float3(input[xy.x+xy.y*1920].rgb);sum+=v*v;}
out[i]=uchar4(float4(sqrt(sum/48.),255.));}
)MSL";
auto lib=[d newLibraryWithSource:[NSString stringWithUTF8String:src] options:nil error:&err];if(!lib){NSLog(@"%@",err);return 1;}auto pipeline=[d newComputePipelineStateWithFunction:[lib newFunctionWithName:@"draw"] error:&err];if(!pipeline)return 2;
auto lens=[d newComputePipelineStateWithFunction:[lib newFunctionWithName:@"focus"] error:&err];auto finalFrame=[d newBufferWithLength:W*H*4 options:MTLResourceStorageModeShared];auto out=[d newBufferWithLength:W*H*4 options:MTLResourceStorageModeShared];auto rasterData=[d newBufferWithLength:W*H*sizeof(Sample) options:MTLResourceStorageModeShared];auto overlay=[d newBufferWithLength:W*H*4 options:MTLResourceStorageModeShared];
const char*names[]={"Leaf","Grass blade","Bark","Wood   /   Weathered board","Sand","Stone   /   River pebble","Brushed metal","Fabric   /   Rib knit","Concrete","Brick","Asphalt","Plaster","Leather","Cork","Paper","Rubber","Wood   /   Tabletop"};
float palette[][4]={{.39,.58,.16,.03},{.43,.67,.22,.03},{.47,.34,.23,.02},{.68,.46,.29,.03},{.81,.68,.48,.04},{.55,.56,.54,.04},{.67,.70,.74,.36},{.33,.50,.53,.04},{.60,.59,.56,.03},{.65,.34,.24,.02},{.32,.32,.33,.06},{.81,.77,.71,.03},{.49,.30,.21,.08},{.71,.51,.32,.03},{.87,.83,.73,.01},{.28,.29,.30,.08}};
FILE*cat=fopen("catalog.txt","r");char key[120];float p[12]={};int k=0;
while(k<17&&fscanf(cat,"%119s%f%f%f",key,p,p+1,p+2)==4){@autoreleasepool{
memset(overlay.contents,0,W*H*4);auto cs=CGColorSpaceCreateDeviceRGB();auto ctx=CGBitmapContextCreate(overlay.contents,W,H,8,W*4,cs,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
model(k);
const char* objects[]={"Leaf lamina","Blade","Tree trunk","Timber board","Wind-shaped sand","River pebble","Metal can","Draped cloth","Concrete block","Clay brick","Road segment","Plaster vase","Leather cover","Bottle stopper","Curled sheet","Rubber ring","Wood tabletop"};
label(ctx,@"AIVERSE    /    RENDERING LAB",82,60,24,true);
label(ctx,[NSString stringWithFormat:@"MACRO       %02d   /   17",k+1],1580,61,27,true);
label(ctx,[NSString stringWithUTF8String:names[k]],49,132,60,true);
label(ctx,@"01    BASE MESH",52,199,24,true);label(ctx,@"02    FINAL RENDER",800,199,24,true);label(ctx,@"03    MATERIAL MAPS",1550,199,24,true);
label(ctx,@"Base color",1742,301,23,true);label(ctx,@"Normal",1742,533,23,true);label(ctx,@"Height",1742,765,23,true);
label(ctx,@"256 × 256",1742,335,21,false);label(ctx,@"256 × 256",1742,567,21,false);label(ctx,@"256 × 256",1742,799,21,false);
label(ctx,[NSString stringWithFormat:@"%lu triangles",(unsigned long)mesh.size()],52,1002,27,true);
label(ctx,[NSString stringWithUTF8String:objects[k]],800,1002,30,true);
label(ctx,[NSString stringWithFormat:@"Tile   %.0f × %.0f mm",p[0],p[1]],1550,1002,26,false);
CGContextRelease(ctx);CGColorSpaceRelease(cs);
std::vector<float>map(256*256);auto f=fopen([[NSString stringWithFormat:@"%s.bin",key]fileSystemRepresentation],"rb");if(!f||fread(map.data(),4,map.size(),f)!=map.size())return 3;fclose(f);
std::vector<unsigned char> col(256*256*4),norm(col.size());maps(k,map,col,norm,p,palette[k==16?3:k]);scans(k,map,col,norm,p[2]);if(k==7||k==5||k==10)for(int j=0;j<256*256;j++){
float luminance=(col[4*j]+col[4*j+1]+col[4*j+2])/765.f;
V tone=k==7?V{.78f,.55f,.35f}:k==5?V{.69f,.659f,.61f}:V{.23f,.254f,.29f};
for(int c=0;c<3;c++)col[4*j+c]=std::clamp(tone[c]*(.68f+.65f*luminance),0.f,1.f)*255;
}auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR32Float width:256 height:256 mipmapped:YES];desc.storageMode=MTLStorageModeShared;auto tex=[d newTextureWithDescriptor:desc];[tex replaceRegion:MTLRegionMake2D(0,0,256,256) mipmapLevel:0 withBytes:map.data() bytesPerRow:1024];desc.pixelFormat=MTLPixelFormatRGBA8Unorm;
auto color=[d newTextureWithDescriptor:desc];auto normal=[d newTextureWithDescriptor:desc];
[color replaceRegion:MTLRegionMake2D(0,0,256,256) mipmapLevel:0 withBytes:col.data() bytesPerRow:1024];
[normal replaceRegion:MTLRegionMake2D(0,0,256,256) mipmapLevel:0 withBytes:norm.data() bytesPerRow:1024];
auto gen=[q commandBuffer];auto blit=[gen blitCommandEncoder];[blit generateMipmapsForTexture:tex];[blit generateMipmapsForTexture:color];[blit generateMipmapsForTexture:normal];[blit endEncoding];[gen commit];[gen waitUntilCompleted];memcpy(p+4,palette[k==16?3:k],16);p[8]=k;if(k==16){p[4]=.58;p[5]=.34;p[6]=.175;p[7]=.12;}
for(int i=0;i<frames;i++){@autoreleasepool{p[3]=frames==1?.94f:(float)i/(frames-1);
memset(rasterData.contents,0,W*H*sizeof(Sample));raster((Sample*)rasterData.contents,k,p[3]);if(k==10) road((Sample*)rasterData.contents,p[3]);if(k==4) grains((Sample*)rasterData.contents,p[3]);auto cmd=[q commandBuffer];auto enc=[cmd computeCommandEncoder];[enc setComputePipelineState:pipeline];[enc setBuffer:rasterData offset:0 atIndex:3];[enc setBuffer:out offset:0 atIndex:0];[enc setBuffer:overlay offset:0 atIndex:1];[enc setBytes:p length:sizeof(p) atIndex:2];[enc setTexture:tex atIndex:0];[enc setTexture:color atIndex:1];[enc setTexture:normal atIndex:2];[enc dispatchThreads:MTLSizeMake(W,H,1) threadsPerThreadgroup:MTLSizeMake(16,16,1)];[enc endEncoding];auto fx=[cmd computeCommandEncoder];[fx setComputePipelineState:lens];[fx setBuffer:finalFrame offset:0 atIndex:0];[fx setBuffer:out offset:0 atIndex:1];[fx setBytes:p length:sizeof(p) atIndex:2];[fx dispatchThreads:MTLSizeMake(W,H,1) threadsPerThreadgroup:MTLSizeMake(16,16,1)];[fx endEncoding];[cmd commit];[cmd waitUntilCompleted];if(cmd.error){NSLog(@"%@",cmd.error);return 5;}if(fwrite(finalFrame.contents,1,W*H*4,stdout)!=W*H*4)return 6;}}
fprintf(stderr,"%02d %s\n",k+1,key);k++;}}return k==17?0:4;}}
