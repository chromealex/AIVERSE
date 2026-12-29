namespace render {
using namespace nemi::render;
struct Device;
struct MeshBuilder { std::vector<nemi::render::MeshVertex> v; std::vector<uint32_t> ix;
  size_t vertexCount()const{return v.size();} const std::vector<nemi::render::MeshVertex>& vertices()const{return v;}
  void addVertex(float3 p,float3 n,uint32_t c){nemi::render::MeshVertex x{};x.pos=p;x.nrm=n;x.rgba=c;v.push_back(x);} void addTriangle(uint32_t a,uint32_t b,uint32_t c){for(auto i:{a,b,c})ix.push_back(i);}
  Mesh upload(Device&); };
struct Device{ int next=1; std::map<int,MeshBuilder> live; int idle=0; std::mt19937 g{9}; int made=0;
  bool waitForResourceIdle(){return true;} void destroyBuffer(gfx::BufferHandle h){live.erase(int(h.id));} };
inline Mesh MeshBuilder::upload(Device& d){Mesh m;m.vb.id=d.next++;m.ib.id=d.next++;d.live[int(m.vb.id)]=*this;d.made++;return m;}
}
namespace editor{struct Body{Json meta;};struct MapDoc{struct{Json worldExtra;std::vector<Body> bodies;int findBody(const std::string&)const{return 0;}}data;};}
struct Rend{ render::Device* d; std::vector<double> log;
 void num(const render::mat4& m){for(float x:m.m)log.push_back(x);}
 void drawMesh(const render::Mesh& m,const render::mat4& w,render::float4 c,uint32_t f=0){log.push_back(-1);num(w);for(float x:{c.x,c.y,c.z,c.w})log.push_back(x);log.push_back(f);if(d->live.count(int(m.vb.id))){auto&b=d->live[int(m.vb.id)];for(auto&v:b.v)for(float x:{v.pos.x,v.pos.y,v.pos.z,v.nrm.x,v.nrm.y,v.nrm.z,float(v.rgba)})log.push_back(x);for(auto i:b.ix)log.push_back(i);}}
 void drawModel(const render::ModelDraw& m){log.push_back(-2);log.push_back(double(m.model->path.size()));num(m.world);for(float x:{m.tint.x,m.tint.y,m.tint.z,m.tint.w})log.push_back(x);log.push_back(m.flags);log.push_back(m.materialMask?double(m.materialMask->size()):0);
  if(m.materials)for(auto&k:*m.materials)for(float x:{k.baseColor.x,k.baseColor.y,k.baseColor.z,k.baseColor.w,float(k.transparent),float(k.castShadow),float(k.alpha)})log.push_back(x);
  for(float x:{m.vertexParameters.x,m.vertexParameters.y,m.vertexParameters.z,m.vertexParameters.w,m.maxVertexOffsetMetres,float(m.useVertexParameters)})log.push_back(x);} };
struct StudioScene{
 struct Pre{std::string bodyId="b";};std::optional<Pre> planetPreview_=Pre{};Json planetLiveSnapshot_,planetForestModelCatalog_;std::string planetLiveProject_="p",planetLivePath_="m",planetForestModelProject_="p";uint64_t planetLiveRevision_=1;
 render::Device dev;render::Device* device_=&dev;Rend renderer_{&dev,{}};render::Camera cam;const render::Camera& viewCamera()const{return cam;}bool planetLiveTerrainVisible_=true;float planetLiveOccluderRadius_=9,planetAuthoredOccluderRadius_=8;
 std::map<uint32_t,std::unique_ptr<render::Model>> planetForestModels_,planetForestLogModels_;std::map<uint32_t,bool> planetForestEvergreen_;std::map<std::tuple<uint32_t,int,int>,std::vector<render::Material>> planetForestSeasonMaterials_;
 std::map<std::tuple<uint32_t,bool,uint32_t>,std::unique_ptr<render::Model>> planetForestRootModels_;struct{std::map<uint32_t,lib::worldprocess::PlanetArborTrunk> arborTrunks;}planetForestOverlays_;
 FAR
 std::map<int64_t,ForestFarChunk> planetForestFarChunks_;std::string planetForestFarBody_,planetForestFarProject_,planetForestFarPath_,planetForestFarEpoch_;uint64_t planetForestFarRevision_=0;using ForestVisualId=std::pair<int64_t,std::string>;std::map<ForestVisualId,float> planetForestDetailWeights_;
 std::chrono::steady_clock::time_point planetForestBlendTime_{};std::string planetForestBlendIdentity_;render::Mesh planetForestBlendProxy_,cube_;std::string lightingStatus_;
 void clearPlanetForestFarMesh(){for(auto&[c,k]:planetForestFarChunks_)dev.destroyBuffer(k.mesh.vb);planetForestFarChunks_.clear();}
 bool planetForestLiveCurrent(const editor::MapDoc&,const std::string&){return true;}
 void drawPlanetForestFarChunks(ROWS rows,float flora,int width,int height);void drawLivePlanetForestMeshes(const editor::MapDoc& doc,const std::string& projectPath,int width,int height);};
