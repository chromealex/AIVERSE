#include <deque>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <map>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <array>
#include <queue>
#include <set>
#include <mutex>
#include <atomic>
#include <thread>
#include <condition_variable>
#include <iostream>
#include <fstream>
#include "engine/fx/SpectraFxCueInbox.h"
#include "engine/fx/SpectraFxGraphAsset.h"
#include "engine/fx/SpectraFxGraphAuthoring.h"
#include "engine/fx/SpectraFxEmitterAsset.h"
#include "engine/fx/SpectraFxGpuEmitterAsset.h"
#include "iface.h"
namespace F=nemi::fx;
static void bits(std::string&o,float v){char b[20];uint32_t x;memcpy(&x,&v,4);snprintf(b,20,"%08x ",x);o+=b;}
static std::string cmds(const F::SpectraFxCommandQueue&q){std::string o;for(auto&c:q.pending_){o+=c.effect+" "+std::to_string(c.key)+" ";for(float v:{c.pos.x,c.pos.y,c.pos.z,c.dir.x,c.scale,c.tint.x,c.tint.y,c.tint.z,c.tint.w})bits(o,v);o+=std::to_string(int(c.kind))+";";}return o;}
static F::SpectraFxCue cueOf(const CueIn&c){F::SpectraFxCue r;r.id=c.id;r.action=F::SpectraFxCue::Action(c.action);r.key=c.key;r.position={c.v[0],c.v[1],c.v[2]};r.scale=c.v[3];r.tint={c.v[4],c.v[5],c.v[6],c.v[7]};return r;}
static F::SpectraFxCueBridge& bridge(){static F::SpectraFxCueBridge b=[]{F::SpectraFxCueBridge b;for(uint32_t i=0;i<8;++i)b.bind(i,{"e"+std::to_string(i)});return b;}();return b;}
static std::string graphFile(const std::string&t,const CueIn&c,bool params){F::SpectraFxGraphAsset a;std::string e="x";if(!F::SpectraFxGraphAssetCodec::readText(t,a,&e))return "! "+e;std::string o=e+a.name+" "+F::SpectraFxGraphAssetCodec::write(a).dump(-1);F::SpectraFxCommandQueue q(256);auto r=params?a.graph.execute(cueOf(c),a.defaults,bridge(),q):a.graph.execute(cueOf(c),bridge(),q);o+=" "+std::to_string(r.emitted)+" "+std::to_string(r.rejected)+" "+std::to_string(r.valid)+cmds(q);return o;}
static std::string edits(const std::vector<Edit>&l){F::SpectraFxGraphAuthoring a(F::SpectraFxGraphAuthoring::createDefault(3));std::string o;for(auto&x:l){F::SpectraFxNode n;n.kind=F::SpectraFxNodeKind(x.kind);n.source=x.source;n.factor=x.factor;n.cueId=x.cue;n.parameter=x.name;std::string e;bool ok=x.what==0?a.append(n,&e):x.what==1?a.update(x.place,n,&e):x.what==2?a.remove(x.place,&e):a.connect(x.place,x.source,&e);o+=std::to_string(ok)+e+";";}F::SpectraFxGraphAsset g;g.name="n";g.graph=a.graph();return o+std::to_string(a.revision())+F::SpectraFxGraphAssetCodec::write(g).dump(-1);}
static std::string emitter(const std::string&t){F::SpectraFxEmitterProgram p;std::string e="x";if(!F::SpectraFxEmitterAssetCodec::readText(t,p,&e))return "! "+e;return e+std::to_string(p.validate(&e))+e+F::SpectraFxEmitterAssetCodec::write(p).dump(-1);}
static std::string gpu(const std::string&t){F::SpectraFxHybridEmitter::Config c;std::string e="x";if(!F::SpectraFxGpuEmitterAsset::readText(t,c,&e))return "! "+e;std::ostringstream o;o<<e<<int(c.backend.preference)<<' '<<uint32_t(c.backend.required)<<' '<<c.backend.particles<<c.backend.allowCpuFallback<<c.cpuEffect<<'|'<<c.impactEffect<<'|';auto&a=c.appearance;std::string b;for(float v:{a.color.x,a.color.y,a.color.z,a.radius,a.crystalThicknessRatio,a.crystalNormal.x,a.crystalNormal.y,a.crystalNormal.z,a.crystalVariation,a.crystalTumbleTurns})bits(b,v);auto&n=c.environment;for(float v:{n.acceleration.x,n.acceleration.y,n.acceleration.z,n.damping,n.groundHeight,n.restitution,n.tangentRetention})bits(b,v);auto&s=c.spawning;for(float v:{s.particlesPerSecond,s.particlesPerMeter,s.lifetime,s.speed,s.spread,s.radius,c.lod.nearDistance,c.lod.farDistance,c.lod.farSpawnScale})bits(b,v);o<<b<<a.additive<<int(a.shape)<<a.crystalEdgeAA<<' '<<a.crystalSeed<<' '<<n.collideGround<<n.reportImpacts<<' '<<s.startupBurst<<' '<<s.seed<<' '<<s.maxSpawnsPerFrame<<' '<<int(s.shape)<<c.lod.cullBeyondFar<<int(c.quality)<<c.autoSpawnGpu<<c.gpuIndirectCompaction<<c.allowUnsortedAlpha<<c.gpuSortAlpha<<int(c.cpuFallback);return o.str();}
static std::string order(const std::vector<CueIn>&l,size_t limit){F::SpectraFxCueInbox b(65536);for(auto&c:l)b.pending_.push_back(cueOf(c));std::string o;b.drainPrioritized([](const F::SpectraFxCue&c){return c.scale;},[&](const F::SpectraFxCue&c){o+=std::to_string(c.id)+" ";return true;},limit);return o;}
static void timed(int what,int n,const std::string&t,const std::vector<CueIn>&l){volatile size_t sink=0;
 if(what==0){auto j=nemi::Json::parse(t);for(int i=0;i<n;++i){F::SpectraFxGraphAsset a;sink=sink+F::SpectraFxGraphAssetCodec::read(j,a);}}
 if(what==1){F::SpectraFxGraphAsset a;F::SpectraFxGraphAssetCodec::readText(t,a);for(int i=0;i<n;++i)sink=sink+F::SpectraFxGraphAssetCodec::write(a).size();}
 if(what==2){F::SpectraFxGraphAsset a;F::SpectraFxGraphAssetCodec::readText(t,a);auto c=cueOf(l[0]);c.key=0;F::SpectraFxCommandQueue q(1<<20);for(int i=0;i<n;++i){sink=sink+a.graph.execute(c,a.defaults,bridge(),q).emitted;q.pending_.clear();}}
 if(what==3){auto j=nemi::Json::parse(t);for(int i=0;i<n;++i){F::SpectraFxEmitterProgram p;sink=sink+F::SpectraFxEmitterAssetCodec::read(j,p);}}
 if(what==4){auto j=nemi::Json::parse(t);for(int i=0;i<n;++i){F::SpectraFxHybridEmitter::Config c;sink=sink+F::SpectraFxGpuEmitterAsset::read(j,c);}}
 if(what==5){std::deque<F::SpectraFxCue> q;for(auto&c:l)q.push_back(cueOf(c));for(int i=0;i<n;++i)sink=sink+F::rankPresentationCues(q,256,[](const F::SpectraFxCue&c){return c.scale;}).size();}
 if(what==6){for(int i=0;i<n;++i){F::SpectraFxGraphAuthoring a(F::SpectraFxGraphAuthoring::createDefault(3));F::SpectraFxNode g;g.kind=F::SpectraFxNodeKind::Scale;g.source=1;for(int k=0;k<8;++k)a.append(g);a.remove(4);sink=sink+a.revision();}}
 if(what==7){F::SpectraFxEmitterProgram p;F::SpectraFxEmitterAssetCodec::readText(t,p);for(int i=0;i<n;++i)sink=sink+p.validate();} if(what==8)for(int i=0;i<n;++i){F::SpectraFxGraphAsset a;sink=sink+F::SpectraFxGraphAssetCodec::readText(t,a);}
 if(what==9)for(int i=0;i<n;++i){F::SpectraFxEmitterProgram p;sink=sink+F::SpectraFxEmitterAssetCodec::readText(t,p);}
 if(what==10)for(int i=0;i<n;++i){F::SpectraFxHybridEmitter::Config c;sink=sink+F::SpectraFxGpuEmitterAsset::readText(t,c);}}
