import sys
from gen_base import G
def run(seed,ticks,f):
    g=G(seed);p=g.p;b=g.b;i=g.i;c=g.c
    shared=b(.6);p(shared)
    if shared:
        caps=[4096,256,4352,1,32,128,256]+[c(0,16,64,300,4000) for _ in range(12)]
        caps[8]=c(64,512,2000);caps[13]=c(100,3000)
        if b(.05): caps[3]=2**32-1
        p(c(20000,40000,65536,200000,sum(caps[:19])*3+5,100 if b(.1) else 90000),c(1,1,2,5,0 if b(.1) else 1),*caps)
    # definitions
    defs=[];kinds=[]
    nd=i(1,4);p(nd)
    for k in range(nd):
        id=c(k+1,k+1,10-k,1 if b(.05) else k+20); kind=c(0,0,1,2) if b(.99) else 3
        na=i(1,6);acts=sorted(set(i(1,9) for _ in range(na)))
        d=[id,kind]
        root=0;methods=[];nodes=[];edges=[]
        if kind==1:
            root=100
            mid=1
            tasks=[100,101,102]
            for t in tasks:
                for _ in range(i(1,3)):
                    sub=[c(*acts,*([x for x in tasks if x>t] or acts)) for _ in range(i(1,3))]
                    methods+= [(mid,t,g.i(0,3)&g.i(0,3),0 if b(.6) else 8,sub)];mid+=1
        if kind==2:
            # a random tree, children contiguous
            nodes=[None];todo=[(0,0)]
            while todo:
                at,dep=todo.pop(0)
                if dep<3 and b(.7 if dep else 1):
                    n=i(1,3);first=len(edges)
                    ch=[]
                    for _ in range(n): ch.append(len(nodes));nodes.append(None);todo.append((ch[-1],dep+1))
                    edges+=ch;nodes[at]=(c(0,1),first,n,0,0,0)
                elif b(.4): nodes[at]=(2,0,0,0,1<<i(0,3),16 if b(.2) else 0)
                else: nodes[at]=(3,0,0,c(*acts),0,0)
        states=c(4,32,256);work=c(20,128,512,4096)
        p(id,kind,root,states,work,len(acts))
        for a in acts:
            y=(1<<i(0,3)) if b(.5) else 0
            p(a,i(1,5),y,0 if b(.7) else 32,1<<i(0,4),y if b(.3) else 0)
        p(len(methods))
        for m in methods: p(*m[:4],len(m[4]),*m[4])
        p(len(nodes))
        for q in nodes:p(*q)
        p(len(edges),*edges)
        defs.append(id);kinds.append((id,kind,acts,len(nodes),methods))
    p(c(4096,8192,65536),c(1,1,2,4))
    ns=0
    nschema=11
    grp=[] # groups
    def op_entity():
        p(1);g.n+=1
    def thinker(e,rev=None,fresh=.95): p(3,e,c(2**19-1,2**19-1,2**19-1,1,257,8193) if b(.98) else c(0,2**19,2**32-1),0 if b(fresh) else -1,rev if rev is not None else i(1,5))
    def sight(e,rev,want=None):
        fb=sorted(set(i(1,9) for _ in range(i(0,3)))) if b(.4) else []
        y=1<<i(0,4)
        p(7,e,c(*defs) if b(.95) else i(0,30),g.facts()&31&~(y if b(.9) else 0),y,0 if b(.8) else (1<<i(0,4)),0 if b(.95) else -1,rev,len(fb))
        for x in fb:p(x,i(0,3) if b(.98) else 4)
    rev=1
    for t in range(ticks):
        # before
        if t==0:
            for k in range(10): op_entity()
        if b(.2): op_entity()
        if b(.06): p(2,g.e())
        rev+=b(.8)
        lo=max(0,g.n-14)
        for e in sorted(set(range(lo,g.n))|set(grp)):
            r=rev if b(.9) else i(1,rev+2)
            if b(.85) and shared or b(.05): thinker(e,r)
            if b(.85): sight(e,r if b(.95) else r+1)
            if b(.3) or t==0: p(8,e,0) if b(.9) else p(8,e,1,-i(0,1),i(0,5),i(0,9),i(0,4),i(0,9),i(0,3),b())
            if b(.1) or t==0: p(9,e,0) if b(.9) else p(9,e,1,-i(0,2),i(0,rev+1),b())
            if t==0 and b(.6) or b(.02): p(5,e,0,1,0,0,0,0,0)
            if b(.02): p(5,e,i(0,3),i(0,130),i(0,t+3),i(0,t+3),b(),b(),b())
            if b(.5): p(6,e,b(.9),4,16,c(1,2,4),c(4,6,16),b(.9),c(0,4,5,16,17,1000,g.big()),i(0,20),b(.1))
        if b(.1): p(4,g.e(),i(0,8))
        # groups
        if t==0 or b(.08):
            e=c(*range(lo,g.n));grp.append(e);grp[:]=grp[-3:];WHO[e]=lo
            p(20,e,0,0);p(30,e)
            ids=sorted(set(i(1,9) for _ in range(i(1,6))))
            p(40,e,len(ids))
            for k,x in enumerate(ids): 
                r=255>>k if b(.97) else 255;HOUSE[e]=ids;PAR[(e,x)]=0;p(x,0 if k==0 and b(.97) else c(*ids[:k]) if k else 0,r,r&(i(0,255)|i(0,255)),lo+ (k if b(.95) else 0),b(.85))
            for m in range(lo,g.n):
                if b(.97): p(21,m,e)
        if grp and b(.04):
            n=i(0,4);keys=[i(0 if b(.1) else 1,9) for _ in range(n)];p(20,c(*grp),i(0,3) if b(.95) else 2**64-1,n)
            for x in sorted(set(keys))+[99+q for q in range(n-len(set(keys)))]: p(x,i(-5,5),c(0,t+3))
        for _ in range(b(.3)): p(21,g.e(),c(*grp) if b(.9) else g.e())
        if b(.03): p(52,i(0,2),1) 
        if b(.12):
            d=c(*kinds)
            if b(.4): p(60,1,"null")
            else:
                k={0:"goap-action-queued",1:c("htn-task","htn-method-chosen"),2:"tree-enter"}.get(d[1],"goap-state") if b(.9) else c("decision","tree-enter","htn-task")
                h="@%d@"%d[0] 
                id=c(*d[2]) if d[1]==0 or b(.5) else i(0,6) if d[1]==2 else c(1,2,3,100,101)
                j='{"definition":%s,"definitionHash":"%s","kind":"%s","id":%s}'%(d[0] if b(.95) else c(-1,0,1.5),h if b(.93) else c("01","","99999999999999999999","x"),k,id if b(.95) else c("0.5","-1","4294967296"))
                if b(.05): j=c('{"a":1}','[1]','{"definition":1,"definitionHash":1,"kind":"x","id":1}')
                p(60,1,j)
        p(0)
        # after
        for _ in range(i(2,25)):
            k=c(10,11,12,12,12,12,13,22,22,22,23,24,31,31,31,32,32,33,41,42,42,42,43,44,44,44,45,45,45,46,46,46,47,47,50,50,50,51,61,61,62)
            e=g.e();q=c(*grp) if grp and b(.97) else g.e()
            e=c(e,i(lo,lo+5),i(lo,lo+5))
            if k==10: p(10,e,i(0,18),c(1,64,100,5000))
            elif k==11: p(11,e,i(0,18))
            elif k==12: p(12,e,b(.8))
            elif k==13: p(13,e,i(0,18),i(0,3),i(1,rev+1),b())
            elif k==22: p(22,e,c(0,0,0,0,0,-1,1),i(0 if b(.05) else 1,12),i(-9,9) if b(.95) else -2**63,c(0,0,t+1,t+4,t),b(.95))
            elif k==23: p(23,e,i(0,12))
            elif k==24: p(24,q,c(0,0,0,1),i(0,12))
            elif k==31:
                nr=i(1,4);ms=sorted(set(i(max(0,g.n-14),g.n-1) for _ in range(i(1,8)))) if b(.95) else [g.e() for _ in range(3)]
                p(31,q,0 if b(.95) else 1,i(0 if b(.05) else 1,5),c(1,3,9,0 if b(.1) else 2),len(ms),nr)
                for m in ms: p(m,i(-9,9),b(.8),i(0,15)|i(0,15),*[i(-5,5) for _ in range(nr)])
                ts=sorted(set(i(1,6) for _ in range(nr*3)))[:nr] or [1]
                while len(ts)<nr: ts.append(ts[-1]+1)
                for x in ts:p(x,i(-2,2))
                p(i(0,5),c(20,200,512,512,1024),b(.95))
            elif k==32: p(32,e)
            elif k==33: p(33,q,c(0,0,1),b(.9))
            elif k==41: p(41,q,0 if b(.9) else 1,i(1,9),b(.8),e,b(.95))
            elif k==42: hs=HOUSE.get(q,[1,2]);z=i(0,min(1,len(hs)-1));p(42,q,WHO.get(q,0)+z,0 if b(.95) else 1,hs[z],c(*hs[z:]),1<<i(4,7) if b(.8) else i(1,255),c(1,4,9),b(.95))
            elif k==43: p(43,q,0 if b(.9) else 1,i(1,9),i(1,9),b(.95))
            elif k==44:
                p(44,q,rev if b(.9) else rev-1,i(1,9));ms=sorted(set(i(max(0,g.n-14),g.n-1) for _ in range(i(0,8))));p(len(ms))
                for m in ms:p(m,i(-1000,1000) if b(.98) else 1001,b(.8))
                p(c(0,5,500),c(50,2000,3000,3000),b(.95))
                if b(.8): p(45,q,b(.8))
            elif k==45: p(45,q,b(.8))
            elif k==46: p(46,q,WHO.get(q,0)+i(0,2) if b() else e,c(1,2,3,8,16,32,64,i(0,255)))
            elif k==47: p(47,q,WHO.get(q,0)+i(0,2),g.e(),i(1,6),c(1,2,4))
            elif k==50: g.damage(11)
            elif k==51: p(51,i(1,11))
            elif k==61: p(61,lo+3 if b(.8) else e)
            elif k==62: p(62)
        p(0);p(b(.06))
    g.write(f)
HOUSE={};WHO={};PAR={}
if __name__=="__main__":
    a,n,t=map(int,sys.argv[1:4])
    for s in range(a,a+n): run(s,t,f"in/{s}.txt")
