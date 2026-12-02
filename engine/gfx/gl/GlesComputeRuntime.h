#pragma once
// Native EGL/GLES only. Keep the GL3.3, Apple GL and WebGL2 translation
// units free of ES3.1 entry points, enums and context assumptions.
#if !defined(AIVERSE_GL_LOADER) && !defined(__APPLE__) && !defined(__EMSCRIPTEN__)
#include "../Gfx.h"
#include "../GlesComputeSource.h"
#include "GLApi.h"
#include <EGL/egl.h>
#include <array>
#include <limits>
#include <map>
#include <vector>

namespace aiverse::gfx {
class GlesComputeRuntime {
 // Local constants let this optional path build with the existing ES3.0
 // headers and resolve only the functions that require ES3.1.
 static constexpr GLenum ComputeShader=0x91B9,StorageBuffer=0x90D2;
 static constexpr GLenum MaxStorageBindings=0x90DD,MaxStorageSize=0x90DE;
 static constexpr GLenum MaxComputeStorageBlocks=0x90DB,MaxCombinedStorageBlocks=0x90DC;
 static constexpr GLenum MaxComputeTextures=0x91BC,MaxComputeUniformBlocks=0x91BB;
 static constexpr GLenum MaxComputeImageUniforms=0x91BD,MaxImageUnits=0x8F38,MaxCombinedOutputs=0x8F39;
 static constexpr GLenum Image2D=0x904D,WriteOnly=0x88B9,Rgba16f=0x881A;
 static constexpr GLenum MaxGroupCount=0x91BE,MaxGroupSize=0x91BF,MaxInvocations=0x90EB;
 static constexpr GLenum ComputeGroupSize=0x8267,StorageBlock=0x92E6,ActiveResources=0x92F5;
 static constexpr GLenum BufferBinding=0x9302,BufferDataSize=0x9303;
 using DispatchFn=void(*)(GLuint,GLuint,GLuint);
 using BarrierFn=void(*)(GLbitfield);
 using BindImageFn=void(*)(GLuint,GLuint,GLint,GLboolean,GLint,GLenum,GLenum);
 using InterfaceFn=void(*)(GLuint,GLenum,GLenum,GLint*);
 using ResourceFn=void(*)(GLuint,GLenum,GLuint,GLsizei,const GLenum*,GLsizei,GLsizei*,GLint*);
 DispatchFn dispatch_{};
 BarrierFn barrier_{};
 InterfaceFn interface_{};
 ResourceFn resource_{};
 BindImageFn bindImage_{};
 struct Pipeline {
  GLuint program{};
  uint32_t buffers{},textures{},x{},y{},uniformBytes{};
  bool rgba16fOutput{};
  std::array<size_t,8> minimumBytes{};
 };
 struct Buffer {GLuint name{};size_t bytes{};};
 std::map<uint32_t,Pipeline> pipelines_;
 uint32_t next_{1},active_{};
 std::array<Buffer,8> buffers_{};
 std::array<GLuint,8> textures_{};
 std::vector<uint8_t> uniforms_;
 GLuint ubo_{},outputImage_{};
 uint64_t maxStorageBytes_{};
 uint32_t maxBuffers_{},maxTextures_{},maxUniformBytes_{},maxInvocations_{},maxCombinedOutputs_{};
 bool rgba16fImages_{};
 uint32_t groupCount_[3]{},groupSize_[3]{};
 bool available_{},healthy_{true},invalid_{},lastDispatch_{};
 void drain(){
  for(unsigned i=0;i<32;++i){const auto e=glGetError();if(e==GL_NO_ERROR)return;if(e==0x0507)healthy_=false;}
 }
 bool check(std::string& error,const char* operation){
  const auto e=glGetError();if(e==GL_NO_ERROR)return healthy_;
  if(e==0x0507)healthy_=false;
  error=std::string("GLES compute ")+operation+": GL error "+std::to_string(unsigned(e));return false;
 }
 static std::string log(GLuint id,bool program){
  GLint size=0;if(program)glGetProgramiv(id,GL_INFO_LOG_LENGTH,&size);else glGetShaderiv(id,GL_INFO_LOG_LENGTH,&size);
  std::string s(size>1?size_t(size):1,'\0');
  if(program)glGetProgramInfoLog(id,GLsizei(s.size()),nullptr,s.data());
  else glGetShaderInfoLog(id,GLsizei(s.size()),nullptr,s.data());
  return s;
 }
 Pipeline* current(){auto it=pipelines_.find(active_);return it==pipelines_.end()?nullptr:&it->second;}
public:
 GlesComputeRuntime()=default;
 GlesComputeRuntime(const GlesComputeRuntime&)=delete;
 GlesComputeRuntime& operator=(const GlesComputeRuntime&)=delete;
 ~GlesComputeRuntime(){
  for(const auto& [id,p]:pipelines_){(void)id;glDeleteProgram(p.program);}
  if(ubo_)glDeleteBuffers(1,&ubo_);
 }
 void initialize(Backend backend){
  if(backend!=Backend::GLES3)return;
  drain();GLint major=0,minor=0;
  glGetIntegerv(GL_MAJOR_VERSION,&major);glGetIntegerv(GL_MINOR_VERSION,&minor);
  if(glGetError()!=GL_NO_ERROR||major<3||(major==3&&minor<1))return;
  dispatch_=reinterpret_cast<DispatchFn>(eglGetProcAddress("glDispatchCompute"));
  barrier_=reinterpret_cast<BarrierFn>(eglGetProcAddress("glMemoryBarrier"));
  interface_=reinterpret_cast<InterfaceFn>(eglGetProcAddress("glGetProgramInterfaceiv"));
  resource_=reinterpret_cast<ResourceFn>(eglGetProcAddress("glGetProgramResourceiv"));
  bindImage_=reinterpret_cast<BindImageFn>(eglGetProcAddress("glBindImageTexture"));
  if(!dispatch_||!barrier_||!interface_||!resource_)return;
  GLint bindings=0,storage=0,combined=0,tex=0,uniforms=0,uniformBindings=0,uniformSize=0,invocations=0;
  GLint64 storageSize=0;
  glGetIntegerv(MaxStorageBindings,&bindings);glGetIntegerv(MaxComputeStorageBlocks,&storage);
  glGetIntegerv(MaxCombinedStorageBlocks,&combined);glGetInteger64v(MaxStorageSize,&storageSize);
  glGetIntegerv(MaxComputeTextures,&tex);glGetIntegerv(MaxComputeUniformBlocks,&uniforms);
  glGetIntegerv(GL_MAX_UNIFORM_BUFFER_BINDINGS,&uniformBindings);
  glGetIntegerv(GL_MAX_UNIFORM_BLOCK_SIZE,&uniformSize);glGetIntegerv(MaxInvocations,&invocations);
  for(unsigned i=0;i<3;++i){
   GLint count=0,size=0;glGetIntegeri_v(MaxGroupCount,i,&count);glGetIntegeri_v(MaxGroupSize,i,&size);
   groupCount_[i]=uint32_t(std::max(0,count));groupSize_[i]=uint32_t(std::max(0,size));
  }
  if(glGetError()!=GL_NO_ERROR||!healthy_||storageSize<=0||uniforms<1||uniformBindings<=8||
     uniformSize<4096||invocations<64||groupSize_[0]<64||!groupCount_[0]||!groupCount_[1]||!groupCount_[2])return;
  maxBuffers_=uint32_t(std::max(0,std::min({bindings,storage,combined,8})));
  maxTextures_=uint32_t(std::max(0,std::min(tex,8)));
  maxStorageBytes_=uint64_t(storageSize);maxUniformBytes_=uint32_t(std::min(uniformSize,4096));
  maxInvocations_=uint32_t(invocations);available_=maxBuffers_>=1;
  GLint images=0,units=0,outputs=0;
  glGetIntegerv(MaxComputeImageUniforms,&images);glGetIntegerv(MaxImageUnits,&units);glGetIntegerv(MaxCombinedOutputs,&outputs);
  if(glGetError()==GL_NO_ERROR){
   maxCombinedOutputs_=uint32_t(std::max(0,outputs));
   rgba16fImages_=bindImage_&&images>=1&&units>=1&&outputs>=2;
  }
 }
 bool supports()const{return available_&&healthy_;}
 bool healthy()const{return healthy_;}
 void fail(){healthy_=false;}
 bool active()const{return active_!=0;}
 bool succeeded()const{return lastDispatch_;}
 bool resources(uint32_t buffers,uint32_t textures)const{
  return supports()&&buffers&&buffers<=maxBuffers_&&textures<=maxTextures_;
 }
 bool imageOutput(uint32_t buffers=1)const{
  return supports()&&rgba16fImages_&&buffers<maxCombinedOutputs_;
 }
 bool bindable(size_t bytes)const{return supports()&&bytes&&bytes<=maxStorageBytes_&&bytes<=size_t(std::numeric_limits<GLsizeiptr>::max());}
 ComputeHandle create(const ComputeDesc& desc,std::string& error){
  lastDispatch_=false;
  const bool mixed=desc.vulkanLayout==VulkanComputeLayout::TextureResources;
  if(active()||!desc.glesPortable||!desc.glsl||desc.textureTableCapacity||
     (!mixed&&desc.vulkanLayout!=VulkanComputeLayout::StorageUniforms)||
     !resources(std::popcount(desc.glesBufferMask),std::popcount(desc.glesSampledMask))||
     (desc.glesRgba16fOutput&&(!mixed||!imageOutput(std::popcount(desc.glesBufferMask))))||
     !desc.localSizeX||!desc.localSizeY||desc.localSizeX>groupSize_[0]||desc.localSizeY>groupSize_[1]||
     uint64_t(desc.localSizeX)*desc.localSizeY>maxInvocations_||next_==UINT32_MAX){
   error="GLES compute descriptor or resource limits unsupported";return {};
  }
  const auto source=makeGlesComputeSource(desc.glsl,mixed,desc.glesBufferMask,desc.glesSampledMask,desc.glesRgba16fOutput);
  if(source.empty()){error="GLES portable compute source rejected";return {};}
  drain();if(!healthy_)return {};
  GLuint shader=glCreateShader(ComputeShader);if(!shader)return {};
  struct ShaderGuard{GLuint id;~ShaderGuard(){glDeleteShader(id);}} sg{shader};
  const char* text=source.c_str();glShaderSource(shader,1,&text,nullptr);glCompileShader(shader);
  GLint ok=0;glGetShaderiv(shader,GL_COMPILE_STATUS,&ok);
  if(!ok){error="GLES compute compile: "+log(shader,false);return {};}
  GLuint program=glCreateProgram();if(!program)return {};
  struct ProgramGuard{GLuint id;~ProgramGuard(){if(id)glDeleteProgram(id);}} pg{program};
  glAttachShader(program,shader);glLinkProgram(program);glGetProgramiv(program,GL_LINK_STATUS,&ok);
  if(!ok){error="GLES compute link: "+log(program,true);return {};}
  Pipeline p{};p.program=program;p.buffers=desc.glesBufferMask;p.textures=desc.glesSampledMask;
  p.x=desc.localSizeX;p.y=desc.localSizeY;p.rgba16fOutput=desc.glesRgba16fOutput;
  GLint group[3]{},blocks=0,uniformBytes=0,storage=0;
  glGetProgramiv(program,ComputeGroupSize,group);glGetProgramiv(program,GL_ACTIVE_UNIFORM_BLOCKS,&blocks);
  if(group[0]!=GLint(p.x)||group[1]!=GLint(p.y)||group[2]!=1||blocks!=1){error="GLES compute group/UBO ABI mismatch";return {};}
  glGetActiveUniformBlockiv(program,0,GL_UNIFORM_BLOCK_DATA_SIZE,&uniformBytes);
  if(uniformBytes<=0||uint32_t(uniformBytes)>maxUniformBytes_){error="GLES compute UBO extent unsupported";return {};}
  p.uniformBytes=uint32_t(uniformBytes);glUniformBlockBinding(program,0,kGlesComputeUniformBinding);
  interface_(program,StorageBlock,ActiveResources,&storage);
  if(storage!=std::popcount(p.buffers)){error="GLES compute SSBO count mismatch";return {};}
  uint32_t seen=0;
  for(GLuint i=0;i<GLuint(storage);++i){
   const GLenum props[]={BufferBinding,BufferDataSize};GLint values[2]{};
   resource_(program,StorageBlock,i,2,props,2,nullptr,values);
   if(values[0]<0||values[0]>=storage||values[1]<0||(seen&(1u<<values[0]))){error="GLES compute SSBO binding mismatch";return {};}
   seen|=1u<<values[0];p.minimumBytes[size_t(values[0])]=size_t(values[1]);
  }
  // Reflect standalone uniforms: exactly the declared sampler2D inputs.
  // UBO members have no standalone location and are deliberately skipped.
  GLint uniformCount=0,nameLength=0;glGetProgramiv(program,GL_ACTIVE_UNIFORMS,&uniformCount);
  glGetProgramiv(program,GL_ACTIVE_UNIFORM_MAX_LENGTH,&nameLength);
  std::vector<char> name(size_t(std::max(1,nameLength)));seen=0;
  const auto expected=std::popcount(p.textures);bool imageSeen=false;
  for(GLuint i=0;i<GLuint(std::max(0,uniformCount));++i){
   GLint count=0;GLenum type=0;glGetActiveUniform(program,i,GLsizei(name.size()),nullptr,&count,&type,name.data());
   const GLint location=glGetUniformLocation(program,name.data());if(location<0)continue;
   GLint binding=-1;glGetUniformiv(program,location,&binding);
   if(type==Image2D){
    if(!p.rgba16fOutput||imageSeen||count!=1||binding!=0){error="GLES compute image ABI mismatch";return {};}
    imageSeen=true;continue;
   }
   if(type!=GL_SAMPLER_2D||count!=1||binding<0||binding>=expected||(seen&(1u<<binding))){error="GLES compute sampler ABI mismatch";return {};}
   seen|=1u<<binding;
  }
  if(std::popcount(seen)!=expected||imageSeen!=p.rgba16fOutput||!check(error,"reflection"))return {};
  const uint32_t id=next_++;pipelines_.emplace(id,p);pg.id=0;return {id};
 }
 void destroy(ComputeHandle h){
  if(h.id==active_){invalid_=true;return;}
  auto it=pipelines_.find(h.id);if(it!=pipelines_.end()){glDeleteProgram(it->second.program);pipelines_.erase(it);}
 }
 bool begin(ComputeHandle h){
  lastDispatch_=false;if(!supports()||active()||!pipelines_.count(h.id))return false;
  active_=h.id;invalid_=false;buffers_={};textures_={};outputImage_=0;uniforms_.clear();return true;
 }
 void buffer(int slot,GLuint name,size_t bytes){
  const auto* p=current();if(!p)return;
  if(slot<0||slot>=8||!(p->buffers&(1u<<slot))||!name||!bindable(bytes)){invalid_=true;return;}
  buffers_[size_t(slot)]={name,bytes};
 }
 void texture(int slot,GLuint name){
  const auto* p=current();if(!p)return;
  if(slot<0||slot>=8||!(p->textures&(1u<<slot))||!name){invalid_=true;return;}
  textures_[size_t(slot)]=name;
 }
 bool image(int slot,GLuint name){
  const auto* p=current();if(!p)return false;
  if(slot!=0||!p->rgba16fOutput||!name){invalid_=true;return false;}
  outputImage_=name;return true;
 }
 void forgetBuffer(GLuint name){if(active())for(auto b:buffers_)if(b.name==name)invalid_=true;}
 void forgetTexture(GLuint name){if(active()){
  if(outputImage_==name)invalid_=true;
  for(auto t:textures_)if(t==name)invalid_=true;
 }}
 void uniforms(const void* data,size_t size){
  const auto* p=current();if(!p)return;
  if(!data||size<p->uniformBytes||size>maxUniformBytes_){invalid_=true;return;}
  const auto* bytes=static_cast<const uint8_t*>(data);uniforms_.assign(bytes,bytes+size);
 }
 bool run(uint32_t x,uint32_t y,std::string& error){
  lastDispatch_=false;const auto* p=current();
  if(!p||!supports()||invalid_||!x||!y||uniforms_.size()<p->uniformBytes)return false;
  const uint64_t gx=(uint64_t(x)+p->x-1)/p->x,gy=(uint64_t(y)+p->y-1)/p->y;
  if(gx>groupCount_[0]||gy>groupCount_[1])return false;
  for(unsigned i=0;i<8;++i){
   if(p->buffers&(1u<<i)){
    const auto& b=buffers_[i];const auto binding=glesComputeBinding(p->buffers,i);
    if(!b.name||!bindable(b.bytes)||b.bytes<p->minimumBytes[binding])return false;
    for(unsigned j=0;j<i;++j)if(buffers_[j].name==b.name)return false;
   }
   if((p->textures&(1u<<i))&&!textures_[i])return false;
  }
  if(p->rgba16fOutput){
   if(!outputImage_||!imageOutput(std::popcount(p->buffers)))return false;
   for(auto t:textures_)if(t==outputImage_)return false;
  }
  drain();if(!healthy_)return false;
  if(!ubo_)glGenBuffers(1,&ubo_);
  if(!ubo_)return false;
  // Orphan the small UBO for every dispatch; earlier queued dispatches
  // retain their old data store, never a later CPU uniform update.
  glBindBuffer(GL_UNIFORM_BUFFER,ubo_);
  glBufferData(GL_UNIFORM_BUFFER,GLsizeiptr(uniforms_.size()),uniforms_.data(),GL_STREAM_DRAW);
  glBindBufferBase(GL_UNIFORM_BUFFER,kGlesComputeUniformBinding,ubo_);
  glUseProgram(p->program);
  for(unsigned i=0;i<8;++i){
   if(p->buffers&(1u<<i))glBindBufferBase(StorageBuffer,glesComputeBinding(p->buffers,i),buffers_[i].name);
   if(p->textures&(1u<<i)){
    const auto unit=glesComputeBinding(p->textures,i);
    glActiveTexture(GL_TEXTURE0+unit);glBindSampler(unit,0);glBindTexture(GL_TEXTURE_2D,textures_[i]);
   }
  }
  if(p->rgba16fOutput)bindImage_(0,outputImage_,0,GL_FALSE,0,WriteOnly,Rgba16f);
  if(!check(error,"bindings"))return false;
  dispatch_(GLuint(gx),GLuint(gy),1);
  const bool encoded=check(error,"dispatch");
  // Include SSBO, buffer update, vertex fetch, texture fetch and transfer
  // visibility. No GPU wait; order is the current GL context command stream.
  barrier_(0xffffffffu);
  if(!check(error,"barrier")){healthy_=false;return false;}
  return lastDispatch_=encoded;
 }
 void end(){
  const auto* p=current();if(!p)return;
  glUseProgram(0);
  for(unsigned i=0;i<uint32_t(std::popcount(p->buffers));++i)glBindBufferBase(StorageBuffer,i,0);
  glBindBufferBase(GL_UNIFORM_BUFFER,kGlesComputeUniformBinding,0);
  if(p->rgba16fOutput)bindImage_(0,0,0,GL_FALSE,0,WriteOnly,Rgba16f);
  active_=0;invalid_=false;buffers_={};textures_={};outputImage_=0;uniforms_.clear();
 }
 // Ordered buffer update/read/copy after compute. No implicit GL finish.
 void memoryBarrier(){if(barrier_)barrier_(0xffffffffu);}
};
}
#endif
