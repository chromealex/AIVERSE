#include "engine/fx/SpectraCheckpointTimelineFile.h"
#include "engine/fx/SpectraDiagnosticBundle.h"
#include "iface.h"
using namespace nemi::spectra;
static GpuCheckpoint in(const C& c){GpuCheckpoint g;g.slots.resize(c.slots.size()/32);if(!g.slots.empty())memcpy((void*)g.slots.data(),c.slots.data(),g.slots.size()*128);g.remainingLifetime=c.lives;g.frameSerial=c.frame;g.shaderBirthSeed=c.seed;g.shaderBirthOrdinal=c.ord;g.shaderBirthSeedEnabled=c.seeded;g.freeSlotOrder=c.free;g.sourceTokens=c.tokens;memcpy(g.birthParameters.data(),c.birth,32);g.hostStateComplete=c.host;g.complete=c.complete;g.gpuOwnedAllocation=c.owned;g.aliveSlotOrder=c.alive;return g;}
static void outc(const GpuCheckpoint& g,C& c){c.slots.resize(g.slots.size()*32);if(!g.slots.empty())memcpy(c.slots.data(),g.slots.data(),g.slots.size()*128);c.lives=g.remainingLifetime;c.frame=g.frameSerial;c.seed=g.shaderBirthSeed;c.ord=g.shaderBirthOrdinal;c.seeded=g.shaderBirthSeedEnabled;c.free=g.freeSlotOrder;c.tokens=g.sourceTokens;memcpy(c.birth,g.birthParameters.data(),32);c.host=g.hostStateComplete;c.complete=g.complete;c.owned=g.gpuOwnedAllocation;c.alive=g.aliveSlotOrder;}
Side SIDE{
[](const C&c){return validOwnedGpuCheckpoint(in(c));},
[](const C&c,uint64_t r,size_t m,B&o){return encodeGpuCheckpointDiagnostic(in(c),r,o,m);},
[](const B&b){return validateGpuCheckpointDiagnostic(b);},
[](const B&b,uint32_t*o){GpuCheckpointRngTrailer t{7,7,7};bool k=decodeGpuCheckpointRng(b,t);memcpy(o,&t,12);return k;},
[](const C&c,const std::string&i,B&o){return encodeRestoreCheckpoint(in(c),i,o);},
[](const B&b,const std::string&i,C&o){GpuCheckpoint g;bool k=decodeRestoreCheckpoint(b,i,g);if(k)outc(g,o);return k;},
[](const B&p,uint32_t t,uint32_t u,B&o){return encodeTimelineCheckpoint(p,t,u,o);},
[](const B&b,uint32_t&t,uint32_t&u,B&o){return decodeTimelineCheckpoint(b,t,u,o);},
[](const B&b,std::vector<double>&n,std::string*js,B&zip,int frames){auto r=inspectGpuCheckpointDiagnostic(b);n={double(r.error),double(r.header.magic),double(r.header.physicalSlots),double(r.header.payloadCrc32),double(r.header.capturedRevision),double(r.header.gpuFrameSerial),double(r.hasRngMetadata),double(r.liveSlots),double(r.deadSlots),double(r.nonFiniteLiveSlots),double(r.invalidAgeSlots),double(r.invalidCpuLifetimeSlots),double(r.mismatchedLifeSlots),double(r.minLiveSlot),double(r.maxLiveSlot),r.minPosition[0],r.minPosition[1],r.minPosition[2],r.maxPosition[0],r.maxPosition[1],r.maxPosition[2],double(r.containsLivePositions)};if(r.structurallyValid()){n.push_back(r.rng.seed);n.push_back(r.rng.ordinal);}
 js[0]=gpuDiagnosticReportJson(r);js[1]=gpuDiagnosticReportJson(r,{false,true});js[2]=gpuDiagnosticReportJson(r,{true,false});
 std::vector<GpuSafeTimelineFrame> f;for(int i=0;i<frames;++i)f.push_back({uint32_t(i),uint32_t(i*7919u*104729u),uint32_t(i%3),1,2,3,i%2==0,i%5!=0});return makeSafeGpuDiagnosticZip(r,f,zip);},
};
