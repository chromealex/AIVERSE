// A device that writes down what it is asked for. `fuse`: the call of this number that may fail does; 0: none.
#include "engine/gfx/Gfx.h"
#include <cstdarg>
#include <functional>
#include <cstring>
#include <map>
#include <string>
namespace nemi { struct Fake final:gfx::Device {
 using B=gfx::BufferHandle;using T=gfx::TextureHandle;
 std::string* log;gfx::DeviceInfo description{};std::string error="boom";int fuse=0,at=0;uint32_t next=1;bool frame=false,indirect=true;uint64_t fence=1,done=0;
 std::map<uint32_t,gfx::TextureDesc> textures;std::map<uint32_t,size_t> buffers;std::vector<std::pair<size_t,BufferReadFn>> reads;
 std::map<uint32_t,std::string> names;std::function<bool(const std::string&,size_t,void*,size_t)> give;bool healthy=true,grows=true;struct Read{uint32_t id;size_t at,n;BufferReadFn f;};std::vector<Read> asked;
 void fill(uint32_t id,size_t o,void* p,size_t n){if(!give||!give(names[id],o,p,n))memset(p,7,n);}
 void answer(){auto q=std::move(asked);asked.clear();for(auto&x:q){std::vector<uint8_t> v(x.n);fill(x.id,x.at,v.data(),x.n);if(!ok())v.clear();x.f(std::move(v));}}
 bool ok(){return ++at!=fuse;}
 void add(const char* f,...){char b[600];va_list v;va_start(v,f);vsnprintf(b,600,f,v);va_end(v);*log+=b;*log+='\n';}
 static uint64_t h(const void* p,size_t n){uint64_t x=1469598103934665603ull;for(size_t i=0;i<n;++i)x=(x^((const uint8_t*)p)[i])*1099511628211ull;return p?x:0;}
 const gfx::DeviceInfo& info()const override{return description;}
 B createBuffer(const gfx::BufferDesc& d)override{if(!ok()){add("buffer refused");return {};}add("%u=buffer %d %d %zu %d%d %llx %s",next,int(d.type),int(d.usage),d.size,d.snapshotUpdates,d.discardOnUpdate,h(d.data,d.data?d.size:0),d.label?d.label:"");buffers[next]=d.size;names[next]=d.label?d.label:"";return {next++};}
 void updateBuffer(B b,const void* p,size_t n,size_t o)override{add("update %u %zu %zu %llx",b.id,n,o,h(p,n));}
 bool updateStorageBufferChecked(B b,const void* p,size_t n,size_t o)override{bool k=ok();add("storage %u %zu %zu %llx %d",b.id,n,o,h(p,n),k);return k;}
 bool updateSharedBufferChecked(B b,const void* p,size_t n,size_t o)override{bool k=ok();add("shared %u %zu %zu %llx %d",b.id,n,o,h(p,n),k);return k;}
 bool supportsStorageBufferCopy()const override{return grows;}
 bool copyStorageBufferChecked(B a,B b,size_t n,size_t x,size_t y)override{bool k=ok();add("copy %u %u %zu %zu %zu %d",a.id,b.id,n,x,y,k);return k;}
 void destroyBuffer(B b)override{add("~buffer %u",b.id);}
 bool bufferInfo(B b,gfx::BufferInfo& o)const override{auto i=buffers.find(b.id);if(i==buffers.end())return false;o={};o.logicalBytes=i->second;o.computeStorageBindable=true;return true;}
 bool blocked=false,images=true,floats=true;bool canUpdateSharedBuffers()const override{return !blocked;}
 T createTexture(const gfx::TextureDesc& d)override{if(!ok()){add("texture refused");return {};}size_t px=(d.format==gfx::PixelFormat::RGBA32F?16:d.format==gfx::PixelFormat::RGBA16F?8:d.format==gfx::PixelFormat::R8?1:4)*std::max(1,d.depth);if(d.dimension!=gfx::TextureDimension::Texture2D)add("deep %d %d",d.depth,int(d.dimension));add("%u=texture %dx%d f%d %d r%d t%d m%d s%d %llx %s",next,d.width,d.height,int(d.format),int(d.filter),d.repeat,d.renderTarget,d.mipmaps,d.storage,h(d.data,d.data?d.width*d.height*px:0),d.label?d.label:"");textures[next]=d;return {next++};}
 void updateTexture(T t,int x,int y,int w,int hh,const void* p,int pitch)override{add("texels %u %d %d %d %d %d %llx",t.id,x,y,w,hh,pitch,h(p,size_t(pitch)*hh));}
 bool updateTextureRegion(T t,const gfx::TextureUploadDesc& d)override{bool k=ok();add("region %u %d %d %d %d %d %llx %d",t.id,d.x,d.y,d.width,d.height,d.rowPitchBytes,h(d.data,size_t(d.rowPitchBytes)*d.height),k);return k;}
 void destroyTexture(T t)override{add("~texture %u",t.id);textures.erase(t.id);}
 bool supports(gfx::PixelFormat)const override{return floats;}
 bool supportsStorageTexture(gfx::PixelFormat,gfx::TextureDimension)const override{return images;}
 bool supportsStorageBufferTextureCopy()const override{return true;}
 bool copyStorageBufferToTexture2D(B b,T t,const gfx::BufferTextureCopy2D& c)override{bool k=ok();add("fill %u %u %d %d %zu %zu %d",b.id,t.id,c.width,c.height,size_t(c.rowPitchBytes),size_t(c.bytesPerPixel),k);return k;}
 bool textureInfo(T t,gfx::TextureInfo& o)const override{auto i=textures.find(t.id);if(i==textures.end())return false;o={};o.width=i->second.width;o.height=i->second.height;o.format=i->second.format;return true;}
 bool copyColor(T a,T b)override{bool k=ok();add("color %u %u %d",a.id,b.id,k);return k;}
 gfx::ShaderHandle createShader(const gfx::ShaderDesc& d)override{if(!ok()){add("shader refused");return {};}add("%u=shader %d %d %llx %llx %llx %s",next,d.textureSlots,d.uniformSlots,h(d.glslVertex,d.glslVertex?strlen(d.glslVertex):0),h(d.glslFragment,d.glslFragment?strlen(d.glslFragment):0),h(d.msl,d.msl?strlen(d.msl):0),d.label?d.label:"");return {next++};}
 void destroyShader(gfx::ShaderHandle x)override{add("~shader %u",x.id);}
 gfx::PipelineHandle createPipeline(const gfx::PipelineDesc& d)override{if(!ok()){add("pipeline refused");return {};}std::string a=d.vertexPerInstance?" each":"";for(int i=0;i<d.attrCount;++i){char b[60];snprintf(b,60," %d/%d/%d",int(d.attrs[i].location),int(d.attrs[i].format),int(d.attrs[i].offset));a+=b;}add("%u=pipeline %u%s s%d i%d c%d b%d z%d%d %s",next,d.shader.id,a.c_str(),int(d.stride),int(d.indexType),int(d.cull),int(d.blend),d.depthTest,d.depthWrite,d.label?d.label:"");return {next++};}
 void destroyPipeline(gfx::PipelineHandle x)override{add("~pipeline %u",x.id);}
 const std::string& lastError()const override{return error;}
 bool supportsCompute()const override{return true;}
 bool supportsStorageUniformCompute(uint32_t)const override{return true;}
 bool supportsGpuAuthoredIndirectDraw()const override{return indirect;}
 bool drawIndexedGpuIndirect(B b,size_t o)override{bool k=ok();add("indirect %u %zu %d",b.id,o,k);return k;}
 gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d)override{if(!ok()){add("kernel refused");return {};}add("%u=kernel %llx %llx %d %d,%d %d %d %d%d %s",next,h(d.msl,d.msl?strlen(d.msl):0),h(d.glsl,d.glsl?strlen(d.glsl):0),int(d.vulkanLayout),d.localSizeX,d.localSizeY,int(d.sampledTextureSlots),int(d.storageUniformSlots),d.glesPortable,d.writesVertexInput,d.label?d.label:"");return {next++};}
 void destroyCompute(gfx::ComputeHandle x)override{add("~kernel %u",x.id);}
 bool beginCompute(gfx::ComputeHandle x)override{bool k=ok()&&frame;add("begin %u %d",x.id,k);return k;}
 void setComputeBuffer(int s,B b)override{add(" b%d=%u",s,b.id);}
 void setComputeTexture(int s,T t)override{add(" t%d=%u",s,t.id);}
 bool bindComputeStorageTexture(int s,T t)override{bool k=ok();add(" i%d=%u %d",s,t.id,k);return k;}
 void setComputeUniforms(const void* p,size_t n)override{add(" u %zu %llx",n,h(p,n));std::string x;for(size_t i=0;i<n/4;++i){char b[12];uint32_t w;memcpy(&w,(const char*)p+i*4,4);snprintf(b,12," %x",w);x+=b;}*log+=x+'\n';}
 void dispatch(uint32_t x,uint32_t y)override{(void)dispatchChecked(x,y);}
 bool dispatchChecked(uint32_t x,uint32_t y)override{bool k=ok();add(" run %u %u %d",x,y,k);return k;}
 bool supportsGpuComputeIndirect()const override{return indirect;}
 bool dispatchGpuIndirect(B b,size_t o)override{bool k=ok();add(" run at %u %zu %d",b.id,o,k);return k;}
 void endCompute()override{add("end");}
 bool readBuffer(B b,void* p,size_t n)override{bool k=!give||ok();add("read %u %zu %d",b.id,n,k);fill(b.id,0,p,n);return k;}
 bool readBufferAsync(B b,size_t n,BufferReadFn f)override{bool k=ok();add("ask %u 0 %zu %d",b.id,n,k);if(k){if(give)asked.push_back({b.id,0,n,std::move(f)});else reads.push_back({n,std::move(f)});}return k;}
 bool whole=false;bool readBufferRangeAsync(B b,size_t o,size_t n,BufferReadFn f)override{if(whole&&!o)return false;bool k=ok();add("ask %u %zu %zu %d",b.id,o,n,k);if(k)asked.push_back({b.id,o,n,std::move(f)});return k;}
 bool supportsTextureDimension(gfx::TextureDimension)const override{return images;}
 bool gpuHealthy()const override{return healthy;}
 bool beginGpuScope(uint64_t)override{return false;}
 uint64_t gpuSubmissionFence()const override{return frame?fence:0;}
 uint64_t gpuCompletedFence()const override{return done;}
 uint64_t frameSerial()const override{return fence;}
 uint64_t completedFrameSerial()const override{return done;}
 bool waitIdle()override{return true;}bool waitForResourceIdle()override{return true;}
 void beginFrame(int w,int hh)override{frame=true;fbW_=w;fbH_=hh;add("frame");}
 void endFrame()override{frame=false;++fence;add("shown");}
 void beginPass(const gfx::PassDesc& p)override{add("pass %u %u",p.colorTarget.id,p.depthTarget.id);}
 bool supportsRenderTargetPasses()const override{return true;}
 bool beginRenderTargets(const gfx::RenderTargetPassDesc& p)override{bool k=ok();add("targets %u %d",p.colors[0].texture.id,k);return k;}
 void endPass()override{add("end pass");}
 void setViewport(const gfx::Rect& r)override{add("view %d %d %d %d",r.x,r.y,r.w,r.h);}
 void setScissor(const gfx::Rect& r)override{add("scissor %d %d %d %d",r.x,r.y,r.w,r.h);}
 void setPipeline(gfx::PipelineHandle p)override{add("use %u",p.id);}
 bool setPipelineChecked(gfx::PipelineHandle p)override{bool k=ok();add("use %u %d",p.id,k);return k;}
 void setVertexBuffer(B b,size_t o)override{add("vertices %u %zu",b.id,o);}
 void setIndexBuffer(B b,size_t o)override{add("indices %u %zu",b.id,o);}
 void setTexture(int s,T t)override{add("texture %d %u",s,t.id);}
 void setUniforms(int s,const void* p,size_t n)override{add("uniforms %d",s);setComputeUniforms(p,n);}
 void draw(uint32_t n,uint32_t f)override{add("draw %u %u",n,f);}
 void drawIndexed(uint32_t n,uint32_t f,int32_t b,uint32_t i)override{add("draw %u %u %d %u",n,f,b,i);}
 bool drawIndexedChecked(uint32_t n,uint32_t f,int32_t b,uint32_t i,bool c)override{bool k=ok();add("draw %u %u %d %u %d %d",n,f,b,i,c,k);return k;}
};}
