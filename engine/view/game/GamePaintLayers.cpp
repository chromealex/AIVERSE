#include "engine/core/HashPrimitives.h"
#include "GamePaintLayers.h"
#include "GameView.h"
#include "engine/render/shaders/generated/game_paint.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>
namespace nemi::game {
namespace {
// ArmyUnitModelLayer.BuildCoastDistance: chamfer distance (1, 1.414214) to the sea / land edge in texels, negative on
// land, 3x3 (1 2 1) smoothing of the staircase, stored as .5 + d / 64 (clamped) in R.
void coastDistance(const std::vector<uint8_t>& sea,int w,int h,std::vector<uint8_t>& out){
 std::vector<float> d(size_t(w)*h);
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  const size_t i=size_t(y)*w+x;const bool s=sea[i]!=0;
  const bool edge=(x>0&&(sea[i-1]!=0)!=s)||(x+1<w&&(sea[i+1]!=0)!=s)||(y>0&&(sea[i-size_t(w)]!=0)!=s)||(y+1<h&&(sea[i+size_t(w)]!=0)!=s);
  d[i]=edge?.5f:32.f;
 }
 for(int pass=0;pass<2;++pass){const int st=pass==0?1:-1;
  for(int y=pass==0?0:h-1;y>=0&&y<h;y+=st)for(int x=pass==0?0:w-1;x>=0&&x<w;x+=st){
   const size_t i=size_t(y)*w+x;const int px=x-st,py=y-st;float v=d[i];
   if(px>=0&&px<w)v=std::min(v,d[size_t(y)*w+px]+1.f);
   if(py>=0&&py<h){v=std::min(v,d[size_t(py)*w+x]+1.f);if(x>0)v=std::min(v,d[size_t(py)*w+x-1]+1.414214f);if(x+1<w)v=std::min(v,d[size_t(py)*w+x+1]+1.414214f);}
   d[i]=v;
  }}
 for(size_t i=0;i<d.size();++i)if(!sea[i])d[i]=-d[i];
 out.assign(size_t(w)*h*4,255);
 for(int y=0;y<h;++y)for(int x=0;x<w;++x){
  float v=0;for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx){
   const int sx=std::clamp(x+dx,0,w-1),sy=std::clamp(y+dy,0,h-1);v+=d[size_t(sy)*w+sx]*(dx==0?2.f:1.f)*(dy==0?2.f:1.f)/16.f;}
  const uint8_t b=uint8_t(std::lround(std::clamp(.5f+v/64.f,0.f,1.f)*255.f));
  const size_t i=(size_t(y)*w+x)*4;out[i]=out[i+1]=out[i+2]=b;
 }
}
}
// Cells of a map with an id and a colour each: the ownership look of OpenWar's ArmyMapWorld.shader, on low material
// quality its mobile variant (engine/render/shaders/game_paint.fdg). Texture 0: rgb the colour of the palette, a the id.
void GamePaintLayers::drawCells(render::Renderer3D& r,gfx::Device& dev,render::PaintLayer& p,const MapGrid& g,const GameView& view,int id,double time){
 auto& l=layers_[id];
 if(!cellPipe_.valid()){
  if(cellShader_.valid()){retirement_->retire(cellShader_);cellShader_={};}
  gfx::ShaderDesc sd;sd.glslVertex=render::game_paint::cells::kVertex;sd.glslFragment=render::game_paint::cells::kFragment;sd.msl=render::game_paint::cells::kMetal;sd.textureSlots=2;sd.label="paint cells";cellShader_=dev.createShader(sd);
  gfx::PipelineDesc pd;pd.shader=cellShader_;pd.attrs[0]={0,gfx::VertexFormat::Float3,0};pd.attrCount=1;pd.stride=sizeof(render::MeshVertex);
  pd.indexType=gfx::IndexType::UInt32;pd.depthWrite=false;pd.cull=gfx::CullMode::None;pd.blend=gfx::BlendMode::Alpha;
  if(cellShader_.valid())cellPipe_=dev.createPipeline(pd);
  if(!cellPipe_.valid()){std::fprintf(stderr,"[paint] cells: %s\n",dev.lastError().c_str());return;}
 }
 const int d=std::max(1,p.density),tw=p.cellsW*d,th=p.cellsH*d;
 if(!l.canvas.handle().valid()){l.canvas.setRetirementOwner(retirement_.get());if(!l.canvas.init(dev,tw,th))return;p.cellsDirty=true;}
 if(p.cellsDirty||p.paletteDirty){
  l.bytes.resize(size_t(tw)*th*4);
  for(int y=0;y<th;++y)for(int x=0;x<tw;++x){
   const uint8_t c=p.cells[size_t(y/d)*p.cellsW+size_t(x/d)];const size_t i=size_t(y)*tw+x;
   for(int k=0;k<3;++k)l.bytes[i*4+size_t(k)]=p.palette[size_t(c)*4+size_t(k)];
   l.bytes[i*4+3]=c;
  }
  if(!l.canvas.upload(0,0,tw,th,l.bytes.data(),tw*4))
   return; // retain palette/cell dirty flags until GPU upload succeeds
  if(p.coast&&p.cellsDirty){   // the shoreline is static: rebuilt only when the sea mask changes
   std::vector<uint8_t> sea(size_t(tw)*th);uint64_t key=kFnv64Offset;
   for(size_t i=0;i<sea.size();++i){sea[i]=l.bytes[i*4+3]==p.seaId;key=fnvMix64(key,sea[i]);}
   if(key!=l.seaKey||!l.coast.valid()){
    std::vector<uint8_t> coast;coastDistance(sea,tw,th,coast);
    if(!l.coast.valid()){gfx::TextureDesc td;td.width=tw;td.height=th;td.filter=gfx::Filter::Linear;td.data=coast.data();td.label="paint coast";l.coast=dev.createTexture(td);}
    else dev.updateTexture(l.coast,0,0,tw,th,coast.data(),tw*4);
    if(!l.coast.valid())return; // retry without acknowledging stale coastline
    l.seaKey=key;
   }
  }
  p.cellsDirty=p.paletteDirty=false;
 }
 if(!l.canvas.flushChecked())return; // retain queued brush commands
 if(!l.mesh.vb.valid()){   // one quad over the bounds, at the terrain height of its centre + lift
  render::MeshBuilder mb;const float y=view.heightAt(g,p.x+p.w*.5f,p.z+p.h*.5f)+p.lift;
  mb.quad(render::float3{p.x,y,p.z},render::float3{p.x,y,p.z+p.h},render::float3{p.x+p.w,y,p.z+p.h},render::float3{p.x+p.w,y,p.z});
  auto mesh=mb.upload(dev);
  if(!mesh.vb.valid() || !mesh.ib.valid() || mesh.indexCount==0) {
   retirement_->retire(mesh.vb);retirement_->retire(mesh.ib);
   return; // no invalid GPU buffers in a deferred render packet
  }
  l.mesh=mesh;
 }
 struct U{render::mat4 vp;render::float4 bounds,size,border,style,outside,groundA,groundB,coastA,beach,shallow,earthNear,earthFar,foam;};
 const size_t o=size_t(p.outside)*4;
 auto c3=[](const std::array<float,3>& c){return render::float4{c[0],c[1],c[2],1};};
 const bool coast=p.coast&&l.coast.valid();
 U u{r.viewProj(),{p.x,p.z,p.w,p.h},{float(tw),float(th),p.smooth,p.borderWidth},{p.borderColor[0],p.borderColor[1],p.borderColor[2],p.borderColor[3]},
     {p.opacity,r.materialQuality()==render::MaterialQuality::Low?0.f:1.f,p.groundLinear?1.f:0.f,float(p.transparent)},
     {p.palette[o]/255.f,p.palette[o+1]/255.f,p.palette[o+2]/255.f,float(p.outside)/255.f},
     {p.groundScale,p.groundStrength,p.ground?1.f:0.f,p.flipHeight},{float(p.teamMin),float(p.teamMax),float(p.contextMin),float(p.contextMax)},
     {float(p.seaId),coast?1.f:0.f,float(std::fmod(time,3600.0)),p.coastDrop},c3(p.beach),c3(p.shallow),c3(p.earthNear),c3(p.earthFar),{p.foam[0],p.foam[1],p.foam[2],float(p.groundRelief)}};
 auto mesh=l.mesh;auto texture=l.canvas.handle();auto pipe=cellPipe_;auto coastTex=coast?l.coast:texture;
 r.queueSunVsmGameplayOverlay([u,mesh,texture,coastTex,pipe](gfx::Device& d){d.setPipeline(pipe);d.setUniforms(0,&u,sizeof(u));d.setTexture(0,texture);d.setTexture(1,coastTex);d.setVertexBuffer(mesh.vb);d.setIndexBuffer(mesh.ib);d.drawIndexed(mesh.indexCount);});
}
void GamePaintLayers::resetLayers(){
 if(dev_){
  for(auto& [id,l]:layers_){
   (void)id;
   l.canvas.shutdown(); // borrowed shared GPU completion owner
   retirement_->retire(l.coast);
   retirement_->retire(l.mesh.vb);
   retirement_->retire(l.mesh.ib);
  }
  // These programs may remain referenced by earlier drawCustom packets.
  retirement_->retire(pipe_);
  retirement_->retire(cellPipe_);
  retirement_->retire(shader_);
  retirement_->retire(cellShader_);
 }
 layers_.clear();memory_.clear();source_.reset();
 shader_={};pipe_={};cellShader_={};cellPipe_={};
 w_=h_=0;lastTime_=-1;revision_=0;
}
void GamePaintLayers::shutdown(){
 resetLayers();
 if(retirement_ && !retirement_->drain())
  throw std::runtime_error("GamePaintLayers shutdown: GPU idle barrier failed");
 retirement_.reset();
 dev_=nullptr;
}
void GamePaintLayers::draw(render::Renderer3D& r,gfx::Device& dev,const std::shared_ptr<render::PaintLayers>& source,
 const MapGrid& g,const GameView& view,const std::vector<uint8_t>* vision,double time,uint8_t viewer){
 if(!source)return; // The editor may also draw its edit scene using this view in the same frame.
 if(dev_ && dev_!=&dev)
  throw std::logic_error("GamePaintLayers: device changed without shutdown");
 if(!dev_){
  retirement_=std::make_unique<render::CanvasGpuRetirement>(dev,gpuDeviceLease_);
  dev_=&dev;
 }
 if(source!=source_||g.w!=w_||g.h!=h_||time<lastTime_||viewer!=viewer_)
  resetLayers(); // retain the owner and all queued GPU resources
 if(source->layers.empty()){resetLayers();return;}
 if(!source_){
  source_=source;w_=g.w;h_=g.h;viewer_=viewer;revision_=1;memory_.assign(size_t(w_)*h_,0);
 }
 if(!pipe_.valid()){
  if(shader_.valid()){retirement_->retire(shader_);shader_={};}
  gfx::ShaderDesc sd;sd.glslVertex=render::game_paint::brush::kVertex;sd.glslFragment=render::game_paint::brush::kFragment;sd.msl=render::game_paint::brush::kMetal;sd.textureSlots=1;sd.label="paint surface";shader_=dev.createShader(sd);
  gfx::PipelineDesc pd;pd.shader=shader_;pd.attrs[0]={0,gfx::VertexFormat::Float3,0};pd.attrCount=1;pd.stride=sizeof(render::MeshVertex);
  pd.indexType=gfx::IndexType::UInt32;pd.depthWrite=false;pd.cull=gfx::CullMode::None;pd.blend=gfx::BlendMode::Alpha;
  if(shader_.valid())pipe_=dev.createPipeline(pd);
  if(!pipe_.valid()){std::fprintf(stderr,"[paint] %s\n",dev.lastError().c_str());return;}
 }
 if(!pipe_.valid())return;
 const float dt=lastTime_<0?1.f:float(std::clamp(time-lastTime_,0.0,0.1));lastTime_=time;
 bool changed=false;
 for(size_t i=0;i<memory_.size();++i)if(!vision||(i<vision->size()&&(*vision)[i]==2)){
  uint8_t owner=i<g.territory.size()?g.territory[i]:0;if(owner!=memory_[i]){memory_[i]=owner;changed=true;}
 }
 if(changed)++revision_;
 for(auto it=layers_.begin();it!=layers_.end();)if(!source->layers.count(it->first)){
  it->second.canvas.shutdown();
  retirement_->retire(it->second.coast);
  retirement_->retire(it->second.mesh.vb);
  retirement_->retire(it->second.mesh.ib);
  it=layers_.erase(it);
 }else ++it;
 for(auto& [id,p]:source->layers){
  if(p.categorical){drawCells(r,dev,p,g,view,id,time);continue;}
  auto& l=layers_[id];const bool field=p.territoryOwner>0;
  if(!p.textureId&&!l.canvas.handle().valid()){
   const int tw=field?w_:std::min(p.width,r.materialQuality()==render::MaterialQuality::Low?512:2048);
   const int th=field?h_:std::max(1,p.height*tw/p.width);
   l.canvas.setRetirementOwner(retirement_.get());if(!l.canvas.init(dev,tw,th))continue;
   l.value.assign(size_t(w_)*h_,0);l.target=l.value;l.bytes.assign(size_t(w_)*h_*4,0);
   l.uploadRetry=false;
  }
  if(field){
   // Compact scalar source, smoothed in CPU space then sampled bilinearly by the GPU.
   // The authoritative ownership is never read back from the rendered texture.
   int x0=w_,y0=h_,x1=-1,y1=-1;
   for(int y=0;y<h_;++y)for(int x=0;x<w_;++x){
    int i=y*w_+x;
    if(l.revision!=revision_){
    float sum=0;
    for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx){int xx=x+dx,yy=y+dy;if(xx>=0&&yy>=0&&xx<w_&&yy<h_&&memory_[yy*w_+xx]==p.territoryOwner)sum+=float((dx==0?2:1)*(dy==0?2:1))/16;}
    l.target[i]=0.5f*sum+0.5f*(memory_[i]==p.territoryOwner?1.f:0.f);
    }
    float& v=l.value[i];v+=std::clamp(l.target[i]-v,-dt*5,dt*5);
    uint8_t a=uint8_t(std::clamp(v*255,0.f,255.f)+0.5f);
    if(a!=l.bytes[size_t(i)*4+3]){l.bytes[size_t(i)*4+3]=a;x0=std::min(x0,x);y0=std::min(y0,y);x1=std::max(x1,x);y1=std::max(y1,y);}
   }
   l.revision=revision_;
   // A previously failed partial upload left the CPU bytes newer than
   // the target texture; retry the complete known image, even if no
   // per-cell difference is visible this frame.
   if(l.uploadRetry){x0=0;y0=0;x1=w_-1;y1=h_-1;}
   if(x1>=x0)
    l.uploadRetry=!l.canvas.upload(x0,y0,x1-x0+1,y1-y0+1,
                  l.bytes.data()+size_t(y0*w_+x0)*4,w_*4);
  }else{
   if(p.clear)l.canvas.clear();
   if(p.copyFrom){
    auto it=layers_.find(p.copyFrom);
    if(it==layers_.end() ||
       !l.canvas.blit(it->second.canvas.handle()))
     continue; // retry copy next frame, before accepting later strokes
    p.copyFrom=0;
   }
   for(auto& stroke:p.strokes)l.canvas.stroke(stroke);
  }
  p.clear=false;p.strokes.clear();
  if(!l.canvas.flushChecked())continue; // retry authored strokes next frame
  if(!p.surface)continue;
  gfx::TextureHandle sample=l.canvas.handle();
  if(p.textureId){auto it=layers_.find(p.textureId);if(it==layers_.end())continue;sample=it->second.canvas.handle();}
  if(!sample.valid())continue;
  // Rebuild only if the visibility/land mask changes; terrain geometry itself is stable.
  // Small flat maps share a single surface draw per layer.
  uint64_t key=kFnv64Offset;
  for(size_t i=0;i<g.flags.size();++i)key=fnvMix64(key,uint64_t(g.flags[i]) | (uint64_t(!vision||(i<vision->size()&&(*vision)[i]>0))<<8));
  if(key!=l.meshKey||!l.mesh.vb.valid()){
  render::MeshBuilder mb;
  for(int y=0;y<h_;++y)for(int x=0;x<w_;++x){
   int i=y*w_+x;if(p.landOnly&&!(g.flags[i]&kCellGround))continue;
   if(vision&&(size_t(i)>=vision->size()||(*vision)[i]==0))continue;
   if(x+1<p.x||y+1<p.z||x>p.x+p.w||y>p.z+p.h)continue;
   auto point=[&](float xx,float zz){return render::float3{xx,view.heightAt(g,xx,zz)+p.lift,zz};};
   mb.quad(point(float(x),float(y)),point(float(x),float(y+1)),point(float(x+1),float(y+1)),point(float(x+1),float(y)));
  }
  // Upload the replacement before retiring old frame-visible geometry.
  // On OOM, keep the last-good surface and retry next frame.
  if(mb.empty()){
   retirement_->retire(l.mesh.vb);retirement_->retire(l.mesh.ib);
   l.mesh={};l.meshKey=key;
  }else{
   auto replacement=mb.upload(dev);
   if(replacement.vb.valid() && replacement.ib.valid() && replacement.indexCount>0){
    retirement_->retire(l.mesh.vb);retirement_->retire(l.mesh.ib);
    l.mesh=replacement;l.meshKey=key;
   }else{
    retirement_->retire(replacement.vb);retirement_->retire(replacement.ib);
   }
  }
  }
  if(!l.mesh.vb.valid()||!l.mesh.ib.valid()||!l.mesh.indexCount)continue;
  struct U{render::mat4 vp;render::float4 bounds,color,style;};
  U u{r.viewProj(),{p.x,p.z,p.w,p.h},{p.color[0],p.color[1],p.color[2],p.color[3]},{p.opacity,p.border,0,0}};
  auto mesh=l.mesh;auto texture=sample;auto pipe=pipe_;
  r.queueSunVsmGameplayOverlay([u,mesh,texture,pipe](gfx::Device& d){d.setPipeline(pipe);d.setUniforms(0,&u,sizeof(u));d.setTexture(0,texture);d.setVertexBuffer(mesh.vb);d.setIndexBuffer(mesh.ib);d.drawIndexed(mesh.indexCount);});
 }
}
}
