import re
import sys
# make.py HERE OLD TO: the old code with what a test of it needs changed, as one file with the test
HERE=sys.argv[1]+'/'; S=sys.argv[2]+'/engine/'; T=sys.argv[3]+'/'
g=open(S+'render/Renderer3DModelGpu.cpp').read()
g=re.sub(r'#include "(?!engine/)(\.\./)?([^"]+)"',lambda m:'#include "engine/'+('' if m[1] else 'render/')+m[2]+'"',g)
g=g.replace('static const bool','const bool').replace('static const uint32_t','const uint32_t').replace('#if defined(__APPLE__)','#if 1')
n=g.count('.prim<')
g=g.replace('a.prim<b.prim','rankOf(a.prim)<rankOf(b.prim)').replace('foreign[j]>=buckets[k].prim && foreign[j]<=buckets[k+1].prim','rankOf(foreign[j])>=rankOf(buckets[k].prim) && rankOf(foreign[j])<=rankOf(buckets[k+1].prim)')
assert g.count('rankOf')==6
# rows between pages keep what an earlier use of the same memory left there: nothing reads them, so they are cleared here
assert 'n<page.slots;++n,row+=36)row[32]' in g
g=g.replace('n<page.slots;++n,row+=36)row[32]','n<page.slots;++n,row+=36)std::fill_n(row,36,0.f),row[32]')
open(T+'gpu.inc','w').write(g)
c=open(S+'render/fledge/GpuCommands.cpp').read()
c=c.replace('static const GpuDrawPolicy p{','static GpuDrawPolicy p; p = GpuDrawPolicy{').replace('static const bool compact','const bool compact')
open(T+'commands.inc','w').write(c)
r=open(S+'render/Renderer3DModelReplay.cpp').read()
a=r.index('bool MacroSurfacePass::icbMaterialEligible'); b=r.index('// Conservative subset of the existing GPU ICB')
open(T+'fine.inc','w').write('namespace nemi::render {\n'+r[a:b]+'}\n')
t=open(HERE+'batches/t.cpp').read()
h=t[:t.index('struct Floats {')]
h=h.replace('#include "recorder.h"','''#include "recorder.h"
#define NEMI_STRATA_STAGING_ENABLED 1
#define __APPLE__ 1
#include "engine/gfx/metal/MetalOrderedRuns.h"
#include "engine/gfx/metal/MetalIndirectSlots.h"
#undef __APPLE__''',1)
h=h.replace('bool MacroSurfacePass::icbMaterialEligible(const Renderer3D&, const ModelItem&) const { return testCard; }\n','')
h=re.sub(r'bool Renderer3D::canSubmitStrataGpuPacket\(.*\n','',h)
h=re.sub(r'void ModelSubmissionLog::record\(.*\n','void ModelSubmissionLog::record(Renderer3D& r, const ModelItem& it, int phase, ModelSubmissionKind kind, gfx::PipelineHandle p) { sentNow.insert(sentNow.end(), {&it - r.modelItems_.data(), int(kind) >= 3 ? int(kind) : 0, p.id}); }\n',h)
h=h.replace('static std::vector<int64_t> marks,','static std::vector<int64_t> sentNow; static std::vector<int64_t> marks,',1)
h=h.replace('#undef acquire','''#undef acquire
#include "'''+T+'''fine.inc"
#include <map>
static std::map<const nemi::render::Primitive*, uint64_t> ranks; static uint64_t rankOf(const nemi::render::Primitive* p) { return ranks.at(p); }
#include "'''+T+'''gpu.inc"
''',1)
m=open(HERE+'card/main.inc').read(); m=m[:m.index('int main(')]+open(HERE+'clusters/main.inc').read()
open(T+'t.cpp','w').write(h+m)
