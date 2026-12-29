"""Sessions of the ledger alone, C++ before against Fledge: ledgers.py FROM TO (seeds), in a folder with ledgers_old and ledgers_new (run.sh)."""
import subprocess,os,shutil,random,hashlib,sys
def run(x,*a): 
    p=subprocess.run([x,*map(str,a)],capture_output=True,text=True); return p.stdout+("!%d"%p.returncode if p.returncode else "")
def h(d): return {f:hashlib.sha256(open(d+"/"+f,"rb").read()).hexdigest() for f in sorted(os.listdir(d))}
O,N="./ledgers_old","./ledgers_new"; bad=0; dmg=0; oks=0
for seed in range(int(sys.argv[1]),int(sys.argv[2])):
    for d in "ab": 
        for k in (d,d+"f"): shutil.rmtree(k,1); os.mkdir(k)
    x=run(O,"make","a",seed,"af"); y=run(N,"make","b",seed,"bf")
    if x!=y or h("a")!=h("b") or h("af")!=h("bf"): bad+=1; print(seed,"make",x,y)
    if run(O,"open","b",0,0)!=run(N,"open","a",0,0): bad+=1; print(seed,"cross")
    r=random.Random(seed)
    for t in range(6):
        for d in "cd": shutil.rmtree(d,1)
        shutil.copytree("a","c"); f=r.choice([q for q in sorted(os.listdir("a")) if q.endswith(".bin")]); b=bytearray(open("a/"+f,"rb").read())
        k=r.randrange(4)
        if k==0: b[r.randrange(len(b))]^=1<<r.randrange(8)
        elif k==1: b=b[:r.randrange(len(b))]
        elif k==2: b+=bytes(r.randrange(256) for _ in range(r.randrange(1,40)))
        else: b=None
        if b is None: os.remove("c/"+f)
        else: open("c/"+f,"wb").write(b)
        shutil.copytree("c","d"); rep=r.randrange(2); dmg+=1
        x=run(O,"open","c",0,rep); y=run(N,"open","d",0,rep); oks+=x[0]=="1"
        if x!=y or h("c")!=h("d"): bad+=1; print(seed,t,f,k,rep,x,y)
print("bad",bad,"damaged",dmg,"opened",oks)
