from places import ROOT, WORK
"""Writes engine/game/fledge/MatchCrossing.cpp: the crossing of a match as static functions of one struct, which the classes with private fields name as a friend."""
import re,sys
D=WORK+"/gl/"
read=lambda n:open(D+n).read()
def split(text):
    """top-level items: (head line .. closing brace)"""
    items=[];cur=[]
    depth=0
    for l in text.split("\n"):
        if not cur and not l.strip(): continue
        cur.append(l);depth+=l.count("{")-l.count("}")
        l=re.sub(r'\s+//.*$','',l) if not l.startswith('//') else l
        done = depth==0 and (l.rstrip().endswith(("}",";")) or re.match(r"\s*(//|#|[A-Z_]+\()",l)) and not (l.rstrip().endswith(">") )
        if l.startswith("//"): continue
        if done: items.append("\n".join(cur));cur=[]
    assert not cur,cur[:3]
    return items
cross=read("crossing.h")
inc=[l for l in cross.split("\n") if l.startswith("#include") and "crossing_" not in l]
body="\n".join(l for l in cross.split("\n") if not l.startswith("#include"))
base=read("crossing_base.h");base=base[base.index("struct Step {"):]
out_struct=read("crossing_base.h");out_struct=out_struct[out_struct.index("// The state of a match"):out_struct.index("struct Step {")]
parts=split(out_struct)+split(base)+split(read("crossing_core.h"))+split(read("crossing_take_base.h"))+split(read("crossing_take.h"))+split(body)
outside=[];inside=[]
for p in parts:
    lines=p.split("\n");k=next(i for i,l in enumerate(lines) if not l.startswith("//"));note="\n".join(lines[:k]);code="\n".join(lines[k:])
    if code.startswith("#include"): continue
    if re.match(r"struct |using |namespace |template <> |template <class T> T blank|template <class K> auto keyOf",code): outside.append(p);continue
    if code.startswith("#define"):
        inside.append(p.replace(" inline void"," static void"));continue
    if re.match(r"(inline|template)[^{]*;$",code,re.S) and "{" not in code: continue   # in a class every function sees the others
    if code.startswith("inline "): code="static "+code[7:]
    elif code.startswith("template"):
        # behind the parameters and a requires-clause, before the type of the result
        m=re.match(r"(template <[^{]*?>(?: requires .*?>(?: \|\| std::is_enum_v<T>)?)?) ((?:void|const T\*|T) )",code)
        assert m,code[:200]
        code=m[1]+" static "+code[m.start(2):]
    elif not re.match(r"(TAKE_)?CORE\(",code): raise SystemExit("what is "+code[:100])
    # The external crossing_base.h assumes const vector<bool> indexing returns bool.
    if code.startswith("template <class L> static void giveList("):
        code=code.split("{",1)[0]+"""{
    o.put(int64_t(n));
    for (size_t i = 0; i < n; ++i) {
        Step s(o, [&] { return "[" + std::to_string(i) + "]"; });
        if constexpr (std::is_same_v<std::ranges::range_value_t<L>, bool>) give(o, bool(l[i]));
        else give(o, l[i]);
    }
}"""
    inside.append((note+"\n" if note else "")+code)
extra='''#include "engine/core/ECS.h"
#include "engine/mechanics/EcsTransmuteBody.h"
#include "engine/sim/Simulation.h"'''
sysinc="algorithm array atomic bit bitset cstring deque map memory mutex optional ranges set span stdexcept string string_view tuple type_traits unordered_map unordered_set utility vector".split()
text='''// A match as whole numbers, for the game layer in Fledge (engine/fledge/game): what crosses the border when Fledge gets it and when C++ gets it
// back. Made from the C++ structs by the translator (docs/fledge/world.md); it goes when the last reader of these structs in C++ does.
#include "engine/game/fledge/MatchCrossing.h"
'''+'#include "engine/game/GameCore.h"   // GameData.h before AbilityData.h\n'+"\n".join(sorted((set(inc)|set(extra.split("\n")))-{'#include "engine/game/GameCore.h"'}))+"\n"+"\n".join(f"#include <{i}>" for i in sysinc)+'''

namespace transmute = nemi::lib::mechanics::transmute;
namespace units = nemi::units;
namespace nemi::game {
using Out = MatchWords;
using In = MatchReader;
namespace {
'''+"\n".join(o for o in outside if not re.search(r"^struct (Out|In) |^namespace |^using ",o,re.M))+'''
} // namespace
}
namespace nemi {
using namespace game;
struct MatchCrossing {
'''+"\n".join(inside)+'''
};
void game::giveMatch(MatchWords& o, Simulation& sim) { MatchCrossing::state(o, sim); }
void game::takeMatch(MatchReader& i, Simulation& sim) { MatchCrossing::takeState(i, sim); }
} // namespace nemi
'''
open(sys.argv[1]+"/engine/game/fledge/MatchCrossing.cpp","w").write(text)
print(len(text),len(inside),[o[:60] for o in outside])
