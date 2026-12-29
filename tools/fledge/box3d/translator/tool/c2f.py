import os; ROOT_=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
#!/usr/bin/env python3
"""C of Box3D -> first version in Fledge. c2f.py FILE.c... ; c2f.py --types"""
import json, re, subprocess, sys, os, pickle
sys.setrecursionlimit(100000)
ROOT=ROOT_+'/c/'; OUT=ROOT_+'/out/'
FCN={'b3FrictionCallback':'fn(f32, u64, f32, u64) -> f32','b3RestitutionCallback':'fn(f32, u64, f32, u64) -> f32','b3CustomFilterFcn':'fn(ShapeId, ShapeId) -> bool','b3PreSolveFcn':'fn(ShapeId, ShapeId, vec3, vec3) -> bool','b3OverlapResultFcn':'fn(ShapeId) -> bool','b3CastResultFcn':'fn(ShapeId, vec3, vec3, f32, u64, int, int) -> f32','b3TreeQueryCallbackFcn':'fn(int, u64) -> bool','b3TreeQueryClosestCallbackFcn':'fn(f32, int, u64) -> f32','b3TreeBoxCastCallbackFcn':'fn(BoxCastInput, int, u64) -> f32','b3TreeRayCastCallbackFcn':'fn(RayCastInput, int, u64) -> f32','b3PlaneResultFcn':'fn(ShapeId, [PlaneResult], int) -> bool','b3MoverFilterFcn':'fn(ShapeId) -> bool','b3CompoundQueryFcn':'fn(CompoundData, int) -> bool','b3MeshQueryFcn':'fn(vec3, vec3, vec3, int) -> bool'}
FCN['b3TreeBoxCastCallbackFcn']='fn(BoxCastInput, int, u64) -> f32'
KEY=set("""as assert break const continue defer else enum extern false fn for if impl in interface let link map match none parallel return spawn lock str struct test true type use value var while int long f32 f64 bool u8 u16 u32 u64 i8 i16 len push pop insert remove array slice chr split join find contains replace trim upper lower abs min max sum sqrt floor range sort reverse unique copy hash args print filter any all count get has keys fail float double byte short ptr delete dot cross length distance normalize mix step clamp sign round fract target feature select index_of wait send receive close""".split())
MOD={'math_functions':'maths','math_internal':'maths','types':'types','collision':'types','id':'types','constants':'types','body':'bodies','shape':'shapes','contact':'contacts','joint':'joints','mesh':'meshes','hull':'hulls','island':'islands','sensor':'sensors','compound':'compounds','height_field':'height_fields','sphere':'spheres','capsule':'capsules','distance':'distances','dynamic_tree':'trees','broad_phase':'pairs','constraint_graph':'graph_colors','convex_manifold':'convex_manifolds','convex_manifold_wide':'wide_edges','triangle_manifold':'triangle_manifolds','manifold':'manifolds','mesh_contact':'mesh_contacts','mesh_pair':'mesh_pairs','mesh_pair_axes':'mesh_pairs','mover':'movers','physics_world':'worlds','recording':'recordings','recording_ops':'recordings','replay':'replays','solver':'solver','solver_set':'solver_sets','table':'pair_sets','id_pool':'id_pools','bitset':'bit_sets','world_snapshot':'snapshots','contact_solver':'contact_solver','contact_solver_wide':'wide_contacts','aabb':'boxes','name_cache':'names','simd':'lanes','simd_scalar':'lanes','core':'maths','base':'maths','arena_allocator':'maths','block_allocator':'maths','container':'maths','ctz':'maths','algorithm':'maths'}
for j in 'distance motor mover parallel pogo prismatic revolute spherical weld wheel'.split(): MOD[j+'_joint']=j+'_joints'
MODS=set(MOD.values())|{'box_rays'}
# always reference / always value
REF=set("Body BodySim BodyState Shape Contact Joint JointSim World Manifold LocalManifold Island SolverSet StepContext BroadPhase DynamicTree Sensor SATCache SimplexCache Simplex TaskContext ContactCache TriangleCache QueryFilter HullData MeshData HeightFieldData CompoundData".split())
VAL=set("Vec3 Vec2 Quat Transform WorldTransform Matrix3 Matrix2 AABB Plane CosSin CastOutput RayResult MassData Filter SurfaceMaterial RayCastInput Capsule Sphere TreeStats SeparatingAxis Softness WorldCastOutput BodyId ShapeId JointId WorldId ContactId Sweep".split())
def fcname(q):
    q=q.replace('const','').replace('*','').strip(); return q if q in FCN else None
OPS={ # name -> (template, prec, argprec list)
'b3Add':('{0}+{1}',9,(9,10)),'b3Sub':('{0}-{1}',9,(9,10)),'b3Mul':('{0}*{1}',10,(10,11)),'b3Neg':('-{0}',11,(12,)),'b3MulSV':('{0}*{1}',10,(10,11)),
'b3MulAdd':('{0}+{1}*{2}',9,(9,10,11)),'b3MulSub':('{0}-{1}*{2}',9,(9,10,11)),'b3Dot':('dot({0}, {1})',12,(0,0)),'b3Cross':('cross({0}, {1})',12,(0,0)),
'b3SubPos':('{0}-{1}',9,(9,10)),'b3OffsetPos':('{0}+{1}',9,(9,10)),'b3ToPos':('{0}',None,(0,)),'b3ToVec3':('{0}',None,(0,)),
'b3AbsFloat':('abs({0})',12,(0,)),'sqrtf':('sqrt({0})',12,(0,)),'b3MakeWorldTransform':('{0}',None,(0,)),
'b3AddV':('{0}+{1}',9,(9,10)),'b3SubV':('{0}-{1}',9,(9,10)),'b3NegV':('-{0}',11,(12,)),'b3CrossV':('cross({0}, {1})',12,(0,0)),
'b3GetXV':('{0}.x',12,(12,)),'b3GetYV':('{0}.y',12,(12,)),'b3GetZV':('{0}.z',12,(12,)),
'b3Add2':('{0}+{1}',9,(9,10)),'b3Sub2':('{0}-{1}',9,(9,10)),'b3Neg2':('-{0}',11,(12,)),'b3MulSV2':('{0}*{1}',10,(10,11)),'b3MulAdd2':('{0}+{1}*{2}',9,(9,10,11)),'b3MulSub2':('{0}-{1}*{2}',9,(9,10,11)),
'b3AddW4':('{0}+{1}',9,(9,10)),'b3SubW4':('{0}-{1}',9,(9,10)),'b3MulW4':('{0}*{1}',10,(10,11)),'b3DivW4':('{0}/{1}',10,(10,11)),'b3NegW4':('-{0}',11,(12,)),
'b3MulAddW4':('{0}+{1}*{2}',9,(9,10,11)),'b3MulSubW4':('{0}-{1}*{2}',9,(9,10,11)),'b3SplatW4':('simd.f32x4_splat({0})',12,(0,)),'b3ZeroW4':('simd.f32x4_splat(0.0)',12,()),
'b3AtomicLoadInt':('{0}',None,(0,)),'b3AtomicLoadU32Raw':('{0}',None,(0,)),'b3AtomicLoadI64':('{0}',None,(0,)),'b3AtomicLoadU32':('{0}',None,(0,)),
}
OPS['b3GetHullPointsWrite']=('{0}.points',12,(12,))
OPS['b3GetHullPlanesWrite']=('{0}.planes',12,(12,))
OPS['b3GetHullVerticesWrite']=('{0}.vertices',12,(12,))
OPS['b3GetHullEdgesWrite']=('{0}.edges',12,(12,))
OPS['b3GetHullSoaVerticesWrite']=('{0}.soa_vertices',12,(12,))
OPS['b3GetHullSoaNormalsWrite']=('{0}.soa_normals',12,(12,))
OPS['b3GetHullVertices']=('{0}.vertices',12,(12,))
OPS['b3GetHullPoints']=('{0}.points',12,(12,))
OPS['b3GetHullEdges']=('{0}.edges',12,(12,))
OPS['b3GetHullPlanes']=('{0}.planes',12,(12,))
OPS['b3GetHullFaces']=('{0}.faces',12,(12,))
OPS['b3GetHullSoaVertices']=('{0}.soa_vertices',12,(12,))
OPS['b3GetHullSoaNormals']=('{0}.soa_normals',12,(12,))
OPS['b3GetHullEdgeCosines']=('{0}.edge_cosines',12,(12,))
OPS['b3GetMeshNodes']=('{0}.nodes',12,(12,))
OPS['b3GetMeshVertices']=('{0}.vertices',12,(12,))
OPS['b3GetMeshTriangles']=('{0}.triangles',12,(12,))
OPS['b3GetMeshMaterialIndices']=('{0}.material_indices',12,(12,))
OPS['b3GetMeshFlags']=('{0}.flags',12,(12,))
OPS['b3GetMeshEdgeAngles']=('{0}.edge_angles',12,(12,))
OPS['b3GetMeshVertexFlags']=('{0}.vertex_flags',12,(12,))
for _k in [k for k in OPS if k.startswith('b3GetMesh')]: OPS[_k+'Write']=OPS[_k]
OPS['b3GetHeightFieldCompressedHeights']=('{0}.compressed_heights',12,(12,))
OPS['b3GetHeightFieldMaterialIndices']=('{0}.material_indices',12,(12,))
OPS['b3GetHeightFieldFlags']=('{0}.flags',12,(12,))
OPS['b3GetHeightFieldVertexBits']=('{0}.vertex_flags',12,(12,))
for _a,_b in (('floorf','floor'),('fabsf','abs'),('ceilf','ceil')): OPS.setdefault(_a,(_b+'({0})',12,(0,)))
OPS['b3GetRoot']=OPS['b3GetMeshNodes']
OPS['b3Length']=('length({0})',12,(0,)); OPS['b3Distance']=('distance({0}, {1})',12,(0,0))
OPS['b3IsLeaf']=('trees.is_leaf({0})',12,(0,))
del OPS['b3IsLeaf']
RENAME={'b3MulV':'mul3','b3DivV':'div3','b3Normalize':'unit','b3Abs':'abs3','b3Sign':'sign3','b3Min':'min3','b3Max':'max3','b3Clamp':'clamp3','b3AbsV':'abs3','b3MinV':'min3','b3MaxV':'max3','b3SplatV':'splat3','b3Min2':'min2'}
SKIPF=set('b3DynamicTree_Save b3DynamicTree_Load b3OpenTreeFile b3DumpHeightData b3LoadHeightField b3DestroyHull b3DestroyMesh b3DestroyHeightField b3DestroyCompound'.split())
STMT_OPS={'b3AtomicStoreU32Raw':'{0} = {1}','b3AtomicFetchAddInt':'{0} += {1}','b3AtomicFetchAddI64':'{0} += {1}','b3AtomicStoreInt':'{0} = {1}','b3AtomicStoreU32':'{0} = {1}'}
def snake(s):
    s=re.sub(r'^b3_?','',s); s=re.sub(r'^B3_','',s)
    if re.fullmatch(r'[A-Z0-9_]+',s) and len(s)>1: s=s.lower()
    s=s.replace('IDs','Ids').replace('AABBs','Aabbs').replace('AABB','Aabb').replace('SATC','SatC').replace('TOI','Toi')
    s=re.sub(r'([a-z0-9])([A-Z])',r'\1_\2',s); s=re.sub(r'([A-Z]+)([A-Z][a-z])',r'\1_\2',s).lower()
    return s
def nm(s):
    n=snake(s)
    return n+'_' if n in KEY or n in MODS or n in ('simd','math') else n
def fld(s):
    n=snake(s); return n+'_' if n in KEY and n not in('distance','count','value','index','sign','length','type','step','min','max','sum','find','filter','map','join','test','hash','dot') else n
def fname(s):
    n=RENAME.get(s) or snake(s)
    if s in('main',): n='main_'
    return n+'_' if n in KEY else n
def tname(s):
    s=re.sub(r'^b3','',s); s=re.sub(r'(Wide|W)$','W4',s); return {'Vec3':'vec3','Pos':'vec3','Vec2':'vec2','WorldTransform':'Transform','FloatW4':'simd.f32x4','V32':'vec3','IntW4':'simd.i32x4','BoxHull':'HullData','AABBV':'AABB'}.get(s,s[0].upper()+s[1:])
def const(s): 
    s=re.sub(r'^b3_?|^B3_','',s); s=re.sub(r'([a-z0-9])([A-Z])',r'\1_\2',s); return s.upper()

def kids(n): return [c for c in n.get('inner',[]) if c and c.get('kind') and not c['kind'].endswith('Comment') and not c['kind'].endswith('Attr')]
SRC={}
def src(f):
    if f not in SRC: SRC[f]=open(f if f.startswith('/') else ROOT+f,encoding='utf-8-sig',newline='').read().encode()
    return SRC[f]
class Ann:
    def __init__(s): s.f=None; s.l=None
    def loc(s,o):
        for k in('spellingLoc','expansionLoc'):
            if k in o: s.loc(o[k])
        if 'offset' in o:
            if 'file' in o: s.f=o['file']
            if 'line' in o: s.l=o['line']
            o['file']=s.f; o['line']=s.l
    def go(s,n):
        if 'loc' in n: s.loc(n['loc'])
        if 'range' in n: s.loc(n['range']['begin']); s.loc(n['range']['end'])
        for c in n.get('inner',[]): 
            if c: s.go(c)
def exp(l): return l.get('expansionLoc',l)
def spell(l): return l.get('spellingLoc',l)
def load(cf):
    pk=ROOT_+'/ast/'+cf.replace('/','_')+'.pkl'
    if os.path.exists(pk): return pickle.load(open(pk,'rb'))
    t=subprocess.run(['clang','-std=gnu17','-fsyntax-only','-w','-DNDEBUG','-DBOX3D_DISABLE_SIMD','-Iinclude','-Isrc','-Xclang','-ast-dump=json',cf],cwd=ROOT,capture_output=True,text=True).stdout
    a=json.loads(t); Ann().go(a)
    os.makedirs(ROOT_+'/ast',exist_ok=True); pickle.dump(a,open(pk,'wb')); return a

SCAL={'float':'f32','double':'f64','int':'int','_Bool':'bool','bool':'bool','char':'int','signed char':'int','unsigned char':'int','short':'int','unsigned short':'int','unsigned int':'int','unsigned':'int','int32_t':'int','uint32_t':'int','uint16_t':'int','uint8_t':'int','int16_t':'int','int8_t':'int','size_t':'int','long':'long','long long':'long','int64_t':'long','unsigned long':'u64','unsigned long long':'u64','uint64_t':'u64','void':'void'}
STORE={'signed char':'i8','unsigned char':'u8','short':'i16','unsigned short':'u16','uint16_t':'u16','uint8_t':'u8','int16_t':'i16','int8_t':'i8'}
class E:
    __slots__=('s','p','t','ptr')
    def __init__(e,s,p=12,t=None,ptr=None): e.s=s;e.p=p;e.t=t;e.ptr=ptr   # ptr: (base,index) pointer into an array of values
    def at(e,p): return e.s if e.p>=p else '('+e.s+')'
class T:
    def __init__(s,ast,mod):
        s.ast=ast; s.mod=mod; s.decl={}; s.uses=set(); s.records={}; s.enumtypes=set(); s.out=[]; s.typedefs={}; s.todo=0; s.filedefs=[]
        s.collect(ast)
    def collect(s,ast):
        last=None
        for n in ast['inner']:
            k=n['kind']
            if k=='RecordDecl' and n.get('completeDefinition') and not n.get('name'): last=n
            if k=='TypedefDecl' and last is not None: s.records[n['name']]=last; last=None
            if k=='RecordDecl' and n.get('completeDefinition') and n.get('name'): s.records[n['name']]=n
            if k=='TypedefDecl': s.typedefs[n['name']]=n
            if k=='EnumDecl':
                if n.get('name'): s.enumtypes.add(n['name'])
    # types
    def ct(s,q,store=False):
        q=re.sub(r'\b(const|volatile|restrict|struct|enum|union)\b','',q); q=re.sub(r'\s+',' ',q).strip()
        m=re.match(r'^(.*?)\s*\[(\d*)\](.*)$',q)
        if m and '(' not in q: return '['+s.ct(m[1]+m[3],True)+']'
        fm=re.fullmatch(r'(b3\w+(Fcn|Callback)) ?\*?',q)
        if fm and fm[1] in FCN: return FCN[fm[1]]
        if '(*)' in q or q.endswith(')'): return 'FN'
        if q.endswith('*'):
            b=q[:-1].strip()
            if b=='void': return 'u64'
            if b=='char': return 'str'
            t=s.ct(b)
            if t+'At' in AT: return t+'At'
            if s.isref(t): return t if not b.endswith('*') else '['+t+']'
            return '['+s.ct(b,True)+']'
        if q.startswith('b3DynamicArray_'):
            return '['+s.ct(q[15:],True)+']'
        if q in STORE and store: return STORE[q]
        if q in SCAL: return SCAL[q]
        if q in('b3AtomicInt','b3AtomicU32'): return 'int'
        if q in s.records and re.match(r'(World|Draw|Explosion)\w*Context$',q): return q
        if q.startswith('(unnamed') or q.startswith('b3') and re.match(r'b3\w+$',q):
            n=re.sub(r'^b3','',q)
            if q in s.enumtypes or (q in s.typedefs and q not in s.records and 'enum' in json.dumps(s.typedefs[q].get('inner',[]))[:400]): return 'int'
            return tname(q)
        return 'TODO<'+q+'>'
    def isref(s,t):
        if t is None or t in AT or t.startswith('fn(') or t.startswith('[') or t in('int','long','u64','f32','f64','bool','vec3','vec2','str','void','FN','i8','u8','i16','u16') or t.startswith('simd') or t.startswith('TODO'): return False
        if t in REF or re.search('(Context|Ctx)$',t): return True
        if t in VAL: return False
        return s.recinfo(t)
    CACHE={}
    def recinfo(s,t):
        if t in T.CACHE: return T.CACHE[t]
        T.CACHE[t]=True
        r=s.records.get('b3'+t) or s.records.get(t)
        if not r: 
            T.CACHE.pop(t); return False if t in('',) else True
        ref=False
        for f in s.fields(r):
            ft=s.ct(f['type']['qualType'])
            if ft.startswith('[') or ft in('str','FN') or s.isref(ft): ref=True
        if r.get('tagUsed')=='union': ref=True
        T.CACHE[t]=ref; return ref
    def fields(s,r):
        out=[]
        for c in kids(r):
            if c['kind']=='FieldDecl' and c.get('name') and not c['name'].startswith('padding') and c['name']!='cacheLine': out.append(c)
            elif c['kind']=='RecordDecl' and not c.get('name'): out+=s.fields(c)
        return out
    def q(s,t):
        "type with module prefix"
        if t is None: return 'TODO<none>'
        if t in AT: return 'int'
        if t.startswith('['): return '['+s.q(t[1:-1])+']'
        if t.startswith('fn('): return re.sub(r'\b([A-Z]\w+)',lambda m:s.q(m[1]),t)
        if re.match(r'^[A-Z]',t) and t!='FN' and not t.startswith('TODO') and s.mod!='types': s.uses.add('types'); return 'types.'+t
        if t.startswith('simd'): s.uses.add('simd')
        return t
    def tn(s,f):
        "function of types"
        if s.mod=='types': return f
        s.uses.add('types'); return 'types.'+f
    def zero(s,t):
        if t in AT: return '-1'
        if t in('int','u8','i8','u16','i16','long','u64'): return '0'
        if t in('f32','f64'): return '0.0'
        if t=='bool': return 'false'
        if t=='vec3': return 'vec3(0.0, 0.0, 0.0)'
        if t=='vec2': return 'vec2(0.0, 0.0)'
        if t=='str': return '""'
        if t.startswith('['): return '[]'
        if t.startswith('fn(') or t=='FN': return s.TODO('null fn')
        if t.startswith('simd.f32x4'): return 'simd.f32x4_splat(0.0)'
        return s.tn('new_'+snake(t))+'()'
    def arrlen(s,q):
        m=re.search(r'\[(\d+)\]',q); return int(m[1]) if m else None
    def zeroq(s,q):
        t=s.ct(q)
        n=s.arrlen(q)
        if n is not None:
            m=re.match(r'^(.*?)\s*\[(\d+)\](.*)$',q)
            inner=m[1]+m[3]; it=s.ct(inner)
            if s.isref(it) and '*' in inner: return f'map(range(0, {n}), _i => {s.nul(it)})'
            if s.isref(it) and not '*' in inner: return f'map(range(0, {n}), _i => {s.zeroq(inner)})'
            return f'array({n}, {s.zeroq(inner)})'
        if q.strip().endswith('*') and s.isref(t): return s.nul(t)
        return s.zero(t)
    def nil(s,t):
        if t in AT: return E('-1',11,t)
        if t.startswith('['): return E('[]',12,t)
        if t=='str': return E('""',12,t)
        if t=='u64': return E('0',12,t)
        if t in NULS: return E(s.nul(t),12,t)
        return E(s.TODO('NULL'),12,None)
    def nul(s,t):
        if t in NULS: return s.tn(NULS[t])
        if s.isref(t): return s.tn('new_'+snake(t))+'()'
        return s.TODO('null '+t)
    def TODO(s,x): s.todo+=1; return 'TODO("'+x.replace('"',"'").replace('\n',' ')[:90]+'")'
    def text(s,n):
        b,e=exp(n['range']['begin']),exp(n['range']['end'])
        if 'offset' not in b or 'offset' not in e or b['file']!=e['file']: return n['kind']
        return src(b['file'])[b['offset']:e['offset']+e['tokLen']].decode()
    def fn(s,name,file=None):
        d=s.mod if name in s.localfn else FN_HOME.get(name) or file
        m=d or s.mod
        f=fname(name)
        if m!=s.mod: s.uses.add(m); return m+'.'+f
        return f
    # expressions
    def macro(s,n):
        b,e=n['range']['begin'],n['range']['end']
        if 'expansionLoc' not in b or 'expansionLoc' not in e: return None
        x,y=b['expansionLoc'],e['expansionLoc']
        if x['offset']!=y['offset'] or x['file']!=y['file']: return None
        tok=src(x['file'])[x['offset']:x['offset']+x['tokLen']].decode()
        if tok in CONSTS: return tok
        return None
    def strip(s,n):
        while n['kind'] in('ParenExpr','ConstantExpr') or (n['kind'] in('ImplicitCastExpr','CStyleCastExpr') and n.get('castKind') in('LValueToRValue','NoOp','FunctionToPointerDecay','ArrayToPointerDecay','BitCast','BuiltinFnToFnPtr')): n=kids(n)[-1]
        return n
    def isnull(s,n):
        while n['kind'] in('ParenExpr','ImplicitCastExpr','CStyleCastExpr'):
            if n.get('castKind')=='NullToPointer': return True
            n=kids(n)[0]
        return False
    def cond(s,n):
        e=s.ex(n)
        if e.t=='bool': return e
        if e.s in('0','1') and e.t=='int': return E('true' if e.s=='1' else 'false',12,'bool')
        if e.t in('int','long','u64','i8','u8','u16','i16'): return E(e.at(4)+'!=0',3,'bool')
        if e.t in('f32','f64'): return E(e.at(4)+'!=0.0',3,'bool')
        if e.t in NULS: return s.isnull_(e,'!=')
        if e.t and e.t.startswith('['): return E(f'len({e.s})!=0',3,'bool')
        if e.t and e.t.startswith('fn('): return E('true',12,'bool')
        return E(s.TODO('cond '+s.text(n)),12,'bool')
    MARK={'Contact':'.contact_id+1','ShapeProxy':'.count','HullData':'.vertex_count','MeshData':'.triangle_count','HeightFieldData':'.column_count','CompoundData':'.node_count','BodyState':'.flags+1','Island':'.island_id+1','LocalManifold':'.point_count+1','Manifold':'.point_count+1','JointSim':'.joint_id+1'}
    def isnull_(s,x,op): return E(x.at(12)+s.MARK.get(x.t,'.NOMARK')+op+'0',3,'bool')
    def conv(s,e,t):
        if e.t==t or e.t is None or t is None: return e
        ints=('int','long','u64','i8','u8','u16','i16')
        if t in('int','i8','u8','u16','i16') and e.t in('i8','u8','u16','i16','int'): return e
        if t in('int','long','u64') and e.t=='bool': return E(f'int({e.s})',12,t)
        if t=='bool' and e.s in('0','1'): return E('true' if e.s=='1' else 'false',12,'bool')
        if t=='bool' and e.t in ints: return E(e.at(4)+'!=0',3,'bool')
        if re.fullmatch(r'-?\d+',e.s) and t in('f32','f64'): return E(e.s+'.0',e.p,t)
        if re.fullmatch(r'-?(\d+|0x[0-9a-fA-F]+)',e.s) and t in ints: return E(e.s,e.p,t)
        if t in('int','i8','u8','u16','i16') and e.t in('long','u64','f32','f64'): return E(f'int({e.s})',12,'int')
        if t=='long' and e.t in ('int','u8','u16','i8','i16'): return E(e.s,e.p,'long')
        if t in('long','u64','f32','f64') and (e.t in ints or e.t in('f32','f64')): return E(f'{t}({e.s})',12,t)
        return e
    def bino(s,n,want=None):
        op=n['opcode']; a,b=kids(n)
        P={'*':10,'/':10,'%':10,'+':9,'-':9,'<<':8,'>>':8,'&':7,'^':6,'|':5,'<':3,'>':3,'<=':3,'>=':3,'==':3,'!=':3,'&&':2,'||':1}
        if op==',':
            x=s.strip(a)
            return s.ex(b)
        if op in('&&','||'):
            x,y=s.cond(a),s.cond(b); p=P[op]
            return E(x.at(p)+op+y.at(p+1),p,'bool')
        if op in('==','!='):
            if s.isnull(b) or s.isnull(a):
                x=s.ex(a if s.isnull(b) else b)
                if x.t in AT: return E(x.at(12)+('<0' if op=='==' else '>=0'),3,'bool')
                if x.t in NULS: return s.isnull_(x,op)
                if x.t and x.t.startswith('['): return E(f'len({x.s}){op}0',3,'bool')
                if x.t and x.t.startswith('fn('): return E('false' if op=='==' else 'true',12,'bool')
                if x.t=='str': return E(x.at(4)+op+'""',3,'bool')
                if x.t=='u64': return E(x.at(4)+op+'0',3,'bool')
                return E((('!' if op=='!=' else '')+'is_none('+x.s+')'),11,'bool')
        x,y=s.ex(a),s.ex(b); p=P[op]
        if op=='<<' and re.fullmatch(r'\d+',x.s) and x.t in('u64','long'): x=E(f'{x.t}({x.s})',12,x.t)
        qt=s.qt(a)
        if x.t in AT and op=='+' : return E(y.at(9) if x.s=='0' else x.at(9)+'+'+y.at(10),9,x.t)
        if qt.rstrip().endswith('*') and op in('+','-') :
            if s.qt(b).rstrip().endswith('*'): return E(s.TODO('ptrdiff '+s.text(n)),12,'int')
            base,idx=(x.ptr if x.ptr else (x.s,'0'))
            i=y.s if idx=='0' and op=='+' else f'{idx}{op}{y.at(10)}'
            el=s.elem(qt)
            return E(f'{base}[{i}]',12,el,ptr=(base,i))
        if op in('==','!=','<','>','<=','>=') and x.ptr and y.ptr and qt.rstrip().endswith('*'):
            if x.ptr[0]==y.ptr[0]: return E(f'{x.ptr[1]}{op}{y.ptr[1]}',3,'bool')
            return E(s.TODO('pointers '+s.text(n)),12,'bool')
        if op in('==','!=') and x.t==y.t and x.t in('Shape','Body','Joint','Island'): return E(x.at(12)+'.id'+op+y.at(12)+'.id',3,'bool')
        if op in('==','!=') and 'bool' in(x.t,y.t) and (x.s in('0','1','true','false') or y.s in('0','1','true','false')):
            if x.s in('0','1','true','false'): x,y=y,x
            v=(y.s in('1','true'))==(op=='==')
            return x if v else E('!'+x.at(11),11,'bool')
        if x.t!=y.t:
            r=s.ct(n['type']['qualType']) if op not in('<','>','<=','>=','==','!=') else None
            big=lambda t:{'bool':0,'i8':1,'u8':1,'i16':1,'u16':1,'int':1,'long':2,'u64':3,'f32':4,'f64':5}.get(t,-1)
            if big(x.t)>=0 and big(y.t)>=0 and op not in('<<','>>'):
                t=x.t if big(x.t)>big(y.t) else y.t
                if t in('u8','i8','u16','i16','bool'): t='int'
                x,y=s.conv(x,t),s.conv(y,t)
        t='bool' if p==3 else ('int' if x.t in('u8','i8','u16','i16') else x.t)
        if op in('-','/','%','<<','>>') : return E(x.at(p)+op+y.at(p+1),p,t)
        return E(x.at(p if p!=3 else 4)+op+y.at(p+1),p,t)
    def qt(s,n): 
        t=n['type']; return t.get('desugaredQualType',t['qualType']) if 'b3' not in t['qualType'] else t['qualType']
    def elem(s,q):
        q=re.sub(r'\bconst\b','',q).strip()
        return s.ct(q[:-1].strip()) if q.endswith('*') else s.ct(q)[1:-1]
    def ex(s,n):
        k=n['kind']
        mc=s.macro(n)
        if mc:
            v=CONSTS[mc]; m='types'
            if s.mod!=m: s.uses.add(m)
            return E(('' if s.mod==m else m+'.')+v[0],12,v[1])
        f=getattr(s,'x_'+k,None)
        if not f: return E(s.TODO(k+' '+s.text(n)),12,s.ct(s.qt(n)) if 'type' in n else None)
        return f(n)
    def x_ParenExpr(s,n): return s.ex(kids(n)[0])
    def x_ConstantExpr(s,n): return s.ex(kids(n)[0])
    def x_IntegerLiteral(s,n):
        l=spell(n['range']['begin'])
        try: t=src(l['file'])[l['offset']:l['offset']+l['tokLen']].decode()
        except Exception: t=n['value']
        t=re.sub(r'[uUlL]+$','',t)
        if not re.fullmatch(r'\d+|0x[0-9a-fA-F]+',t): t=n['value']
        if int(t,0)>0x7fffffff: return E(t,12,'u64' if 'long' in n['type']['qualType'] else 'long')
        return E(t,12,s.ct(n['type']['qualType']))
    def x_CharacterLiteral(s,n): return E(str(n['value']),12,'int')
    def x_FloatingLiteral(s,n):
        l=spell(n['range']['begin']); t=None
        try: t=src(l['file'])[l['offset']:l['offset']+l['tokLen']].decode()
        except Exception: pass
        if not t or not re.match(r'^[0-9.]',t): t=n['value']
        t=t.rstrip('fF')
        if t.startswith('.'): t='0'+t
        if t.endswith('.'): t+='0'
        if '.' not in t and 'e' not in t: t+='.0'
        if abs(float(t)-3.40282347e38)<1e33: t='3.4028235e38'
        return E(t,12,s.ct(n['type']['qualType']))
    def x_StringLiteral(s,n): return E(n['value'],12,'str')
    def bare(s,n):
        while n['kind'] in('ParenExpr','ConstantExpr','ImplicitCastExpr','CStyleCastExpr'): n=kids(n)[-1]
        return n
    def nbytes(s,n):
        "count of items in n*sizeof(T)"
        u=s.bare(n)
        if u['kind']=='UnaryExprOrTypeTraitExpr': return '1'
        if u['kind']=='BinaryOperator' and u['opcode']=='*':
            a,b=[s.bare(k) for k in kids(u)]
            if b['kind']=='UnaryExprOrTypeTraitExpr': return s.conv(s.ex(a),'int').s
            if a['kind']=='UnaryExprOrTypeTraitExpr': return s.conv(s.ex(b),'int').s
        return s.TODO('bytes '+s.text(n))
    def alloc(s,n):
        u=s.bare(n)
        if u['kind']!='CallExpr' or n.get('castKind')!='BitCast': return None
        ks=kids(u); c=s.strip(ks[0]); nm_=c.get('referencedDecl',{}).get('name')
        if nm_ not in('b3Alloc','b3AllocZero','b3StackAlloc','b3GrowAlloc','b3GrowAllocZeroed','b3Bump'): return None
        q=re.sub(r'\bconst\b','',n['type']['qualType']).strip(); 
        if not q.endswith('*') or q=='void *': return None
        el=q[:-1].strip(); t=s.ct(el,True); s.uses.add('maths'); mm='' if s.mod=='maths' else 'maths.'
        z=s.zeroq(el) if not el.endswith('*') else s.nul(t) if s.isref(t) else '[]'
        if 'Grow' in nm_: return E(f'{mm}grown({s.ex(ks[1]).s}, {s.nbytes(ks[3])}, {z})',12,'['+t+']')
        k=s.nbytes(ks[2] if nm_ in('b3StackAlloc','b3Bump') else ks[1])
        if k=='1' and s.isref(t): return E(z,12,t)
        if s.isref(t): return E(f'map(range(0, {k}), _i => {z})',12,'['+t+']')
        return E(f'array({k}, {z})',12,'['+t+']')
    def x_ImplicitCastExpr(s,n):
        a=s.alloc(n)
        if a: return a
        c=n['castKind']; k=kids(n)[0]; e=s.ex(k)
        if c in('LValueToRValue','NoOp','FunctionToPointerDecay','ArrayToPointerDecay','BitCast','ToVoid','BuiltinFnToFnPtr','ArrayToPointerDecay'):return e
        if c=='NullToPointer': return s.nil(s.ct(n['type']['qualType']))
        t=s.ct(n['type']['qualType'])
        if c in('IntegralCast','IntegralToFloating','FloatingToIntegral','FloatingCast'):
            if e.t=='bool' and t!='bool' : return e   # C: comparisons are int
            return s.conv(e,t)
        if c in('IntegralToBoolean','FloatingToBoolean'): return s.cond(k)
        if c=='PointerToBoolean' and e.t in AT: return E(e.at(4)+'>=0',3,'bool')
        if c=='PointerToBoolean': return E('!is_none('+e.s+')',11,'bool')
        return E(s.TODO(c),12,t)
    def x_CStyleCastExpr(s,n):
        a=s.alloc(n)
        if a: return a
        c=n['castKind']; k=kids(n)[-1]
        if c in('IntegralCast','IntegralToFloating','FloatingToIntegral','FloatingCast','NoOp','IntegralToBoolean'):
            e=s.ex(k); q=n['type']['qualType']; t=s.ct(q)
            if e.t=='bool' and t!='bool': return E(f'int({e.s})',12,'int')
            r=s.conv(e,t)
            d=n['type'].get('desugaredQualType',q)
            if d in STORE and r.s==e.s and not re.fullmatch(r'\d+',e.s): 
                s.uses.add('maths'); return E(f"{'' if s.mod=='maths' else 'maths.'}to_{STORE[d]}({e.s})",12,'int') if 'unsigned' in d or 'char' in d or 'short' in d else r
            return r
        if c=='NullToPointer': return s.nil(s.ct(n['type']['qualType']))
        if c in('BitCast','ToVoid'):
            e=s.ex(k)
            if e.t and s.isref(e.t): return e
            if s.ct(n['type']['qualType'])==e.t: return e
            return E(s.TODO('cast '+s.text(n)),12,s.ct(n['type']['qualType']))
        return s.ex(k)
    def x_DeclRefExpr(s,n):
        d=n['referencedDecl']; name=d['name']
        if d['kind']=='EnumConstantDecl':
            if s.mod!='types': s.uses.add('types')
            return E(('' if s.mod=='types' else 'types.')+const(name),12,'int')
        if d['kind']=='FunctionDecl': return E(s.fn(name),12,'FN')
        t=s.ct(d['type']['qualType'])
        if d['id'] in s.views:
            b,i=s.views[d['id']]; return E(f'{b}[{i}]',12,t[1:-1],ptr=(b,i))
        if d['id'] in s.ctxt: return E(s.names[d['id']],12,s.ctxt[d['id']])
        if d['id'] in s.names:
            v=s.names[d['id']]
            if d['id'] in s.refarr: t='['+t+']'
            if d['id'] in s.byval and t.startswith('['): t=t[1:-1]
            if d['id'] in s.cells: return E(v+'[0]',12,t)
            return E(v,12,t)
        if name in('b3Vec3_zero','b3Pos_zero'): return E('vec3(0.0, 0.0, 0.0)',12,'vec3')
        g=GLOB.get(name)
        if g:
            m,v=g
            if m!=s.mod: s.uses.add(m); v=m+'.'+v
            return E(v,12,t)
        return E(s.TODO('global '+name),12,t)
    def x_MemberExpr(s,n):
        b=kids(n)[0]; f=n['name']
        if f=='' : return s.ex(b)   # anonymous union
        if f=='base' and 'BoxHull' in s.qt(b): return s.ex(b)
        e=s.ex(b); t=s.ct(s.qt(n)); q=re.sub(r'\bconst\b|\*','',s.qt(b)).strip()
        if q.startswith('b3DynamicArray_'):
            if f=='data': return E(e.s,e.p,s.ct(q))
            if f=='count': return E(f'len({e.s})',12,'int')
            if f=='capacity': return E(f'len({e.s})',12,'int')
        if q in('b3AtomicInt','b3AtomicU32'): return E(e.s,e.p,'int')
        if e.t in AT:
            if f=='conflictListHead': return E(e.at(9)+'+2',9,'QHVertexAt')
            return E(AT[e.t]%e.s+'.'+fld(f),12,t)
        if q=='b3BoxHull' and f=='base': return E(e.s,e.p,'HullData')
        if q=='b3HullBuilder':
            h={'vertexList':('1','QHVertexAt'),'orphanedList':('0','QHVertexAt'),'faceList':('0','QHFaceAt'),'vertexBase':('b.vertex_first','QHVertexAt'),'edgeBase':('0','QHHalfEdgeAt'),'faceBase':('1','QHFaceAt')}.get(f)
            if h: return E(h[0],12,h[1])
        base=e.at(12)
        if n.get('isArrow') and s.qt(b).rstrip().endswith('*') and not e.ptr and e.t and e.t.startswith('['): base+= '[0]'
        if e.t=='simd.f32x4' and f in 'xyzw': return E(base+'.'+'abcd'['xyzw'.index(f)],12,'f32')
        if s.isref(t) and s.qt(n).rstrip().endswith('*') and (q[2:],fld(f)) in ARRF: t='['+t+']'
        return E(base+'.'+fld(f),12,t)
    def x_ArraySubscriptExpr(s,n):
        a,i=kids(n); x=s.ex(a); y=s.ex(i)
        t=s.ct(s.qt(n))
        if x.ptr: return E(f'{x.ptr[0]}[{x.ptr[1]}+{y.at(9)}]' if y.s!='0' and x.ptr[1]!='0' else f'{x.ptr[0]}[{y.s}]' if y.s!='0' else f'{x.ptr[0]}[{x.ptr[1]}]',12,t)
        return E(f'{x.at(12)}[{y.s}]',12,t)
    def x_UnaryOperator(s,n):
        op=n['opcode']; k=kids(n)[0]
        if op=='-': e=s.ex(k); return E('-'+e.at(12),11,'int' if e.t in STORE.values() else e.t)
        if op=='+': return s.ex(k)
        if op=='~': e=s.ex(k); return E('~'+e.at(12),11,e.t)
        if op=='!':
            e=s.cond(k)
            m=re.fullmatch(r'!(is_none\(.*\))',e.s)
            if m: return E(m[1],12,'bool')
            return E('!'+e.at(11),11,'bool')
        if op=='&':
            u=s.strip(k)
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id'] in s.cells: return E(s.names[u['referencedDecl']['id']],12,'['+s.ct(s.qt(k))+']')
            e=s.ex(k)
            if u['kind']=='ArraySubscriptExpr' and not s.isref(e.t):
                a,i=kids(u); x=s.ex(a); y=s.ex(i)
                b,j=x.ptr or (x.s,'0')
                return E(e.s,12,e.t,ptr=(b,y.s if j=='0' else f'{j}+{y.at(9)}'))
            return E(e.s,e.p,e.t)
        if op=='*':
            e=s.ex(k)
            if e.ptr: return E(e.s,12,e.t)
            if e.t and e.t.startswith('['): return E(e.at(12)+'[0]',12,e.t[1:-1])
            return e
        if op in('++','--'):
            e=s.ex(k); u=s.strip(k)
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id'] in s.moving: e=E(e.ptr[1],12,'int')
            st=f'{e.s} {op[0]}= 1'
            if n.get('isPostfix'): s.post.append(st)
            else: s.pre.append(st)
            return e
        return E(s.TODO('unary '+op),12)
    def x_BinaryOperator(s,n):
        if n['opcode']=='=':
            return E(s.TODO('assign in expr '+s.text(n)),12)
        return s.bino(n)
    def x_ConditionalOperator(s,n):
        a,b,c=kids(n); x=s.cond(a); y=s.ex(b); z=s.ex(c); t=y.t if y.t else z.t
        if y.t!=z.t:
            r=s.ct(s.qt(n)); y,z=s.conv(y,r),s.conv(z,r); t=r
        if t=='f32' and re.fullmatch(r'-?[\d.e-]+',y.s) and re.fullmatch(r'-?[\d.e-]+',z.s): return E(f'f32({x.at(1)} ? {y.at(1)} : {z.at(1)})',12,t)
        return E(f'{x.at(1)} ? {y.at(1)} : {z.at(1)}',0,t)
    def x_UnaryExprOrTypeTraitExpr(s,n): return E(s.TODO('sizeof '+s.text(n)),12,'int')
    def x_ImplicitValueInitExpr(s,n): 
        q=s.qt(n); return E(s.zeroq(q),12,s.ct(q))
    def x_CompoundLiteralExpr(s,n): return s.ex(kids(n)[0])
    def x_InitListExpr(s,n):
        q=s.qt(n); t=s.ct(q)
        ks=[c for c in n.get('inner',[]) if c]
        if 'array_filler' in n:
            ks=[c for c in n['array_filler'][1:]]; ln=s.arrlen(q)
            if len(ks)<ln:
                el=re.sub(r'\[\d+\]','',q,1)
                if not ks or all(s.strip(c)['kind']=='IntegerLiteral' and s.strip(c)['value']=='0' for c in ks): return E(s.zeroq(q),12,t)
                it=[s.val(c).s for c in ks]+[s.zeroq(el)]*(ln-len(ks)); return E('['+', '.join(it)+']',12,t)
        if t.startswith('['):
            return E('['+', '.join(s.val(c).s for c in ks)+']',12,t)
        if len(ks)==1 and t not in('vec3','vec2') and not t[0].isupper(): return s.ex(ks[0])
        if t=='simd.f32x4': s.uses.add('simd'); return E('simd.f32x4('+', '.join(s.conv(s.ex(c),'f32').s for c in ks)+')',12,t)
        if t in('vec3','vec2'):
            v=[s.conv(s.ex(c),'f32').s for c in ks]; v=[f'f32({x})' if re.search(r'[(\[?]',x) and not re.fullmatch(r'f32\([^()]*\)',x) else x for x in v]; v+=['0.0']*((3 if t=='vec3' else 2)-len(v))
            return E(f'{t}({", ".join(v)})',12,t)
        r=s.records.get('b3'+t) or s.records.get(re.sub(r'\bconst\b|struct','',q).strip())
        if not r: return E(s.TODO('init '+q),12,t)
        fs=s.rawfields(r)
        zero=all(s.iszero(c) for c in ks)
        if zero: return E(s.zero(t),12,t)
        if len(ks)>len(fs): return E(s.TODO('init '+s.text(n)),12,t)
        parts=[]
        for f,c in zip(fs,ks+[None]*(len(fs)-len(ks))):
            if f is None or f.get('name','').startswith('padding'): continue
            ft=s.ct(f['type']['qualType'],True)
            if c is None or (c['kind']=='ImplicitValueInitExpr'): v=s.zeroq(f['type']['qualType'])
            else:
                v=s.conv(s.val(c),ft); vt=v.t; v=v.s
                if f['name']=='points' and ft=='[vec3]' and vt=='vec3':
                    cnt=s.strip(ks[1]) if len(ks)>1 else {}
                    v=f'[{v}]' if cnt.get('value')!='2' else f'[{v}, {v[:-1]}2]' if v.endswith('1') else s.TODO('proxy points')
            fn_=fld(f['name']); parts.append(fn_ if fn_==v else f'{fn_}: {v}')
        have={x.split(':')[0] for x in parts}
        for f in s.fields(r):
            if fld(f['name']) not in have: parts.append(fld(f['name'])+': '+s.zeroq(f['type']['qualType'])); have.add(fld(f['name']))
        x=s.q(t)+' { '+', '.join(parts)+' }'
        return E(x,12,t)
    def rawfields(s,r): return [c if c.get('name') else None for c in kids(r) if c['kind']=='FieldDecl']
    def iszero(s,c):
        c=s.strip(c)
        while c['kind']=='ImplicitCastExpr': c=s.strip(kids(c)[0])
        if c['kind']=='ImplicitValueInitExpr': return True
        if c['kind']=='IntegerLiteral': return c['value']=='0'
        if c['kind']=='InitListExpr': return all(s.iszero(k) for k in c.get('inner',[]) if k)
        return False
    def val(s,n):
        "a value to be stored: copies what is shared"
        e=s.ex(n)
        if s.isref(e.t) and not s.qt(n).rstrip().endswith('*'):
            u=s.strip(n)
            if u['kind'] in('DeclRefExpr','MemberExpr','ArraySubscriptExpr','UnaryOperator'): return E(s.tn('copy_'+snake(e.t))+f'({e.s})',12,e.t)
        return e
    def x_CallExpr(s,n):
        ks=kids(n); c=s.strip(ks[0]); args=ks[1:]; t=s.ct(s.qt(n))
        name=c['referencedDecl']['name'] if c['kind']=='DeclRefExpr' and c['referencedDecl']['kind']=='FunctionDecl' else None
        if name and name.startswith('I_'):
            a=[s.ex(x) if i==0 or name!='I_push' else s.val(x) for i,x in enumerate(args)]
            if name=='I_push': return E(f'push({a[0].s}, {a[1].s})',12,'void')
            if name=='I_reserve': return E('',12,'void')
            s.uses.add('maths'); mm='' if s.mod=='maths' else 'maths.'
            el=a[0].t[1:-1] if a[0].t and a[0].t.startswith('[') else None
            if name in('I_new_array','I_drop'): return E(a[0].s+' = []' if '.' in a[0].s else '',12,'void')
            if name=='I_add': return E(f"{mm}add({a[0].s}, {s.zero(el)})",12,'int')
            if name=='I_resize':
                if s.isref(el): s.uses.add('types'); return E(f"while len({a[0].s})<{a[1].at(4)} {{ push({a[0].s}, {s.zero(el)}) }}\n{'	'}{mm}cut({a[0].s}, {a[1].s})",12,'void')
                return E(f"{mm}resize({a[0].s}, {a[1].s}, {s.zero(el)})",12,'void')
            if name=='I_zero': return E(f"{mm}fill({a[0].s}, {s.zero(el)})",12,'void')
            return E(f"{mm}{name[2:]}({', '.join(x.s for x in a)})",12,'int')
        if name in('b3Log','b3Prefetch') or name and 'Tracy' in name: return E('',12,'void')
        if name=='b3StoreAABBV':
            x=s.ex(s.bare(args[0])); y=s.ex(args[1]); z=s.ex(args[2])
            return E(f'{x.s} = {y.s}' if z.s=='true' else f'if {z.s} {{ {x.s} = {y.s} }}',12,'void')
        if name=='b3LoadV':
            x=s.ex(args[0]).s
            return E(x[:-2] if x.endswith('.x') else s.TODO('load '+x),12,'vec3')
        if name in('b3Free','b3StackFree','b3FreeId_'): return E('',12,'void')
        if name in('memset','memcpy','memmove'):
            x=s.ex(s.bare(args[0])); mm='' if s.mod=='maths' else 'maths.'; s.uses.add('maths')
            def ptr(x): return (x.ptr[0],x.ptr[1],'['+x.t+']') if x.ptr else (x.s,'0',x.t) if x.t and x.t.startswith('[') else None
            u=ptr(x)
            if name!='memset' and s.bare(args[2])['kind']=='UnaryExprOrTypeTraitExpr' and x.t and s.isref(x.t) and s.ex(s.bare(args[1])).t==x.t: return E(s.tn('set_'+snake(x.t))+f'({x.s}, {s.ex(s.bare(args[1])).s})',12,'void')
            if u:
                k=s.nbytes(args[2])
                if name=='memset' and s.iszero(args[1]): return E(f'{mm}fill_part({u[0]}, {u[1]}, {k}, {s.zero(u[2][1:-1])})',12,'void')
                if name!='memset':
                    w=ptr(s.ex(s.bare(args[1])))
                    if w: return E(f'{mm}copy_part({u[0]}, {u[1]}, {w[0]}, {w[1]}, {k})',12,'void')
            elif name=='memset' and s.iszero(args[1]) and x.t and s.isref(x.t): return E(s.tn('set_'+snake(x.t))+f'({x.s}, {s.zero(x.t)})',12,'void')
            elif name=='memset' and s.iszero(args[1]) and x.t: return E(f'{x.s} = {s.zero(x.t)}',12,'void')
        if name=='__builtin_inff': s.uses.add('types'); return E('f32(types.INFINITY)',12,'f32')
        if name in OPS:
            f,p,ap=OPS[name]; a=[s.conv(s.ex(x),s.ct(x['type']['qualType'])) for x in args]
            if p is None: return E(a[0].s,a[0].p,t)
            if 'simd.' in f: s.uses.add('simd')
            return E(f.format(*[x.at(q) for x,q in zip(a,ap)]),p,t)
        if name and 'refetch' in name: return E('',12,'void')
        if name=='__builtin_isnan': x=s.ex(args[0]); return E(f'{x.at(4)}!={x.at(4)}',3,'bool')
        if name=='__builtin_isinf_sign': x=s.ex(args[0]); return E(f'abs({x.s})>3.4028235e38',3,'bool')
        if name in STMT_OPS:
            a=[s.ex(x) for x in args]; return E(STMT_OPS[name].format(*[x.s for x in a]),0,'void')
        a=[]
        if name in NEEDB: a.append('b')
        if name in NEEDW: a.append('world' if s.hasworld else s.TODO('world'))
        if name is None:
            if args and s.qt(args[-1])=='void *': args=args[:-1]
        pq=re.search(r'\((.*)\)$',c['type']['qualType'] if name else ''); pq=pq[1].split(',') if pq else []
        skip=False
        for i,x in enumerate(args):
            pt=pq[i].strip() if i<len(pq) else ''
            if skip: skip=False; continue
            if name in NEEDW and pt.startswith('b3WorldId'): continue
            fc=fcname(pt)
            if fc:
                u=s.strip(x); skip=i+1<len(pq) and pq[i+1].strip()=='void *'
                if u['kind']=='DeclRefExpr' and u['referencedDecl']['kind']=='FunctionDecl':
                    k_=len(FCN[fc].split(')')[0].split(',')); v=['p','q','r','u','v','w','z'][:k_]
                    ctx=s.ex(args[i+1]).s if skip else None
                    v=[x+'_' for x in v]; a.append('('+', '.join(v)+') => '+s.fn(u['referencedDecl']['name'])+'('+', '.join(v+([ctx] if ctx else []))+')')
                else: a.append(s.ex(x).s)
                continue
            e=s.ex(x)
            if name is None and e.t and e.t.startswith('['):
                u=s.strip(x)
                if u['kind']=='UnaryOperator' and u['opcode']=='&': e=E(e.s+'[0]',12,e.t[1:-1])
            if name and s.isnull(x) and i in REFARR.get(name,()): a.append('[]'); 
            if name and s.isnull(x) and i in VIEWP.get(name,()): a+=['0'] if i in REFARR.get(name,()) else [e.s,'0']; continue
            if name and s.isnull(x) and i in REFARR.get(name,()): continue
            if name and i in VIEWP.get(name,()):
                if e.ptr: a+=[e.ptr[0],e.ptr[1]]
                elif e.t and e.t.startswith('['): a+=[e.s,'0']
                else: a+=[f'[{e.s}]' if re.search(r"^\w+$|\.",e.s) else s.TODO('view of '+e.s),'0']
                continue
            if e.ptr and e.ptr[1]!='0' and name in FN_HOME and (i in REFARR.get(name,()) or (not s.isref(e.t) and not byvalue(name,i))): NEWV.setdefault(name,set()).add(i)
            if name and i in REFARR.get(name,()):
                if e.ptr: e=E(e.ptr[0],12,'['+e.t+']') if e.ptr[1]=='0' else E(s.TODO(f'view {e.ptr[0]}, {e.ptr[1]}'),12,'['+e.t+']')
                elif e.t and not e.t.startswith('['): e=E(f'[{e.s}]',12,'['+e.t+']')
                a.append(e.s); continue
            if e.t=='bool' and i<len(pq) and s.ct(pq[i]) in('int','long'): e=E(f'int({e.s})',12,'int')
            if e.ptr and not s.isref(e.t):
                if e.ptr[1]!='0' and not(name and byvalue(name,i)): e=E(s.TODO(f'view {e.ptr[0]}, {e.ptr[1]}'),12,e.t)
                elif not(name and byvalue(name,i)): e=E(e.ptr[0],12,e.t)
            elif name and s.qt(x).rstrip().endswith('*') and not s.isref(e.t) and e.t and not e.t.startswith('[') and e.t not in AT and e.t not in('long','str','FN') and not(name and byvalue(name,i)):
                e=E(s.TODO('address of '+e.s),12,e.t)
            elif name and byvalue(name,i) and e.t and e.t.startswith('['): e=E(e.at(12)+'[0]',12)
            a.append(e.s)
        callee=s.fn(name) if name else s.ex(ks[0]).at(12)
        return E(f"{callee}({', '.join(a)})",12,t)
    # statements
    def func(s,n):
        s.loops=set(); s.names={}; s.views={}; s.cells=set(); s.assigned=set(); s.pre=[]; s.post=[]; s.used={}; s.addr=set()
        body=[c for c in kids(n) if c['kind']=='CompoundStmt'][0]; params=[c for c in kids(n) if c['kind']=='ParmVarDecl']
        s.scan(body); s.arrvars=set()
        ps=[]; head=[]
        s.hasworld=False; s.rec=None
        if n['name'] in NEEDB: ps.append('b: '+s.q('HullBuilder'))
        if n['name'] in NEEDW:
            ps.append('world: '+s.q('World')); s.used['world']=0; s.hasworld=True
        if any(p.get('name')=='world' for p in params): s.hasworld=True
        cbseen=False
        for i,p in enumerate(params):
            if not p.get('name'): p['name']='unused%d'%i
            if fcname(p['type']['qualType']): cbseen=True
            if p['type']['qualType']=='void *' and cbseen and re.search('ontext',p['name']): s.names[p['id']]='NOCONTEXT'; continue
            if p['type']['qualType'].startswith('b3WorldId') and n['name'] in NEEDW: s.names[p['id']]='world.id'; continue
            if p['type']['qualType']=='void *':
                ct_=s.casted(body,p['id'])
                if ct_: nn=s.uniq(p); s.ctxt[p['id']]=s.ct(ct_); ps.append(f'{nn}: {s.q(s.ct(ct_))}'); continue
            nn=s.uniq(p); qt=p['type']['qualType']; t=s.ct(qt)
            if s.isref(t) and qt.rstrip().endswith('*') and i in REFARR.get(n['name'],()): t='['+t+']'; s.refarr.add(p['id'])
            if i in VIEWP.get(n['name'],()):
                at=nn+'_at'; ps.append(f'{nn}: {s.q(t)}')
                if p['id'] in s.assigned_whole: ps.append(f'{at}0: int'); head.append(f'var {at} = {at}0'); s.moving.add(p['id'])
                else: ps.append(f'{at}: int')
                s.views[p['id']]=(nn,at); continue
            if byvalue(n['name'],i): t=t[1:-1]; s.byval.add(p['id'])
            else: s.byval.discard(p['id'])
            if p['id'] in s.assigned and not (s.isref(t) and not qt.rstrip().endswith('*') and p['id'] not in s.assigned_whole):
                ps.append(f'{nn}0: {s.q(t)}'); head.append(f'var {nn} = {nn}0')
            elif p['id'] in s.addr and not s.isref(t) and not t.startswith('['):
                ps.append(f'{nn}0: {s.q(t)}'); head.append(f'let {nn}: [{s.q(t)}] = [{nn}0]'); s.cells.add(p['id'])
            else: ps.append(f'{nn}: {s.q(t)}')
        rt=s.ct(re.match(r'^(.*?)\s*\(',n['type']['qualType'])[1]); s.rt=rt
        L=[]; s.end=exp(n['range']['begin'])['offset']; s.file=exp(n['range']['begin'])['file']
        for c in s.comments(n): L.append(c)
        L.append(f"fn {fname(n['name'])}({', '.join(ps)})"+(f' -> {s.q(rt)}' if rt!='void' else '')+' {')
        L+=['\t'+h for h in head]
        L+=s.block(body,1)
        L.append('}')
        return '\n'.join(L)
    moving=set(); localfn=set(); byval=set(); ctxt={}; refarr=set()
    def casted(s,n,i):
        if n['kind'] in('CStyleCastExpr','ImplicitCastExpr') and n.get('castKind')=='BitCast' and n['type']['qualType']!='void *':
            u=s.strip(n)
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id']==i: return n['type']['qualType']
        for c in kids(n):
            r=s.casted(c,i)
            if r: return r
        return None
    def uniq(s,d):
        base=nm(d['name']); 
        if base in s.used and s.used[base]!=d['id']:
            pass  # inner blocks may use a name again
        s.used[base]=d['id']; s.names[d['id']]=base; return base
    assigned_whole=set()
    def scan(s,n):
        k=n['kind']
        tgt=None
        if (k=='BinaryOperator' and n['opcode']=='=') or k=='CompoundAssignOperator': tgt=kids(n)[0]
        if k=='UnaryOperator' and n['opcode'] in('++','--'): tgt=kids(n)[0]
        if tgt is not None:
            u=s.strip(tgt); whole=True
            while u['kind'] in('MemberExpr','ArraySubscriptExpr'):
                if u['kind']=='MemberExpr' and u.get('isArrow'): break
                if u['kind']=='ArraySubscriptExpr': break
                # stop at shared structs
                b=kids(u)[0]
                if s.isref(s.ct(s.qt(b))): break
                u=s.strip(b); whole=False
            if u['kind']=='DeclRefExpr':
                s.assigned.add(u['referencedDecl']['id'])
                if whole: s.assigned_whole=s.assigned_whole|{u['referencedDecl']['id']}
        if k=='DoStmt':
            l=n['range']['begin'].get('expansionLoc')
            if l and src(l['file'])[l['offset']:l['offset']+l['tokLen']]==b'B3_SWAP':
                def f(m):
                    if m['kind']=='UnaryOperator' and m['opcode']=='&':
                        u=s.strip(kids(m)[0])
                        if u['kind']=='DeclRefExpr': s.assigned.add(u['referencedDecl']['id']); s.assigned_whole=s.assigned_whole|{u['referencedDecl']['id']}
                    for c in kids(m): f(c)
                f(n); return
        if k=='UnaryOperator' and n['opcode']=='&':
            u=s.strip(kids(n)[0])
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['kind'] in('VarDecl','ParmVarDecl'): s.addr.add(u['referencedDecl']['id'])
        for c in kids(n): s.scan(c)
    def comments(s,n):
        "comment lines right above"
        l=exp(n['range']['begin']); f=l['file']; b=src(f); o=b.rfind(b'\n',0,l['offset'])+1
        out=[]
        while o>0:
            p=b.rfind(b'\n',0,o-1)+1; line=b[p:o-1].decode().strip()
            if line.startswith('//'): out.insert(0,line.replace('b3','')); o=p
            else: break
        return out
    def block(s,n,d):
        L=[]
        items=kids(n) if n['kind']=='CompoundStmt' else [n]
        for c in items: L+=s.stmt(c,d)
        return L
    def flush(s,d,main):
        ind='\t'*d; pre,post=s.pre,s.post; s.pre=[];s.post=[]
        return [ind+x for x in pre]+main+[ind+x for x in post]
    def stmt(s,n,d):
        ind='\t'*d; k=n['kind']; L=[ind+c for c in s.comments(n)] if 'offset' in exp(n['range']['begin']) else []
        if k=='CompoundStmt': 
            inner=s.block(n,d+1)
            return L+([ind+'if true {']+inner+[ind+'}'] if inner else [])
        if k=='NullStmt': return []
        f=getattr(s,'s_'+k,None)
        if f: return L+f(n,d)
        # expression
        if k in('BinaryOperator',) and n['opcode']=='=': return L+s.assign(n,d)
        if k=='BinaryOperator' and n['opcode']==',': return L
        if k in('ParenExpr',): return s.stmt(kids(n)[0],d)
        if k=='CStyleCastExpr' and n.get('castKind')=='ToVoid': return []
        if k=='CompoundAssignOperator':
            a,b=kids(n)
            if 'b3GetMillisecond' in s.text(b): return []
            x=s.ex(a); u=s.strip(a)
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id'] in s.moving: x=E(x.ptr[1],12,'int')
            y=s.conv(s.ex(b),x.t)
            if x.s.startswith('len(') and n['opcode']=='-=' and y.s=='1': return L+s.flush(d,[f"{ind}pop({x.s[4:-1]})"])
            return L+s.flush(d,[f"{ind}{x.s} {n['opcode']} {y.s}"])
        e=s.ex(n)
        if k=='UnaryOperator' and n['opcode'] in('++','--'): return L+s.flush(d,[])
        if e.s=='': return []
        l=ind+e.s
        for a_,b_ in(('.data.as_node.axis','.axis'),('.data.as_leaf.type_','.axis'),('.data.as_leaf.type','.axis'),('.data.as_node.child_offset','.child_offset'),('.data.as_leaf.triangle_count','.child_offset')): l=l.replace(a_,b_)
        return L+s.flush(d,[l])
    def assign(s,n,d):
        ind='\t'*d; a,b=kids(n)
        bb=s.strip(b)
        if bb['kind']=='BinaryOperator' and bb['opcode']=='=':   # a = b = c
            r=s.assign(bb,d); x=s.ex(a); y=s.ex(kids(bb)[0]); return r+s.flush(d,[f'{ind}{x.s} = {y.s}'])
        x=s.ex(a)
        if x.s.startswith('len('): s.uses.add('maths'); return s.flush(d,[f"{ind}{'' if s.mod=='maths' else 'maths.'}cut({x.s[4:-1]}, {s.ex(b).s})"])
        if 'b3GetMillisecond' in s.text(b) or 'b3GetTicks' in s.text(b): return []
        isptr=s.qt(a).rstrip().endswith('*') and x.t not in AT
        ua=s.strip(a)
        if isptr and ua['kind']=='DeclRefExpr' and ua['referencedDecl']['id'] in s.moving:
            y=s.ex(b); bs,ix=s.views[ua['referencedDecl']['id']]
            if y.ptr and y.ptr[0]==bs: return s.flush(d,[f'{ind}{ix} = {y.ptr[1]}'])
            return s.flush(d,[f'{ind}{ix} = '+s.TODO(f'other base {y.s}')])
        if s.isnull(b): return s.flush(d,[f'{ind}{x.s} = '+(s.nil(x.t).s if x.t else s.TODO('NULL'))])
        if s.isref(x.t) and not isptr:
            y=s.ex(b); u=s.strip(a)
            if u['kind']=='DeclRefExpr' and bb['kind'] in('CallExpr','CompoundLiteralExpr','InitListExpr'): return s.flush(d,[f'{ind}{x.s} = {y.s}'])
            return s.flush(d,[f"{ind}{s.tn('set_'+snake(x.t))}({x.s}, {y.s})"])
        y=s.val(b)
        if y.ptr and isptr and s.isref(y.t): y=E(y.s,y.p,y.t)
        elif y.ptr and isptr: y=E(s.TODO('pointer '+y.s),12)
        y=s.conv(y,x.t)
        return s.flush(d,[f'{ind}{x.s} = {y.s}'])
    def s_DeclStmt(s,n,d):
        ind='\t'*d; L=[]
        for v in kids(n):
            if v['kind']!='VarDecl': continue
            q=v['type']['qualType']; t=s.ct(q)
            if kids(v) and 'b3GetTicks' in s.text(kids(v)[0]): continue
            if v['name']=='world' and kids(v):
                c_=s.strip(kids(v)[0])
                if c_['kind']=='CallExpr' and s.strip(kids(c_)[0])['referencedDecl']['name'] in GETW:
                    s.names[v['id']]='world'; s.unl='Unlocked' in s.strip(kids(c_)[0])['referencedDecl']['name']; s.hasworld=True
                    if n_calls_only(n): return []
                    continue
                if c_['kind']=='MemberExpr': s.hasworld=True
            init=[c for c in kids(v)]; isptr=q.replace('const','').rstrip().endswith('*') and t not in AT
            if t in AT:
                kw='var' if v['id'] in s.assigned else 'let'; nn=s.uniq(v)
                e=s.ex(kids(v)[0]) if kids(v) else E('-1',12,t)
                if v['id'] in s.addr: s.cells.add(v['id']); L+=s.flush(d,[f'{ind}let {nn} = [{e.s}]']); continue
                L+=s.flush(d,[f'{ind}{kw} {nn} = {e.s}']); continue
            nn=s.uniq(v); kw='var' if v['id'] in s.assigned else 'let'
            if s.isref(t) and not isptr and v['id'] in s.assigned and v['id'] not in s.assigned_whole: kw='let'
            if s.isref(t) and not isptr: 
                # whole assignment uses set_ or new value
                pass
            if not init:
                z=s.zeroq(q) if not isptr or s.isref(t) else '[]' if t.startswith('[') else s.TODO('null '+q)
                e=E(z,12,t)
                if t.startswith('['): kw='let'
                if v['id'] in s.addr and not s.isref(t) and not t.startswith('['): s.cells.add(v['id']); L.append(f'{ind}let {nn}: [{s.q(t)}] = [{z}]'); continue
                ty=': '+s.q(t) if z[0].isdigit() or z=='[]' or z.startswith('array(') or z.startswith('map(') else ''
                if t in('int','bool'): ty=''
                L.append(f'{ind}{kw} {nn}{ty} = {z}'); continue
            i=init[0]
            if s.isnull(i): L+=s.flush(d,[f'{ind}var {nn}: {s.q(t)} = '+s.nil(t).s]); continue
            e=s.val(i)
            if isptr and s.isref(t) and e.t and e.t.startswith('['): s.refarr.add(v['id']); t='['+t+']'
            if isptr and e.ptr and not s.isref(e.t):
                if v['id'] in s.assigned_whole: s.views[v['id']]=(e.ptr[0],nn); s.moving.add(v['id']); L+=s.flush(d,[f'{ind}var {nn} = {e.ptr[1]}']); continue
                if re.fullmatch(r'\w+',e.ptr[1]): s.views[v['id']]=e.ptr; L+=s.flush(d,[]); continue
                s.views[v['id']]=(e.ptr[0],nn); L+=s.flush(d,[f'{ind}let {nn} = {e.ptr[1]}']); continue
            if isptr and not e.ptr and not s.isref(e.t) and e.t and not e.t.startswith('[') and e.t not in('long','str','FN'):
                # address of one value in a struct: keep the place
                if v['id'] not in s.assigned_whole:
                    s.views[v['id']]=None; s.place[v['id']]=e.s
                    s.views.pop(v['id']); s.names[v['id']]=e.s; s.alias.add(v['id']); s.ctxt[v['id']]=e.t; continue
            e=s.conv(e,t)
            if v['id'] in s.addr and not s.isref(t) and not t.startswith('['): s.cells.add(v['id']); L+=s.flush(d,[f'{ind}let {nn}: [{s.q(t)}] = [{e.s}]']); continue
            ty=''
            if t in('f32','long','u64','vec3','vec2') and (t!='vec3' or 1): 
                if t in('f32','long','u64') and (re.fullmatch(r'-?[\d.e+-]+|0x\w+',e.s) or ' ? ' in e.s or t=='f32' and re.search(r'\d\.\d',e.s)): ty=': '+t
                if t=='vec3' and ' ? ' in e.s: ty=': vec3'
            if t.startswith('[') and (e.s=='[]' or re.match(r'array\(|\[|map\(',e.s)): ty=': '+s.q(t)
            L+=s.flush(d,[f'{ind}{kw} {nn}{ty} = {e.s}'])
        return L
    place={}; alias=set()
    def s_ReturnStmt(s,n,d):
        ind='\t'*d; k=kids(n)
        if not k: return [ind+'return']
        if s.isnull(k[0]): return [ind+'return '+s.nil(s.rt).s]
        u=s.strip(k[0]); e=s.ex(k[0]) if u['kind']=='DeclRefExpr' and u['referencedDecl']['kind']=='VarDecl' and u['referencedDecl']['name'] not in GLOB else s.val(k[0])
        e=s.conv(e,s.rt)
        r=s.flush(d,[]) 
        if r: return r+[f'{ind}return {e.s}  // CHECK order']
        return [f'{ind}return {e.s}']
    unl=False
    def s_IfStmt(s,n,d):
        ind='\t'*d; ks=kids(n); c=s.cond(ks[0]);
        if c.s=='is_none(world)':
            if not s.unl: return []
            c=E('world.locked')
        c=E(c.s.replace('!is_none(world.recording)','world.recording.on').replace('is_none(world.recording)','!world.recording.on'))
        L=s.flush(d,[])
        L.append(f'{ind}if {c.s} {{'); L+=s.block(ks[1],d+1)
        while len(ks)>2:
            e=ks[2]
            if e['kind']=='IfStmt':
                ks=kids(e); c=s.cond(ks[0]); 
                if s.pre or s.post: c=E(s.TODO('side effect ')+c.s); s.pre=[];s.post=[]
                L.append(f'{ind}}} else if {c.s} {{'); L+=s.block(ks[1],d+1)
            else:
                b=s.block(e,d+1)
                if b: L.append(f'{ind}}} else {{'); L+=b
                break
        L.append(ind+'}'); return L
    def mods(s,n,ids):
        "is one of these variables or any call-visible length changed in n"
        k=n['kind']
        if (k=='BinaryOperator' and n['opcode']=='=') or k=='CompoundAssignOperator' or (k=='UnaryOperator' and n['opcode'] in('++','--','&')):
            u=s.strip(kids(n)[0])
            while u['kind'] in('MemberExpr','ArraySubscriptExpr'): u=s.strip(kids(u)[0])
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id'] in ids: return True
        return any(s.mods(c,ids) for c in kids(n))
    def refs(s,n):
        r=set()
        if n['kind']=='DeclRefExpr': r.add(n['referencedDecl']['id'])
        for c in kids(n): r|=s.refs(c)
        return r
    def s_ForStmt(s,n,d):
        ind='\t'*d; init,_,cond,inc,body=(n['inner']+[{}]*5)[:5]
        L=[]
        ok=False
        if init and init.get('kind')=='DeclStmt' and len(kids(init))==1 and cond and inc:
            v=kids(init)[0]; c=s.strip(cond); i=s.strip(inc)
            if c['kind']=='BinaryOperator' and c['opcode']=='<' and i['kind']=='UnaryOperator' and i['opcode']=='++':
                a,b=kids(c)
                while a['kind']=='ImplicitCastExpr': a=kids(a)[0]
                if a['kind']=='DeclRefExpr' and a['referencedDecl']['id']==v['id'] and not s.mods(body,{v['id']}|s.refs(b)):
                    ok=True
        if ok:
            st=s.ex(kids(v)[0]); hi=s.ex(b); nn=s.uniq(v)
            L+=s.flush(d,[f'{ind}for {nn} in {st.at(1)}..{hi.at(1)} {{'])
            L+=s.block(body,d+1); L.append(ind+'}'); return L
        if init and init.get('kind')=='DeclStmt':
            for v in kids(init):
                if nm(v['name']) in s.loops: 
                    k=2
                    while nm(v['name']+str(k)) in s.loops: k+=1
                    v['name']+=str(k)
                s.loops.add(nm(v['name']))
        if init and init.get('kind'): L+=s.stmt(init,d)
        c=s.cond(cond).s if cond and cond.get('kind') else 'true'
        if s.pre or s.post: c=s.TODO('side effect in cond')+c; s.pre=[];s.post=[]
        save=getattr(s,'inc',None); s.inc=inc if inc and inc.get('kind') else None
        L.append(f'{ind}while {c} {{'); L+=s.block(body,d+1)
        if s.inc: L+=s.stmt(s.inc,d+1)
        s.inc=save; L.append(ind+'}'); return L
    def s_WhileStmt(s,n,d):
        ind='\t'*d; c,b=kids(n)[-2:]; e=s.cond(c); 
        po=[]
        if s.post and not s.pre: po=s.post; s.post=[]
        if s.pre: e=E(s.TODO('side effect')+e.s); s.pre=[];s.post=[]
        save=getattr(s,'inc',None); s.inc=None
        L=[f'{ind}while {e.s} {{']+[ind+'\t'+x for x in po]+s.block(b,d+1)+[ind+'}']+[ind+x for x in po]; s.inc=save; return L
    def s_DoStmt(s,n,d):
        ind='\t'*d; b,c=kids(n)
        l=n['range']['begin'].get('expansionLoc')
        if l:
            tok=src(l['file'])[l['offset']:l['offset']+l['tokLen']].decode()
            if tok.startswith('B3_REC'): return s.record(n,d,tok)
            if tok=='B3_SWAP':
                cs=[]
                def f(n):
                    if n['kind']=='CallExpr': cs.append(n); return
                    for c in kids(n): f(c)
                f(n); x,y=[s.ex(kids(s.strip(a))[0]).s if s.strip(a)['kind']=='UnaryOperator' else s.TODO('swap') for a in kids(cs[1])[1:3]]
                s.sw=getattr(s,'sw',0)+1
                return [f'{ind}let old{s.sw} = {x}',f'{ind}{x} = {y}',f'{ind}{y} = old{s.sw}']
        # do ... while
        z=s.strip(c)
        save=getattr(s,'inc',None); s.inc=None
        L=[ind+'while true {']+s.block(b,d+1); e=s.cond(c); s.inc=save
        if s.has(b,'ContinueStmt'): L.append(ind+'\t'+s.TODO('continue in do'))
        return L+[f'{ind}\tif !{e.at(11)} {{ break }}',ind+'}']
    def record(s,n,d,tok):
        ind='\t'*d; out=[]
        def find(n):
            if n['kind']=='VarDecl' and n.get('name','').startswith('rec') and kids(n): out.append(('v',n))
            if n['kind']=='CallExpr': out.append(('c',n)); return
            for c in kids(n): find(c)
        find(n)
        v=[x for k,x in out if k=='v']; c=[x for k,x in out if k=='c']
        if len(v)!=1 or len(c)!=1: return [ind+s.TODO('record '+tok)]
        il=kids(v[0])[0]; vals=[s.ex(k).s for k in kids(il)]
        cn=s.strip(kids(c[0])[0])['referencedDecl']['name']; m=re.match(r'b3RecWrite(Ret|Args)?_(\w+)',cn)
        fn_='write_'+snake(m[2]); ex=[s.ex(k).s for k in kids(c[0])[3:]]
        s.uses.add('recordings')
        if os.environ.get('NOREC','1')=='1': return []
        return [f"{ind}if world.recording.on {{ recordings.{fn_}({', '.join(['world.recording']+vals+ex)}) }}"]
    def has(s,n,k): return n['kind']==k or any(s.has(c,k) for c in kids(n))
    def s_BreakStmt(s,n,d): return ['\t'*d+('break' if not getattr(s,'insw',0) else s.TODO('break in switch'))]
    def s_ContinueStmt(s,n,d):
        L=[]
        if getattr(s,'inc',None): L=s.stmt(s.inc,d)
        return L+['\t'*d+'continue']
    def s_GotoStmt(s,n,d): return ['\t'*d+s.TODO('goto')]
    def s_LabelStmt(s,n,d): return ['\t'*d+s.TODO('label')]+s.block(kids(n)[0],d)
    def s_SwitchStmt(s,n,d):
        ind='\t'*d; e,b=kids(n)[-2:]; x=s.ex(e); L=[f'{ind}match {x.s} {{']
        cases=[]; 
        def openc(c):
            labs=[]
            while c['kind'] in('CaseStmt','DefaultStmt'):
                if c['kind']=='CaseStmt': k=kids(c); labs.append(s.ex(k[0]).s); c=k[-1]
                else: labs.append('_'); c=kids(c)[0]
            cases.append((labs,[c]))
        for c in kids(b):
            if c['kind'] in('CaseStmt','DefaultStmt'): openc(c)
            else: cases[-1][1].append(c)
        dflt=False
        for i,(labs,body) in enumerate(cases):
            flat=[]
            for c in body: flat+=kids(c) if c['kind']=='CompoundStmt' else [c]
            if flat and flat[-1]['kind']=='BreakStmt': flat=flat[:-1]; end=True
            else: end=bool(flat) and (flat[-1]['kind']=='ReturnStmt' or flat[-1]['kind']=='IfStmt') or i==len(cases)-1
            if '_' in labs: labs=['_']; dflt=True
            save=getattr(s,'insw',0); s.insw=0
            out=[]
            for c in flat: out+=s.stmt(c,d+2)
            s.insw=save
            if not end: out.append(ind+'\t\t'+s.TODO('fallthrough'))
            L.append(f"{ind}\t{'|'.join(labs)} => {{"); L+=out; L.append(ind+'\t}')
        if not dflt: L.append(ind+'\t_ => {}')
        return L+[ind+'}']
NULS={'Contact':'NO_CONTACT','HullData':'NO_HULL','MeshData':'NO_MESH','HeightFieldData':'NO_HEIGHT_FIELD','CompoundData':'NO_COMPOUND','ShapeProxy':'NO_PROXY','BodyState':'NO_BODY_STATE','Island':'NO_ISLAND','LocalManifold':'NO_LOCAL_MANIFOLD','Manifold':'NO_MANIFOLD','JointSim':'NO_JOINT_SIM'}
def n_calls_only(n): return len(kids(n))==1
def axis_(l):
    for a_,b_ in(('.data.as_node.axis','.axis'),('.data.as_leaf.type_','.axis'),('.data.as_leaf.type','.axis'),('.data.as_node.child_offset','.child_offset'),('.data.as_leaf.triangle_count','.child_offset')): l=l.replace(a_,b_)
    return l
AT={'QHVertexAt':'b.vertices[%s]','QHHalfEdgeAt':'b.edges[%s]','QHFaceAt':'b.faces[%s]'}
GETW=('b3GetWorld','b3GetUnlockedWorld','b3GetWorldFromId','b3GetUnlockedWorldFromId')
NEEDW=set()
def needw(t,ast):
    ch=False
    def calls(n,out):
        if n['kind']=='CallExpr':
            c=t.strip(kids(n)[0])
            if c['kind']=='DeclRefExpr': out.add(c['referencedDecl']['name'])
        if n['kind']=='VarDecl' and n.get('name')=='world': 
            u=t.strip(kids(n)[0]) if kids(n) else None
            if u is None or u['kind']!='CallExpr': out.add('LOCALWORLD')
        for c in kids(n): calls(c,out)
        return out
    for n in ast['inner']:
        if n['kind']!='FunctionDecl' or n['name'] in NEEDW or n['name'] in GETW: continue
        body=[c for c in kids(n) if c['kind']=='CompoundStmt']
        if not body: continue
        c=calls(body[0],set()); has=any(p.get('name')=='world' and '*' in p['type']['qualType'] for p in kids(n) if p['kind']=='ParmVarDecl') or 'LOCALWORLD' in c
        if c&set(GETW) and not any('b3World *' in p['type']['qualType'] for p in kids(n) if p['kind']=='ParmVarDecl') or (c&NEEDW and not has): NEEDW.add(n['name']); ch=True
    return ch
NEEDB=set('b3QHVList_Init b3QHVList_Contains b3QHVList_Insert b3QHVList_Remove b3QHVList_PushBack b3QHFList_Init b3QHFList_Contains b3QHFList_Insert b3QHFList_Remove b3QHFList_PushBack b3IsEdgeConvex b3IsEdgeConcave b3VertexCountOfFace b3LinkFace b3LinkFaces b3NewellPlane b3CheckConsistency b3HullBuilder_RecacheConflicts'.split())
CONSTS={}; FN_HOME={}; GLOB={}; BYVAL={}
def byvalue(name,i): return i in BYVAL.get(name,())
def homes(ast):
    for n in ast['inner']:
        if n['kind']=='FunctionDecl' and any(c['kind']=='CompoundStmt' for c in kids(n)) and 'file' in exp(n['loc']):
            f=exp(n['loc'])['file']
            if '/usr' in f: continue
            FN_HOME[n['name']]='box_rays' if f.endswith('simd.c') else MOD.get(os.path.splitext(os.path.basename(f))[0],'maths')
        if n['kind']=='VarDecl' and 'file' in exp(n['loc']):
            f=exp(n['loc'])['file']
            if '/usr' in f: continue
            GLOB[n['name']]=(MOD.get(os.path.splitext(os.path.basename(f))[0],'maths'),const(n['name']))
def valueparams(t,ast):
    "const T* parameters that point to one value: passed as values. Ends when nothing changes."
    for n in ast['inner']:
        if n['kind']!='FunctionDecl': continue
        ps=[c for c in kids(n) if c['kind']=='ParmVarDecl']; body=[c for c in kids(n) if c['kind']=='CompoundStmt']
        if not body: continue
        for i,p in enumerate(ps):
            q=p['type']['qualType']
            if not re.match(r'^const \w+ \*$',q) or q in('const void *','const char *'): continue
            tt=t.ct(q)
            if not tt.startswith('['): continue
            if any(arr_use(t,body[0],p['id'])): continue
            BYVAL.setdefault(n['name'],set()).add(i)
def arr_use(t,n,i,root=None):
    k=n['kind']; root=root or n
    if k=='VarDecl' and kids(n) and n['type']['qualType'].rstrip().endswith('*'):
        u=t.strip(kids(n)[0])
        if u['kind']=='DeclRefExpr' and u['referencedDecl']['id']==i: yield from arr_use(t,root,n['id'])
    if k=='ArraySubscriptExpr' or (k=='BinaryOperator' and n['opcode'] in('+','-','==','!=','=')):
        for c in kids(n):
            u=t.strip(c)
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id']==i: yield True
    if k=='CallExpr':
        ks=kids(n); c=t.strip(ks[0]); nm_=c.get('referencedDecl',{}).get('name')
        for j,a in enumerate(ks[1:]):
            u=t.strip(a)
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id']==i and nm_ in ARR and j in ARR[nm_]: yield True
    for c in kids(n): yield from arr_use(t,c,i,root)
ARRF={('ContactData','manifolds'),('CompoundDef','hulls'),('CompoundDef','meshes'),('ContactConstraint','constraints'),('Contact','manifolds'),('StepContext','states'),('StepContext','sims'),('GraphColor','manifold_constraints'),('GraphColor','contact_constraints'),('GraphColor','wide_constraints'),('MeshPairContext','patches'),('TaskContext','x')}
ARR={}; REFARR={}; VIEWP={}; NEWV={}
def viewload():
    import glob
    for f in glob.glob(ROOT_+'/ast/viewp*.json'):
        for k,v in json.load(open(f)).items(): VIEWP.setdefault(k,set()).update(v)
def viewsave():
    if NEWV: json.dump({k:sorted(v) for k,v in NEWV.items()},open(ROOT_+f'/ast/viewp_{os.getpid()}.json','w'))
def refarr_use(t,n,i,root=None):
    k=n['kind']; root=root or n
    if k=='VarDecl' and kids(n) and n['type']['qualType'].rstrip().endswith('*'):
        u=t.strip(kids(n)[0])
        if u['kind']=='DeclRefExpr' and u['referencedDecl']['id']==i and refarr_use(t,root,n['id']): return True
    if k=='ArraySubscriptExpr' or (k=='BinaryOperator' and n['opcode'] in('+','-')):
        for c in kids(n):
            u=t.strip(c)
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id']==i: return True
    if k=='CallExpr':
        ks=kids(n); c=t.strip(ks[0]); nm_=c.get('referencedDecl',{}).get('name')
        for j,a in enumerate(ks[1:]):
            u=t.strip(a)
            if u['kind']=='DeclRefExpr' and u['referencedDecl']['id']==i and nm_ in REFARR and j in REFARR[nm_]: return True
    return any(refarr_use(t,c,i,root) for c in kids(n))
def refarrs(t,ast):
    ch=False
    for n in ast['inner']:
        if n['kind']!='FunctionDecl': continue
        ps=[c for c in kids(n) if c['kind']=='ParmVarDecl']; body=[c for c in kids(n) if c['kind']=='CompoundStmt']
        if not body: continue
        for i,p in enumerate(ps):
            if '*' in p['type']['qualType'] and i not in REFARR.get(n['name'],()) and t.isref(t.ct(p['type']['qualType'])) and refarr_use(t,body[0],p['id']): REFARR.setdefault(n['name'],set()).add(i); ch=True
    return ch
def arrparams(t,ast):
    ch=False
    for n in ast['inner']:
        if n['kind']!='FunctionDecl': continue
        ps=[c for c in kids(n) if c['kind']=='ParmVarDecl']; body=[c for c in kids(n) if c['kind']=='CompoundStmt']
        if not body: continue
        for i,p in enumerate(ps):
            if '*' in p['type']['qualType'] and any(arr_use(t,body[0],p['id'])) and i not in ARR.setdefault(n['name'],set()): ARR[n['name']].add(i); ch=True
    return ch
for l in open(ROOT+'include/box3d/constants.h',encoding='utf-8-sig').read().splitlines()+open(ROOT+'src/math_internal.h').read().splitlines()+open(ROOT+'include/box3d/math_functions.h',encoding='utf-8-sig').read().splitlines()+open(ROOT+'src/constraint_graph.h').read().splitlines()+open(ROOT+'src/manifold.h').read().splitlines()+open(ROOT+'include/box3d/base.h').read().splitlines():
    m=re.match(r'^\s*#define (B3_[A-Z0-9_]+)\s+(.+)$',l)
    if m and m[1] not in('B3_API','B3_INLINE','B3_FORCE_INLINE','B3_BREAKPOINT','B3_ZERO_INIT','B3_ENABLE_VALIDATION','B3_NULL_ID','B3_ID_INLINE') and '(x)' not in m[1]:
        CONSTS[m[1]]=(m[1][3:],'f32' if re.search(r'\df\b|\.\d|LINEAR_SLOP|LengthUnits',m[2]) else 'int')
CONSTS['NULL_INDEX']=('-1','int')
def allasts():
    fs=sorted('src/'+f for f in os.listdir(ROOT+'src') if f.endswith('.c') and f not in('scheduler.c','timer.c','parallel_for.c','wide8.c','core.c','block_allocator.c','arena_allocator.c'))
    return fs
def setup():
    pk=ROOT_+'/ast/setup.pkl'
    if os.path.exists(pk):
        d=pickle.load(open(pk,'rb')); FN_HOME.update(d[0]); GLOB.update(d[1]); BYVAL.update(d[2]); ARR.update(d[3]); NEEDW.update(d[4]); REFARR.update(d[5]); return
    A=[(f,load(f)) for f in allasts()]; Ts=[(T(a,'x'),a) for f,a in A]
    for t,a in Ts: homes(a)
    while any([arrparams(t,a) for t,a in Ts]): pass
    for t,a in Ts: valueparams(t,a)
    while any([needw(t,a) for t,a in Ts]): pass
    while any([refarrs(t,a) for t,a in Ts]): pass
    pickle.dump((FN_HOME,GLOB,BYVAL,ARR,NEEDW,REFARR),open(pk,'wb'))
def functions(cf,files,mod,only=None):
    a=load(cf); t=T(a,mod); seen=[]; todo={}
    t.localfn={n['name'] for n in a['inner'] if n['kind']=='FunctionDecl' and any(c['kind']=='CompoundStmt' for c in kids(n)) and 'file' in exp(n['loc']) and os.path.basename(exp(n['loc'])['file']) in files}
    hp=ROOT_+'/tool/'+mod+'_hand.fdg'; hand=set(re.findall(r'^fn (\w+)',open(hp).read(),re.M)) if os.path.exists(hp) else set()
    for n in a['inner']:
        if n['kind']=='FunctionDecl' and any(c['kind']=='CompoundStmt' for c in kids(n)) and 'file' in exp(n['loc']) and os.path.basename(exp(n['loc'])['file']) in files:
            if fname(n['name']) in hand: continue
            if n['name'] in OPS or n['name'] in STMT_OPS or n['name'] in SKIPF or n['name'] in GETW or re.search('Bytes$|ByteCount$|Prefetch',n['name']) or (only and n['name'] not in only): continue
            t.todo=0; x=t.func(n); seen.append(x); 
            if t.todo: todo[n['name']]=t.todo
        elif n['kind']=='VarDecl' and 'file' in exp(n['loc']) and os.path.basename(exp(n['loc'])['file']) in files:
            t.names={};t.views={};t.cells=set();t.pre=[];t.post=[]
            i=kids(n)
            if i:
                e=t.ex(i[0]); c=const(n['name']); 
                if re.fullmatch(r'-?[\d.e]+|".*"',e.s): seen.append(f"const {c}: {e.t} = {e.s}")
                else: seen.append(f"fn make_{c.lower()}() -> {t.q(e.t)} {{ return {e.s} }}\nlet {c} = make_{c.lower()}()")
    return t,seen,todo
if __name__=='__main__':
    setup(); viewload(); FN_HOME['b3GetSimdWidth']='lanes'; os.makedirs(OUT,exist_ok=True)
    for cf in sys.argv[1:]:
        base=os.path.splitext(os.path.basename(cf))[0]; mod=MOD.get(base,'box_rays'); cfile=base
        if base=='simd_c': cfile='simd'
        if base.endswith('_wide') or base=='simd': cfile='wide4'
        files={base+'.c',base+'.h'}|{'convex_manifold_wide':{'convex_manifold_wide.inl'},'contact_solver_wide':{'contact_solver_wide.inl'},'mesh_contact':{'mesh_pair.h','mesh_pair_axes.inl','mesh_pair_axes.h'},'simd_c':{'simd.c'},'simd':{'simd_scalar.h'},'math_functions':{'math_internal.h'},'recording':{'recording_ops.inl'}}.get(base,set())
        t,seen,todo=functions('src/'+cfile+'.c',files,mod)
        hp=ROOT_+'/tool/'+mod+'_hand.fdg'; hand=open(hp).read() if os.path.exists(hp) else ''
        us='\n'.join('use '+u for u in sorted((t.uses|{m for m in MODS|{'simd','encoding'} if re.search(r'\b'+m+r'\.',re.sub('//.*','',hand))})-{mod}))
        open(OUT+mod+'.fdg','w').write(us+'\n\n'+re.sub(r'(?m)^fn \w+\(\) \{\}\n','',hand)+axis_('\n\n'.join(seen))+'\n')
        print(mod,len(seen),'functions',sum(todo.values()),'todo',todo)
    viewsave()
