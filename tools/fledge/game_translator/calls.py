"""What the translator knows of the engine: functions that have a name in Fledge already, and how the ones of the core are said."""
from tw import *
def f(name,y=None,nog=True): return name
def num1(name): return lambda s,d,a,me,y: X(f"{s.rt('num.'+name)}({', '.join(s.val(s.ex(e)).t for e in a)})",y if y.k!="bad" else NUM)
def side(name):
    def go(s,d,a,me,y):
        ts=[x for x in s.T.targs(d) if x.startswith("nemi::")]
        c=s.T.of(((ts[0] if ts else "nemi::game::PlayerEconomy"),None));r=s.ex(a[1]).t if len(a)>1 else ""
        if name=="slots": return X(f"{s.rt('sides.slots')}(g)",INT)
        p=s.pool(c)
        if name=="count": return X(f"{s.rt('sides.sides_of')}(g, {p})",INT)
        if name=="if": return X(f"{s.rt('sides.maybe')}(g, {p}, {r})",Ty("ptr",c.rec,a=c,name=c.name))
        if name=="assign": return X(f"{s.rt('sides.assign')}(g, {p}, () => {s.own_arg(a[1])})",VOID)
        if name=="clear": return X(f"{s.rt('sides.clear')}(g, {p})",VOID)
        if name in("by_index","by_packed"): return X(f"{s.rt('pools.'+name)}({p})",Ty("list",a=Ty("val",s.t.records.get("Entity"),name="pools.Entity")))
        return X(f"{s.rt('sides.of')}(g, {p}, {r})",c)
    return go
def sim(t,y): return lambda s,d,a,me,r: X(t,y or r)
def simf(t,y=None): return lambda s,d,a,me,r: X(f"{s.rt(t)}({', '.join(['g']+[s.val(s.ex(e)).t for e in a if e['kind']!='CXXDefaultArgExpr'])})",y or r)
def rng(t): return lambda s,d,a,me,r: X(f"{s.rt('chance.'+t)}({', '.join([me.t]+[s.ex(e).t for e in a])})",r)
def meth(t): return lambda s,d,a,me,r: X(f"{s.rt(t)}({', '.join([me.t]+[s.val(s.ex(e)).t for e in a])})",r if r.k!="bad" else NUM)
def restored(s,d,a,me,r):
    def raw(e):
        x=s.ex(e);t=re.sub(r"^unchecked\((?:u64|long)\((.*)\)\)$",r"\1",x.t) if x.y.k=="u64" else x.t
        return t
    return X(f"{s.rt('chance.restore')}({me.t}, {raw(a[0])}, {raw(a[1])})",VOID)
def put(s,d,a,me,r):
    if me is not None or "std::vector<long" not in d["type"][0] and "EncounterRow" not in d["type"][0]: s.no_put=True;h=s.cfg["calls"].pop("put");y=s.call(d,a,me,None);s.cfg["calls"]["put"]=h;return y
    v=[s.conv(s.val(s.ex(e)),LONG).t for e in a[1:]]
    return X(f"{s.rt('pairs.append')}({s.ex(a[0]).t}, [{', '.join(v)}])",VOID)
def quoted(fn): return lambda s,d,a,me,r: fn(s,a,me,r)
def one_of(s,q):
    y=s.T.of(("nemi::"+q,None));s.restype[q]=y;return X("g."+s.resname(q),Ty("ptr",y.rec,a=y,name=y.name))
ENT=Ty("val",name="pools.Entity")
CALLS={
 "fxMin":num1("least"),"fxMax":num1("most"),"fxClamp":num1("within"),"fxAbs":num1("size"),"fxSqrt":num1("root"),"fxSinTurns":num1("sine"),"fxCosTurns":num1("cosine"),"fxAtan2Turns":num1("bearing"),"fxTanTurns":num1("tangent"),"fxAsinTurns":num1("arc_sine"),"fxAcosTurns":num1("arc_cosine"),
 "q16":num1("steps"),"fromQ16":num1("from_steps"),
 "Fixed::fromInt":num1("of"),"FloatReal::fromInt":num1("of"),"Fixed::fromRatio":num1("ratio"),"Fixed::fromRaw":num1("from_steps"),
 "Fixed::toInt":meth("num.cut"),"Fixed::floorInt":meth("num.floored"),"Fixed::toDouble":meth("num.float"),"Fixed::bits":meth("num.bits"),"Fixed::ceilInt":meth("num.ceiled"),
 "Fixed::operator*":None,"Fixed::operator/":None,
 "fxNormalize":lambda s,d,a,me,r:X(f"{s.rt('vec.normal')}({s.val(s.ex(a[0])).t})",r),"fxLength":lambda s,d,a,me,r:X(f"{s.rt('vec.length')}({s.val(s.ex(a[0])).t})",NUM),
 "BasicVec3::dot":meth("vec.dot"),"BasicVec3::length":meth("vec.length"),"BasicVec3::lengthSq":meth("vec.square"),"BasicVec3::xz":lambda s,d,a,me,r:X(f"{s.rt('vec.ground')}({me.t})",Ty("val",name="vec.V2")),"BasicVec2::dot":meth("vec.dot2"),"BasicVec2::length":meth("vec.length2"),"BasicVec2::lengthSq":meth("vec.square2"),
 "moveTowards":lambda s,d,a,me,r:X(f"{s.rt('vec.move_towards')}({s.boxarg(a[0])}, {s.val(s.ex(a[1])).t}, {s.ex(a[2]).t})",BOOL),"isWhole":num1("is_whole"),"realFromBits":num1("of_bits"),"realFromDouble":num1("from_float"),
 "fxNormalize":None, "sideOf":side("of"),"sideEconomy":side("of"),"sideEconomySlots":side("slots"),"sideCount":side("count"),"sideIf":side("if"),"assignSides":side("assign"),"clearSides":side("clear"),"entitiesByIndex":side("by_index"),"entitiesByPacked":side("by_packed"),
 "hostOf":sim("g",CTX),"gameRules":lambda s,d,a,me,r:(lambda y:(s.core.setdefault("rules",y),X("g.core.rules",y))[1])(Ty("ptr",s.T.of(("nemi::game::Rules",None)).rec,a=s.T.of(("nemi::game::Rules",None)),name="Rules")),"gameCoreOf":sim("g",CTX),
 "Simulation::world":sim("g",CTX),"Simulation::dt":sim("g.dt",NUM),"Simulation::tick":sim("g.tick",LONG),"Simulation::rng":sim("g.chance",Ty("heap",name="chance.Random")),
 "Simulation::players":sim("g",Ty("players")),
 "Simulation::emit":simf("events.emit",VOID),
 "put":put,"Random::restore":restored,
 "Random::range":rng("between"),"Random::below":rng("below"),"Random::unit":rng("unit"),"Random::next":rng("next"),
 "Entity::valid":lambda s,d,a,me,r:X(f"{me.at(ATOM)}.index!=4294967295",BOOL,CMP),"Entity::packed":meth("pools.packed"),"Entity::fromPacked":lambda s,d,a,me,r:X(f"{s.rt('pools.unpacked')}({s.ex(a[0]).t})",r),
}
def said(name): return lambda s,d,a,me,r: X(f"{s.rt('digest.'+name)}({me.t}, {as_long(s.val(s.ex(a[0])))})",VOID)
def sim0(f): return lambda s,d,a,me,r: X(f"{me.t}.{f}",BOOL)
def as_long(x):
    m=re.match(r"^unchecked\(u64\((.*)\)\)$",x.t)
    if x.y.k=="u64": return m[1] if m else f"unchecked(long({x.t}))"
    return x.t if x.y.k!="bool" else f"{x.at(ATOM)} ? 1 : 0"
def entity_or(s,d,a,me,r):
    x=s.val(s.ex(a[0]));m=re.match(r"^pools\.packed\(([^()]*(?:\([^()]*\))?[^()]*)\)$",x.t)
    return X(f"{s.rt('digest.entity')}({me.t}, {m[1]})",VOID) if m else said("wide")(s,d,a,me,r)
def marked(s,d,a,me,r):
    v=[s.val(s.ex(e)).t if e["kind"]!="CXXDefaultArgExpr" else n for e,n in zip(a,("","0","1"))]
    if len(v)>1 and v[1]!="0": v[1]=as_long(s.val(s.ex(a[1])))
    return X(f"{s.rt('digest.section')}({me.t}, {', '.join(v)})",VOID)
CALLS.update({"Hasher::u64":entity_or,"Hasher::u32":said("narrow"),"Hasher::i64":said("signed_wide"),"Hasher::i32":said("signed_narrow"),"Hasher::fx":lambda s,d,a,me,r:X(f"{s.rt('digest.number')}({me.t}, {s.val(s.ex(a[0])).t})",VOID),
 "Hasher::v3":lambda s,d,a,me,r:X(f"{s.rt('digest.point')}({me.t}, {s.val(s.ex(a[0])).t})",VOID),"Hasher::str":lambda s,d,a,me,r:X(f"{s.rt('digest.text')}({me.t}, {s.val(s.ex(a[0])).t})",VOID),
 "Hasher::label":lambda s,d,a,me,r:X(f"{s.rt('digest.label')}({me.t}, {s.val(s.ex(a[0])).t})",VOID),"Hasher::section":marked,"Hasher::sectioning":lambda s,d,a,me,r:X(f"{me.t}.by_parts",BOOL),
 "Archive::writing":sim0("writing"),"Archive::ok":sim0("ok"),"Archive::fail":lambda s,d,a,me,r:X(f"{s.rt('archive.fail')}({me.t})",VOID),"Archive::remaining":lambda s,d,a,me,r:X(f"{s.rt('archive.left')}({me.t})",INT),
 "Archive::count":lambda s,d,a,me,r:X(f"{s.rt('archive.count')}({me.t}, {s.val(s.ex(a[0])).t}, {s.val(s.ex(a[1])).t if len(a)>1 and a[1]['kind']!='CXXDefaultArgExpr' else 1})",INT),
 "Hasher::value":lambda s,d,a,me,r:X(f"unchecked(u64({me.t}.at))",r)})
CALLS={k:v for k,v in CALLS.items() if v}
OUT=re.compile(r"engine/(fledge|sim|fluid|world|vehicles|physis|cloth|actor|character|gfx|compute|render|video|platform|i18n|pack|core/(Worker|Thread|Arch|Hash|Log|Bench|ECS|Simd)|lua|pulse|data|playtest|roads|mechanics/(XpPickups|Telegraphs|Perks|Summons|Senses\w*|WoundsDisease|BossEncounter|BossSchedule|MobBehaviour)|core/SweptShapes|nav/(PathRequestQueue|NavMesh|CompositePlanner|GridLinks|GraphSearch)|\w+/SystemRegistration|core/(SystemAccess|DenseBuckets|Archive|PersistentEcs|SystemRegistration|EcsTransmute\w*|ParallelEcs\w*))|engine/\w+/(SystemAccess|Archive|PersistentEcs|SystemRegistration|EcsTransmute\w*|Gpu\w+|Fidelity)\.|engine/game/(GridFieldData|Planets|SoftlockMap|Dungeon|ProgressionData|Strategic\w*|PlanetSea\w*|ComputerPlayerHost|EncountersApi|Script\w*|Native\w*|\w*Api|LiveEdits|HostSystems|MechanicTrial|Playtest\w*|Avoidance|GpuOrca\w*|SharedMatch|MapPlanet\w*)\.")
CFG={"patches":{
 "direct_control":[("var ns = len(p.squad)","var ns: long = len(p.squad)")],
 "save":[("var val = 0\n\t\trun = archive.half(a, run)\n\t\tval = archive.wide(","var val: long = 0\n\t\trun = archive.half(a, run)\n\t\tval = archive.wide("),("a.numeric_mode==numeric_mode.numeric_mode()","!archive.converted(a)"),("\tif a.writing&&TODO(World::poolCount)!=COUNT____+non_scene_save_pool_count()+outside.persistent_ecs_component_count(outside.simulation_persistent_ecs2(g))+host_pools {\n\t\treturn false\n\t}\n",""),
  ("let count_ = archive.count(a, 0, 8)","let count_ = archive.count(a, 0, 2)"),("archive.count(a, rows!=0 ? size : 0, 8)","archive.count(a, rows!=0 ? size : 0, 4)")],
 "vision":[("\tlet at_x = [pairs.the(s.tab).dir[0].x]\n",""),("ways: at_x[0..len(pairs.the(s.tab).dir)*3]","ways: outside.flat_of(pairs.the(s.tab))"),("\tpairs.the(s.tab).dir[0].x = at_x[0]\n","")],
 "graphs":[("int(9223372036854775807)","2147483647")],
 "telegraphs":[("outside.in_place_in_place8(at_origin)","at_place"),("\tlet at_origin = [s.pose.origin]\n","\tlet at_place = [s.pose.origin.x, s.pose.origin.y, s.pose.yaw]\n"),("\ts.pose.origin = at_origin[0]\n","\ts.pose = AreaPose { origin: vec.V2 { x: at_place[0], y: at_place[1] }, yaw: at_place[2] }\n"),("outside.in_place_in_place9(p.origin)","[p.origin.x, p.origin.y, p.yaw]"),("outside.in_place_in_place10(a)","[num.zero(), a.radius, a.inner, a.half_angle, a.length, a.half_width]")],
 "script":[("struct ScriptEngine {\n}","struct ScriptEngine {\n\thooks: int\n\tstandard: int // which of StdFn are the engine's own, one bit each\n\tuser: bool\n\thost: fn(int, ptr, long) -> long // what is asked, and its numbers\n}")],
 "native":[("struct NativeModules {\n}","struct NativeModules { hooks: long }"),("NativeModules {\n\t\t\n","NativeModules {\n\t\thooks: 0\n")],
 "game_core":[("push(it.blob, int(v))\n\tpush(it.blob, int(v>>8))","push(it.blob, int(v&255))\n\tpush(it.blob, int(v>>8&255))")],
 "originals":[("let spawns = game_core.core_scratch(g).death_spawns\n\tpairs.clear(game_core.core_scratch(g).death_spawns)","let scratch = game_core.core_scratch(g)\n\tlet spawns = scratch.death_spawns\n\tscratch.death_spawns = []")],
 "skill_objects":[("let deaths = game_core.core_scratch(g).area_deaths\n\tpairs.clear(game_core.core_scratch(g).area_deaths)","let scratch = game_core.core_scratch(g)\n\tlet deaths = scratch.area_deaths\n\tscratch.area_deaths = []")],
 "progression":[("fn io(g: game.Game, a: archive.Archive, r: ProgUnitRow)","fn io(a: archive.Archive, r: ProgUnitRow)"),("in_.spawns = st.orb_queue\n\tpairs.clear(st.orb_queue)","in_.spawns = st.orb_queue\n\tst.orb_queue = []")],
 "xp_pickups":[("outside.perks_sound_pickups(len(s.orbs)>0 ? 1 : 0, len(s.orbs), s.next_id)","_sound_orbs(s)"),("outside.in_place_in_place6(c.collect_radius)","[c.collect_radius, c.magnet_radius, c.grab_radius, c.attract_speed, c.attract_accel, c.max_speed]")],
 "search_frontier":[("int(9223372036854775807)","2147483647")],
 "surface":[("struct SphereTables {\n\tdir: [vec.V3]\n","struct SphereTables {\n\tdir: [vec.V3]\n\tflat: [num.Num] // the same numbers in a row, once they are asked for\n"),("\treturn SphereTables {\n\t\tdir: [],","\treturn SphereTables {\n\t\tflat: [],\n\t\tdir: [],")],
 "crossing":[("return surface.SphereTables { ","return surface.SphereTables { flat: [], ")],
 "map_grid":[("\tlet at_x = [pairs.the(pairs.the(me.surf).tab).dir[0].x]\n\tl.middles = at_x[0..n*3]\n\tpairs.the(pairs.the(me.surf).tab).dir[0].x = at_x[0]\n","\tl.middles = outside.flat_of(pairs.the(pairs.the(me.surf).tab))\n")],
 "avoidance":[("let solved: [vec.V2] = []","let solved: [vec.V2] = array(s, vec.new_v2())"),("TODO(partial_sort)","pairs.sort_with(nb, (p1, p2) => _nearer(g, agents, p1, p2))"),("TODO(sort of a part)","sorted = len(nb)"),
  ("\t\treturn TODO(component without a row)","\t\treturn -1"),("cw2 = _wait(g, keep, crossing_scratch, person)\n","cw2 = _wait(g, keep, crossing_scratch, person)\n\t\tif cw2<0 { return true }\n"),("\t\tg.crossing_wait.data[n].peeked = true\n\t\tg.crossing_wait.data[n].peek_until = tick+outside.simulation_tick_rate(g)\n","\t\tif n>=0 {\n\t\t\tg.crossing_wait.data[n].peeked = true\n\t\t\tg.crossing_wait.data[n].peek_until = tick+outside.simulation_tick_rate(g)\n\t\t}\n")],
 "shared_match":[("\tlet host = host_systems2(g)\n\tlet characters = outside.system_registration_characters(g, host)\n\treturn outside.system_registration_line_clear(host, from+up, characters[g.character_unit.data[c].slot-1].pos+up)","\treturn outside.character_seen(pairs.the(g.core.script), g.character_unit.data[c].slot, from+up)"),("TODO(nth_element)","pairs.sort_with(out, (a, b) => _closer(g, center, a, b))"),("g.grid_body.data[old]!=pairs.the(now)","!_same_body(g.grid_body.data[old], pairs.the(now))"),('outside.json_get_fx(t.view, "flyHeight", num.ratio(24, 10))',"_fly_height(t)")],
 "planet_sea_volume":[("\t\tlet first = TODO(operator   of iter:previous.corners)\n",""),("TODO(std::equal)","_same_corners(previous, candidate, def.corner_base, n)")],
 "planets":[("TODO(std::is_sorted)","_rising(preserve_pose)")],
 "graph_search":[("nodes: [start][..]","nodes: [u32(start)]")],
 "boss_encounter":[("let words: [long] = array(20, 0)","let words: [long] = array(20, 0)\n\tlet known: [long] = [s.phase, s.started, s.phase_started, s.ready_at, s.last_tick, s.cursor, s.pending_attack, s.pending_key, s.busy ? 1 : 0, s.enraged ? 1 : 0, s.defeated ? 1 : 0, s.initialized ? 1 : 0]\n\tfor i in 0..12 { words[i] = known[i] }"),("\tlet rows = [[], []]\n\treturn rows[i]","\treturn []"),("TODO(std::copy_n)","for i in 0..min(len(s.add_next), 8) { words[12+i] = s.add_next[i] }"),("TODO(name in_place)","new_boss_step()"),("s.uses[s.pending_key] += 1","s.uses[s.pending_key] = get(s.uses, s.pending_key, 0)+1")],
 "dungeon":[("\tTODO(map.emplace)\n","")],
 "match_objectives":[("\t\t\ts.racers[","\t\t\tif has(s.racers, row.a) { return none }\n\t\t\ts.racers["),("\t\t\tso = !TODO(map.emplace).second\n",""),("TODO_std_array_int64_t_sizeof_","[long]")],
 "computer_player_host":[("var rs = chance.state(memory.rng)","var rs = unchecked(u64(chance.state(memory.rng)))"),("var ri = chance.inc(memory.rng)","var ri = unchecked(u64(chance.inc(memory.rng)))"),("chance.restore(memory.rng, rs, ri)","chance.restore(memory.rng, unchecked(long(rs)), unchecked(long(ri)))"),
  ("ri!=u64(player)*2+1","long(ri)!=player*2+1"),("var has_ = TODO(bad.has_value)","var has_ = memory.ctl_kind!=\"\""),
  ("\t\t\tif !a.writing {\n\t\t\t\tmemory.ctl\n\t\t\t\tmemory.ctl_kind = kind\n\t\t\t}\n\t\t\tif !pairs.the(expected).archive(a, memory.ctl, player) {\n\t\t\t\tarchive.fail(a)\n\t\t\t}\n\t\t} else if !a.writing {\n\t\t\tmemory.ctl = none\n\t\t}","\t\t\tpairs.stop(\"a registered player\")\n\t\t} else if !a.writing {\n\t\t\tmemory.ctl_kind = \"\"\n\t\t}"),("\tTODO(world of bad:World::pool)\n","\tpairs.stop(\"prediction\")\n"),("!TODO(bad.has_value)","state.ctl_kind==\"\""),("\t\t\tstate.ctl\n",""),("\t\tpairs.the(kind).update(g, state.ctl)\n","\t\tpairs.stop(\"a registered player\")\n")],
 "computer_player":[("\tme.ctl = TODO(value of bad:std::any)\n","")],
 "vehicle_systems":[("\t\t\tpools.place(out, pairs.the(rs).racers[int(x.racer-1)], x.input)\n","\t\t\tlet frame = vehicles.new_vehicle_frame()\n\t\t\tframe.input = x.input\n\t\t\tpools.place(out, pairs.the(rs).racers[int(x.racer-1)], frame)\n"),("&&TODO(world of pool:heap:VehicleFrame)",""),("pairs.the(d).controller.velocity==vec.V3 { x: num.zero(), y: num.zero(), z: num.zero() }","vec.square(pairs.the(d).controller.velocity)==num.zero()")],
 "encounters":[("TODO(std::data) ? 1 : 0, words: len(list)*8/8","0, words: 0")],
 "swept_shapes":[("\tif TODO(RequiresExpr) {\n\t\treturn p.z\n\t} else {\n\t}","\treturn p.z")],
 "internal":[("!pairs.the(st).user_scripts","true")],
 "orca_gpu_batch":[("gpu_orca.GpuOrcaBuffers { agents: gfx.new_handle(), neighbours: gfx.new_handle(), lines: gfx.new_handle(), velocities: gfx.new_handle() }","gpu_orca.GpuOrcaBuffers {  }")],
 "path_request_queue":[("me: PathRequestQueue2) {\n\tpairs.clear_map(me.cache)\n","me: PathRequestQueue2) {\n"),("\tlet me = new_path_request_queue2()\n\tme.cfg = new_path_queue_config()\n\tme.pending = []\n\tme.active = []\n\tme.cache = {}\n","\tlet me = new_path_request_queue2()\n\tme.cfg = new_path_queue_config()\n\tme.pending = []\n\tme.active = []\n")],
 "composite_planner":[("\tTODO(map.emplace)\n","")],
 "grid_links":[("TODO_GraphWithLinks_Graph_","GraphWithLinks"),("pairs.Pair { a: u, b: 0 }","pairs.Pair { a: u, b: long(0) }"),("off-mesh links\")\n\t\treturn\n","off-mesh links\")\n\t\treturn me\n"),("invalid off-mesh link\")\n\t\t\treturn\n","invalid off-mesh link\")\n\t\t\treturn me\n")],
 "heat_map":[("\tvar deep = 0.0\n","\tvar deep: f32 = 0.0\n")],
 "clones":[("TODO(one surface.SphereTables)","")],
 "perks":[("TODO_Book","battle_deck.Book"),("outside.in_place_in_place5(at_rng_state)","at_rng_state"),("let at_rng_state = [s.rng_state]","let at_rng_state: [long] = [unchecked(long(s.rng_state)), unchecked(long(s.rng_inc))]"),("s.rng_state = at_rng_state[0]","s.rng_state = unchecked(u64(at_rng_state[0]))"),("owner: w!=none ? 1 : 0","owner: w"),("\towner: int\n","\towner: Weigher?\n"),("\tme.store.used = me.before\n","\treturn\n")],
 "grid_fields":[("let blk = f.block_on[..]","let blk: [int] = map(f.block_on, x => x)"),("\t\tif TODO(enum constant native)==TODO(enum constant little) {\n\t\t\tif a.trace==none {\n\t\t\t\toutside.archive_block(a, len(runs)>0 ? 1 : 0, len(runs)*8)\n\t\t\t\treturn\n\t\t\t}\n\t\t}\n",""),
  ("outside.hash__bytes(ch, TODO(address in a list) ? 1 : 0, min(FIELD_CHUNK, f.w-x0)*8)","digest.whole(ch, f.v, l*cells(f)+y*f.w+x0, min(FIELD_CHUNK, f.w-x0))"),("FieldRule { kind: k.kind,","FieldRule { kind: map_fields.field_step_of(grid_field_data.ordinal_field_kernel_kind(k.kind)),"),("u64(random[0]), u64(random[1])","random[0], random[1]")],

 "commerce":[("\thave -= taken\n","\tif a.slot!=0 {\n\t\tsides.of(g, g.player_economy, a.slot).stock[r.currency] = have-taken\n\t} else {\n\t\ta.wallet = have-taken\n\t}\n"),("\tvar have = a.slot","\tlet have = a.slot")],
 "economy":[("pairs.Pair { a: int(pools.packed(o.target_))","pairs.Pair { a: pools.packed(o.target_)")],
 "environment":[("pairs.first_above(me.cum, d)-0","pairs.upper_by(me.cum, d, (v, x) => v<x)")],

 
 "prompts":[("texts.at(p.id, chr(':'))!=TODO(name npos)","texts.at(p.id, chr(':'))>=0")],
 "routes":[("-> TODO_value_type","-> vec.V3")],

 "flow_field":[("_cache(me, fi, cell) = best","_set_cache(me, fi, cell, best)")],
},"globals":{"gVisionToken":("vision_token",LONG)},"walks":{"NearestWeaponTargets":("$.ranking.items[..$.ranking.count_]","nemi::lib::mechanics::RankedWeaponTarget")},"idle":{"PathTimer","MoveToFlowTimed","Timed"},"not":re.compile(r"\b(Json|ArchiveWriter|ArchiveReader|ByteReader|ByteWriter|SystemRegistry|SystemAccess|lua_State|GpuKernel\w*|JsonDoc|RulesReader)\b|gfx::"),"unsaid":re.compile(r"engine/(gfx|compute(?!/ComputePolicy)|render|video|platform|lua|\w+/Gpu\w+|sim/(Pers|System|Native)|game/(Script|Native))"),"outside":OUT,"inside":re.compile(r"engine/fledge/(MapWays|MapCells|FogSight|PlanetSight|Telegraph|Perks|Summons|Vehicle|VehicleHarm|VehicleSeats|Encounters|BossSchedule|Traffic|TrafficTurns|TrafficRoutes|TrafficWalks|TrafficStops|CubeSphere|Dungeon|Planets?|People|Crowd\w*|Avoidance)\.h$|engine/game/(Fidelity|Planets|Dungeon|ComputerPlayerHost|Avoidance|SharedMatch|MapPlanet\w*|PlanetSea\w*|ProgressionData)\.|engine/mechanics/(?!EcsTransmute)|engine/vehicles/|engine/sim/(RecurringWork)|SweptShapes|engine/core/(HashPrimitives)|engine/sim/ProjectileProgram|engine/nav/(GridLinks|PathRequestQueue|CompositePlanner|GraphSearch)"),"modules":{"engine/core/Random.h":"chance","engine/game/Economy.cpp":"economy"},"foreign":{"digest","archive","num","vec","pools","sides","pairs","texts","chance","clones"},"calls":CALLS,"consts":{},"ctx_fields":{},"given":{"Archive":("archive.Archive",False),"Hasher":("digest.Hasher",False),"Random":("chance.Random",False),"SideRoster":("sides.Roster",False),"NeutralSide":("sides.Neutral",False)},
 "consts":{"kNullEntity":("pools.nobody()",ENT),"kOne":("num.one()",NUM)}}

SKIP={("StdRules","below"),("Lanes","ask")}
