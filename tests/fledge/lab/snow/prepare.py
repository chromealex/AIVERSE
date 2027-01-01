# Small game/outside and game/clones, with only what planets need: the real ones bring in the whole game, which takes many minutes to compile.
# prepare.py SRC: the folder with copies of the modules.
import re,sys
o=open(sys.argv[1]+'/game/outside.fdg').read()
fns=re.split(r'\n(?=(?:fn|//|value|struct|let|const|test|@)\b|//)',o)
want=[f for f in fns if re.match(r'fn (_cube|_three|_of_three|_ground_way|cube_sphere_\w+|fixed_math_fx_\w+|_AXES|_\w*faces\w*)\(',f)]
extra=[f for f in fns if re.match(r'(let|const) ',f)]
open(sys.argv[1]+'/game/outside.fdg','w').write('use game/cube_sphere\nuse cube_sphere as engine_sphere\nuse space as engine_space\nuse game/num\nuse real\nuse game/vec\nuse game/fixed\nuse game/pairs\n\n'+'\n'.join(re.findall(r'^let _SIDES.*?\]$',o,re.M|re.S)+want)+'\n')
open(sys.argv[1]+'/game/clones.fdg','w').write('use game/surface\n\nfn clone_list_body_def(x: [surface.BodyDef]) -> [surface.BodyDef] {\n\tlet out: [surface.BodyDef] = []\n\tfor v in x { push(out, surface.clone_body_def(v)) }\n\treturn out\n}\n')
