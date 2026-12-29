import re,sys
D='@REPO@/engine/fledge/'; B='@WORK@/bk/'
tab=open(B+'fx_table.fdg').read()
C={n:int(v) for n,v in re.findall(r'^const ([A-Z_0-9]+) = (\d+)',tab,re.M)}
names=[n for n in C if C['MOST_PARTICLES' ]<=C[n] and tab.index('const '+n+' =')>=tab.index('const MOST_PARTICLES')]
names=names[:names.index('EMITTER')]
heads=names[:names.index('SIZES')]; tables=names[names.index('SIZES'):]
kind={}
for a,b in zip(heads,heads[1:]+['SIZES']): kind[a]={1:'f32',3:'Vec',4:'Range',9:'Turn'}[C[b]-C[a]]
ren={'LOOP':'looped','BOX':'box_size','EXIT':'leave','ENTER':'enter'}
fld={n:ren.get(n,n.lower()) for n in heads}
# the struct
body=[];last=None
for n in heads:
    k={'f32':'f32','Vec':'vectors.Vec','Range':'Range','Turn':'Turn'}[kind[n]]
    if k==last: body[-1][0].append(fld[n])
    else: body.append(([fld[n]],k)); last=k
struct='value struct Emitter {\n\tbase: int // where its curves and lists stand in the table\n'
import textwrap
for f,k in body:
    for l in textwrap.wrap(', '.join(f),110): struct+='\t'+l.rstrip(',')+': '+k+'\n'
struct+='}\n'
open('@WORK@/struct.txt','w').write(struct)
off=0; tconst=''
for n in tables: tconst+=f'const {n} = {C[n]-C["SIZES"]}\n'
tconst+=f'const TABLES = {C["EMITTER"]-C["SIZES"]}\n'
open('@WORK@/tconst.txt','w').write(tconst)
P=dict(AGE='age',LIFE_SHARE='life_share',STEP='step',UID_NUMBER='uid_number',PLACE='place',SPEED='speed',SIZE='size',ROTATION='rotation',TINT='tint',PER_LIFE='per_life',SPIN='spin',SCALE='scale',OWN_SPEED='own_speed',ASPECT='aspect',SHOWN_SPEED='shown_speed',START_DIRECTION='start_direction',DEPTH='depth',ROTATION_X='rotation_x',ROTATION_Y='rotation_y',GRAVITY='gravity',NOISE_SIZE='noise_size')
I=dict(AT='place',BEFORE='before',DIRECTION='direction',SIDE='side',FRONT='front',SCALE='scale',TINT='tint',TIME='time',MOVED='moved',SPEED='speed',SIZE_TIMES='size_times',ROTATION_MORE='rotation_more',LIFE_TIMES='life_times',TIME_TIMES='time_times')
def close(s,i):
    d=0
    for j in range(i,len(s)):
        if s[j] in '([': d+=1
        elif s[j] in ')]':
            d-=1
            if d==0: return j
def puts(s,what,name):
    # fw.put(ARR, at, V) -> X = V
    out='';i=0
    for m in iter(lambda:re.compile(what).search(s,i),None):
        o=s.index('(',m.start()); c=close(s,o)
        out+=s[i:m.start()]+name(m)+' = '+s[m.end():c]; i=c+1
    return out+s[i:]
def tr(s,mod):
    F=r'(?:fw\.)?'; T=r'(?:tb\.|fx_table\.)'
    s=s.replace('w.p[','p[').replace('w.p,','p,')
    ps=r'(?:n\.a|a|i\*fw\.PARTICLE|i\*PARTICLE)\+'+F+r'P_'
    idx='n.i' if mod=='step' else 'i'
    X='w.p[%s].'%idx
    s=puts(s,F+r'put(?:_colour)?\(p, '+ps+r'(\w+), ',lambda m:X+P[m[1]])
    s=re.sub(F+r'(?:vec|colour_at)\(p, '+ps+r'(\w+)\)',lambda m:X+P[m[1]],s)
    s=re.sub(r'\bp\['+ps+r'(\w+)\]',lambda m:X+P[m[1]] if m[1] in P else m[0],s)
    s=re.sub(r'w\.q\[(?:n\.q|q|i\*fw\.PARTICLE_WORDS|i\*PARTICLE_WORDS)\+'+F+r'Q_(\w+)\]',lambda m:'w.q[%s].'%idx+m[1].lower(),s)
    sl=r'(?:n\.slot\*fw\.PLAY|b\.slot\*fw\.PLAY|play|i)\+'+F+'I_'
    S='w.plays[%s].'%{'step':'n.slot','spawn':'b.slot','world':'slot'}[mod]
    s=puts(s,F+r'put\(w\.play, '+sl+r'(\w+), ',lambda m:S+I[m[1]])
    s=re.sub(F+r'(?:vec|colour_at)\(w\.play, '+sl+r'(\w+)\)',lambda m:S+I[m[1]],s)
    s=re.sub(r'w\.play\['+sl+r'(\w+)\]',lambda m:S+I[m[1]] if m[1] in I else m[0],s)
    # emitters
    e={'step':r'(?:n\.e|e)','spawn':r'(?:b\.e|e)','world':'e'}[mod]
    def em(x): return 'w.emitters[%s].'%x
    s=re.sub(T+r'vec\((?:w\.table|t), ('+e+r')\+'+T+r'(\w+)\)',lambda m:em(m[1])+fld[m[2]],s)
    def two(m):
        n=m[2]
        if n in tables: return m[0]
        r=em(m[1])+fld[n]
        if m[3]: return r+'.high'
        return r+('.low' if kind[n]=='Range' else '.x' if kind[n]=='Vec' else '')
    s=re.sub(r'(?:w\.table|\bt)\[('+e+r')\+'+T+r'(\w+)(\+1)?\]',two,s)
    s=re.sub(r'\((?:w\.table|t), ('+e+r'), '+T+r'(\w+)\)',lambda m:'('+em(m[1])+fld[m[2]]+')',s)
    s=re.sub(r'\((?:w\.table|t), ('+e+r'), '+T+r'(\w+), ',lambda m:'(w, '+m[1]+', '+em(m[1])+fld[m[2]]+', ',s)
    s=re.sub(r'\(w, ('+e+r'), '+T+r'(\w+), ',lambda m:'(w, '+m[1]+', '+em(m[1])+fld[m[2]]+', ',s)
    s=re.sub(r'_(own|three)\(w, n, '+T+r'(\w+), ',lambda m:'_'+m[1]+'(w, n, w.emitters[n.e].'+fld[m[2]]+', ',s)
    return s
for f,m in (('fx_step','step'),('fx_spawn','spawn'),('fx_world','world')):
    open(D+f+'.fdg','w').write(tr(open(B+f+'.fdg').read(),m))
# the table
s=tab
a=s.index('fn _emitter('); b=s.index('// `programs`, `forms`'); h=s[a:b]
h=re.sub(r'\bt\[([A-Z_0-9]+)\]',lambda m:'m.'+fld[m[1]] if m[1] in fld else m[0],h)
h=re.sub(r'_range\(t, ([A-Z_0-9]+), (.*)\)\n',lambda m:f'm.{fld[m[1]]} = _range(t, {m[2]})\n',h)
h=re.sub(r'_set\(t, ([A-Z_0-9]+), (.*)\)\n',lambda m:f'm.{fld[m[1]]} = _vec({m[2]})\n' if m[1] in fld else m[0],h)
s=s[:a]+h+s[b:]
c0=s.index('// The fields of an emitter.'); c1=s.index('const SAMPLES')
s=s[:c0]+'@@STRUCT\n'+struct+'\n@@CONST\n'+tconst+'\n'+s[c1:]
open(D+'fx_table.fdg','w').write(s)
