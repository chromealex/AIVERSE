#include "mock.h"
#include "engine/gfx/Gfx.h"
#include "engine/gfx/metal/MetalIndirectInstances.h"
#include "engine/gfx/metal/MetalOrderedRuns.h"
#include <cstring>
#include <memory>
#include <string>
#include <vector>
using namespace nemi::gfx; using namespace nemi;
static int bad=0;
#define CHECK(c) do{ if(!(c)){++bad;printf("FAILED more:%d: %s (%s)\n",__LINE__,#c,g.lastError().c_str());} }while(0)
static size_t logged(const char*w){size_t n=0;for(auto&l:mockLog)n+=l.find(w)!=std::string::npos;return n;}
int more(void* layer){
  auto dev=createMetalDevice(layer); Device& g=*dev;
  printf("mdi %d icb %d mesh %d tables %u\n",g.supportsMultiDrawIndirect(),g.supportsGpuEncodedIcb(),g.supportsMeshletTables(),g.textureTableCaps().maxTextures);
  // screen
  int came=0; uint64_t tag=0;
  for(int f=0;f<6;++f){
    g.beginFrame(64+f/3*16,48);
    if(f==1)g.captureNextFrame([&](int w,int h,std::vector<uint8_t>p){came+=w==64&&h==48&&p.size()==64*48*4;});
    if(f==3)g.captureNextFrameTagged([&](uint64_t s,int w,int,std::vector<uint8_t>p){tag=s;came+=w==80?10:0;});
    PassDesc p; g.beginPass(p); CHECK(!g.beginOffscreenFrame()); g.setViewport({0,0,64,48}); g.pushGpuDebugGroup("x"); g.popGpuDebugGroup(); g.endPass();
    if(f==4)CHECK(g.readTextureDepthPixelAsync({},3,3,[&](bool,float){came+=100;}));
    g.endFrame();
    if(f==0){ g.setScreenReadable(true); }
  }
  g.waitIdle(); printf("captures came=%d tag=%llu serial %llu\n",came,(unsigned long long)tag,(unsigned long long)g.frameSerial());
  // resources
  TextureDesc td; td.width=td.height=16; td.renderTarget=true; auto color=g.createTexture(td); td.format=PixelFormat::RGBA16F; auto hdr=g.createTexture(td); td.format=PixelFormat::Depth; auto depth=g.createTexture(td); CHECK(color.valid()&&hdr.valid()&&depth.valid());
  auto small=[&](PixelFormat f,int layers){TextureDesc t;t.width=t.height=64;t.format=f;t.mipmaps=false;t.repeat=true;if(layers){t.dimension=TextureDimension::Texture2DArray;t.arrayLayers=layers;}return g.createTexture(t);};
  TextureHandle maps[14]; for(auto&m:maps){m=small(PixelFormat::RGBA8,0);CHECK(m.valid());}
  auto atlas=small(PixelFormat::RGBA8,2),pages=small(PixelFormat::RGBA8,4); CHECK(atlas.valid()&&pages.valid());
  std::vector<float> zeros(60*64); std::vector<uint32_t> idx(300); for(size_t i=0;i<idx.size();++i)idx[i]=uint32_t(i%64);
  auto vb=g.createBuffer({BufferType::Vertex,Usage::Immutable,zeros.size()*4,zeros.data()}); auto ib=g.createBuffer({BufferType::Index,Usage::Immutable,idx.size()*4,idx.data()});
  std::vector<DrawIndexedIndirectCommand> cmds(8); for(int i=0;i<8;++i){cmds[i].indexCount=3*(i+1);cmds[i].instanceCount=1;cmds[i].firstIndex=3*i;cmds[i].firstInstance=i;}
  auto icpu=g.createBuffer({BufferType::Indirect,Usage::Dynamic,8*20,cmds.data()}); 
  std::vector<uint8_t> big(8*20+16*144+96); std::memcpy(big.data(),cmds.data(),160); auto igpu=g.createBuffer({BufferType::Storage,Usage::Dynamic,big.size(),big.data()});
  auto groups=g.createBuffer({BufferType::Storage,Usage::Dynamic,16*16,big.data()});
  auto shader=[&](const char*extra){std::string s=std::string(extra)+"vertex vs_main fragment fs_main mesh_main\n";ShaderDesc d;d.msl=strdup(s.c_str());return g.createShader(d);};
  auto pipe=[&](ShaderHandle s,PixelFormat f){PipelineDesc p;p.shader=s;p.attrs[0]={0,VertexFormat::Float3,0};p.attrCount=1;p.stride=60;p.indexType=IndexType::UInt32;p.colorFormat=f;return g.createPipeline(p);};
  auto plain=pipe(shader(""),PixelFormat::RGBA8), pbr=pipe(shader("#define NEMI_MODEL_SSR 1\n#define GPU_INSTANCE_BUFFER 1\n"),PixelFormat::RGBA8), vt=pipe(shader("#define NEMI_MODEL_SSR 1\n#define GPU_INSTANCE_BUFFER 1\n#define NEMI_MODEL_VT 1\n"),PixelFormat::RGBA8), rigid=pipe(shader("// NEMI_RIGID_MESH_ENTRY\n#define NEMI_INST 4\n"),PixelFormat::RGBA8);
  CHECK(plain.valid()&&pbr.valid()&&vt.valid()&&rigid.valid());
  std::vector<float> inst(8*36,0.f); for(int i=0;i<8;++i)inst[i*36+34]=float(i+1);
  uint32_t slots[4]={1,3,5,7}; uint32_t many[2]={2,900};
  auto* enc=dynamic_cast<MetalIndirectEncoder*>(dev.get()); auto* ord=dynamic_cast<MetalOrderedRuns*>(dev.get()); CHECK(enc&&ord);
  for(int round=0;round<5;++round){
    mockLog.clear(); mockLogging=true;
    CHECK(g.beginOffscreenFrame());
    uint32_t t1=0,t2=0,t3=0;
    if(g.supportsGpuEncodedIcb()){ g.setGpuIcbUniformBinding(true);
      t1=g.prepareGpuEncodedIndexedIcb(igpu,vb,ib,slots,4,inst.data(),4*144); CHECK(t1);
      CHECK(!g.prepareGpuEncodedIndexedIcb(igpu,vb,ib,many,2,inst.data(),2*144));
      std::vector<GpuIcbVirtualMaterial> v(4); for(auto&m:v){m.physicalAtlas=atlas;m.pageTable=pages;m.params[0]=1;m.params[1]=4;m.hasPbr=true;for(int i=0;i<6;++i)m.pbrTextures[i]=maps[i];for(auto&f:m.pbrU2)f=.5f;}
      t2=g.prepareGpuEncodedIndexedIcbWithVirtualMaterials(igpu,vb,ib,slots,4,inst.data(),4*144,v.data()); CHECK(t2||!getenv("NEMI_EXPERIMENTAL_ICB_PER_COMMAND_VT"));
      std::vector<GpuIcbPbrMaterial> b(4); for(auto&m:b){for(int i=0;i<6;++i)m.textures[i]=maps[i+2];}
      t3=g.prepareGpuEncodedIndexedIcbWithPbrMaterials(igpu,vb,ib,slots,4,inst.data(),4*144,b.data()); CHECK(t3||!getenv("NEMI_EXPERIMENTAL_ICB_PER_COMMAND_PBR"));
      g.finishGpuEncodedIcbPreparation();
    }
    MetalOrderedRange pg[2]={{0,3},{3,5}};
    uint32_t o1=ord->prepareOrderedRuns(igpu,ib,0,8,160,{}),o2=ord->prepareOrderedRuns(igpu,ib,0,8,160,pg); CHECK(o1&&o2);
    CHECK(!ord->prepareOrderedRuns(igpu,ib,0,800,160,{}));
    PassDesc p; p.colorTarget=color; p.depthTarget=depth; g.beginPass(p);
    g.setPipeline(plain); g.setVertexBuffer(vb); g.setIndexBuffer(ib); g.setUniforms(0,inst.data(),inst.size()*4);
    float u[16]={1}; g.setUniforms(1,u,64); for(int i=0;i<13;++i)g.setTexture(i,maps[i]);
    CHECK(g.drawIndexedIndirect(icpu,0,8,20)==g.supportsMultiDrawIndirect());
    CHECK(g.drawIndexedGpuIndirect(igpu,20)); CHECK(!g.drawIndexedGpuIndirect(igpu,big.size()));
    CHECK(enc->drawIndirectSlots(igpu,slots,4)); CHECK(enc->drawIndirectInstances(igpu,20,160,144)); g.setUniforms(0,inst.data(),inst.size()*4);
    if(!g.supportsMultiDrawIndirect())g.setPipeline(pbr); CHECK(ord->drawOrderedRuns(o1,0,UINT32_MAX)); CHECK(!ord->drawOrderedRuns(o2,0,4)); CHECK(ord->drawOrderedRuns(o2,3,5)); CHECK(!ord->drawOrderedRuns(o1+77,0,1));
    if(t1)CHECK(g.executeGpuEncodedIndexedIcb(t1));
    g.setPipeline(pbr);
    if(t3)CHECK(g.executeGpuEncodedIndexedIcb(t3));
    CHECK(g.drawIndexedIndirect(icpu,0,8,20)==g.supportsMultiDrawIndirect());
    CHECK(ord->drawOrderedRuns(o2,0,3)); CHECK(ord->drawOrderedRuns(o2,0,3));
    if(t2){g.setPipeline(vt);g.setTexture(13,atlas);g.setTexture(14,pages);CHECK(g.executeGpuEncodedIndexedIcb(t2));}
    g.setPipeline(rigid); g.setUniforms(0,inst.data(),4*144); std::vector<uint8_t> k(368);
    if(g.supportsMeshletTables()){
      CHECK(enc->drawCookedMeshInstances(30,0,0,k.data(),368,{groups,2,5},inst.data(),4*144,3));
      CHECK(enc->drawCookedMeshInstances(30,0,0,k.data(),368,{groups,2,5},inst.data(),4*144,3));
      CHECK(!enc->drawCookedMeshInstances(30,0,0,k.data(),368,{groups,2,5},inst.data()+36,4*144,3));
    }
    g.drawIndexed(6);
    g.endPass();
    PassDesc h; h.colorTarget=hdr; g.beginPass(h); g.setAsyncPipelineVariants(true); g.setPipeline(plain); g.setVertexBuffer(vb); g.setIndexBuffer(ib); g.setUniforms(0,inst.data(),144); g.drawIndexed(3); g.endPass();
    g.endFrame(); mockLogging=false;
    if(round==4&&getenv("SHOW"))for(auto&l:mockLog)puts(l.c_str());
  }
  printf("hdr draws in the last frame %zu, icb bytes %zu, mesh draws %llu tables %llu, executes %zu\n",logged("drawIndexedPrimitives:indexCount"),g.gpuIcbInstanceUploadBytes(),(unsigned long long)g.meshDrawCount(),(unsigned long long)g.meshletTableDrawCount(),logged("executeCommands"));
  CHECK(g.enableModelGpuCounters(true)); size_t models=0;
  for(int f=0;f<5;++f){g.beginFrame(64,48);PassDesc q;g.beginPass(q);for(int i=0;i<3;++i){g.sampleModelGpuCounter(i,true);g.sampleModelGpuCounter(i,false);}g.endPass();g.endFrame();models+=g.takeModelGpuCounters().size();}
  g.waitIdle();models+=g.takeModelGpuCounters().size();printf("models %zu\n",models);
  // a broken GPU
  mockFail=true; g.beginOffscreenFrame(); int late=0; g.readBufferAsync(vb.valid()?groups:groups,16,[&](std::vector<uint8_t>b){late+=b.empty()?1:100;}); g.endFrame(); g.waitIdle(); mockFail=false;
  CHECK(!g.gpuHealthy()); CHECK(!g.beginOffscreenFrame()); g.beginFrame(64,48); g.endFrame(); CHECK(late==1);
  dev.reset(); return bad;
}
