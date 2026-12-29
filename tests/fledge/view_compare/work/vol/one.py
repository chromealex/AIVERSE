import re
s=open('doc.py').read()
i=s.index("from collections import Counter")
exec(s[:i].replace("P=run(['p'+n for n in names])","P=run(['p'+n for n in names])"))
lo,hi=0,len(lines)
import subprocess
def crash(ls): return subprocess.run(['./doc'],input='\n'.join(ls)+'\n',capture_output=True,text=True).returncode!=0
while hi-lo>1:
    m=(lo+hi)//2
    if crash(lines[lo:m]): hi=m
    else: lo=m
open('crash.txt','w').write(lines[lo]+'\n'); print(lines[lo][:3000] if len(lines[lo])<3000 else re.findall(r'.{60}1e\+.{20}',lines[lo]))
