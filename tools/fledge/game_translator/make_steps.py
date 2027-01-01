import re
S={"economy":"economy.sys_economy","fields":"economy.sys_fields","production":"economy.sys_production","construction":"economy.sys_construction","settlers":"settlers.sys_settlers","lanes":"lanes.sys_lanes","garrison":"economy.sys_garrison","waves":"game_core.sys_script_waves","neutrals":"world.sys_neutrals","orders":"units.sys_orders","mech":"mech.sys_mech","abilities":"combat.sys_abilities","effects":"effects.sys_effects","originals":"originals.sys_originals","targeting":"combat.sys_targeting","fieldops":"field_ops.tick_field_ops","weapon.cadence":"game_core.sys_weapon_cadence","movement":"units.sys_movement","weapons":"combat.sys_weapons","projectiles":"combat.sys_projectiles","encounters":"encounters.tick_encounters","commerce":"commerce.tick_commerce","raid":"raid.tick_raid","progression":"progression.tick_progression","environment":"environment.tick_environment","death":"combat.sys_death","capture":"world.sys_capture","creep":"world.sys_creep","gridfields":"grid_fields.tick_grid_fields","vision":"vision.sys_vision","environment3":"environment.tick_environment_fog","modes":"modes.sys_modes","victory":"game_core.sys_script_victory","triggers":"game_core.sys_script_triggers","traffic":"traffic.tick_traffic_collect","dungeon":"dungeon.sys_dungeon","fidelity":"fidelity.sys_fidelity","transit":"planets.sys_transit","heat.walls":"heat_map.update_walls","outcome":"game_core.freeze_outcome","gameplayClock":"game_core.gameplay_clock"}
mods=sorted({v.split(".")[0] for v in S.values()}|{"game","crossing","script","command","num","vec","pools","game_core","computer_player_host"})
print("use c as std_c\n"+"".join(f"use game/{m}\n" for m in mods)+"\n// One system on a state of a match, for the comparison with C++.\n@export(nemi_game_fdg_step) fn step(name: str, words: [long]) -> [long]! {\n\tlet g = game.new_game()\n\tcrossing.load(g, crossing.Row { w: words, at: 0 })\n\tg.core.script = script.new_engine(0, 255, false, (what, at, n) => 0)\n\t_run(g, name)\n\tlet out: [long] = []\n\tcrossing.save(g, out, [])\n\treturn out\n}\n\n// A command of a player: its numbers are behind those of the match.\n@export(nemi_game_fdg_command) fn command_of(words: [long], at: int) -> [long]! {\n\tlet g = game.new_game()\n\tcrossing.load(g, crossing.Row { w: words, at: 0 })\n\tg.core.script = script.new_engine(0, 255, false, (what, at, n) => 0)\n\tlet c = command.new_command()\n\tc.tick = words[at]\n\tc.player = int(words[at+1])\n\tc.flags = int(words[at+2])\n\tc.type_ = int(words[at+3])\n\tc.seq = words[at+4]\n\tc.target_ = pools.unpacked(unchecked(u64(words[at+5])))\n\tc.point = vec.V3 { x: num.of_bits(unchecked(u64(words[at+6]))), y: num.of_bits(unchecked(u64(words[at+7]))), z: num.of_bits(unchecked(u64(words[at+8]))) }\n\tc.param = words[at+9]\n\tvar i = at+11\n\tfor _ in 0..int(words[at+10]) {\n\t\tpush(c.units, pools.unpacked(unchecked(u64(words[i]))))\n\t\ti += 1\n\t}\n\tfor k in i..len(words) { push(c.args_, words[k]) }\n\tgame_core.apply_command(g, c)\n\tlet out: [long] = []\n\tcrossing.save(g, out, [])\n\treturn out\n}\n\n// What a computer player does before a step: the match, then the commands it sends, all in one list behind the length of the match.\n@export(nemi_game_fdg_think) fn think(words: [long], player: int, seed: long) -> [long]! {\n	let g = game.new_game()\n	crossing.load(g, crossing.Row { w: words, at: 0 })\n	g.core.script = script.new_engine(0, 255, false, (what, at, n) => 0)\n	computer_player_host.computer_player_update(g, player, seed)\n	let out: [long] = [0]\n	crossing.save(g, out, [])\n	out[0] = len(out)\n	for c in g.sent {\n		for v in [long(c.player), c.flags, c.type_, unchecked(long(pools.packed(c.target_))), unchecked(long(num.bits(c.point.x))), unchecked(long(num.bits(c.point.y))), unchecked(long(num.bits(c.point.z))), c.param, len(c.units)] { push(out, v) }\n		for u in c.units { push(out, unchecked(long(pools.packed(u)))) }\n		push(out, len(c.args_))\n		for a in c.args_ { push(out, a) }\n	}\n	return out\n}\n\nfn _run(g: game.Game, name: str) {")
print("\n".join(f'\tif name=="{k}" {{ {v}(g) }}' for k,v in S.items())+"\n}")
print('''
// A match that C++ hands over for a while: it lies in a memory of its own, C++ holds the function and calls it with an operation.
let _KEPT = std_c.is_null(std_c.null())

struct Match { g: game.Game, out: [long], names: [str] }

extern fn _move(to, from: ptr, bytes: long) = "memcpy"
extern fn _longs_at(a: [long], from: long) -> ptr = "fdg_c_offset"

fn _taken(at: ptr, n: long) -> [long] {
	let out = array(int(n), long(0))
	_move(_longs_at(out, 0), at, n*8)
	return out
}

@export(nemi_game_fdg_match) fn match_of(hooks, standard, modules: int, host: fn(int, ptr, long) -> long) -> fn(int, long, ptr, long) -> long {
	let m = Match { g: game.new_game(), out: [], names: [] }
	m.g.core.script = script.new_engine(hooks, standard, true, host)
	m.g.core.native.hooks = modules
	return (what, a, at, n) => _operate(m, what, a, at, n)
}

fn _operate(m: Match, what: int, a: long, at: ptr, n: long) -> long {
	let g = m.g
	if what==0 { crossing.load(g, crossing.Row { w: _taken(at, n), at: 0 }) } // the match from C++
	if what==6 { crossing.refresh(g, crossing.Row { w: _taken(at, n), at: 0 }) } // and what a script did to it
	if what==1 { // a system
		_run_at(g, int(a))
		game.flush(g)
	}
	if what==2 { game_core.apply_command(g, _command_at(_taken(at, n), 0)) }
	if what==3 { // a computer player
		computer_player_host.computer_player_update(g, int(a), _taken(at, n)[0])
	}
	if what==4 { // how many words the match has: their number, that of the sections, the sections, the words; then the commands
		let words: [long] = []
		let cuts: [long] = []
		crossing.save(g, words, cuts)
		m.out = [len(words), len(cuts)]
		for c in cuts { push(m.out, c) }
		for w in words { push(m.out, w) }
		_sent(g, m.out)
		return len(m.out)
	}
	if what==5 { _move(at, _longs_at(m.out, 0), n*8) }
	return 1
}

fn _command_at(words: [long], at: int) -> command.Command {
	let c = command.new_command()
	c.tick = words[at]
	c.player = int(words[at+1])
	c.flags = int(words[at+2])
	c.type_ = int(words[at+3])
	c.seq = words[at+4]
	c.target_ = pools.unpacked(unchecked(u64(words[at+5])))
	c.point = vec.V3 { x: num.of_bits(unchecked(u64(words[at+6]))), y: num.of_bits(unchecked(u64(words[at+7]))), z: num.of_bits(unchecked(u64(words[at+8]))) }
	c.param = words[at+9]
	var i = at+11
	for _ in 0..int(words[at+10]) {
		push(c.units, pools.unpacked(unchecked(u64(words[i]))))
		i += 1
	}
	for k in i..len(words) { push(c.args_, words[k]) }
	return c
}

fn _sent(g: game.Game, out: [long]) {
	for c in g.sent {
		for v in [long(c.player), c.flags, c.type_, unchecked(long(pools.packed(c.target_))), unchecked(long(num.bits(c.point.x))), unchecked(long(num.bits(c.point.y))), unchecked(long(num.bits(c.point.z))), c.param, len(c.units)] { push(out, v) }
		for u in c.units { push(out, unchecked(long(pools.packed(u)))) }
		push(out, len(c.args_))
		for a in c.args_ { push(out, a) }
	}
	g.sent = []
}

fn _run_at(g: game.Game, i: int) {''')
print("\n".join(f'\tif i=={i} {{ {v}(g) }}' for i,v in enumerate(S.values()))+"\n}")
open("systems.h","w").write("// The systems of the game that Fledge runs, by number.\ninline const char* const kGameSystems[] = {"+", ".join(f'"{k}"' for k in S)+"};\n")
