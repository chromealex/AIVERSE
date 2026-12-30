from places import ROOT, WORK
"""The modules of the game layer and the main file of its library, into the repository."""
import re,sys,glob,os,shutil
sys.path.insert(0,WORK+"/gl")
R=sys.argv[1];out=R+"/engine/fledge/game";os.makedirs(out,exist_ok=True)
for f in glob.glob(out+"/*.fdg"): os.remove(f)
for f in sorted(glob.glob(WORK+"/gl/game/*.fdg"))+[WORK+"/hand/calls.fdg"]:
    t=open(f).read();t=re.sub(r"\n{3,}","\n\n",t).strip()+"\n"
    open(out+"/"+os.path.basename(f),"w").write(t)
src=open(WORK+"/gl/make_steps.py").read()
S=eval(re.search(r"^S=(\{.*\})$",src,re.M)[1])
mods=sorted({v.split(".")[0] for v in S.values()}|{"calls","game","crossing","script","command","num","vec","pools","game_core","computer_player_host"})
host=src[src.index("struct Match {"):src.index("fn _command_at(")]
host=host.replace("extern fn _move","extern fn _move").replace("crossing.save(g, words, cuts)\n","crossing.save(g, words, cuts)\n")
rest=src[src.index("fn _command_at("):src.index("fn _run_at(")]
host=host.replace("\tif what==5 {","""\tif what==7 { // something else that C++ asks for; what it gives is behind the result
		m.out = [0]
		m.out[0] = calls.call(g, int(a), crossing.Row { w: _taken(at, n), at: 0 }, m.out)
		return len(m.out)
	}
	if what==5 {""")
host=host.replace("\treturn 1\n}\n","\treturn 1\n}\n")
main='''// The game layer of a match: library nemi_game_fdg. C++ (engine/game/fledge/MatchSession.cpp) hands a match over, lets systems, commands and
// computer players run on it, and takes it back. The modules are in the folder `game`; how they came from C++ is in docs/fledge/world.md.
use c as std_c
'''+"".join(f"use game/{m}\n" for m in mods)+'''
let _KEPT = std_c.is_null(std_c.null()) // the module of C has to be in use, for _longs_at

// A match lies in a memory of its own; C++ holds the function and calls it with an operation.
'''+host.replace("@export(nemi_game_fdg_match)","// `standard`: which of the standard functions of a script are the engine's own rules, a bit each. `host` answers for the scripts and native modules.\n@export(nemi_game_fdg_match)")+rest+"// The numbers are those of MatchSystem in engine/game/fledge/MatchSession.h.\nfn _run_at(g: game.Game, i: int) {\n"+"\n".join(f'\tif i=={i} {{ {v}(g) }}' for i,v in enumerate(S.values()))+"\n}\n"
open(R+"/engine/fledge/nemi_game_fdg.fdg","w").write(main)
enum=[ "".join(p[:1].upper()+p[1:] for p in re.split(r"[._]",k)) for k in S]
CALLS="DealDamage CastAbility AddHeroXp EnvironmentDamage CommerceAct ApplyPayload MembersAlive CastPlayerAbility CastPlayerAbilityFree OrderUnits ProgressionGrantXp ProgressionGrantPerk ProgressionChoose ProgressionReroll ProgressionOpen RaidExtract VictoryRules WaveRules AutoBuild SellStructure SpawnOnCell MoveTo Steer OrbRange PickupGoal Reachable EscapeBudget EscapeAllowed AimCandidates GridBenchmark GroupBenchmark HeadlessReport".split()
def wrap(l):
    o=[];c="   "
    for x in l:
        if len(c)+len(x)>118: o.append(c);c="   "
        c+=" "+x+","
    return "\n".join(o+[c])
h=R+"/engine/game/fledge/MatchSession.h";t=open(h).read()
for tag,l in(("MatchSystem",enum),("MatchCall",CALLS)): t=re.sub(r"(enum class "+tag+r" : int \{\n).*?(\n\};)",lambda m:m[1]+wrap(l)+m[2],t,flags=re.S)
open(h,"w").write(t);print(enum,len(CALLS))
