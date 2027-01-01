"""Compare ScriptStd Lua calls with the standalone project VM on the same fixtures."""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.headless_speed import compare, measure


# Preserve the old openStdApi surface when its registration file goes away.
METHODS = """players alive defeat team_of is_wave_player wave_players presence victory_rules tickets score
territory territory_total winner set_winner rng_unit rng_below emit spawn spawn_on_cell free_spot
order has_orders pos owner waves wave_done lane_wave_sources wave_clock_ticks next_wave_tick
wave_objective wave_flow trigger_defs trigger_areas type_flags trig_init trig_enabled trig_fired
trig_edge trig_started trig_events trig_players trig_player_matches trig_count trig_targets
trig_owner_targets trig_area_update trig_script_condition trig_script_action alive_entity
trig_campaign wave_has_route wave_route is_unit var add_var player_slots stock add_resource
researched research set_type_disabled hp add_unit_flags stat deal_damage add_buff set_owner
message_index add_score set_tickets set_region_owner_by_name regions_owned nearest_enemy_structure
cast_player_ability reset_cooldowns set_production hostile ratio auto_build_rules type_cost
auto_built can_train find_auto_spot pay refund place_structure sell_rules unit_type""".split()
CONSTANTS = """PRES_ANY PRES_BUILT PRES_UNIT PRES_KEY PRES_STRUCTURE PRES_DEPLOYER EV_WAVE EV_TRAIN_DONE
EV_PLAYER_DEFEATED EV_MESSAGE EV_PLAYER_ABILITY EV_DIED EV_BUILD_DONE EV_RESEARCHED EV_CAPTURED
EV_REGION_CLAIMED EV_ABILITY EV_LEVEL_UP UNIT_SILENT EV_NOT_ENOUGH EV_TRIGGER_FIRED EV_SOLD
STAT_MAX_HP HOSTILE_NEUTRAL ORDER_MOVE ORDER_ATTACK_MOVE ORDER_ATTACK""".split()


def fixture(folder, case):
    project = folder / "project"
    (project / "scripts/std").mkdir(parents=True)
    (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
    suffix = "" if case in ("user", "bad") else "_" + case
    source = ROOT / "tests/fledge/modules" / f"project_core{suffix}_test.fdg"
    literals = {k: v.replace('""', '"') for k, v in
                re.findall(r'^const (\w+)=@"((?:[^"]|"")*)"$', source.read_text(), re.M)}
    for path, key in (("a.json", "MAP"), ("rules.json", "RULES")):
        (project / path).write_text(literals[key])
    for key, name in (("VICTORY", "victory"), ("WAVES", "waves"), ("STD", "triggers")):
        if key in literals:
            (project / "scripts/std" / (name + ".lua")).write_text(literals[key])
    script = "hooks.lua" if case == "dispatch" else "game.lua"
    key = {"bad": "BAD", "defs": "SOURCE"}.get(case, "USER")
    (project / "scripts" / script).write_text(literals[key])
    return project


def surface(game):
    # Parse every name without invoking an operation with missing arguments.
    # Execute every constant and compare the values to Lua's registration.
    assert len(set(METHODS)) == 88 and len(set(CONSTANTS)) == 27
    rules = game / "rules.json"
    data = json.loads(rules.read_text())
    del data["triggers"]
    rules.write_text(json.dumps(data))
    (game / "scripts/std/triggers.lua").write_text("function std.triggers(t) end")
    calls = "\n".join(f"core.{name}()" for name in METHODS)
    values = "\n".join(f'game.log("{key}",core.{key})' for key in CONSTANTS)
    (game / "scripts/hooks.lua").write_text(f"function on_start()\nif false then\n{calls}\nend\n{values}\nend")


def trace(exe, project):
    p = subprocess.run([exe, "--project", ".", "--seed", "7", "--max-seconds", "1"],
                       cwd=project, text=True, capture_output=True, timeout=120)
    assert p.returncode == 0, (exe.name, p.returncode)
    lines = [row for row in (p.stdout + p.stderr).splitlines() if row.startswith(("[script", "Checksum:"))]
    assert len(lines) > 1 and sum(row.startswith("Checksum:") for row in lines) == 1, lines
    return lines


def timed(project, runners, args):
    rules = json.loads((project / "rules.json").read_text())
    rules["victory"] = {"mode": "survive", "seconds": 600}
    (project / "rules.json").write_text(json.dumps(rules))
    (project / "scripts/std/triggers.lua").write_text("""std.period.triggers = 20
function std.triggers(t)
  if core.trig_script_condition(1,1,1) then core.trig_script_action(1,1,2,nil,3,0,6) end
end""")
    (project / "scripts/hooks.lua").write_text("""function gate(c)
  return c.args.tag=="pass"
end
function apply(c)
  core.add_var("count",fx(1))
  if c.args.tag=="outer" then core.trig_script_action(1,2,1,nil,7,0,9) end
end""")
    result = compare(lambda side: measure(runners[side], project, None, args), args.repeat)
    print(json.dumps(result), flush=True)
    assert result["ticks"] == args.seconds * 20 and not result["slower"]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("--repeat", type=int, default=0)
    parser.set_defaults(seed=7, workers=0, seconds=120, timeout=120)
    args = parser.parse_args()
    runners = args.native.resolve(strict=True), args.fledge.resolve(strict=True)
    assert not runners[0].samefile(runners[1])
    for case in ("user", "bad", "defs", "events", "waves", "dispatch", "surface"):
        with tempfile.TemporaryDirectory() as work:
            project = fixture(Path(work), "dispatch" if case == "surface" else case)
            if case == "surface":
                surface(project)
            native, actual = [trace(exe, project) for exe in runners]
            assert native == actual, (case, native, actual)
            if case != "bad":
                assert not any(line.startswith("[script error") for line in actual), case
            if case == "surface":
                assert [line.split()[2] for line in actual if line.startswith("[script")] == CONSTANTS
            print(case, len(actual) - 1, next(s for s in actual if s.startswith("Checksum:")), flush=True)
            if case == "dispatch" and args.repeat:
                timed(project, runners, args)


if __name__ == "__main__":
    main()
