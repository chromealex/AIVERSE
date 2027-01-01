import subprocess,sys,os,collections
for w in ["queue and leave","room and out","whole matches","hosted"]:
    o=subprocess.run(["./leak"],env={**os.environ,"W":w},capture_output=True,text=True).stdout.splitlines()
    print("==",w)
    for l in o:
        f=l.split()
        if len(f)<3 or not f[0].isdigit(): continue
        r=subprocess.run(["addr2line","-f","-e","leak"]+f[2:],capture_output=True,text=True).stdout.splitlines()
        n=[x for x in r[::2] if x.startswith("f_") or x.startswith("tn_")]
        print(f[0],f[1]," < ".join(n)[:200])
