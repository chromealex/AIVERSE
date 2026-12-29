#include "tests/fledge/recorder.h"
#include <functional>
#include <vector>
struct Dev:Recorder{
 std::map<uint32_t,std::vector<uint8_t>>mem;std::map<int,uint32_t>bound;struct Wait{std::function<void(std::vector<uint8_t>)>f;std::vector<uint8_t>b;};std::vector<Wait>waits;uint64_t many=0;bool d_press=false;
 Dev(){about.backend=gfx::Backend::Vulkan;}
 gfx::BufferHandle createBuffer(const gfx::BufferDesc&d)override{auto h=Recorder::createBuffer(d);if(h.valid()){auto&m=mem[h.id];m.resize(d.size);add(d.data!=nullptr);if(d.data){memcpy(m.data(),d.data,d.size);add(d.data,d.size);}}return h;}
 void updateBuffer(gfx::BufferHandle h,const void*p,size_t n,size_t at)override{Recorder::updateBuffer(h,p,n,at);memcpy(mem.at(h.id).data()+at,p,n);}
 void destroyBuffer(gfx::BufferHandle h)override{if(h.id)Recorder::destroyBuffer(h);}
 void bye(uint32_t id){many+=id*7919ull;}
 void destroyTexture(gfx::TextureHandle h)override{bye(h.id);}void destroyCompute(gfx::ComputeHandle h)override{bye(h.id);}void destroyShader(gfx::ShaderHandle h)override{bye(h.id);}void destroyPipeline(gfx::PipelineHandle h)override{bye(h.id);}
 void updateTexture(gfx::TextureHandle t,int x,int y,int w,int h,const void*p,int pitch)override{add("tex"),add(t.id),add(uint64_t(x)),add(uint64_t(y)),add(uint64_t(w)),add(uint64_t(h));for(int r=0;r<h;r++)add((const char*)p+size_t(r)*pitch,size_t(w)*16);}
 bool supportsStorageBufferTextureCopy()const override{return true;}
 bool copyStorageBufferToTexture2D(gfx::BufferHandle b,gfx::TextureHandle t,const gfx::BufferTextureCopy2D&c)override{add("copy"),add(b.id),add(t.id),add(uint64_t(c.width)),add(uint64_t(c.height)),add(c.sourceOffset),add(c.rowPitchBytes),add(c.bytesPerPixel),add(c.generateMipmaps);return accepts();}
 void setComputeBuffer(int s,gfx::BufferHandle h)override{Recorder::setComputeBuffer(s,h);bound[s]=h.id;}
 void dispatch(uint32_t x,uint32_t y)override{add("run"),add(x),add(y);}
 bool dispatchChecked(uint32_t x,uint32_t y)override{dispatch(x,y);return true;}
 bool readBufferAsync(gfx::BufferHandle h,size_t n,std::function<void(std::vector<uint8_t>)>f)override{add("ask"),add(h.id),add(n);if(!accepts())return false;
  std::vector<uint8_t>b(n);auto&in=mem.at(bound.at(4));for(size_t i=0;i<n/32;i++){uint32_t w[8]{};w[2]=random(3)!=0;memcpy(w+3,in.data()+i*96+80,8);memcpy(b.data()+i*32,w,32);}waits.push_back({f,b});return true;}
 bool readBuffer(gfx::BufferHandle h,void*p,size_t n)override{add("take"),add(h.id),add(n);if(!accepts())return false;for(size_t i=0;i<n/4;i++)if(d_press&&i%7>4)((uint32_t*)p)[i]=random(99);else ((float*)p)[i]=around(d_press?.1f:2.f);return true;}
 bool waitForSubmittedGpuWork()override{add("wait");return accepts();}
 void beginFrame(int w,int h)override{add("frame"),add(uint64_t(w)),add(uint64_t(h));++fence;while(!waits.empty()&&random(2)){auto x=waits.front();waits.erase(waits.begin());x.f(x.b);}}
 bool computeDispatchSucceeded()const override{return true;} void endFrame()override{add("frame ends");}
 gfx::ShaderHandle createShader(const gfx::ShaderDesc&d)override{add("shader"),add(d.label),add(uint64_t(d.textureSlots)),add(d.msl);if(!accepts())return{};return{++next};}
 gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&d)override{add("pipe"),add(d.shader.id),add(uint64_t(d.attrCount)),add(uint64_t(d.stride)),add(uint64_t(d.indexType)),add(uint64_t(d.cull)),add(uint64_t(d.blend)),add(d.depthTest),add(d.depthWrite);if(!accepts())return{};return{++next};}
 void setPipeline(gfx::PipelineHandle h)override{add("set pipe"),add(h.id);}
 void setVertexBuffer(gfx::BufferHandle h,size_t a)override{add("vb"),add(h.id),add(a);}
 void setIndexBuffer(gfx::BufferHandle h,size_t a)override{add("ib"),add(h.id),add(a);}
 void setTexture(int s,gfx::TextureHandle h)override{add("st"),add(uint64_t(s)),add(h.id);}
 void setUniforms(int s,const void*p,size_t n)override{add("un"),add(uint64_t(s)),add(p,n);}
 void drawIndexed(uint32_t a,uint32_t b,int32_t c,uint32_t n)override{add("draw"),add(a),add(b),add(uint64_t(c)),add(n);}
};
inline void prep(Dev&d,int k){state=88172645463325252ull+uint64_t(k)*104729;digest=2166136261u;d.refuses=k%3==0?0:k%3==1?300:40;d.compute=k%23!=22;d.d_press=k%4==1;}
