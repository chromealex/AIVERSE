# scenes.fdg -> scenes.c: the same scenes for the C library (only the forms that scenes.fdg uses)
import re,os; os.chdir(os.path.dirname(os.path.abspath(__file__)))
src=open('scenes.fdg').read()
camel=lambda n: re.sub(r'_([a-z0-9])',lambda m:m.group(1).upper(),n)
pascal=lambda n: camel('_'+n)
def fields(e): return re.sub(r'\.([a-z][a-z0-9_]*)\b(?!\()',lambda m:'.'+camel(m.group(1)),e)
body=src[src.index('fn build('):src.index('fn state(')]
src=src.replace('probes.','')
pre=src[src.index('fn body('):src.index('fn build(')]
body=src[src.index('fn build('):src.index('fn state(')]
out=[]
i=body.index('\t\tlet cd = '); j=body.index('\t\tpile(s, 40, 6, 5.0'); body=body[:i]+'@@COMPOUND\n'+body[j:]
skip=0
for l in (pre+body).split('\n'):
    if l=='@@COMPOUND': out.append(open('scenes_compound.c').read()); continue
    if 'create_debug_shape' in l: continue
    if 'shape_enable_mesh_pairs' in l: out.append('b3Shape_EnableMeshPairs(id, true);'); continue
    if 'body_set_mass_data' in l: out.append('b3Body_SetMassData(b, (b3MassData){500.0f, V(0,0,0), {V(80.0f,0,0),V(0,90.0f,0),V(0,0,100.0f)}});'); continue
    t=l.strip(); ind=l[:len(l)-len(l.lstrip())]
    l2=t
    m=re.match(r'fn (\w+)\((.*)\)(?: -> (.*?))? \{',t)
    ty={'int':'int','f32':'float','Scene':'Scene*','vec3':'b3Vec3','types.Quat':'b3Quat','types.BodyId':'b3BodyId'}
    if m:
        ps=[p.split(': ') for p in m.group(2).split(', ')]
        out.append('static %s %s(%s) {'%(ty.get(m.group(3),'void'),m.group(1),', '.join(ty[b]+' '+a for a,b in ps))); continue
    t=t.replace('probes.','') if True else t
    def ex(e):
        e=e.replace('vec3(','V(').replace('maths.QUAT_IDENTITY','b3Quat_identity')
        e=re.sub(r'\b(\d+)\.(\d+)\b',r'\1.\2f',e)
        e=re.sub(r'\bf32\(','(float)(',e); e=re.sub(r'\bint\(','(int)(',e); e=re.sub(r'\blong\(','(long long)(',e)
        def st(m):
            k='b3'+m.group(1); fs=re.sub(r'(\w+): ',lambda q:'.'+camel(q.group(1))+' = ',m.group(2)); return '(%s){ %s }'%(k,fs)
        for _ in range(2): e=re.sub(r'types\.(\w+) \{ (.*) \}',st,e)
        e=re.sub(r'\bs\.world\b','s->world',e); e=re.sub(r'\bs\.hulls\[(.*?)\]',r's->hulls[\1]',e)
        e=re.sub(r'(shapes|joints)\.create_(\w+)\(s->world, ',lambda m:'b3Create%s(%s'%(pascal(m.group(2)),'' if m.group(1)=='shapes' else 's->world, '),e)
        e=re.sub(r'b3Create(\w+)Shape\(b, d, \(b3',r'b3Create\1Shape(b, &d, &(b3',e)
        e=re.sub(r'(b3Create\w+Shape\(\w), defs.default_shape_def\(\), ',r'\1, SD, ',e).replace('Shape(b, d, ','Shape(b, &d, ')
        e=re.sub(r'hulls\.make_box_hull\((.*)\)\)$',r'&BOX(\1)->base)',e).replace('mesh, ident)','mesh, ident)')
        e=re.sub(r'(b3Create\w+Joint\(s->world), d',r'\1, &d',e)
        e=re.sub(r'bodies\.create_body\(s->world, d',r'b3CreateBody(s->world, &d',e)
        e=re.sub(r'\b(defs|joints|worlds|meshes|height_fields|hulls)\.(\w+)\(',lambda m:'b3'+pascal(m.group(2))+'(',e)
        e=e.replace('b3DefaultWorldDef','b3DefaultWorldDef')
        return fields(e)
    if m:=re.match(r'for (\w+) in (.+)\.\.(.+) \{$',t):
        l2='for (int %s = %s; %s < %s; %s++) {'%(m.group(1),m.group(2),m.group(1),m.group(3),m.group(1))
    elif m:=re.match(r'push\(s\.(\w+), (.*)\)$',t):
        l2='PUSH(%s, %s);'%(m.group(1),ex(m.group(2)))
    elif t.startswith('let s = Scene'): l2='Scene* s = calloc(1, sizeof(Scene)); def.createDebugShape = make_; def.destroyDebugShape = free_; s->world = b3CreateWorld(&def);'
    elif t.startswith('def.world_id'): l2=''
    elif t.startswith('R.s ='): l2='R_s = seed;'
    elif t in('return b','return s'): l2=t+';'
    elif m:=re.match(r'(\} else )?if (.*) \{$',t): l2='%sif (%s) {'%(m.group(1) or '',ex(m.group(2)))
    elif t in('}','} else {','') or t.startswith('//'): pass
    elif m:=re.match(r'(let|var) (\w+) = (.*)$',t):
        l2='__auto_type %s = %s;'%(m.group(2),ex(m.group(3)))
    else: l2=ex(t)+';'
    out.append(ind+l2)
head='''// Made by make_scenes.py out of scenes.fdg
#include "box3d/box3d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
static void* make_(const b3DebugShape* s,void* c); static void free_(void* u,void* c); static long long R_s;
static float rnd(float a, float b) { R_s = (R_s*1103515245+12345)%2147483648LL; float f = (float)((R_s/256)%65536)/65535.0f; return a+(b-a)*f; }
typedef struct { b3WorldId world; b3BodyId bodies[20000]; int bodiesN; b3JointId joints[20000]; int jointsN; b3ShapeId shapes[20000]; int shapesN; b3HullData* hulls[16]; int hullsN; } Scene;
#define PUSH(k, x) (s->k[s->k##N++] = (x))
static b3Vec3 V(float x, float y, float z) { return (b3Vec3){x,y,z}; }
static b3ShapeDef sd_; static b3ShapeDef* sdf(void) { sd_ = b3DefaultShapeDef(); return &sd_; }
#define SD sdf()
static b3BoxHull* BOX(float x, float y, float z) { static b3BoxHull h; h = b3MakeBoxHull(x,y,z); return &h; }
static b3JointDef b3DefaultJointDef(void) { return b3DefaultWeldJointDef().base; }
static b3Quat qr(void) { float x=rnd(-1.0f,1.0f); float y=rnd(-1.0f,1.0f); float z=rnd(-1.0f,1.0f); b3Vec3 a=b3Normalize(V(x,y,z)); return b3MakeQuatFromAxisAngle(a, rnd(-3.0f,3.0f)); }
static void build_joints(Scene* s, int kind);
'''
state=open('scenes_tail.c').read()
open('scenes.c','w').write(head+'\n'.join(out)+state)
