#include <thread>
#include "mock.h"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <memory>
#include <chrono>
#include <algorithm>
using std::string;
std::vector<string> mockLog; bool mockLogging=false; int mockErrors=0; int mockLatency=1; bool mockFail=false;
struct Obj;
struct Obj {
  uint64_t magic=0xfeedbeef; string cls; int rc=1; bool dead=false; bool permanent=false; int number;
  std::map<string,int64_t> num; std::map<string,Obj*> obj; std::vector<uint8_t> bytes; std::vector<Obj*> items; std::map<int64_t,Obj*> at;
  std::map<std::pair<int,int>,std::vector<uint8_t>> pix; string text;
  std::vector<std::function<void()>> work; std::vector<Obj*> keeps; bool open=false; Obj* cmd=nullptr; bool pipe=false;
};
static std::vector<Obj*> all; static std::map<string,Obj*> classes; static std::vector<Obj*> pool; static std::vector<Obj*> inflight; static double clockNow=1000;
static void err(const char* f,...){va_list a;va_start(a,f);char b[600];vsnprintf(b,sizeof b,f,a);va_end(a);if(++mockErrors<60)fprintf(stderr,"MOCK ERROR: %s\n",b);mockLog.push_back(string("ERROR ")+b);}
extern "C" void* _NSConcreteMallocBlock[32];
static bool isBlock(void*o){return o&&*(void**)o==(void*)_NSConcreteMallocBlock;}
static Obj* make(const string& c){auto*o=new Obj;o->cls=c;o->number=int(all.size());all.push_back(o);return o;}
static Obj* live(void*p,const char*what){if(!p)return nullptr;auto*o=(Obj*)p;if(o->magic!=0xfeedbeef){err("not an object for %s",what);abort();}if(o->dead)err("dead %s#%d used by %s",o->cls.c_str(),o->number,what);return o;}
static Obj* keep(Obj*o){if(isBlock(o))return o;if(o)o->rc++;return o;}
static void drop(Obj*o){if(isBlock(o))return;if(!o||o->permanent)return;if(o->dead){err("%s#%d released too often",o->cls.c_str(),o->number);return;}if(--o->rc==0){o->dead=true;if(o->open)err("%s#%d freed without endEncoding",o->cls.c_str(),o->number);
  for(auto&[k,v]:o->obj)drop(v);for(auto*v:o->items)drop(v);for(auto&[k,v]:o->at)drop(v);for(auto*v:o->keeps)drop(v);o->keeps.clear();o->bytes.assign(o->bytes.size(),0xdd);}}
static Obj* later(Obj*o){if(o)pool.push_back(o);return o;}
static Obj* str(const string&s){auto*o=make("NSString");o->text=s;return o;}
static Obj* prop(Obj*o,const string&k,const char*cls){auto&v=o->obj[k];if(!v)v=make(cls);return v;}
static int bpp(int64_t f){switch(f){case 10:return 1;case 25:case 30:return 2;case 115:return 8;case 125:return 16;case 105:return 8;default:return 4;}}
static std::vector<uint8_t>& pixels(Obj*t,int slice,int level){Obj*b=t;while(b->obj.count("parent")){level+=int(b->num["level0"]);slice+=int(b->num["slice0"]);b=b->obj["parent"];}
  auto&v=b->pix[{slice,level}];size_t w=std::max<int64_t>(1,b->num["width"]>>level),h=std::max<int64_t>(1,b->num["height"]>>level),d=std::max<int64_t>(1,b->num["depth"]>>level);if(v.empty())v.resize(w*h*d*bpp(b->num["pixelFormat"]));return v;}
static void finishOne(Obj*c){c->num["status"]=mockFail?5:4;c->num["GPUStartTime"]=V(clockNow).i;clockNow+=0.002;c->num["GPUEndTime"]=V(clockNow).i;for(auto*k:c->keeps)drop(k);c->keeps.clear();drop(c);}
static void settle(size_t left){while(inflight.size()>left){Obj*c=inflight.front();inflight.erase(inflight.begin());for(auto&w:c->work)w();c->work.clear();finishOne(c);}}
static bool starts(const string&s,const char*p){return s.rfind(p,0)==0;}
static const std::map<string,std::set<string>> kinds={
 {"R",{"setRenderPipelineState:","setDepthStencilState:","setCullMode:","setFrontFacingWinding:","setViewport:","setScissorRect:","setDepthBias:slopeScale:clamp:","setVertexBuffer:offset:atIndex:","setFragmentBuffer:offset:atIndex:","setVertexBytes:length:atIndex:","setFragmentBytes:length:atIndex:","setVertexTexture:atIndex:","setFragmentTexture:atIndex:","setVertexSamplerState:atIndex:","setFragmentSamplerState:atIndex:","drawPrimitives:vertexStart:vertexCount:","drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:","drawIndexedPrimitives:indexType:indexBuffer:indexBufferOffset:indirectBuffer:indirectBufferOffset:","useResource:usage:stages:","setMeshBuffer:offset:atIndex:","setMeshBytes:length:atIndex:","drawMeshThreadgroups:threadsPerObjectThreadgroup:threadsPerMeshThreadgroup:","executeCommandsInBuffer:withRange:","executeCommandsInBuffer:indirectBuffer:indirectBufferOffset:","useResource:usage:"}},
 {"B",{"copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:","copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toBuffer:destinationOffset:destinationBytesPerRow:destinationBytesPerImage:","copyFromBuffer:sourceOffset:sourceBytesPerRow:sourceBytesPerImage:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:","copyFromTexture:sourceSlice:sourceLevel:sourceOrigin:sourceSize:toTexture:destinationSlice:destinationLevel:destinationOrigin:","generateMipmapsForTexture:","fillBuffer:range:value:"}},
 {"C",{"setComputePipelineState:","setBuffer:offset:atIndex:","setTexture:atIndex:","setBytes:length:atIndex:","dispatchThreadgroups:threadsPerThreadgroup:","dispatchThreadgroupsWithIndirectBuffer:indirectBufferOffset:threadsPerThreadgroup:","memoryBarrierWithScope:","useResource:usage:","setAccelerationStructure:atBufferIndex:"}},
 {"A",{"buildAccelerationStructure:descriptor:scratchBuffer:scratchBufferOffset:","refitAccelerationStructure:descriptor:destination:scratchBuffer:scratchBufferOffset:","writeCompactedAccelerationStructureSize:toBuffer:offset:","copyAndCompactAccelerationStructure:toAccelerationStructure:"}},
 {"J",{"setBuffer:offset:atIndex:","setTexture:atIndex:","setArgumentBuffer:offset:","encodedLength","setIndirectCommandBuffer:atIndex:","setSamplerState:atIndex:","setAccelerationStructure:atBufferIndex:"}},
 {"I",{"setVertexBuffer:offset:atIndex:","setFragmentBuffer:offset:atIndex:","setRenderPipelineState:","drawIndexedPrimitives:indexCount:indexType:indexBuffer:indexBufferOffset:instanceCount:baseVertex:baseInstance:","reset"}}};
static const std::map<string,string> encoders={{"MTLRenderCommandEncoder","R"},{"MTLBlitCommandEncoder","B"},{"MTLComputeCommandEncoder","C"},{"MTLAccelerationStructureCommandEncoder","A"},{"MTLArgumentEncoder","J"},{"MTLIndirectRenderCommand","I"}};
static Obj* encoder(Obj*cmd,const char*cls){if(cmd->num["status"]!=0)err("encoder on a committed command buffer");if(cmd->obj.count("enc")&&cmd->obj["enc"]&&cmd->obj["enc"]->open)err("%s while %s is open",cls,cmd->obj["enc"]->cls.c_str());
  auto*e=make(cls);e->open=true;e->cmd=cmd;drop(cmd->obj["enc"]);cmd->obj["enc"]=keep(e);return later(e);}
static void range(Obj*b,int64_t at,int64_t n,const char*w){if(!b){err("%s: nil buffer",w);return;}if(at<0||n<0||at+n>int64_t(b->bytes.size()))err("%s: %ld+%ld outside buffer of %zu",w,(long)at,(long)n,b->bytes.size());}
static string show(const char*sel,const char*types,const std::vector<int64_t>&a){string s=sel;for(size_t i=0;types[i];++i){char b[80];if(types[i]=='o'){auto*o=(Obj*)a[i];if(o)snprintf(b,sizeof b," %s#%d",o->cls.c_str(),o->number);else snprintf(b,sizeof b," nil");}else if(types[i]=='d')snprintf(b,sizeof b," %g",D(a[i]));else if(types[i]=='p')snprintf(b,sizeof b," %s",a[i]?"ptr":"null");else snprintf(b,sizeof b," %ld",(long)a[i]);s+=b;}return s;}
static Obj* descriptorTexture(Obj*d){auto*t=make("MTLTexture");t->num=d->num;auto def=[&](const char*k,int64_t v){if(!t->num.count(k))t->num[k]=v;};def("pixelFormat",70);def("textureType",2);def("width",1);def("height",1);def("depth",1);def("arrayLength",1);def("mipmapLevelCount",1);def("sampleCount",1);return t;}
static std::set<string> warned;
int64_t dispatch(void* p,const char* sel,const char* types,std::initializer_list<V> args,const char* res){
  std::vector<int64_t> a;for(auto&v:args)a.push_back(v.i);
  auto*o=live(p,sel);for(size_t i=0;types[i];++i)if(types[i]=='o')live((void*)a[i],sel);
  string s=sel;
  if(!o){if(warned.insert(s).second)fprintf(stderr,"mock: %s to nil\n",sel);return 0;}
  if(mockLogging)mockLog.push_back(o->cls+"#"+std::to_string(o->number)+" "+show(sel,types,a));
  auto O=[&](size_t i){return (Obj*)a[i];};auto R=[&](Obj*x){return int64_t(x);};
  auto ek=encoders.find(o->cls);Obj*cmd=o->cmd;
  if(ek!=encoders.end()){
    bool common=s=="endEncoding"||s=="setLabel:"||s=="pushDebugGroup:"||s=="popDebugGroup"||starts(s,"sampleCounters");
    if(!common&&!kinds.at(ek->second).count(s))err("%s does not know %s",o->cls.c_str(),sel);
    if(cmd&&!o->open)err("%s after endEncoding of %s#%d",sel,o->cls.c_str(),o->number);
    if(cmd)for(size_t i=0;types[i];++i)if(types[i]=='o'&&O(i))cmd->keeps.push_back(keep(O(i)));
  }
  // device
  if(s=="newBufferWithLength:options:"){if(a[0]<=0||a[0]>(int64_t(1)<<31)){err("newBufferWithLength %ld",(long)a[0]);return 0;}auto*b=make("MTLBuffer");b->bytes.resize(a[0]);b->num["options"]=a[1];return R(b);}
  if(s=="newBufferWithBytes:length:options:"){if(a[1]<=0||!a[0]){err("newBufferWithBytes %ld",(long)a[1]);return 0;}auto*b=make("MTLBuffer");b->bytes.assign((uint8_t*)a[0],(uint8_t*)a[0]+a[1]);b->num["options"]=a[2];return R(b);}
  if(s=="newCommandQueue")return R(make("MTLCommandQueue"));
  if(s=="newTextureWithDescriptor:"){auto*d=O(0);if(d->num["width"]<1||d->num["height"]<1)err("texture without size");return R(descriptorTexture(d));}
  if(s=="newSamplerStateWithDescriptor:")return R(make("MTLSamplerState"));
  if(s=="newDepthStencilStateWithDescriptor:")return R(make("MTLDepthStencilState"));
  if(s=="newLibraryWithSource:options:error:"){if(O(0)->text.find("#error")!=string::npos){auto*e=make("NSError");e->text="mock compile error";*(Obj**)a[2]=later(e);return 0;}auto*l=make("MTLLibrary");l->text=O(0)->text;return R(l);}
  if(s=="newFunctionWithName:"){if(o->text.find(O(0)->text)==string::npos)return 0;auto*f=make("MTLFunction");f->text=O(0)->text;return R(f);}
  if(s=="newComputePipelineStateWithFunction:error:"){if(!a[0])err("compute state of nil");return R(make("MTLComputePipelineState"));}
  if(s=="newRenderPipelineStateWithDescriptor:options:reflection:error:"){if(!O(0)->obj["vertexFunction"])err("pipeline without vertexFunction");auto*st=make("MTLRenderPipelineState");st->num=O(0)->num;return R(st);}
  if(s=="newRenderPipelineStateWithMeshDescriptor:options:reflection:error:")return R(make("MTLRenderPipelineState"));
  if(s=="newArgumentEncoderWithBufferIndex:"){auto*e=make("MTLArgumentEncoder");return R(e);}
  if(s=="supportsTextureSampleCount:")return a[0]==1||a[0]==2||a[0]==4;
  if(s=="supportsFamily:")return getenv("MOCK_FAMILY")?a[0]<=atoi(getenv("MOCK_FAMILY")):1;
  if(s=="supportsBCTextureCompression"||s=="supportsRaytracing")return 1;
  if(s=="argumentBuffersSupport")return 1;
  if(s=="name")return R(later(str(o->text.empty()?"Mock GPU":o->text)));
  if(s=="respondsToSelector:")return 1;
  if(s=="maxTotalThreadsPerThreadgroup")return 1024;
  if(s=="isLowPower"||s=="isHeadless"||s=="isRemovable")return o->num[s];
  if(s=="recommendedMaxWorkingSetSize")return int64_t(8)<<30;
  if(s=="supportsCounterSampling:")return 1;
  if(s=="counterSets"){auto*l=make("NSArray");auto*c=make("MTLCounterSet");c->text="timestamp";l->items={c};return R(later(l));}
  if(s=="sampleTimestamps:gpuTimestamp:"){clockNow+=0.0001;*(uint64_t*)a[0]=uint64_t(clockNow*1e9);*(uint64_t*)a[1]=uint64_t(clockNow*1e9);return 0;}
  if(s=="newCounterSampleBufferWithDescriptor:error:"){auto*b=make("MTLCounterSampleBuffer");b->num=O(0)->num;b->bytes.resize(8*o->num["x"]+8*O(0)->num["sampleCount"]);for(size_t i=0;i<b->bytes.size()/8;++i)((uint64_t*)b->bytes.data())[i]=uint64_t(clockNow*1e9)+i*1000000;return R(b);}
  if(s=="resolveCounterRange:"){auto*d=make("NSData");if((a[0]+a[1])*8>int64_t(o->bytes.size()))err("resolve outside samples");else d->bytes.assign(o->bytes.begin()+a[0]*8,o->bytes.begin()+(a[0]+a[1])*8);return R(later(d));}
  if(s=="bytes")return int64_t(o->bytes.data());
  if(s=="newAccelerationStructureWithSize:"){if(a[0]<=0)err("accel of %ld bytes",(long)a[0]);auto*b=make("MTLAccelerationStructure");b->num["size"]=a[0];return R(b);}
  if(s=="newIndirectCommandBufferWithDescriptor:maxCommandCount:options:"){auto*b=make("MTLIndirectCommandBuffer");b->num["size"]=a[1];return R(b);}
  // objects
  if(s=="localizedDescription")return R(later(str(o->text)));
  if(s=="contents"){if(o->num["options"]&0x20)err("contents of a private buffer");return int64_t(o->bytes.data());}
  if(s=="length")return int64_t(o->bytes.size());
  if(s=="gpuAddress")return int64_t(o->bytes.data());
  if(s=="gpuResourceID")return 0x1000+o->number;
  if(s=="objectAtIndexedSubscript:"){auto&v=o->at[a[0]];if(!v)v=make(o->cls.substr(0,o->cls.size()-5));return R(v);}
  if(s=="count")return int64_t(o->items.size());
  if(s=="objectAtIndex:")return a[0]<int64_t(o->items.size())?R(o->items[a[0]]):(err("objectAtIndex"),0);
  if(s=="addObject:"){o->items.push_back(keep(O(0)));return 0;}
  if(s=="isEqual:")return o==O(0)||(o->cls==O(0)->cls&&o->text==O(0)->text);
  if(s=="encodedLength")return 256;
  if(s=="size")return o->num["size"];
  // commands
  if(s=="commandBuffer"){auto*c=make("MTLCommandBuffer");return R(later(c));}
  if(s=="commit"){if(o->num["status"]!=0)err("commit twice");if(o->obj.count("enc")&&o->obj["enc"]&&o->obj["enc"]->open)err("commit with open %s",o->obj["enc"]->cls.c_str());o->num["status"]=2;inflight.push_back(keep(o));settle(size_t(mockLatency));return 0;}
  if(s=="status"){if(o->num["status"]==2&&++o->num["polls"]>3){auto it=std::find(inflight.begin(),inflight.end(),o);if(it!=inflight.end())settle(inflight.size()-size_t(it-inflight.begin())-1);}return o->num["status"];}
  if(s=="error"){if(o->num["status"]!=5)return 0;auto*e=make("NSError");e->text="mock GPU error";return R(later(e));}
  if(s=="GPUStartTime"||s=="GPUEndTime")return o->num[s];
  if(s=="presentDrawable:"){if(!a[0])err("present nil");else if(O(0)->num["presented"]++)err("presented twice");return 0;}
  if(s=="blitCommandEncoder"||s=="blitCommandEncoderWithDescriptor:")return R(encoder(o,"MTLBlitCommandEncoder"));
  if(s=="computeCommandEncoder"||s=="computeCommandEncoderWithDescriptor:")return R(encoder(o,"MTLComputeCommandEncoder"));
  if(s=="accelerationStructureCommandEncoder")return R(encoder(o,"MTLAccelerationStructureCommandEncoder"));
  if(s=="renderCommandEncoderWithDescriptor:"){auto*d=O(0);if(!d)err("nil pass");bool any=false;string about;if(d->obj["colorAttachments"])for(auto&[k,v]:d->obj["colorAttachments"]->at)if(v->obj["texture"]){any=true;v->obj["texture"]->num["drawn"]=1;about+=" c"+std::to_string(k)+"="+std::to_string(v->obj["texture"]->number)+" load"+std::to_string(v->num["loadAction"])+" store"+std::to_string(v->num["storeAction"]);}
     if(auto*x=d->obj["depthAttachment"])if(x->obj["texture"]){any=true;about+=" d="+std::to_string(x->obj["texture"]->number)+" load"+std::to_string(x->num["loadAction"])+" store"+std::to_string(x->num["storeAction"]);}
     if(!any)err("pass without attachments");if(mockLogging)mockLog.push_back("   pass"+about);return R(encoder(o,"MTLRenderCommandEncoder"));}
  if(s=="endEncoding"){o->open=false;return 0;}
  if(s=="copyFromBuffer:sourceOffset:toBuffer:destinationOffset:size:"){range(O(0),a[1],a[4],sel);range(O(2),a[3],a[4],sel);auto*f=O(0);auto*t=O(2);if(f&&t)cmd->work.push_back([=]{if(a[1]+a[4]<=int64_t(f->bytes.size())&&a[3]+a[4]<=int64_t(t->bytes.size()))memmove(t->bytes.data()+a[3],f->bytes.data()+a[1],size_t(a[4]));});return 0;}
  if(s=="fillBuffer:range:value:"){range(O(0),a[1],a[2],sel);auto*f=O(0);cmd->work.push_back([=]{memset(f->bytes.data()+a[1],int(a[3]),size_t(a[2]));});return 0;}
  if(starts(s,"copyFromTexture:")&&s.find("toBuffer")!=string::npos){auto*t=O(0);auto*b=O(9);int bp=bpp(t->num["pixelFormat"]);int64_t w=a[6],h=a[7];if(a[3]+w>std::max<int64_t>(1,t->num["width"]>>a[2])||a[4]+h>std::max<int64_t>(1,t->num["height"]>>a[2]))err("copy from outside the texture");if(t->num["framebufferOnly"])err("copy of a framebufferOnly texture");range(b,a[10],a[11]*(h-1)+w*bp,sel);if(a[11]<w*bp)err("row too short");
     cmd->work.push_back([=]{auto&v=pixels(t,int(a[1]),int(a[2]));int64_t tw=std::max<int64_t>(1,t->num["width"]>>a[2]);for(int64_t y=0;y<h;++y)memcpy(b->bytes.data()+a[10]+y*a[11],v.data()+((a[4]+y)*tw+a[3])*bp,size_t(w*bp));});return 0;}
  if(starts(s,"copyFromBuffer:")&&s.find("toTexture")!=string::npos){auto*b=O(0);auto*t=O(7);int bp=bpp(t->num["pixelFormat"]);int64_t w=a[4],h=a[5];range(b,a[1],a[2]*(h-1)+w*bp,sel);cmd->work.push_back([=]{auto&v=pixels(t,int(a[8]),int(a[9]));int64_t tw=std::max<int64_t>(1,t->num["width"]>>a[9]);for(int64_t y=0;y<h;++y)memcpy(v.data()+((a[11]+y)*tw+a[10])*bp,b->bytes.data()+a[1]+y*a[2],size_t(w*bp));});return 0;}
  if(starts(s,"copyFromTexture:")){auto*f=O(0);auto*t=O(9);if(!t)err("copy to nil");else cmd->work.push_back([=]{pixels(t,int(a[10]),int(a[11]))=pixels(f,int(a[1]),int(a[2]));});return 0;}
  if(s=="generateMipmapsForTexture:"){if(O(0)->num["mipmapLevelCount"]<2)err("mips of one level");return 0;}
  if(starts(s,"replaceRegion:")){bool sl=s.find("slice")!=string::npos;int64_t slice=sl?a[7]:0;int64_t ptr=a[sl?8:7],row=a[sl?9:8];int64_t f=o->num["pixelFormat"];if(!ptr){err("replace from null");return 0;}if(o->num["storageMode"]==2)err("replaceRegion of a private texture");int64_t tw=std::max<int64_t>(1,o->num["width"]>>a[6]),th=std::max<int64_t>(1,o->num["height"]>>a[6]);if((f<130&&f!=0)){if(a[0]+a[3]>tw||a[1]+a[4]>th||a[3]<1||a[4]<1){err("replace outside: %ld %ld %ld %ld of %ld %ld",(long)a[0],(long)a[1],(long)a[3],(long)a[4],(long)tw,(long)th);return 0;}int bp=bpp(f);if(row<a[3]*bp&&o->num["textureType"]!=0)err("replace: row %ld too short",(long)row);auto&v=pixels(o,int(slice),int(a[6]));for(int64_t y=0;y<a[4];++y)memcpy(v.data()+((a[2]*th+a[1]+y)*tw+a[0])*bp,(void*)(ptr+y*row),size_t(a[3]*bp));}return 0;}
  if(starts(s,"newTextureViewWithPixelFormat")){auto*t=make("MTLTexture");t->num=o->num;t->num["pixelFormat"]=a[0];t->num["textureType"]=a[1];t->num["level0"]=a[2];t->num["mipmapLevelCount"]=a[3];t->num["slice0"]=a[4];t->num["arrayLength"]=a[5];t->num["width"]=std::max<int64_t>(1,o->num["width"]>>a[2]);t->num["height"]=std::max<int64_t>(1,o->num["height"]>>a[2]);t->obj["parent"]=keep(o);if(a[2]+a[3]>o->num["mipmapLevelCount"])err("view levels outside");return R(t);}
  // render
  if(s=="setRenderPipelineState:"||s=="setComputePipelineState:"){if(!a[0])err("%s nil",sel);o->pipe=true;return 0;}
  if(starts(s,"draw")&&ek!=encoders.end()){if(!o->pipe&&cmd)err("draw without pipeline");if(s.find("indexCount")!=string::npos){range(O(3),a[4],a[1]*(a[2]?4:2),sel);if(!a[1]||!a[5])err("empty draw");}if(s.find("indirectBuffer")!=string::npos){range(O(4),a[5],20,sel);range(O(2),a[3],4,sel);}return 0;}
  if(starts(s,"dispatch")){if(!o->pipe)err("dispatch without pipeline");for(size_t i=s[8]=='T'&&s.find("Indirect")!=string::npos?2:0;i<a.size();++i)if(a[i]<1)err("dispatch of 0");return 0;}
  if(s=="executeCommandsInBuffer:withRange:"){if(a[1]+a[2]>O(0)->num["size"])err("execute outside");return 0;}
  if(s=="indirectRenderCommandAtIndex:"){if(a[0]<0||a[0]>=o->num["size"])err("command outside");auto&v=o->at[a[0]];if(!v){v=make("MTLIndirectRenderCommand");}return R(v);}
  if(s=="resetWithRange:"){if(a[0]+a[1]>o->num["size"])err("reset outside");return 0;}
  if(starts(s,"buildAcceleration")||starts(s,"refitAcceleration")||starts(s,"copyAndCompact"))return 0;
  if(starts(s,"writeCompacted")){auto*b=O(1);auto*x=O(0);range(b,a[2],4,sel);cmd->work.push_back([=]{*(uint32_t*)(b->bytes.data()+a[2])=uint32_t(x->num["size"]/2);});return 0;}
  if(ek!=encoders.end()||s=="setLabel:"){ if(starts(s,"setVertexBuffer:")||starts(s,"setFragmentBuffer:")||starts(s,"setBuffer:")||starts(s,"setMeshBuffer:")){if(O(0)&&a[1]>=int64_t(O(0)->bytes.size()))err("%s: offset %ld of %zu",sel,(long)a[1],O(0)->bytes.size());if(a[2]<0||a[2]>30)err("%s index %ld",sel,(long)a[2]);}
     if((starts(s,"setVertexBytes")||starts(s,"setFragmentBytes")||starts(s,"setBytes")||starts(s,"setMeshBytes"))&&(a[1]<1||a[1]>4096||!a[0]))err("%s: %ld bytes",sel,(long)a[1]);
     return 0;}
  // screen
  if(s=="nextDrawable"){auto*d=make("CAMetalDrawable");auto*t=make("MTLTexture");t->num={{"pixelFormat",80},{"textureType",2},{"width",int64_t(D(o->num["drawableW"]))},{"height",int64_t(D(o->num["drawableH"]))},{"mipmapLevelCount",1},{"arrayLength",1},{"sampleCount",1},{"framebufferOnly",o->num["framebufferOnly"]}};d->obj["texture"]=t;return R(later(d));}
  if(s=="setDrawableSize:"){o->num["drawableW"]=a[0];o->num["drawableH"]=a[1];return 0;}
  if(s=="sharedCaptureManager")return R(prop(o,"shared","MTLCaptureManager"));
  if(s=="supportsDestination:"||s=="startCaptureWithDescriptor:error:")return 1;
  if(s=="stopCapture")return 0;
  if(s=="fileURLWithPath:")return R(later(str(O(0)->text)));
  if(s=="renderPassDescriptor"||s=="vertexDescriptor"||s=="computePassDescriptor"||s=="blitPassDescriptor"){string c={s=="renderPassDescriptor"?"MTLRenderPassDescriptor":s=="vertexDescriptor"?"MTLVertexDescriptor":s=="computePassDescriptor"?"MTLComputePassDescriptor":"MTLBlitPassDescriptor"};if(o->cls!=c)err("%s to %s",sel,o->cls.c_str());return R(later(make(c)));}
  if(s=="colorAttachments")return R(prop(o,s,o->cls=="MTLRenderPassDescriptor"?"MTLRenderPassColorAttachmentDescriptorArray":"MTLRenderPipelineColorAttachmentDescriptorArray"));
  if(s=="attributes")return R(prop(o,s,"MTLVertexAttributeDescriptorArray"));
  if(s=="layouts")return R(prop(o,s,"MTLVertexBufferLayoutDescriptorArray"));
  if(s=="depthAttachment")return R(prop(o,s,"MTLRenderPassDepthAttachmentDescriptor"));
  if(s=="sampleBufferAttachments")return R(prop(o,s,"SampleAttachmentArray"));
  if(s=="processInfo")return R(prop(o,s,"NSProcessInfo"));
  if(s=="dataWithBytes:length:"){auto*d=make("NSData");d->bytes.assign((uint8_t*)a[0],(uint8_t*)a[0]+a[1]);return R(later(d));}
  if(s=="length"&&o->cls=="NSData")return int64_t(o->bytes.size());
  if(s=="bytes"&&o->cls=="NSData")return R((Obj*)o->bytes.data());
  if(s=="copy"){auto*n=make(o->cls);n->num=o->num;for(auto&[k,v]:o->obj)n->obj[k]=keep(v);return R(n);}
  if(s=="newBinaryArchiveWithDescriptor:error:"){auto*x=make("MTLBinaryArchive");if(auto*u=O(0)->obj["url"]){FILE*f=fopen(u->text.c_str(),"rb");char b[8]={};if(f){if(!fread(b,1,7,f))b[0]=0;fclose(f);}if(string(b)!="archive"){auto*e=make("NSError");e->text="bad archive";*(Obj**)a[1]=later(e);x->rc=0;x->dead=true;return 0;}}return R(x);}
  if(s=="addRenderPipelineFunctionsWithDescriptor:error:"){if(o->cls!="MTLBinaryArchive"||!O(0)->obj["vertexFunction"])err("bad add");live(O(0),"add");o->num["added"]++;return 1;}
  if(s=="serializeToURL:error:"){FILE*f=fopen(O(0)->text.c_str(),"wb");if(!f){auto*e=make("NSError");e->text="cannot write";*(Obj**)a[1]=later(e);return 0;}fprintf(f,"archive %ld",(long)o->num["added"]);fclose(f);return 1;}
  if(s=="newLibraryWithData:error:"){auto*l=make("MTLLibrary");l->text.assign(O(0)->bytes.begin(),O(0)->bytes.end());if(l->text.find("bad")==0){auto*e=make("NSError");e->text="bad library";*(Obj**)a[1]=later(e);drop(l);return 0;}return R(l);}
  if(s=="writeToFile:atomically:"){FILE*f=fopen(O(0)->text.c_str(),"wb");if(!f)return 0;fwrite(o->bytes.data(),1,o->bytes.size(),f);fclose(f);return 1;}
  if(starts(s,"set")&&s.back()==':'&&s.find(':')==s.size()-1){string k=s.substr(3,s.size()-4);k[0]=char(tolower(k[0]));if(types[0]=='o'){auto*n=keep(O(0));drop(o->obj[k]);o->obj[k]=n;}else o->num[k]=a[0];return 0;}
  if(s=="setClearColor:"||s.find("setClear")==0)return 0;
  if(res[0]=='g'||res[0]=='n'){auto f=o->obj.find(s);return f==o->obj.end()?0:R(f->second);}
  if(res[0]=='l'||res[0]=='b'){string k=s;if(starts(k,"is"))k=string(1,char(tolower(k[2])))+k.substr(3);return o->num[k];}
  err("mock does not know %s of %s",sel,o->cls.c_str());return 0;
}
long mockAlive(){long n=0;for(auto*o:all)if(!o->dead&&!o->permanent)++n;return n;}
void mockReport(){std::map<string,int> n;for(auto*o:all)if(!o->dead&&!o->permanent)n[o->cls]++;fprintf(stderr,"alive:");for(auto&[k,v]:n)fprintf(stderr," %s=%d",k.c_str(),v);fprintf(stderr,"\n");}
void* mockLayer(int w,int h){auto*o=make("CAMetalLayer");o->permanent=true;o->num["drawableW"]=V(double(w)).i;o->num["drawableH"]=V(double(h)).i;return o;}
struct Sel{string n;};
static std::map<string,char*> sels;
struct U3{uint64_t v[3];};
extern "C" {
void* sel_registerName(const char*n){auto&s=sels[n];if(!s)s=strdup(n);return s;}
const char* sel_getName(void*s){return (const char*)s;}
void* objc_getClass(const char*n){auto&c=classes[n];if(!c){c=make(n);c->permanent=true;c->num["isClass"]=1;}return c;}
void* objc_retain(void*o){if(isBlock(o))return o;if(o){live(o,"retain");((Obj*)o)->rc++;}return o;}
void objc_release(void*o){drop((Obj*)o);}
void* objc_autorelease(void*o){if(o)pool.push_back((Obj*)o);return o;}
void* objc_retainAutoreleasedReturnValue(void*o){return objc_retain(o);}
void* objc_autoreleasePoolPush(){pool.push_back(nullptr);return (void*)(pool.size());}
void objc_autoreleasePoolPop(void*t){size_t n=(size_t)t-1;while(pool.size()>n){auto*o=pool.back();pool.pop_back();drop(o);}}
void* object_getClass(void*o){return o;}
void* class_getInstanceMethod(void*,void*s){return s;}
const char* method_getTypeEncoding(void*m){string s=(const char*)m;return s=="waitUntilCompleted"||s=="commit"||s.rfind("set",0)==0?"v":"@";}
void* _NSConcreteMallocBlock[32];
U3 objc_msgSend_stret(void*o,void*sel,void*x,void*){string s=(const char*)sel;live(o,(char*)sel);if(s=="operatingSystemVersion")return {{uint64_t(getenv("MOCK_OS")?atoi(getenv("MOCK_OS")):15),0,0}};if(s=="accelerationStructureSizesWithDescriptor:"){live(x,"sizes");return {{4096,1024,512}};}err("stret %s",(char*)sel);return {};}
int64_t objc_msgSend(void*p,void*sel,void*x){string s=(const char*)sel;if(isBlock(p))return 1;auto*o=live(p,(char*)sel);if(!o)return 0;
  if(s=="retainCount")return o->rc;
  if(s=="alloc"||s=="new"){return int64_t(make(o->cls));}
  if(s=="init")return int64_t(o);
  if(s=="stringWithUTF8String:")return int64_t(later(str((const char*)x)));
  if(s=="initWithUTF8String:"){o->text=(const char*)x;return int64_t(o);}
  if(s=="UTF8String")return int64_t(o->text.c_str());
  if(s=="waitUntilCompleted"){auto it=std::find(inflight.begin(),inflight.end(),o);if(it!=inflight.end())settle(inflight.size()-size_t(it-inflight.begin())-1);else if(o->num["status"]<4)err("wait for a command buffer that was not committed");return 0;}
  if(s=="processInfo")return dispatch(p,"processInfo","",{}, "get");
  if(s=="fileURLWithPath:")return dispatch(p,(char*)sel,"o",{x},"get");
  if(s=="dataWithContentsOfFile:"){FILE*f=fopen(((Obj*)x)->text.c_str(),"rb");if(!f)return 0;auto*d=make("NSData");char b[4096];size_t n;while((n=fread(b,1,4096,f))>0)d->bytes.insert(d->bytes.end(),b,b+n);fclose(f);return int64_t(later(d));}
  if(s=="arrayWithObject:"){auto*l=make("NSArray");l->items={keep((Obj*)x)};return int64_t(later(l));}
  if(s=="operatingSystemVersionString")return int64_t(later(str("Version 15.6 (Build 24G84)")));
  err("objc_msgSend %s to %s",(char*)sel,o->cls.c_str());return 0;}
double CACurrentMediaTime(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
void* MTLCreateSystemDefaultDevice(){static Obj*d=nullptr;if(!d){d=make("MTLDevice");d->permanent=true;}return d;}
void* nemi_mtl_all_devices(){auto*l=make("NSArray");l->items={keep((Obj*)MTLCreateSystemDefaultDevice())};return l;}
void* nemi_mtl_timestamps(){static Obj*s=nullptr;if(!s){s=str("timestamp");s->permanent=true;}return s;}
int64_t nemi_mtl_get(const int64_t*p,int32_t i){return p[i];} void nemi_mtl_put(int64_t*p,int32_t i,int64_t v){p[i]=v;}
double nemi_mtl_get_double(const double*p,int32_t i){return p[i];} void nemi_mtl_put_double(double*p,int32_t i,double v){p[i]=v;}
float nemi_mtl_get_float(const float*p,int32_t i){return p[i];} void nemi_mtl_put_float(float*p,int32_t i,float v){p[i]=v;}
void* nemi_mtl_pointer(int64_t v){return (void*)v;} int64_t nemi_mtl_address(void*p){return (int64_t)p;} void* nemi_mtl_offset(char*p,int64_t n){return p+n;} bool nemi_mtl_is_null(const void*p){return !p;}
int32_t nemi_mtl_get_int(const int32_t*p,int64_t i){return p[i];} void nemi_mtl_put_int(int32_t*p,int64_t i,int32_t v){p[i]=v;}
struct Job{int64_t done;void*result,*error;};
void* nemi_mtl_job(){return calloc(1,sizeof(Job));} int32_t nemi_mtl_job_done(Job*j){if(j->done==1){j->done=2;return 0;}return j->done!=0;}
void* nemi_mtl_job_result(Job*j){return j->result;} void* nemi_mtl_job_error(Job*j){return j->error;} void nemi_mtl_job_free(Job*j){drop((Obj*)j->result);drop((Obj*)j->error);free(j);}
void nemi_mtl_job_library(void*d,void*s,Job*j){Obj*e=nullptr;j->result=(void*)dispatch(d,"newLibraryWithSource:options:error:","oop",{s,(void*)0,(void*)&e},"new");j->error=keep(e);j->done=1;}
void nemi_mtl_job_pipeline(void*d,void*s,int64_t o,Job*j){Obj*e=nullptr;j->result=(void*)dispatch(d,"newRenderPipelineStateWithDescriptor:options:reflection:error:","olpp",{s,o,(void*)0,(void*)&e},"new");j->done=1;}
unsigned char* SHA256(const unsigned char*,size_t,unsigned char*);
void* CC_SHA256(const void*d,uint32_t n,unsigned char*o){return SHA256((const unsigned char*)d,n,o);}
void* NSTemporaryDirectory(){return later(str("mocktmp"));}
void* dispatch_data_create(const void*b,int64_t n,void*,void*){auto*d=make("data");d->bytes.assign((uint8_t*)b,(uint8_t*)b+n);return d;}
void* dispatch_queue_attr_make_with_qos_class(void*,uint32_t q,int){if(q!=17)err("quality");return nullptr;}
void* dispatch_queue_create(const char*,void*){return make("queue");}
void dispatch_async(void*,void*b){auto*x=(void**)b;std::thread([&]{((void(*)(void*))x[2])(b);}).join();}
void* dispatch_semaphore_create(long n){auto*s=make("semaphore");s->num["n"]=n;return s;}
long dispatch_semaphore_signal(void*s){((Obj*)s)->num["n"]++;return 1;}
long dispatch_semaphore_wait(void*s,uint64_t){return ((Obj*)s)->num["n"]>0?0:1;}
uint64_t dispatch_time(uint64_t,int64_t n){return n;}
}
