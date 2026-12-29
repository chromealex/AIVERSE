# find_sources.py: adds to support.txt the sources of the old engine that define what the linker misses, and compiles them. For a new comparison: put its
# name into the list below after a first run.sh, with WORK as there.
import re,subprocess,glob,os,sys
W=os.environ['WORK'];O=W+'/old/';X='clang++';H=os.path.dirname(os.path.abspath(__file__))
F=f'-std=c++20 -O1 -ffp-contract=off -fno-math-errno -ffunction-sections -fdata-sections -w -I{O} -I{O}libraries/include -I{O}third_party/lua -I{O}third_party'
src={os.path.relpath(p,O):open(p,errors='ignore').read() for p in glob.glob(O+'engine/**/*.cpp',recursive=True) if 'Renderer3D' not in p}
have=set(open(H+'/support.txt').read().split())
for turn in range(9):
    subprocess.run(f'rm -f {W}/support_{X}.a; ar rcs {W}/support_{X}.a {W}/support_{X}/*.o',shell=True)
    miss=set()
    for n in ['queue','clusters','batches']:
        o=' '.join(p for p in glob.glob(f'{W}/{n}{X}/*.o'))
        r=subprocess.run(f'{X} -rdynamic {o} {W}/renderer_{X}/*.o {W}/support_{X}.a {W}/allfdg_old.o -Wl,-z,muldefs -lm -lpthread -ldl -o {W}/found',shell=True,capture_output=True,text=True)
        miss|=set(re.findall(r"undefined reference to `([^'\n]*)'",r.stderr))
    print(turn,len(miss),sorted(miss)[:4])
    if not miss: break
    new=set()
    for m in miss:
        name=re.sub(r'\(.*','',m).split(' ')[-1]; parts=[p for p in name.split('::') if p]
        f=parts[-1]; c=parts[-2] if len(parts)>1 and parts[-2][:1].isupper() else None
        pat=re.compile(r'\b'+re.escape(c+'::'+f)+r'\s*\(' if c else r'^(?!\s|return|using)[\w:<>&\*\s,]*\b'+re.escape(f)+r'\s*\([^;]*?\)[^;{]*\{',re.M)
        hit=[p for p,t in src.items() if pat.search(t)]
        if len(hit)>4 or not hit: print('  ?',m[:120],len(hit)); continue
        new|=set(hit)
    new-=have
    if not new: break
    have|=new; print('  +',*sorted(new))
    ps=[subprocess.Popen(f'{X} {F} -c {O}{p} -o {W}/support_{X}/{p.replace("/","_")}.o 2>&1 | grep error: | head -2',shell=True) for p in sorted(new)]
    for q in ps:q.wait()
open(H+'/support.txt','w').write('\n'.join(sorted(have))+'\n')
