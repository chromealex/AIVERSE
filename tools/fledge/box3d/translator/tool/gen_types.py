import os; ROOT_=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
import sys; sys.argv=['x']; sys.path.insert(0,ROOT_+'/tool')
from c2f import *
setup(); T.CACHE.clear()
seen,ens=pickle.load(open(ROOT_+'/ast/recs.pkl','rb'))
t=None; recs={}
for f in allasts():
    a=load(f); t2=T(a,'types'); 
    for k,v in t2.records.items(): recs.setdefault(k,v)
    t=t or t2; t.enumtypes|=t2.enumtypes
    for k,v in t2.typedefs.items(): t.typedefs.setdefault(k,v)
t.records=recs
DROP=set("""b3HullMap_bucket b3HullMap_itr b3HullMap b3MeshMap_bucket b3MeshMap_itr b3MeshMap b3MaterialMap_bucket b3MaterialMap_itr b3MaterialMap b3VertexMap_bucket b3VertexMap_itr b3VertexMap b3NameMap_bucket b3NameMap_itr b3NameMap b3GeometryHashMap_bucket b3GeometryHashMap_itr b3GeometryHashMap b3GeometryEntry b3GeometryRegistry b3RegistrySlot b3SolverBlock b3Version b3AtomicInt b3AtomicU32 b3AtomicI64 b3Vec3 b3Vec2 b3Pos b3StackEntry b3Stack b3OverflowBlock b3ArenaSharedState b3Arena b3Block b3BlockAllocator b3V32 b3128 b3FloatW4 b3SyncBlock b3SolverStage b3NameEntry b3Sensor b3QHListNode b3QHVertex b3QHHalfEdge b3QHFace b3HorizonFrame b3HullBuilder b3HullWorkSizes b3BoxHull b3VertexNode b3SpatialHash b3WeldData b3RingEncoder b3VertexRing b3VertexRingEntry b3SnapHeader b3SnapReader b3WorkerContext b3BlockDim b3SensorTaskContext b3SensorQueryContext b3JointPair b3SharedHull b3SharedMesh b3HullInstance b3MeshInstance b3DebugPoint b3DebugLine b3CompoundData b3HullData b3MeshData b3MeshNode b3HeightFieldData b3World b3TaskContext b3StepContext b3DynamicTree b3TreeView b3Capacity b3Bucket b3NodePair b3IndexPair b3PairContext b3CandidatePair b3CompoundPairContext b3CrossContext b3TriangleQueryContext b3MeshDef b3MeshPairContext b3Shape b3Contact b3JointSim b3ContactCache b3MeshContact b3ConvexContact b3WidePrepareSpan b3ContactPrepareSpan b3MeshPrepareSpan b3JointPrepareSpan b3ConvexConstraintW4 b3ConvexConstraint4 b3GraphColor b3BitSet b3HashSet b3DebugShape b3DebugDraw b3NameCache b3WorldDef""".split())
hand=open(ROOT_+'/tool/types_hand.fdg').read()
for m in re.finditer(r'^(value )?struct (\w+)',hand,re.M): DROP.add('b3'+m[2])
def dropf(f): return re.match(r'b3(Rec|Snap)',f)
out=[]; news=[]
def emit(k):
    r=recs[k]; n=tname(k); ref=t.isref(n) or n=='QueryFilter'; fs=[]
    for f in t.fields(r):
        q=f['type']['qualType']; ft=t.ct(q,True)
        nm_=fld(f['name'])
        if (n,nm_) in ARRF: ft='['+ft+']'
        if nm_ in('internal_value',): continue
        if q.replace('const','').strip()=='void *': ft='u64'
        fs.append((nm_,ft,q,t.comments(f)))
    out.append('\n'.join([c.replace('///','//') for c in t.comments(r)]+[('' if ref else 'value ')+f'struct {n} {{']+[x for nm_,ft,q,c in fs for x in ['\t'+y.replace('///','//') for y in c]+[f'\t{nm_}: {ft}']]+['}']))
    z=lambda ft,q: '0' if ft=='u64' else ('[]' if ft.startswith('[') and t.arrlen(q) is None else t.zeroq(q))
    x_=', '.join(f'{nm_}: {z(ft,q)}' for nm_,ft,q,c in fs)
    x_=x_.replace('array(4, NO_CONTACT)','map(range(0, 4), _i => NO_CONTACT)')
    if 'TODO' not in x_ and 'new_world()' not in x_ and 'new_debug_draw()' not in x_ and f'fn new_{snake(n)}()' not in hand: news.append(f'fn new_{snake(n)}() -> {n} {{\n\treturn {n} {{ '+x_+' }\n}')
    if ref:
        cp=[]; st=[]
        for nm_,ft,q,c in fs:
            isp=q.rstrip().endswith('*')
            if ft.startswith('[') and not isp and not q.startswith('b3Dyn'):
                el=ft[1:-1]; ln=t.arrlen(q)
                if t.isref(el): cp.append(f'{nm_}: map(a.{nm_}, x => copy_{snake(el)}(x))'); st.append(f'\tfor i in 0..{ln} {{ set_{snake(el)}(to.{nm_}[i], a.{nm_}[i]) }}')
                else: cp.append(f'{nm_}: copy(a.{nm_})'); st.append(f'\tfor i in 0..{ln} {{ to.{nm_}[i] = a.{nm_}[i] }}')
            elif t.isref(ft) and not isp: cp.append(f'{nm_}: copy_{snake(ft)}(a.{nm_})'); st.append(f'\tset_{snake(ft)}(to.{nm_}, a.{nm_})')
            else: cp.append(f'{nm_}: a.{nm_}'); st.append(f'\tto.{nm_} = a.{nm_}')
        if not re.search('Context$|^World|Broad|Events$|Def$|ConstraintGraph|SolverSet',n) or n in('JointDef',):
          if not n.endswith('W4'):
              news.append(f"fn copy_{snake(n)}(a: {n}) -> {n} {{\n\treturn {n} {{ "+', '.join(cp)+' }\n}')
              news.append(f"fn set_{snake(n)}(to: {n}, a: {n}) {{\n"+'\n'.join(st)+'\n}')
names=[]
for k in list(seen)+[k for k in recs if k.endswith('W4') and k!='b3FloatW4']+[k for k in recs if (k.startswith('b3') or re.match(r'(World|Draw|Explosion)\w*Context$',k)) and k not in seen and not k.startswith('b3DynamicArray') and not k.startswith('b3RecArgs')]:
    if k in DROP or dropf(k) or k in names or k not in recs: continue
    names.append(k)
    emit(k)
cons=[]
for l in ['PI: f32 = 3.1415927','DEG_TO_RAD: f32 = 0.017453292','RAD_TO_DEG: f32 = 57.29578','MIN_SCALE: f32 = 0.01','TWO_PI: f32 = 6.2831855','PI_OVER_TWO: f32 = 1.5707964','PI_OVER_FOUR: f32 = 0.7853982','SQRT3: f32 = 1.7320508','HUGE: f32 = 1.0e5','MAX_WORKERS = 32','GRAPH_COLOR_COUNT = 24','CONTACT_MANIFOLD_COUNT_BUCKETS = 8','LINEAR_SLOP: f32 = 0.005','MIN_CAPSULE_LENGTH: f32 = LINEAR_SLOP','MIN_FRICTION_WEIGHT: f32 = 1e-10','OVERLAP_SLOP: f32 = 0.1*LINEAR_SLOP','MAX_ROTATION: f32 = 0.25*PI','SPECULATIVE_DISTANCE: f32 = 4.0*LINEAR_SLOP','MESH_REST_OFFSET: f32 = 1.0*LINEAR_SLOP','CONTACT_RECYCLE_DISTANCE: f32 = 10.0*LINEAR_SLOP','CONTACT_RECYCLE_ANGULAR_DISTANCE: f32 = 0.99240386','MAX_AABB_MARGIN: f32 = 0.05','AABB_MARGIN_FRACTION: f32 = 0.125','TIME_TO_SLEEP: f32 = 0.5','MAX_RESTITUTION_ITERATIONS = 63','MAX_MANIFOLD_POINTS = 4','GYROSCOPIC_ITERATIONS = 1','MAX_HULL_VERTICES = 128','MAX_HULL_FACES = 128','MAX_HULL_EDGES = 128','PARALLEL_EDGE_TOL: f32 = 0.005','MAX_SHAPE_CAST_POINTS = 128','SHAPE_POWER = 22','CHILD_POWER = 20','MAX_SHAPES = 1<<SHAPE_POWER','MAX_CHILD_SHAPES = 1<<CHILD_POWER','OVERFLOW_INDEX = GRAPH_COLOR_COUNT-1','DYNAMIC_COLOR_COUNT = GRAPH_COLOR_COUNT-4','MAX_CLIP_POINTS = 64','NULL_INDEX = -1','BOUNDARY_EDGE_ANGLE = -128','HULL_VERSION: u64 = 0x6B1E39D4A87C25F3','MESH_VERSION: u64 = 0x24AA0BF74682501D','HEIGHT_FIELD_VERSION: u64 = 0x5A69A297D7ACE1CD','COMPOUND_VERSION: u64 = 0xD1FF25F04CA21D1F','FLT_MAX: f32 = 3.4028235e38','FLT_MIN: f32 = 1.1754944e-38','FLT_EPSILON: f32 = 1.1920929e-7']: cons.append('const '+l)
for k,(f,es) in ens.items():
    if '/usr' in f or f=='?' or re.match(r'b3_?(rec|Rec)',es[0][0]) or not es[0][0].startswith('b3'): continue
    cons.append('')
    for a,b in es: cons.append(f'const {const(a)} = {b}')
open(ROOT_+'/out/types.fdg','w').write('// Types and constants\nuse simd\n\n'+'\n'.join(cons)+'\n\nfn make_infinity() -> f32 {\n\tlet zero: f32 = 0.0\n\treturn 1.0/zero\n}\nlet INFINITY: f32 = make_infinity()'+'\n\n'+hand+'\n'+'\n\n'.join(out)+'\n\n'+'\n\n'.join(news)+'\n')
t=open(ROOT_+'/out/types.fdg').read()
t=re.sub(r'\tuser_context: u64\n','',t); t=re.sub(r', user_context: (0|a\.user_context)','',t); t=re.sub(r'\tto\.user_context = .*\n','',t)
open(ROOT_+'/out/types.fdg','w').write(t)
print(len(names)); print(' '.join(names))
