import sys,json,random,tempfile,shutil
from pathlib import Path
sys.path.insert(0,'@WORK@'); from duo import Srv
seed,N=int(sys.argv[1]),int(sys.argv[2]); B=sys.argv[3] if len(sys.argv)>3 else "@WORK@/new101"
n=bad=errs=0
RULES={"resources":{"gold":{}},"types":{"spear":{"move":{"speed":3},"sight":30,"radius":0.4,"health":{"max":100},"weapons":[{"range":1,"damage":10,"cooldown":1}],"cost":{"gold":20}},"archer":{"move":{"speed":3},"sight":30,"radius":0.4,"health":{"max":60},"weapons":[{"range":6,"damage":8,"cooldown":1}],"cost":{"gold":30}}}}
def camp(R):
    k=R.randint(2,4); names="abcdefgh"[:R.randint(k,8)]
    pr=[{"id":x,"adj":R.sample([y for y in names if y!=x],1),"income":{"gold":R.randint(0,50)},**({"owner":i+1} if i<k else {})} for i,x in enumerate(names)]
    d={"players":[{"name":"P%d"%i} for i in range(k)],"start":{"gold":R.choice([100,300])},"movesPerTurn":R.randint(1,2),"recruit":{"spear":{},"archer":{"gold":40}},"provinces":pr,
       "armies":[{"owner":i+1,"at":names[i],"units":{"spear":R.randint(2,12),"archer":R.randint(1,5)}} for i in range(k)]}
    if R.random()<.3: d["battle"]={"mode":"simulate","seconds":40,"size":[32,20]}
    if R.random()<.5: d["diplomacy"]={"schema":1,"aiPlayers":R.sample(range(1,k+1),R.randint(1,k)),"tradeIncome":{"gold":5},"pairs":[{"a":1,"b":2,"relation":R.choice([500,-400,1000])}]}
    if R.random()<.06: d["provinces"][0]["owner"]=77
    return d
for g in range(N):
    R=random.Random(seed*1000+g); C=R.choice
    with tempfile.TemporaryDirectory() as t:
        S=[]
        for i,b in enumerate(("@WORK@/old",B)):
            p=Path(t)/str(i)/"p"; (p/"maps").mkdir(parents=True); (p/"game.json").write_text('{"module":"game","rules":"rules.json","maps":[{"file":"maps/map.json"}]}')
            (p/"rules.json").write_text(json.dumps(RULES)); (p/"maps/map.json").write_text('{"size":[16,16],"entities":[]}'); (p/"strategic.json").write_text(json.dumps(camp(random.Random(g)))); (p/"bad.json").write_text("[1"); (p/"s").mkdir()
            S.append((p,Srv(b,p)))
        cd=camp(R); prov=[x["id"] for x in cd["provinces"]]+["zz"]; tok=["",""]; st={}
        for c in range(45):
            k=R.randint(0,21) if c else 0; pl=st.get("current",1)
            if R.random()<.12: pl=C([1,2,3,9])
            arm=[a["id"] for a in st.get("armies",[]) if isinstance(a,dict)]+[99] if isinstance(st.get("armies"),list) else [1,2]
            if k==0: q=("strategic_load",C([{"def":cd,"seed":R.randint(0,9)}]*4+[{},{"file":C(["bad.json","../x.json","none.json","a.txt","strategic.json"])}]))
            elif k<7: q=("strategic_order",{**({"player":pl} if R.random()<.4 else {}),"move":{"army":C(arm),"to":C(prov)}})
            elif k<9: q=("strategic_order",{"recruit":{"province":C(prov),"type":C(["spear","archer","zz"]),**({"count":R.randint(0,3)} if R.random()<.7 else {})}})
            elif k<12: q=("strategic_order",C([{"end_turn":True}]*5+[{"end_turn":False},{}]))
            elif k<13: q=("strategic_diplomacy",{"action":C(["offer","accept","war","break","zz"]),"other":C([1,2,3,9]),"treaty":C(["peace","alliance","tradePact","qq"]),**({"player":C([pl,0,1.5,"a",2])} if R.random()<.3 else {}),**({"x":1} if R.random()<.05 else {})})
            elif k<15: q=("strategic_bots",{**({"turns":R.randint(0,12)} if R.random()<.7 else {}),**({"players":R.sample([1,2,3],2)} if R.random()<.3 else {}),**({"battle":C(["auto","auto","simulate","x"])} if R.random()<.4 else {})})
            elif k<16: q=("strategic_battle_map",{"army":C(arm),"to":C(prov)})
            elif k<17: q=("strategic_save",C([{},{"file":"s/x.json"},{"file":"y.json"}]))
            elif k<18: q=("strategic_state",{})
            elif k<19: q=("strategic_campaign_state",{})
            else:
                a=C(["load","diplomacy","endTurn","botTurn","botTurn","endTurn","zz"]); d={"expectedToken":None,"confirmed":R.random()<.95,"action":a}
                if R.random()<.05: d["expectedToken"]="1:2:3"
                if a=="load": d[C(["def","def","file","text"])]=C([cd,"strategic.json",json.dumps(cd)])
                if a=="diplomacy" or R.random()<.04: d["order"]={"action":C(["offer","war","accept"]),"other":C([1,2]),"treaty":"peace"}
                q=("strategic_campaign_apply",d)
            r=[]
            for i,(p,s) in enumerate(S):
                a=dict(q[1])
                if q[0]=="strategic_campaign_apply" and a["expectedToken"] is None: a["expectedToken"]=s.call("strategic_campaign_state",{})[1].get("token","")
                e,x=s.call(q[0],a)
                if isinstance(x,dict) and "token" in x: x["token"]=x["token"].split(":")[-1]
                r.append((e,json.dumps(x).replace(str(p),"P")))
            n+=1; errs+="\"error\"" in r[0][1][:12] or r[0][0]
            if r[0]!=r[1]:
                bad+=1
                if bad<14: print(g,c,json.dumps(q)[:200],"\n  OLD",r[0][1][:300],"\n  NEW",r[1][1][:300])
            x=json.loads(S[0][1].call("strategic_state",{})[1] and json.dumps(S[0][1].call("strategic_state",{})[1])); y=S[1][1].call("strategic_state",{})[1]
            if x!=y: print("STATE",g,c,q); bad+=1; break
            st=x if "armies" in x else {}
        f=[{str(z.relative_to(p)):z.read_bytes() for z in p.rglob("*") if z.is_file() and ".nemi" not in str(z)} for p,_ in S]
        if f[0]!=f[1]: print("FILES",g,[(z,(f[0].get(z) or b"")[-300:],(f[1].get(z) or b"")[-300:]) for z in {*f[0],*f[1]} if f[0].get(z)!=f[1].get(z)]); bad+=1
        for _,s in S:
            if s.end(): print("EXIT",g); bad+=1
print(n,"calls",errs,"errors",bad,"differ")
