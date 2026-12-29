import sys,re,pathlib,shutil,tempfile
sys.path.insert(0,'@REPO@/tools/fledge'); import generate as g
src=pathlib.Path('@REPO@/engine/fledge'); dst=pathlib.Path('@WORK@/few/src'); shutil.rmtree(dst,ignore_errors=True)
shutil.copytree(src,dst,ignore=shutil.ignore_patterns('*.cpp','*.h','generated'))
import os
if os.environ.get('OVER'):
    for f in pathlib.Path(os.environ['OVER']).glob('*.fdg'): shutil.copy(f,dst)
if os.environ.get('OUT'): pass
r=(dst/'nemi_fdg.fdg').read_text(); i=r.index('use exports') if 'use exports' in r else 0
def fn(n):
    a=r.index('@export(nemi_fdg_'+n+')'); return r[a:r.index('\n\n',a)]+'\n\n'
DATA='use globe\nuse land\nuse game_data\nuse road_shapes\nuse road_paint\nuse key_codes\n\n@export(nemi_fdg_road_shape) fn road_shape(name: str, metre: f32) -> [f32] = road_shapes.shape(name, metre)\n@export(nemi_fdg_road_tile) fn road_tile(mat, size: int) -> [u8] = road_paint.tile(mat, size)\n\n'+''.join(fn(n) for n in ('data_most_rows','data_scan','data_dump'))
w=(dst/'exports/world.fdg').read_text(); a=w.index('@export(nemi_fdg_globe_plant)'); DATA+=w[a:w.index('\n\n',a)]+'\n\n'
m=(dst/'exports/media.fdg').read_text()
for n in ('key_table','key_browser','key_named'): a=m.index('@export(nemi_fdg_'+n+')'); DATA+=m[a:m.index('\n}\n',a)]+'\n}\n\n'
import os
if os.environ.get('EXTRA'): shutil.copy(os.environ['EXTRA'],dst/'exports/view_extra.fdg'); r+='\nuse exports/view_extra as _view_extra\n'
(dst/'nemi_fdg.fdg').write_text('\n'.join(l for l in r.splitlines() if any(l.startswith('use exports/'+o+' ') for o in os.environ['ONLY'].split()))+'\n'+DATA)
g.IN_UNITS=set(); g.WITH_C.clear(); g.LIBRARIES['nemi_fdg']=dst; g.ROOT=dst.parent
with tempfile.TemporaryDirectory() as t:
    for n,s in g.make('nemi_fdg',__import__('os').environ.get('F','@FLEDGE@'),pathlib.Path(t)).items(): (dst.parent/n).write_text(s)
