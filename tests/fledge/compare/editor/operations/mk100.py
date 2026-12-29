import json,random,sys,shutil,tempfile
sys.path[:0]=['@WORK@','@NEW@/tests/audio']
import mk99; from sound_gen_mcp import call_all; from pathlib import Path
def make(p,R):
    R.random_=0; w,h=mk99.make(p,R); mf=p/'maps/m.json'; m=json.loads(mf.read_text())
    m.pop("roadNetwork",0)
    if R.random()<.8: m["roadNetwork"]={"signals":True,"nodes":[{"id":1,"x":1.5,"z":h/2},{"id":2,"x":w-2.12345,"z":h/3,"y":3},{"id":5,"x":w/2,"z":2.5,"y":1.5}],"edges":[{"id":1,"a":1,"b":2,"type":"street_2",**({"c1":[w/3,1.25],"c2":[w/2,h-2,4]} if R.random()<.5 else {}),"stops":[{"at":0.3,"side":1}],"driveways":[{"at":.2},{"at":.7,"side":-1}]},{"id":4,"a":5,"b":2,"type":"avenue_4","y1":2,"bridge":{"scheme":"beam","spans":3}}]}
    mf.write_text(json.dumps(m))
    if R.random()<.3:
        r=json.loads((p/'rules.json').read_text()); r["roadTypes"]={"my":{"extends":"street_2","speed":30}}; (p/'rules.json').write_text(json.dumps(r))
    return w,h
def calls(R,w,h,n):
    C=R.choice; o=lambda d,k,f,q=.35: d.__setitem__(k,f()) if R.random()<q else None
    X=lambda: C([R.randint(0,w),R.uniform(0,w),round(R.uniform(0,w),3)]); Z=lambda: C([R.randint(0,h),round(R.uniform(0,h),2)])
    P=lambda: C([[X(),Z()],[X(),Z(),C([0,2,5,-3])],[X(),Z()]]); E=lambda: C([1,1,1,2,3,4,4,5,6,99]); T=lambda: C(["street_2","avenue_4","street_2","highway_4","my","path","zz","dirt"])
    out=[]
    for _ in range(n):
        k=R.randint(0,19)
        if k==0: c=C([("road_types",{}),("road_network",{})])
        elif k==1: c=("road_type_set",{"id":C(["my","my2","_x",""]),"type":C([None,{"extends":"street_2","lanes":{"forward":2}},{"extends":"zz"},{"extends":"avenue_4","median":{"width":3}}])})
        elif k<8:
            cu=C(["straight","smooth","bezier",None,"straight","q"] if R.random()<.3 else ["straight","smooth","bezier",None]); pts=[P() for _ in range(4 if cu=="bezier" and R.random()<.9 else R.randint(1 if R.random()<.1 else 2,4))]
            if R.random()<.3: pts[0]=E()
            if R.random()<.06: pts[-1]=C([["a",1],[1]])
            d={"points":pts,"type":T()}
            if cu: d["curve"]=cu
            o(d,"snap",lambda:C([0,.5,3.333])); o(d,"reversed",lambda:C([True,False]),.2); o(d,"fromLanes",lambda:{"edge":E(),"lanes":C([[0,0],[0,1],1]),"dir":C([1,-1])},.2); o(d,"toLanes",lambda:{"edge":E(),"lanes":[0]},.1); c=("road_add",d)
        elif k<10:
            d={"node":C([1,2,3,5,6,77])}; o(d,"x",X,.6); o(d,"z",Z,.6); o(d,"y",lambda:C([0,4,-3.5])); c=("road_node_set",d)
        elif k<13:
            d={"edge":E()}; o(d,"type",T,.3); o(d,"c1",P); o(d,"c2",P); o(d,"straight",lambda:C([True,False]),.2); o(d,"y1",lambda:C([1,2.25]),.2); o(d,"y2",lambda:3,.2); o(d,"reversed",lambda:C([True,False]),.2); o(d,"bridge",lambda:C([None,{"scheme":"arch","spans":40,"open":2.5},{"material":"stone"},{"scheme":"beam","waterLevel":-1},5]),.3); c=("road_edge_set",d)
        elif k<16:
            d={"edge":E()}; o(d,"at",lambda:C([0,.25,.777777,1.5,-1])); o(d,"point",P); o(d,"side",lambda:C([1,-1,-7])); o(d,"length",lambda:C([10,22.5])); o(d,"taper",lambda:6); o(d,"width",lambda:3.1,.2); o(d,"shelter",lambda:C([True,False])); o(d,"remove",lambda:True,.3); o(d,"parking",lambda:True); o(d,"stall",lambda:5.5,.2); c=("road_stop_set",d)
        elif k<17:
            d={"edge":E()}; o(d,"at",lambda:C([0,.25,1.5])); o(d,"point",P); o(d,"side",lambda:-1); o(d,"width",lambda:4.2); o(d,"depth",lambda:3); o(d,"remove",lambda:True); c=("road_driveway_set",d)
        elif k<18:
            d={"edge":E()}; o(d,"at",P); o(d,"t",lambda:C([.1,.3333])); c=("road_split",d)
        elif k<19:
            d={}; o(d,"edges",lambda:[E(),E()],.6); o(d,"nodes",lambda:[E()],.3); o(d,"all",lambda:True,.1); c=("road_delete",d)
        else: c=("undo",{})
        out.append(c)
    return out
bad=n=errs=0; seed=int(sys.argv[1]); B=sys.argv[3] if len(sys.argv)>3 else "new100"
for g in range(int(sys.argv[2])):
    R=random.Random(seed*1000+g); res=[]
    with tempfile.TemporaryDirectory() as t:
        p=Path(t)/"src"; w,h=make(p,R); cs=calls(R,w,h,40)+[("map_save",{})]
        d=Path(t)/"p"; shutil.copytree(p,d); a=call_all("@WORK@/"+B,"@NEW@",d,cs)
        fails=[q for q,x in zip(cs,a) if x[1]]; cs=[q for q,x in zip(cs,a) if not x[1]]; cs+=[R.choice(fails)] if fails else []
        for b in("old",B):
            d=Path(t)/"p"; shutil.rmtree(d,ignore_errors=True); shutil.copytree(p,d); a=call_all("@WORK@/"+b,"@NEW@",d,cs)
            res.append((a,{str(f.relative_to(d)):f.read_bytes() for f in d.rglob("*") if f.is_file() and ".nemi" not in str(f)}))
    (a,fa),(c,fc)=res
    for q,x,y in zip(cs,a,c):
        n+=1; errs+=bool(x[1])
        if json.dumps(x)!=json.dumps(y):
            bad+=1
            if bad<10:
                print(g,json.dumps(q)[:300])
                for k in {**x[2],**y[2]}:
                    u,v=x[2].get(k),y[2].get(k)
                    if u!=v:
                        if isinstance(u,list) and isinstance(v,list): print("  ",k,len(u),len(v),[(str(i)[:300],str(j)[:300]) for i,j in zip(u,v) if i!=j][:2])
                        else: print("  ",k,str(u)[:250],"|",str(v)[:250])
    for k in {**fa,**fc}:
        if fa.get(k)!=fc.get(k): bad+="cache" not in k; "cache" in k or print(g,"file",k,[(u[:900],v[:900]) for u,v in zip(fa[k].decode().split("roadNetwork")[1:],fc[k].decode().split("roadNetwork")[1:]) if u!=v][:1])
print("calls",n,"errors",errs,"bad",bad)
