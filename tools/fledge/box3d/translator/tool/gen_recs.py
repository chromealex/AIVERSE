import os; ROOT_=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# recordings.fdg and replays.fdg: the list of ops comes from recording_ops.inl, the rest from tool/*_hand.fdg
import re,glob
R=ROOT_+'/'
s=re.sub(r'//.*','',open(R+'c/src/recording_ops.inl').read())
ops=re.findall(r'B3_REC_OP\(\s*(0x\w+),\s*(\w+),\s*(\w+),(.*?)\)\s*(?=B3_REC_OP|$)',s,re.S)
T=dict(F32='f32',BOOL='bool',I32='int',VEC3='vec3',POSITION='vec3',QUAT='types.Quat',STR='str',GEOMID='int',TRANSFORM='types.Transform',WORLDXF='types.Transform',U64='u64',AABB='types.AABB',SPHERE='types.Sphere',CAPSULE='types.Capsule',MATERIAL='types.SurfaceMaterial',FILTER='types.Filter',MASSDATA='types.MassData',LOCKS='types.MotionLocks',BODYID='types.BodyId',SHAPEID='types.ShapeId',JOINTID='types.JointId',BODYDEF='types.BodyDef',SHAPEDEF='types.ShapeDef',EXPLOSIONDEF='types.ExplosionDef')
for x in 'Parallel Distance Filter Motor Prismatic Revolute Spherical Weld Wheel Mover Pogo'.split(): T[x.upper()+'JOINTDEF']='types.%sJointDef'%x
# the original does not record this call, and its replay goes another way
ops.append(('','ShapeEnableMeshPairs','RET_NONE','ARG(SHAPEID, shape) ARG(BOOL, flag)'))
RET={'RET_BODYID':'types.BodyId','RET_SHAPEID':'types.ShapeId','RET_JOINTID':'types.JointId'}
def snake(n): return re.sub(r'(?<!^)(?=[A-Z])','_',n).lower()
SKIP={'DestroyWorld','QueryTag','RecordingBounds','StateHash'}
fns={}
for f in glob.glob(R+'pkg/*.fdg'):
    m=f.split('/')[-1][:-4]
    if m in('recordings','replays','access','live','probes','scenes','fuzz'): continue
    for g in re.findall(r'^fn (\w+)\(',open(f).read(),re.M): fns.setdefault(g,m)
enum=[];arms=[]
for o,n,r,a in ops:
    if n in SKIP or n.startswith('Query'): continue
    args=[(t,snake(x)) for t,x in re.findall(r'ARG\(\s*(\w+),\s*(\w+)',a) if t!='WORLDID']
    ts=[T[t] for t,x in args]
    if r!='RET_NONE': ts.append(RET[r])
    enum.append('\t'+n+('('+', '.join(ts)+')' if ts else ''))
    v=['abcdefgh'[i] for i in range(len(ts))]
    pat='recordings.'+n+('('+', '.join(v)+')' if v else '')
    fn={'Step':'world_step'}.get(n) or snake(n).replace('set_local_frame_a','set_local_frame_a')
    if fn=='create_compound_shape': fn='create_baked_compound_shape'
    if fn not in fns: print('NO',fn); continue
    geo=[i for i,(t,x) in enumerate(args) if t=='GEOMID']
    call=lambda vs:'%s.%s(p.world%s)'%(fns[fn],fn,''.join(', '+x for x in vs))
    vs=v[:len(args)]
    def wrap(c):
        if r=='RET_NONE': return c
        k={'RET_BODYID':'body','RET_SHAPEID':'shape','RET_JOINTID':'joint'}[r]; return f'made_{k}(p, {c}, {v[-1]})'
    if geo:
        g=geo[0]; kind='hull' if 'Hull' in n else 'mesh' if 'Mesh' in n else 'field' if 'Height' in n else 'compound'
        w=list(vs); w[g]=f'found_{kind}(p, {v[g]})'
        arms.append(f'\t\t{pat} => {{ if has_{kind}(p, {v[g]}) {{ {wrap(call(w))} }} }}')
    elif n=='DestroyBody': arms.append(f'\t\t{pat} => {{\n\t\t\tforget_body(p, a)\n\t\t\t{call(vs)}\n\t\t}}')
    else: arms.append(f'\t\t{pat} => {{ {wrap(call(vs))} }}')
enum+=['\t// A query with its filter and all it found','\tQuery(Ask, types.QueryFilter, [Hit])','\t// hash_world_state after a step','\tStateHash(u64)']
e='enum Op {\n'+'\n'.join(enum)+'\n}'
open(R+'pkg/recordings.fdg','w').write(open(R+'tool/recordings_hand.fdg').read().replace('//OPS',e))
arms+=['\t\trecordings.Query(ask, filter_, hits) => { do_query(p, ask, filter_, hits) }','\t\trecordings.StateHash(h) => { check_state(p, h) }']
mods=sorted(set(re.findall(r'(\w+)\.\w+\(p\.world','\n'.join(arms)))|{'encoding','maths','recordings','reflect','snapshots','types','worlds','shapes','bodies'})
try: h=open(R+'tool/replays_hand.fdg').read()
except OSError: h=None
if h: open(R+'pkg/replays.fdg','w').write('\n'.join('use '+m for m in mods)+'\n\n'+h.replace('//ARMS','fn do_op(p: Player, op: recordings.Op) {\n\tmatch op {\n'+'\n'.join(arms)+'\n\t}\n}'))
