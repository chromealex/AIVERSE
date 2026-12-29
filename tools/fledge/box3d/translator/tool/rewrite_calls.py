import os; ROOT_=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# the calls of write_x in pkg to recordings.write(world.recording, recordings.X(...)); once
import re,glob
R=ROOT_+'/pkg/'
def camel(s): return ''.join(w.capitalize() for w in s.split('_'))
for f in glob.glob(R+'*.fdg'):
    s=o=open(f).read()
    def sub(m):
        a=re.sub(r'^world\.id(, )?','',m[2]); n=camel(m[1])
        return 'recordings.write(world.recording, recordings.%s%s) }\n'%(n,'('+a+')' if a else '')
    s=re.sub(r'recordings\.write_(\w+)\(world\.recording(?:, (.*?))?\) \}\n',sub,s)
    if s!=o: open(f,'w').write(s)
