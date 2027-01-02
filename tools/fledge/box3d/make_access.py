# getters and setters of the public header, called the same way in C and in Fledge: access.fdg, access.h
# PACKAGE: the folder packages/box3d of chromealex/fledge
import re,glob,os; P=os.path.abspath(os.environ['PACKAGE']); os.chdir(os.path.dirname(os.path.abspath(__file__))); ROOT=os.path.abspath('../../..')
h=open(ROOT+'/third_party/box3d/include/box3d/box3d.h').read(); h=re.sub(r'//.*','',h); h=re.sub(r'\s+',' ',h)
def snake(n):
    n=re.sub(r'AABB','Aabb',n); n=re.sub(r'(?<=[a-z0-9])(?=[A-Z])','_',n); return re.sub(r'(?<=[A-Z])(?=[A-Z][a-z])','_',n).lower()
mods={}
for f in glob.glob(P+'/*.fdg'):
    m=os.path.basename(f)[:-4]
    if m in('box3d','scenes','fuzz','access','recordings','replays','snapshots'): continue
    for l in open(f):
        q=re.match(r'fn (\w+)\((.*?)\)(?: -> (.*?))? \{',l)
        if q: mods.setdefault(q[1],(m,q[2],q[3]))
fd=['use types','use maths','use probes']; cc=['// Made by make_access.py'] ; used=set(); body=[]; miss=[]
kinds=['Body','Shape','Joint','World']+['%sJoint'%k for k in 'Parallel Distance Motor Mover Pogo Prismatic Revolute Spherical Weld Wheel'.split()]
skip={'World_Step','World_Draw','Body_Disable','World_SetWorkerCount','World_GetWorkerCount','World_GetUserData','Body_GetUserData','Shape_GetUserData','Joint_GetUserData','World_RebuildStaticTree','World_GetProfile','World_GetMaxCapacity','World_DumpMemoryStats','World_EnableSpeculative','Body_IsValid','Shape_IsValid','Joint_IsValid','World_IsValid','World_SetGravity','Body_SetMassData','World_GetWorldId','Shape_GetMeshMaterialCount','Shape_GetMesh','Body_EnableSleep','World_EnableSleeping'}
nget=nset=0
for k in kinds:
    idt={'Body':'b3BodyId','Shape':'b3ShapeId','World':'b3WorldId'}.get(k,'b3JointId'); fid={'b3BodyId':'types.BodyId','b3ShapeId':'types.ShapeId','b3JointId':'types.JointId'}.get(idt)
    get=[];cg=[];st=[];cs=[]
    for m in re.finditer(r'B3_API ([\w ]+?\*?) b3(%s_\w+)\( ?([^)]*?) ?\);'%k,h):
        ret,name,args=m[1].strip(),m[2],[a.strip() for a in m[3].split(',')]
        if name in skip: continue
        sn=snake(name)
        if not args[0].startswith(idt): continue
        if sn not in mods:
            miss.append(name); continue
        mod=mods[sn][0]; call=lambda extra: f"{mod}.{sn}(world"+('' if k=='World' else ', id')+''.join(', '+e for e in extra)+')'
        ccall=lambda extra: f"b3{name}(id"+''.join(', '+e for e in extra)+')'
        if len(args)==1 and ret!='void':
            g={'float':('probes.number(k, %s)','F(%s)'),'bool':('probes.yes(k, %s)','N(%s)'),'int':('probes.whole(k, %s)','N(%s)'),'b3Vec3':('probes.vector(k, %s)','V3(%s)'),'b3Pos':('probes.vector(k, %s)','V3(%s)'),'b3Quat':('probes.turn(k, %s)','Q4(%s)'),'b3Transform':('probes.pose(k, %s)','T7(%s)'),'b3WorldTransform':('probes.pose(k, %s)','T7(%s)'),'b3Matrix3':('probes.matrix(k, %s)','M9(%s)'),'b3AABB':('probes.box(k, %s)','B6(%s)'),'b3BodyType':('probes.whole(k, %s)','N(%s)'),'b3ShapeType':('probes.whole(k, %s)','N(%s)'),'b3JointType':('probes.whole(k, %s)','N(%s)'),'b3MassData':('probes.mass(k, %s)','MD(%s)')}.get(ret)
            if not g: miss.append(name+'->'+ret); continue
            get.append('\t'+g[0]%call([])); cg.append('\t'+g[1]%ccall([])+';'); used.add(mod); nget+=1
        elif ret=='void' and len(args)>1:
            es=[];ec=[];ok=True
            for i,a in enumerate(args[1:]):
                t,nm=a.rsplit(' ',1); key='v%d'%i
                pre={'float':('let %s = probes.any(%.1ff, %.1ff)'),'bool':'b','b3Vec3':'v','b3Transform':'t','b3Quat':'q'}.get(t)
                if pre is None: ok=False;break
                lo,hi=(0.0,1.0)
                if 'upper' in nm or 'max' in nm.lower() : lo,hi=(1.0,3.0)
                if 'hertz' in nm.lower(): lo,hi=0.5,5.0
                if 'lower' in nm: lo,hi=-1.0,0.0
                if t=='float': es.append(('let %s = probes.any(%.1f, %.1f)'%(key,lo,hi),key)); ec.append(('float %s = rnd(%.1ff, %.1ff);'%(key,lo,hi),key))
                if t=='bool': es.append(('let %s = probes.any(0.0, 1.0)>0.3'%key,key)); ec.append(('bool %s = rnd(0.0f, 1.0f)>0.3f;'%key,key))
                if t=='b3Vec3': es.append(('let %s = probes.any3()'%key,key)); ec.append(('b3Vec3 %s = r3_();'%key,key))
                if t=='b3Quat': es.append(('let %s = probes.any_turn()'%key,key)); ec.append(('b3Quat %s = qr();'%key,key))
                if t=='b3Transform': es.append(('let %s = probes.any_pose()'%key,key)); ec.append(('b3Transform %s = t_();'%key,key))
            if not ok: miss.append(name+'('+m[3]+')'); continue
            if k in('World',): miss.append(name); continue
            n=len(st)
            st.append('\tif which==%d {\n'%n+''.join('\t\t%s\n'%a for a,_ in es)+'\t\t'+call([b for _,b in es])+'\n\t}')
            cs.append('\tif (which==%d) { '%n+' '.join(a for a,_ in ec)+' '+ccall([b for _,b in ec])+'; }'); used.add(mod); nset+=1
        else: miss.append(name)
    s=snake(k); ida='' if k=='World' else ', id: '+fid
    body.append(f"fn look_{s}(world: types.World{ida}, k: probes.Hash) {{\n"+'\n'.join(get)+'\n}\n')
    cc.append(f"static void look_{s}({idt} id) {{\n"+'\n'.join(cg)+'\n}')
    body.append(f"fn change_{s}(world: types.World{ida}, which: int) {{\n"+'\n'.join(st or ['\tprobes.nothing()'])+f'\n}}\nconst CHANGES_{s.upper()} = {len(st)}\n')
    cc.append(f"static void change_{s}({idt} id, int which) {{\n"+'\n'.join(cs)+f'\n}}\n#define CHANGES_{s.upper()} {len(st)}')
open('access.fdg','w').write('\n'.join(['use types','use probes']+['use '+m for m in sorted(used)])+'\n\n'+'\n'.join(body))
open('access.h','w').write('\n'.join(cc)+'\n')
print('getters',nget,'setters',nset); print('not covered:',' '.join(miss))
