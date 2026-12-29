# syntax of single files: name[=file with the same flags]
one(){ python3 - "$1" <<'P'
import json,shlex,subprocess,sys
R=__import__('os').path.expandvars('${REPO}'); O=__import__('os').path.expandvars('${REPO}'); f,_,like=sys.argv[1].partition('='); like=like or f
e=[e for e in json.load(open(__import__('os').path.expandvars('${WORK}/compdb.json'))) if e['file']==O+'/'+like and ' -c ' in e['command']][0]
a=[x for x in shlex.split(e['command'].replace(O,R)) if x!='ccache'];i=a.index('-o');a=a[:i]+a[i+2:];a[a.index('-c')]='-fsyntax-only';a=[R+'/'+f if x==R+'/'+like else x for x in a]
r=subprocess.run(a,capture_output=True,text=True,cwd=__import__('os').path.expandvars('${WORK}/build'));print('ok ' if r.returncode==0 else 'BAD',f);print('\n'.join([l for l in r.stderr.split('\n') if 'error' in l or 'warning' in l][:8]),end='')
P
}; export -f one; printf '%s\n' "$@" | xargs -P 4 -I{} bash -c 'one {}'
